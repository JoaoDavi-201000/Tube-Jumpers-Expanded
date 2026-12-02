#include "tj/game.hpp"
#include <fstream>
#include <iostream>
using namespace tj;
static void check(bool condition, const char *message) {
  if (!condition)
    throw std::runtime_error(message);
}
int main(int argc, char **argv) {
  try {
    if (argc > 1 && std::string(argv[1]) == "--self-test") {
      Data data(argv[2]);
      check(data.achievements.size() == 31, "achievement definitions");
      check(data.patterns.size() == 24, "wave definitions");
      check(roundEven(2.5) == 2 && roundEven(3.5) == 4 && roundEven(-2.5) == -2,
            "banker rounding");
      check(levelFor(24.9) == 0 && levelFor(25) == 25 &&
                levelFor(INFINITY) == 0,
            "difficulty boundaries");
      check(!validBindings({"KeyW", "KeyW", "KeyZ", "KeyM"}),
            "duplicate bindings rejected");
      check(validBindings({"KeyW", "Space", "Digit1", "ArrowUp"}),
            "valid bindings");
      check(!validLayout({}), "bad layout rejected");
      check(validLayout(defaultLayout(320, 568)), "default layout");
      check(validateName("João Davi")["ok"], "Unicode name");
      check(!validateName("A\nB")["ok"].get<bool>(),
            "control characters rejected");
      check(!validateName(std::string(25, 'a'))["ok"].get<bool>(),
            "long name rejected");
      auto area =
          areaCentroid(clipBelow({{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}, 0));
      check(std::abs(area.area - 2) < 1e-12 &&
                std::abs(area.center.y + .5) < 1e-12,
            "submerged centroid");
      check(!overlaps({{0, 0}, {1, 0}, {1, 1}, {0, 1}},
                      {{2, 0}, {3, 0}, {3, 1}, {2, 1}}),
            "sensor separation");
      // These exact values come from the supplied Planck implementation.
      // A cyclically shifted box or algebraically rewritten interpolation
      // changes buoyancy/contacts enough to alter long AI outcomes.
      b2PolygonShape box;
      for (bool transformed : {false, true}) {
        if (transformed)
          box.SetAsBox(1.5, .25, {0, 0}, 0);
        else
          box.SetAsBox(1.5, .25);
        const Vec vertices[] = {{1.5, -.25}, {1.5, .25},
                                {-1.5, .25}, {-1.5, -.25}};
        const Vec normals[] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        for (int i = 0; i < 4; ++i) {
          check(box.m_vertices[i] == vertices[i], "Planck box vertex order");
          check(box.m_normals[i] == normals[i], "Planck box normal order");
        }
      }
      b2ClipVertex input[2]{}, output[2]{};
      input[0].v.Set(.1, .2);
      input[1].v.Set(.9, .3);
      check(b2ClipSegmentToLine(output, input, {1, 0}, .4, 0) == 2,
            "clipped segment has two points");
      check(output[1].v.x == .4000000000000001 &&
                output[1].v.y == .23750000000000002,
            "Planck weighted clipping rounding");
      std::cout << "core boundary cases passed\n";
      return 0;
    }
    Data data(argc > 1 ? argv[1] : ".");
    Json request;
    std::cin >> request;
    auto tmp = std::filesystem::temp_directory_path() / "tj-probe-saves";
    Storage storage(tmp);
    Game g(data, storage, request.value("seed", 1u));
    g.testMode = true;
    g.chooseMode(request.value("mode", "classic"));
    g.chooseCount(request.value("count", 2));
    for (auto &i : request.value("ai", Json::array()))
      g.toggleAI(i);
    if (request.contains("aiDifficulty"))
      for (auto &s : g.setup)
        if (s.type == "ai")
          s.aiDifficulty = request["aiDifficulty"];
    if (!g.start())
      throw std::runtime_error("start failed");
    for (int i = 0; i < int(g.players.size()); ++i)
      g.ready(i);
    int frames = request.value("frames", 500);
    double dt = request.value("dt", .02);
    Json traces = Json::array();
    for (int i = 0; i < frames; ++i) {
      if (request.value("protectOthers", false))
        for (auto &p : g.players)
          if (p.id != 0)
            p.protectedUntil = 1e9;
      for (auto &op : request.value("operations", Json::array())) {
        if (op.at("frame") != i)
          continue;
        auto type = op.at("type").get<std::string>();
        if (type == "pause")
          g.pause();
        else if (type == "resume")
          g.resume();
        else if (type == "die")
          g.die(op.at("player"));
        else if (type == "spawnObject")
          g.spawnObject(op.at("index"));
        else if (type == "velocity")
          g.players.at(op.at("player"))
              .entity->body->SetLinearVelocity(vector(op.at("value")));
        else if (type == "position") {
          auto b = g.players.at(op.at("player")).entity->body;
          b->SetTransform(vector(op.at("value")), b->GetAngle());
        }
      }
      for (int id = 0; id < 4; ++id)
        g.held[id] = request.value("hold", false);
      if (request.contains("actions"))
        for (auto &a : request["actions"])
          if (a["frame"] == i) {
            int id = a["player"];
            if (id >= 0 && id < 4)
              g.held[id] = a["pressed"];
          }
      g.frame(dt);
      if (i % request.value("sampleEvery", 1) == 0)
        { auto trace=g.trace();if(request.value("debugConstraints",false)){Json joints=Json::array(),contacts=Json::array();for(auto j=g.physics->world.GetJointList();j;j=j->GetNext()){auto f=j->GetReactionForce(1);joints.push_back({{"x",f.x},{"y",f.y},{"torque",j->GetReactionTorque(1)}});}for(auto c=g.physics->world.GetContactList();c;c=c->GetNext()){Json points=Json::array();for(int n=0;n<c->GetManifold()->pointCount;++n){auto &p=c->GetManifold()->points[n];points.push_back({{"normal",p.normalImpulse},{"tangent",p.tangentImpulse}});}contacts.push_back(points);}Json masses=Json::array();for(auto &e:g.entities)if(!e->destroyed)for(auto &[id,b]:e->bodies){auto c=b->GetLocalCenter();masses.push_back({{"node",id},{"mass",b->GetMass()},{"inertia",b->GetInertia()},{"cx",c.x},{"cy",c.y}});}trace["masses"]=masses;trace["jointImpulses"]=joints;trace["contactImpulses"]=contacts;}traces.push_back(trace); }
    }
    std::cout << Json{{"traces", traces}, {"events", g.events}}.dump();
    return 0;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
