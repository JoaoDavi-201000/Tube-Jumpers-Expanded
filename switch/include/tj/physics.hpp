#pragma once
#include "tj/visual_pose.hpp"
#include "tj/core.hpp"
#include <Box2D/Box2D.h>
#include <deque>
#include <memory>
namespace tj {
using Vec = b2Vec2;
inline Vec rotate(Vec p, double a) {
  return {jsmath::cos(a) * p.x - jsmath::sin(a) * p.y,
          jsmath::sin(a) * p.x + jsmath::cos(a) * p.y};
}
inline Vec vector(const Json &p) {
  return {p.value("x", 0.), p.value("y", 0.)};
}
struct Entity;
struct FixtureInfo {
  Entity *entity = nullptr;
  int layer = 0;
  bool wave = false;
  std::string node;
};
struct Sprite {
  b2Body *body;
  Vec local, scale;
  double angle;
  Json data;
};
struct Fluid {
  b2Fixture *fixture;
  uint32_t mask;
  double surface, density, drag, angularDrag;
};
struct Entity {
  const unsigned long long visualId=visualIdentity();
  std::string kind;
  Json nodes, script;
  std::vector<std::pair<std::string, b2Body *>> bodies;
  std::vector<Sprite> sprites;
  std::vector<b2Fixture *> fixtures;
  std::deque<FixtureInfo> fixtureInfo;
  b2Body *body = nullptr;
  Vec lastPosition{0, 0}, lastVelocity{0, 0};
  bool destroyed = false;
  int player = -1, netId = 0;
  Json lifecycle = nullptr;
  Json expiry = nullptr;
};
struct Area {
  double area;
  Vec center;
};
Area areaCentroid(const std::vector<Vec> &);
std::vector<Vec> clipBelow(const std::vector<Vec> &, double);
std::vector<Vec> fixturePolygon(b2Fixture *);
bool overlaps(const std::vector<Vec> &, const std::vector<Vec> &,
              double margin = 0);
Json component(const Json &, const std::string &);
Json descendants(const Json &, const Json &);
class Physics : public b2ContactListener {
public:
  b2World world;
  int steps = 0;
  bool fast = false;
  std::vector<Fluid> fluids;
  std::vector<b2Contact *> entered;
  Json impulses = Json::array();
  Physics() : world({0, -9.81}) { world.SetContactListener(this); }
  void BeginContact(b2Contact *c) override { entered.push_back(c); }
  void PreSolve(b2Contact *, const b2Manifold *) override;
  void PostSolve(b2Contact *, const b2ContactImpulse *) override;
  Fluid &addFluid(b2Fixture *, uint32_t, double, double, double, double);
  void remove(b2Body *);
  void destroy(Entity &);
  std::unique_ptr<Entity> make(const Json &, const std::string &kind = "",
                               const Json &position = nullptr);
  void buoyancy();
  bool waterContact(b2Body *, bool waveOnly = false) const;
  void step(double dt) {
    impulses.clear();
    world.Step(dt, 8, 3);
    steps++;
  }
};
} // namespace tj
