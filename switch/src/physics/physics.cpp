#include "tj/physics.hpp"
#include <set>
#include <unordered_map>
namespace tj {
void Physics::PostSolve(b2Contact *contact, const b2ContactImpulse *impulse) {
  auto node = [](b2Fixture *fixture) {
    auto info = static_cast<FixtureInfo *>(fixture->GetUserData());
    return info ? info->node : std::string();
  };
  // Source listeners reduce Planck's cumulative island-report arrays.
  const double normal = impulse->reportedNormalImpulse;
  const double tangent = impulse->reportedTangentImpulse;
  impulses.push_back({{"a", node(contact->GetFixtureA())},
                      {"b", node(contact->GetFixtureB())},
                      {"normal", normal},
                      {"tangent", tangent}});
}
Json component(const Json &n, const std::string &type) {
  for (auto &c : n.at("components"))
    if (c["type"] == type)
      return c["data"];
  return nullptr;
}
Json descendants(const Json &nodes, const Json &root) {
  std::set<std::string> ids{root.at("id").get<std::string>()};
  bool changed = true;
  while (changed) {
    changed = false;
    for (auto &n : nodes)
      if (ids.count(n["parent"].get<std::string>()) &&
          !ids.count(n["id"].get<std::string>())) {
        ids.insert(n["id"].get<std::string>());
        changed = true;
      }
  }
  Json a = Json::array();
  for (auto &n : nodes)
    if (ids.count(n["id"].get<std::string>()))
      a.push_back(n);
  return a;
}
Area areaCentroid(const std::vector<Vec> &p) {
  if (p.size() < 3)
    return {0, {0, 0}};
  double twice = 0, x = 0, y = 0;
  for (size_t i = 0; i < p.size(); ++i) {
    auto a = p[i], b = p[(i + 1) % p.size()];
    double cross = a.x * b.y - b.x * a.y;
    twice += cross;
    x += (a.x + b.x) * cross;
    y += (a.y + b.y) * cross;
  }
  return std::abs(twice) < 1e-12
             ? Area{0, {0, 0}}
             : Area{std::abs(twice / 2), {x / (3 * twice), y / (3 * twice)}};
}
std::vector<Vec> clipBelow(const std::vector<Vec> &p, double y) {
  std::vector<Vec> out;
  for (size_t i = 0; i < p.size(); ++i) {
    auto a = p[i], b = p[(i + 1) % p.size()];
    bool ia = a.y <= y, ib = b.y <= y;
    if (ia)
      out.push_back(a);
    if (ia != ib) {
      double t = (y - a.y) / (b.y - a.y);
      out.push_back({a.x + t * (b.x - a.x), y});
    }
  }
  return out;
}
std::vector<Vec> fixturePolygon(b2Fixture *f) {
  std::vector<Vec> p;
  auto s = f->GetShape();
  if (s->GetType() == b2Shape::e_polygon) {
    auto poly = static_cast<b2PolygonShape *>(s);
    for (int i = 0; i < poly->m_count; ++i)
      p.push_back(f->GetBody()->GetWorldPoint(poly->m_vertices[i]));
  } else if (s->GetType() == b2Shape::e_circle) {
    auto circle = static_cast<b2CircleShape *>(s);
    auto c = f->GetBody()->GetWorldPoint(circle->m_p);
    for (int i = 0; i < 64; ++i) {
      double a = i * std::acos(-1) / 32;
      p.push_back(c + Vec{circle->m_radius * jsmath::cos(a),
                          circle->m_radius * jsmath::sin(a)});
    }
  }
  return p;
}
bool overlaps(const std::vector<Vec> &a, const std::vector<Vec> &b,
              double margin) {
  if (a.size() < 3 || b.size() < 3)
    return false;
  for (auto *poly : {&a, &b})
    for (size_t i = 0; i < poly->size(); ++i) {
      auto p = (*poly)[i], q = (*poly)[(i + 1) % poly->size()];
      Vec normal{-(q.y - p.y), q.x - p.x};
      double amin = INFINITY, amax = -INFINITY, bmin = INFINITY,
             bmax = -INFINITY;
      for (auto v : a) {
        double d = b2Dot(normal, v);
        amin = std::min(amin, d);
        amax = std::max(amax, d);
      }
      for (auto v : b) {
        double d = b2Dot(normal, v);
        bmin = std::min(bmin, d);
        bmax = std::max(bmax, d);
      }
      double tolerance = margin * normal.Length();
      if (amax + tolerance < bmin || bmax + tolerance < amin)
        return false;
    }
  return true;
}
void Physics::PreSolve(b2Contact *c, const b2Manifold *) {
  if (!fast)
    return;
  auto a = static_cast<Entity *>(c->GetFixtureA()->GetBody()->GetUserData()),
       b = static_cast<Entity *>(c->GetFixtureB()->GetBody()->GetUserData());
  if (a && b && a->player >= 0 && b->player >= 0)
    c->SetEnabled(false);
}
Fluid &Physics::addFluid(b2Fixture *f, uint32_t m, double s, double d,
                         double drag, double a) {
  fluids.push_back({f, m, s, d, drag, a});
  return fluids.back();
}
void Physics::remove(b2Body *b) {
  fluids.erase(
      std::remove_if(fluids.begin(), fluids.end(),
                     [&](auto &f) { return f.fixture->GetBody() == b; }),
      fluids.end());
  world.DestroyBody(b);
}
void Physics::destroy(Entity &e) {
  if (e.destroyed)
    return;
  if (e.body) {
    e.lastPosition = e.body->GetPosition();
    e.lastVelocity = e.body->GetLinearVelocity();
  }
  for (auto &[id, b] : e.bodies)
    remove(b);
  e.destroyed = true;
}
std::unique_ptr<Entity> Physics::make(const Json &nodes,
                                      const std::string &kind,
                                      const Json &position) {
  auto e = std::make_unique<Entity>();
  e->nodes = nodes;
  std::map<std::string, Json> map;
  for (auto &n : nodes)
    map[n["id"].get<std::string>()] = n;
  Json root;
  for (auto &n : nodes)
    if (!map.count(n["parent"].get<std::string>())) {
      root = n;
      break;
    }
  if (root.is_null())
    throw std::runtime_error("Entity has no root");
  e->kind = kind.empty() ? root["name"].get<std::string>() : kind;
  struct Transform {
    Vec p, scale;
    double angle;
  };
  std::map<std::string, Transform> ts;
  std::function<Transform(const Json &)> transform = [&](const Json &n) {
    std::string id = n["id"];
    if (ts.count(id))
      return ts.at(id);
    auto q = n["rotation"];
    Transform t{vector(n["position"]), vector(n["scale"]),
                2 * jsmath::atan2(q["z"].get<double>(), q["w"].get<double>())};
    std::string parent = n["parent"];
    if (map.count(parent)) {
      auto p = transform(map.at(parent));
      t.p = p.p + rotate({t.p.x * p.scale.x, t.p.y * p.scale.y}, p.angle);
      t.scale = {p.scale.x * t.scale.x, p.scale.y * t.scale.y};
      t.angle += p.angle;
    } else if (!position.is_null())
      t.p = vector(position);
    ts[id] = t;
    return t;
  };
  std::map<std::string, b2Body *> bodies;
  for (auto &n : nodes) {
    auto rb = component(n, "Rigidbody2D");
    if (rb.is_null())
      continue;
    auto t = transform(n);
    b2BodyDef d;
    int type = rb["m_BodyType"];
    d.type = type == 0   ? b2_dynamicBody
             : type == 1 ? b2_kinematicBody
                         : b2_staticBody;
    d.position = t.p;
    d.angle = t.angle;
    d.linearDamping = rb["m_LinearDrag"];
    d.angularDamping = rb["m_AngularDrag"];
    d.gravityScale = rb["m_GravityScale"];
    d.fixedRotation = (rb["m_Constraints"].get<int>() & 4) != 0;
    d.allowSleep = rb["m_SleepingMode"] != 0;
    d.awake = true;
    d.userData = e.get();
    auto b = world.CreateBody(&d);
    std::string id = n["id"];
    bodies[id] = b;
    e->bodies.emplace_back(id, b);
    if (n["id"] == root["id"])
      e->body = b;
  }
  std::function<b2Body *(const Json &)> owner = [&](const Json &n) -> b2Body * {
    std::string id = n["id"], p = n["parent"];
    return bodies.count(id) ? bodies.at(id)
           : map.count(p)   ? owner(map.at(p))
                            : nullptr;
  };
  for (auto &n : nodes) {
    auto b = owner(n);
    if (!b)
      continue;
    auto t = transform(n);
    std::string bid;
    for (auto &[id, body] : e->bodies)
      if (body == b)
        bid = id;
    auto bt = transform(map.at(bid));
    auto offset = rotate(t.p - bt.p, -bt.angle);
    for (auto &c : n["components"]) {
      auto d = c["data"];
      std::string type = c["type"];
      b2PolygonShape poly;
      b2CircleShape circle;
      b2Shape *shape = nullptr;
      if (type == "BoxCollider2D") {
        auto o = vector(d["m_Offset"]);
        auto center =
            rotate({o.x * t.scale.x, o.y * t.scale.y}, t.angle - bt.angle);
        auto size = vector(d["m_Size"]);
        poly.SetAsBox(size.x * std::abs(t.scale.x) / 2,
                      size.y * std::abs(t.scale.y) / 2, offset + center,
                      t.angle - bt.angle);
        shape = &poly;
      } else if (type == "CircleCollider2D") {
        auto o = vector(d["m_Offset"]);
        circle.m_p = offset + Vec{o.x * t.scale.x, o.y * t.scale.y};
        circle.m_radius = d["m_Radius"].get<double>() *
                          std::max(std::abs(t.scale.x), std::abs(t.scale.y));
        shape = &circle;
      } else if (type == "PolygonCollider2D") {
        std::vector<Vec> points;
        for (auto &p : d["m_Points"]["m_Paths"][0]) {
          auto v = vector(p);
          points.push_back(offset + rotate({v.x * t.scale.x, v.y * t.scale.y},
                                           t.angle - bt.angle));
        }
        if (points.size() > 12)
          throw std::runtime_error("Unsupported polygon vertex count");
        poly.Set(points.data(), int(points.size()));
        shape = &poly;
      }
      if (shape && d.value("m_Enabled", 0)) {
        bool material = d.contains("m_Material") &&
                        !d["m_Material"].value("guid", std::string()).empty();
        b2FixtureDef fd;
        fd.shape = shape;
        fd.density =
            d.value("m_Density", 1.) == 0 ? 1 : d.value("m_Density", 1.);
        fd.friction = material ? 0 : .4;
        fd.restitution = material ? .5 : 0;
        fd.isSensor = d.value("m_IsTrigger", 0) != 0;
        e->fixtureInfo.push_back({e.get(), n["layer"], false, n["id"]});
        fd.userData = &e->fixtureInfo.back();
        e->fixtures.push_back(b->CreateFixture(&fd));
      }
      if (type == "SpriteRenderer")
        e->sprites.push_back({b, offset, t.scale, t.angle - bt.angle, d});
    }
  }
  for (auto &[id, b] : e->bodies) {
    auto rb = component(map.at(id), "Rigidbody2D");
    b2MassData md;
    b->GetMassData(&md);
    double mass = rb["m_Mass"], ratio = md.mass ? mass / md.mass : 1;
    md.mass = mass;
    md.I = md.I ? md.I * ratio : ((rb["m_Constraints"].get<int>() & 4) ? 0 : 1);
    b->SetMassData(&md);
  }
  for (auto &n : nodes) {
    auto d = component(n, "HingeJoint2D");
    if (d.is_null() || !d.value("m_Enabled", 0))
      continue;
    std::string id = n["id"];
    if (!bodies.count(id))
      continue;
    b2Body *other = nullptr;
    for (auto &candidate : nodes)
      if (candidate["id"] != n["id"] &&
          !component(candidate, "Rigidbody2D").is_null()) {
        other = bodies.at(candidate["id"].get<std::string>());
        break;
      }
    if (!other)
      continue;
    b2RevoluteJointDef jd;
    jd.bodyA = bodies.at(id);
    jd.bodyB = other;
    jd.collideConnected = d["m_EnableCollision"].get<int>() != 0;
    jd.localAnchorA = vector(d["m_Anchor"]);
    jd.localAnchorB = vector(d["m_ConnectedAnchor"]);
    jd.enableLimit = d["m_UseLimits"].get<int>() != 0;
    jd.lowerAngle =
        d["m_AngleLimits"]["m_LowerAngle"].get<double>() * std::acos(-1) / 180;
    jd.upperAngle =
        d["m_AngleLimits"]["m_UpperAngle"].get<double>() * std::acos(-1) / 180;
    jd.enableMotor = d["m_UseMotor"].get<int>() != 0;
    jd.motorSpeed =
        d["m_Motor"]["m_MotorSpeed"].get<double>() * std::acos(-1) / 180;
    jd.maxMotorTorque = d["m_Motor"]["m_MaximumMotorForce"];
    world.CreateJoint(&jd);
  }
  for (auto &c : root["components"])
    if (c["type"] == "MonoBehaviour" && c["data"].value("script", "") == "Tube")
      e->script = c["data"];
  return e;
}
void Physics::buoyancy() {
  if (!steps)
    return;
  for (auto &fluid : fluids) {
    auto water = fixturePolygon(fluid.fixture);
    for (auto b = world.GetBodyList(); b; b = b->GetNext()) {
      auto e = static_cast<Entity *>(b->GetUserData());
      if (b->GetType() != b2_dynamicBody ||
          (e && e->lifecycle.is_object() &&
           e->lifecycle.value("phase", "") == "sinking"))
        continue;
      for (auto f = b->GetFixtureList(); f; f = f->GetNext()) {
        auto info = static_cast<FixtureInfo *>(f->GetUserData());
        int layer = info ? info->layer : 0;
        if (!(fluid.mask & (1u << layer)))
          continue;
        auto poly = fixturePolygon(f);
        double skin =
            fluid.fixture->GetShape()->m_radius +
            (f->GetType() == b2Shape::e_circle ? 0 : f->GetShape()->m_radius);
        if (!overlaps(poly, water, skin))
          continue;
        auto sub = areaCentroid(clipBelow(poly, fluid.surface));
        if (sub.area < 1e-8)
          continue;
        auto v = b->GetLinearVelocityFromWorldPoint(sub.center);
        b->ApplyForce({-fluid.drag * sub.area * v.x,
                       9.81 * b->GetGravityScale() * fluid.density * sub.area -
                           fluid.drag * sub.area * v.y},
                      sub.center, true);
        if (b->GetMass())
          b->ApplyTorque(-fluid.angularDrag * sub.area * b->GetInertia() /
                             b->GetMass() * b->GetAngularVelocity(),
                         true);
      }
    }
  }
}
bool Physics::waterContact(b2Body *b, bool waveOnly) const {
  for (auto edge = b->GetContactList(); edge; edge = edge->next) {
    auto c = edge->contact;
    if (!c->IsTouching())
      continue;
    for (auto &f : fluids)
      if (c->GetFixtureA() == f.fixture || c->GetFixtureB() == f.fixture) {
        auto info = static_cast<FixtureInfo *>(f.fixture->GetUserData());
        if (!waveOnly || (info && info->wave))
          return true;
      }
  }
  return false;
}
} // namespace tj
