#include "tj/game.hpp"
#include <chrono>
#include <set>
#include <sstream>
namespace tj {
static bool ball(const std::string &k) {
  return k == "Beach Ball" || k == "CicleTube";
}
static double pace(double l) { return 1.8 + .4 * clamp(l, 0, 1000) / 1000; }
static std::array<double, 5> policy(const std::string &d) {
  return d == "easy"   ? std::array<double, 5>{.32, .12, .48, .35, .14}
         : d == "hard" ? std::array<double, 5>{.065, .30, .065, .06, .012}
                       : std::array<double, 5>{.16, .24, .20, .15, .045};
}
AI::AI(std::string d, uint32_t seed) : difficulty(std::move(d)), rng(seed) {
  nextDecision = rng.next() * policy(difficulty)[0];
}
bool AI::active(Game &g, Player &p) {
  if (g.time < nextDecision)
    return pressed;
  auto policy_ = policy(difficulty);
  auto pos = p.entity->body->GetPosition(),
       velocity = p.entity->body->GetLinearVelocity();
  double horizon = policy_[1], best = INFINITY;
  Tube *target = nullptr;
  for (auto &t : g.tubes) {
    double gap = pos.x - t.entity->body->GetPosition().x,
           score = std::abs(gap) + (gap < -1.1 ? 3 : 0);
    if (score < best) {
      best = score;
      target = &t;
    }
  }
  if (!target)
    return false;
  if (g.time >= biasUntil) {
    double zones[] = {-.78, -.48, 0, .45, .72};
    bias = zones[rng.integer(0, 5)] * (difficulty == "hard" ? .7 : 1);
    biasUntil = g.time + 1.2 + rng.next() * 3;
  }
  auto b = target->entity->body;
  double aim = b->GetPosition().x + b->GetLinearVelocity().x * horizon + bias;
  for (auto &e : g.entities) {
    if (e->destroyed || !(e->kind == "Shark" || e->kind == "Drone" ||
                          e->kind == "Swimer" || ball(e->kind)))
      continue;
    auto hp = e->body->GetPosition(), hv = e->body->GetLinearVelocity();
    double hx = hp.x + hv.x * horizon, hy = hp.y + hv.y * horizon;
    if (std::abs(hx - aim) < 1.1 && std::abs(hy - pos.y) < 1.6)
      aim += hx >= aim ? -.25 : .25;
  }
  double noise = (rng.next() * 2 - 1) * policy_[2];
  pressed = pos.x + velocity.x * horizon > aim + policy_[3] + noise;
  double pressure = curves(levelFor(g.distance)).pressure;
  if (rng.next() < std::min(.30, policy_[4] + pressure * .05))
    pressed = !pressed;
  nextDecision = g.time + policy_[0] * (.85 + rng.next() * 1.6);
  decisions++;
  if (pressed)
    presses++;
  return pressed;
}
Game::Game(const Data &d, Storage &s, uint32_t seed)
    : data(d), storage(s), rng(seed), splashRng(seed ^ 0x51a57),
      achievements(d, s) {
  auto language = s.read("tubejumpers.expanded.language",
                         s.read("tubejumpers.language", "en"));
  if (language != "en" && language != "pt-BR" && language != "es")
    language = "en";
  settings = normalizeSettings(
      s.read("tubejumpers.expanded.settings", nullptr),
      language.is_string() ? language.get<std::string>() : "en");
  locale = settings["language"];
  chooseCount(2);
  menu();
}
void Game::event(Json e, bool authoritative) {
  if (!e.contains("id"))
    e["id"] = "event:" + std::to_string(++eventSequence);
  if (e.value("type", "") == "wave_passed" && scene == "game" &&
      state == "playing") {
    for (auto &p : players)
      if (p.type == "human" && p.active) {
        networkWaves++;
        break;
      }
  }
  Json ps = Json::array();
  for (auto &p : players)
    ps.push_back(
        {{"type", !online || std::find(ownedProfiles.begin(), ownedProfiles.end(), p.profile) != ownedProfiles.end() ? p.type : "remote"},
         {"active", online && authoritative && e.contains("eligible") ? std::find(e["eligible"].begin(), e["eligible"].end(), Json(p.profile)) != e["eligible"].end() : p.active}, {"profile", p.profile}});
  if (!online || authoritative)
    achievements.event(e, mode, online && e.contains("match") ? e["match"].get<std::string>() : roundId, time, ps, winner, testMode);
  events.push_back(e);
  while (events.size() > 512)
    events.erase(events.begin());
}
void Game::chooseCount(int count) {
  if (count < 1 || count > 4)
    throw std::range_error("Player count must be 1, 2, 3 or 4");
  setup.clear();
  for (int i = 0; i < count; ++i) {
    Slot s;
    s.color = i;
    setup.push_back(s);
  }
  state = "setup";
}
bool Game::chooseMode(const std::string &m) {
  if (m != "classic" && m != "oneBoat" && m != "fast")
    return false;
  mode = m;
  state = "count";
  return true;
}
int Game::freeColor(int id, int requested) const {
  for (int i = 0; i < 10; ++i) {
    int c = ((requested + i) % 10 + 10) % 10;
    bool used = false;
    for (int j = 0; j < int(setup.size()); ++j)
      if (j != id && setup[j].color == c)
        used = true;
    if (!used)
      return c;
  }
  throw std::range_error("No free participant color");
}
bool Game::setSetupColor(int id,int requested) {
  if(id<0||id>=int(setup.size())||setup[id].type!="human")return false;
  setup[id].color=freeColor(id,requested);return true;
}
bool Game::toggleAI(int id) {
  if (id < 1 || id >= int(setup.size()))
    return false;
  auto &s = setup[id];
  if (s.type == "ai") {
    s.type = "human";
    s.name = s.backup.value("name", "");
    s.defaultName = s.backup.value("defaultName", true);
    s.color = freeColor(id, s.backup.value("color", id));
    return true;
  }
  s.backup = {
      {"name", s.name}, {"defaultName", s.defaultName}, {"color", s.color}};
  std::vector<std::string> names = {"Nova", "Pip",  "Bolt", "Milo", "Zig",
                                    "Luna", "Finn", "Rex",  "Kiki", "Ace",
                                    "Nico", "Rio",  "Dex",  "Sky",  "Toby"};
  names.erase(std::remove_if(names.begin(), names.end(),
                             [&](auto &n) {
                               for (auto &slot : setup)
                                 if (slot.type == "ai" && slot.name == n)
                                   return true;
                               return false;
                             }),
              names.end());
  std::vector<int> colors;
  for (int i = 0; i < 10; ++i) {
    bool used = false;
    for (int j = 0; j < int(setup.size()); ++j)
      if (j != id && setup[j].color == i)
        used = true;
    if (!used)
      colors.push_back(i);
  }
  s.name = names[rng.integer(0, int(names.size()))];
  s.color = colors[rng.integer(0, int(colors.size()))];
  s.type = "ai";
  s.defaultName = false;
  return true;
}
void Game::menu() {
  for (auto &s : setup)
    s.streak = 0;
  build(true);
  state = "title";
  held.fill(false);
  pressed.fill(false);
}
void Game::build(bool menu_) {
  entities.clear();
  waves.clear();
  physics = std::make_unique<Physics>();
  physics->fast = mode == "fast" && !menu_;
  tubes.clear();
  players.clear();
  living.clear();
  particles.clear();
  scene = menu_ ? "menu" : "game";
  time = distance = 0;
  finalDistance = result = nullptr;
  winner = -1;
  gameOver = false;
  pauseOverlay = false;
  winnerTime = INFINITY;
  roundId = "round:" +
            std::to_string(
                std::chrono::steady_clock::now().time_since_epoch().count());
  validDistance = networkWaves = networkTeams = 0;
  lastAchievementMeter = -1;
  aiOnlySince = INFINITY;
  humanCutoff = nullptr;
  cleanupUntil = 0;
  lifecycleSerial = 0;
  camera = Camera{};
  camera.y = menu_ ? -1 : -2;
  splashRng = RNG(rng.initial ^ 0x51a57);
  nextHeight = 2;
  nextWidth = 1;
  waveLastPosition = waveWait = 0;
  patternIndex = -1;
  patternCursor = patternSerial = 0;
  pending = Json::array();
  objectTimer = 0;
  objectWait = mode == "fast" ? 2.8 : 5;
  auto nodes = data.scenes.at(menu_ ? "Main Menu" : "Game");
  std::map<std::string, Json> map;
  for (auto &n : nodes)
    map[n["id"].get<std::string>()] = n;
  for (auto &n : nodes) {
    if (!n["active"].get<int>() || component(n, "Rigidbody2D").is_null())
      continue;
    auto parent = n["parent"].get<std::string>();
    if (map.count(parent) &&
        !component(map.at(parent), "Rigidbody2D").is_null())
      continue;
    auto mono = component(n, "MonoBehaviour");
    bool adjusted = false;
    for (auto &c : n["components"])
      if (c["type"] == "MonoBehaviour" &&
          c["data"].value("script", "") == "Tube" &&
          c["data"].value("ajustSpeed", 0))
        adjusted = true;
    if (!menu_ && mode == "oneBoat" && adjusted)
      continue;
    std::string name = n["name"];
    if (name == "Waves" || name == "Cloud" ||
        (menu_ && (name == "Player" || name == "Drone" || name == "Arm")))
      continue;
    auto e = physics->make(descendants(nodes, n));
    if (!e->body)
      continue;
    auto ptr = e.get();
    entities.push_back(std::move(e));
    if (!ptr->script.is_null()) {
      Tube t;
      t.entity = ptr;
      t.adjust = ptr->script.value("ajustSpeed", 0) != 0;
      t.speed = ptr->script["Speed"];
      for (auto &node : ptr->nodes)
        for (auto &c : node["components"])
          if (c["type"] == "MonoBehaviour" &&
              c["data"].value("script", "") == "Line") {
            t.lineLength = c["data"]["lineLength"];
            t.lineHeight = c["data"]["lineHieght"];
            for (auto &holder : ptr->nodes)
              if (holder["id"] == node["parent"])
                t.lineOffset = vector(holder["position"]);
          }
      tubes.push_back(t);
    }
    if (!menu_ && ball(ptr->kind))
      registerEntity(ptr);
  }
  distanceTube = 0;
  leader = 0;
  for (int i = 0; i < int(tubes.size()); ++i) {
    if (tubes[i].adjust)
      distanceTube = i;
    else
      leader = i;
  }
  for (auto &t : tubes)
    if (t.adjust)
      t.target = leader;
  if (!menu_)
    nextObject = rng.integer(0, int(data.original["spawnObjects"].size()));
  for (auto &n : nodes)
    if (n["name"] == "WaveFlat") {
      auto eff = component(n, "BuoyancyEffector2D");
      b2BodyDef bd;
      bd.position = vector(n["position"]);
      auto b = physics->world.CreateBody(&bd);
      b2PolygonShape shape;
      auto scale = vector(n["scale"]);
      shape.SetAsBox(scale.x / 2, scale.y / 2);
      b2FixtureDef fd;
      fd.shape = &shape;
      fd.isSensor = true;
      auto f = b->CreateFixture(&fd);
      physics->addFluid(
          f, eff["m_ColliderMask"]["m_Bits"].get<uint32_t>(),
          bd.position.y + eff["m_SurfaceLevel"].get<double>() * scale.y,
          eff["m_Density"], eff["m_LinearDrag"], eff["m_AngularDrag"]);
      break;
    }
}
Vec Game::boatSpawn(int index, int count, bool center) const {
  auto body = tubes[index % tubes.size()].entity->body;
  int rank = index / int(tubes.size()),
      per = int(std::ceil(double(count) / tubes.size()));
  return body->GetWorldPoint(
      {center ? 0 : ((rank % 4) - (std::min(4, per) - 1) / 2.) * .6,
       .9 + std::floor(rank / 4.) * 1.4});
}
void Game::tint(Player &p) {
  p.entity->player = p.id;
  for (auto &s : p.entity->sprites)
    s.data["color"] = s.data["sprite"] == "Pants" ? p.pants : p.skin;
}
bool Game::start() {
  if (mode != "classic" && mode != "oneBoat" && mode != "fast")
    return false;
  for (int i = 0; i < int(setup.size()); ++i) {
    auto &s = setup[i];
    if (s.type == "human" && (s.name.empty() || s.defaultName)) {
      s.name = data.text("playerName", locale, {{"number", i + 1}}, touch);
      s.defaultName = true;
    }
    auto valid = validateName(s.name);
    if (!valid["ok"].get<bool>())
      return false;
    s.name = valid["name"];
    s.color = freeColor(i, s.color);
    if (s.type == "human" && !online)
      s.profile = bindProfile(storage, s.profile, s.name, s.color, i);
  }
  build(false);
  state = "ready";
  held.fill(false);
  pressed.fill(false);
  Json points = Json::array();
  std::string holder;
  for (auto &n : data.scenes["Game"])
    if (n["name"] == "SpawnPoints")
      holder = n["id"];
  for (auto &n : data.scenes["Game"])
    if (n["parent"] == holder)
      points.push_back(n);
  std::sort(points.begin(), points.end(),
            [](auto &a, auto &b) { return a["order"] < b["order"]; });
  for (int i = 0; i < int(setup.size()); ++i) {
    Json pos = points[(i + rotation) % 4]["position"];
    if (online || mode == "oneBoat" || setup.size() > 4) {
      auto p = boatSpawn(i, int(setup.size()));
      pos = {{"x", p.x}, {"y", p.y}};
    }
    auto e = physics->make(data.prefabs["Player"], "Player", pos);
    auto ptr = e.get();
    entities.push_back(std::move(e));
    auto skin =
        data.original["skinColors"]
                     [rng.integer(0, int(data.original["skinColors"].size()))];
    players.emplace_back(
        ptr, i, setup[i], skin, data.original["playerColors"][setup[i].color],
        rng.initial ^ uint32_t((i + 1) * 2654435761u) ^ uint32_t(rotation));
    players.back().protectedUntil = online ? 1.25 : 0;
    tint(players.back());
  }
  for (int i = int(players.size()) - 1; i >= 0; --i)
    living.push_back(i);
  rotation = rotation == 3 ? 0 : rotation + 1;
  update(0);
  return true;
}
void Game::ready(int id) {
  if (state != "ready" || id < 0 || id >= int(players.size()) ||
      players[id].ready)
    return;
  players[id].ready = true;
  event({{"type", "ready"}, {"player", id}, {"time", time}});
  if (std::all_of(players.begin(), players.end(),
                  [](auto &p) { return p.ready; })) {
    for (auto &t : tubes)
      t.speed = 4;
    for (auto &p : players) {
      p.enabled = true;
      p.showName = false;
    }
    state = "playing";
    event({{"type", "all-ready"}, {"time", time}});
  }
}
bool Game::scaled() const {
  return !remoteView && (scene == "menu" || state == "playing" || state == "ending");
}
void Game::frame(double real) {
  double dt = scaled() ? clamp(real, 0, .33333334) : 0;
  accumulator += dt;
  while (accumulator >= .02) {
    if(beforeVisualStep)beforeVisualStep();
    fixed(.02);
    accumulator -= .02;
  }
  update(dt);
  pressed.fill(false);
}
void Game::splash(double x, double y) {
  audioEvent("splash");
  for (int i = splashRng.integer(40, 61); i > 0; --i) {
    double angle = splashRng.uniform(std::acos(-1) * .15, std::acos(-1) * .85),
           speed = splashRng.uniform(4, 5);
    particles.push_back({x, y, jsmath::cos(angle) * speed, jsmath::sin(angle) * speed,
                         splashRng.uniform(.05, .25), time + 5});
  }
}
void Game::fixed(double dt) {
  time += dt;
  physics->buoyancy();
  for (auto &t : tubes) {
    if (t.currentSpeed != t.speed)
      t.currentSpeed = lerp(t.currentSpeed, t.speed + t.extraSpeed, dt);
    auto v = t.entity->body->GetLinearVelocity();
    t.entity->body->SetLinearVelocity({-t.currentSpeed, v.y});
  }
  physics->step(dt);
  for (auto &t : tubes) {
    bool contact = false;
    for (auto *c : physics->entered) {
      auto a = c->GetFixtureA(), b = c->GetFixtureB();
      if (a->GetBody() != t.entity->body && b->GetBody() != t.entity->body)
        continue;
      for (auto &f : physics->fluids)
        if (f.fixture == a || f.fixture == b)
          contact = true;
    }
    if (contact) {
      if (t.splashTime > 1) {
        auto p = t.entity->body->GetPosition();
        splash(p.x + 1, p.y - .7);
      }
      t.splashTime = 0;
    }
  }
  for (auto *c : physics->entered) {
    auto a = static_cast<Entity *>(c->GetFixtureA()->GetBody()->GetUserData()),
         b = static_cast<Entity *>(c->GetFixtureB()->GetBody()->GetUserData());
    if (!a || !b || a == b || !c->IsTouching())
      continue;
    if (mode != "fast" && a->player >= 0 && b->player >= 0 &&
        players[a->player].active && players[b->player].active &&
        (a->body->GetLinearVelocity() - b->body->GetLinearVelocity()).Length() >
            .15) {
      auto &pa = players[a->player];
      auto &pb = players[b->player];
      pa.contactPlayer = pb.id;
      pb.contactPlayer = pa.id;
      pa.contactTime = pb.contactTime = time;
      event({{"type", "player_contact"},
             {"player", pa.id},
             {"other", pb.id},
             {"time", time}});
    }
    for (int i = 0; i < 2; ++i) {
      auto ball_ = i ? b : a, player = i ? a : b;
      if (ball(ball_->kind) && player->player >= 0 &&
          players[player->player].active)
        event({{"type", "ball_player_contact"},
               {"object", ball_->lifecycle.value("id", 0)},
               {"player", player->player},
               {"time", time}});
    }
  }
  physics->entered.clear();
  double maxX = -INFINITY;
  for (auto &t : tubes)
    maxX = std::max(maxX, t.entity->body->GetPosition().x);
  for (auto &e : entities)
    if (e->lifecycle.is_object() && e->player < 0 &&
        !e->lifecycle.value("passed", false) &&
        e->body->GetPosition().x > maxX + 3) {
      e->lifecycle["passed"] = true;
      if (e->kind == "Shark" || e->kind == "Drone" || e->kind == "Swimer") {
        if (e->kind != "Swimer")
          event({{"type", e->kind == "Shark" ? "shark_passed" : "drone_passed"},
                 {"object", e->lifecycle["id"]},
                 {"time", time}});
        event({{"type", "hazard_passed"},
               {"object", e->lifecycle["id"]},
               {"time", time}});
      }
    }
  for (auto &p : players)
    if (!p.entity->destroyed && physics->waterContact(p.entity->body) &&
        p.active && p.enabled && time >= p.protectedUntil) {
      double x = p.entity->body->GetPosition().x;
      bool safe = false;
      for (auto &t : tubes) {
        double gap = x - t.entity->body->GetPosition().x;
        if (gap < 1.5 && gap > -1.5)
          safe = true;
      }
      if (!safe)
        die(p.id);
    }
  if (state == "playing" && mode == "fast" && !gameOver && !living.empty()) {
    for (auto &p : players) {
      if (!p.active && std::isfinite(p.respawnAt) && time >= p.respawnAt) {
        if(online&&p.type=="human"&&std::find(connectedProfiles.begin(),connectedProfiles.end(),p.profile)==connectedProfiles.end())continue;
        auto b = tubes[p.id % tubes.size()].entity->body;
        auto pos = boatSpawn(p.id, int(players.size()), true);
        auto e = physics->make(data.prefabs["Player"], "Player",
                               {{"x", pos.x}, {"y", pos.y}});
        for (auto &[id, body] : e->bodies)
          body->SetLinearVelocity(b->GetLinearVelocity());
        p.entity = e.get();
        entities.push_back(std::move(e));
        tint(p);
        p.active = p.enabled = true;
        p.contactPlayer = -1;
        p.respawnAt = INFINITY;
        p.respawns++;
        p.aliveSince = time;
        p.protectedUntil = time + 1.25;
        if (std::find(living.begin(), living.end(), p.id) == living.end())
          living.push_back(p.id);
        event({{"type", "fast_respawn"},
               {"player", p.id},
               {"total", p.respawns},
               {"time", time}});
      }
      if (p.active) {
        int seconds = int(std::floor(time - p.aliveSince));
        if (seconds != p.lastSurvival) {
          p.lastSurvival = seconds;
          event({{"type", "fast_survival"},
                 {"player", p.id},
                 {"seconds", seconds},
                 {"time", time}});
        }
      }
    }
  }
}
void Game::update(double dt) {
  for (auto &t : tubes) {
    if (t.adjust && t.target >= 0) {
      double gap = t.entity->body->GetPosition().x -
                   tubes[t.target].entity->body->GetPosition().x;
      t.extraSpeed = gap > 6 ? 2 : gap < 4 ? -2 : 0;
    }
    t.splashTime += dt;
  }
  if (scene == "game") {
    if (state == "ready")
      for (int i = 0; i < std::min(4, int(players.size())); ++i)
        if (pressed[i])
          ready(i);
    if (scaled())
      for (auto &p : players)
        if (p.enabled && p.active) {
          bool action =
              p.type == "ai" ? p.ai.active(*this, p)
                             : online ? networkInput[p.profile] : p.id < 4 && held[p.id];
          if (action)
            p.entity->body->ApplyForceToCenter({-5, 0}, true);
          if (time >= p.protectedUntil && p.entity->body->GetPosition().y < -5)
            die(p.id);
        }
    double prior = levelFor(distance);
    distance = distanceFor(tubes[distanceTube].entity->body->GetPosition().x);
    if (state == "playing" &&
        int(std::floor(distance)) != lastAchievementMeter) {
      lastAchievementMeter = int(std::floor(distance));
      event({{"type", "distance_progress"},
             {"distance", distance},
             {"time", time},
             {"id",
              roundId + ":distance:" + std::to_string(lastAchievementMeter)}});
    }
    if (levelFor(distance) != prior)
      event({{"type", "difficulty_tier_changed"},
             {"level", levelFor(distance)},
             {"time", time}});
    validDistance = time * 3.5 + 2 >= distance ? distance : 0;
    objectTimer += dt;
    int objects = 0;
    for (auto &e : entities)
      if (e->lifecycle.is_object() && e->player < 0)
        objects++;
    if (objectTimer > objectWait &&
        objects < curves(levelFor(distance)).maxObjects)
      spawnObject();
    if (time >= winnerTime && state != "over") {
      state = "over";
      event({{"type", "game-over"}, {"time", time}});
    }
  }
  if (scene == "game" && state == "playing") {
    int humans = 0, bots = 0;
    for (auto &p : players)
      if (p.active) {
        if (p.type == "human") {
          humans++;
          int second = int(std::floor(time));
          if (second != p.lastHumanSecond) {
            p.lastHumanSecond = second;
            event({{"type", "human_survival"},
                   {"player", p.id},
                   {"seconds", second},
                   {"time", time}});
          }
        } else
          bots++;
      }
    if (mode != "fast" && !humans && bots >= 2) {
      if (!std::isfinite(aiOnlySince))
        aiOnlySince = time;
      if (time - aiOnlySince >= 10)
        for (auto &p : players)
          if (p.active && p.type == "ai") {
            p.ai.difficulty = "easy";
            p.ai.nextDecision = 0;
          }
    } else
      aiOnlySince = INFINITY;
  }
  double maxX = -INFINITY;
  for (auto &t : tubes)
    maxX = std::max(maxX, t.entity->body->GetPosition().x);
  for (auto &w : waves) {
    for (auto &f : physics->fluids)
      if (f.fixture == w->fixture)
        f.surface = w->body->GetPosition().y + w->height * .4;
    if (!w->passed && w->body->GetPosition().x - w->width * .7 > maxX + 2) {
      w->passed = true;
      event({{"type", "wave_passed"},
             {"height", w->height},
             {"pattern", w->pattern},
             {"time", time}});
      for (auto &p : pending)
        if (p[0] == w->serial) {
          auto &entry = p[1];
          entry["passed"] = entry["passed"].get<int>() + 1;
          if (entry.value("closed", false) &&
              entry["passed"] == entry["total"]) {
            event({{"type", "wave_pattern_completed"},
                   {"pattern", entry["id"]},
                   {"time", time}});
            entry["completed"] = true;
          }
        }
    }
    if (time >= w->expiry) {
      physics->remove(w->body);
      w->body = nullptr;
    }
  }
  waves.erase(std::remove_if(waves.begin(), waves.end(),
                             [](auto &w) { return !w->body; }),
              waves.end());
  pending.erase(
      std::remove_if(pending.begin(), pending.end(),
                     [](auto &p) { return p[1].value("completed", false); }),
      pending.end());
  double x = tubes[leader].entity->body->GetPosition().x;
  if (std::abs(x - waveLastPosition) > waveWait &&
      int(waves.size()) <
          curves(scene == "menu" ? 0 : levelFor(distance)).maxWaves)
    createWave();
  for (auto &p : particles) {
    p.vy -= 9.81 * dt;
    p.x += p.vx * dt;
    p.y += p.vy * dt;
  }
  particles.erase(std::remove_if(particles.begin(), particles.end(),
                                 [&](auto &p) { return p.end <= time; }),
                  particles.end());
  cameraUpdate(dt);
  lifecycle(dt);
  for(auto &e:entities)if(!e->destroyed&&e->expiry.is_number()&&e->expiry.get<double>()<=time)physics->destroy(*e);
  // Dead player records remain addressable for results/respawn; only nonplayer
  // owners are collected.
  entities.erase(std::remove_if(entities.begin(), entities.end(),
                                [&](auto &e) {
                                  if (!e->destroyed)
                                    return false;
                                  for (auto &p : players)
                                    if (p.entity == e.get())
                                      return false;
                                  return true;
                                }),
                 entities.end());
}
void Game::removePlayer(int id) {
  if (gameOver)
    return;
  living.erase(std::remove(living.begin(), living.end(), id), living.end());
  bool human = false;
  for (int i : living)
    if (i != id && players[i].type == "human")
      human = true;
  if (!human)
    humanCutoff = {{"time", time}, {"distance", distance}, {"completed", 0}};
  if (mode == "fast") {
    players[id].respawnAt = time + 30;
    players[id].aliveSince = INFINITY;
  }
  bool solo = setup.size() == 1;
  if (mode == "fast"
          ? living.empty()
          : (solo && living.empty()) || (!solo && living.size() == 1)) {
    gameOver = true;
    winner = solo || mode == "fast" ? -1 : living[0];
    state = "ending";
    finalDistance =
        distanceFor(tubes[distanceTube].entity->body->GetPosition().x);
    if (!solo)
      for (auto &s : setup)
        s.streak = 0;
    if (winner >= 0) {
      setup[winner].streak = players[winner].streak + 1;
      for (auto &p : players)
        p.streak = setup[p.id].streak;
    }
    result = {{"mode", mode},
              {"kind", mode == "fast" ? "cooperative"
                       : solo         ? "solo"
                                      : "competitive"},
              {"name", solo || mode == "fast" ? players[id].name
                                              : players[winner].name},
              {"distance", finalDistance},
              {"durationMs", time * 1000},
              {"challengesCompleted", 0},
              {"challengesFailed", 0}};
    auto e = result;
    e["type"] = "result";
    e["time"] = time;
    event(e);
    for (auto &t : tubes)
      t.speed = 0;
    winnerTime = time + (solo ? 0 : 4);
  }
}
void Game::die(int id) {
  auto &p = players[id];
  if (!p.active)
    return;
  removePlayer(id);
  auto pos = p.entity->body->GetPosition();
  splash(pos.x, pos.y - .7);
  p.active = p.enabled = false;
  if (mode == "fast")
    physics->destroy(*p.entity);
  else
    registerEntity(p.entity, true);
  event({{"type", "player_entered_water"}, {"player", id}, {"time", time}});
  if (mode != "fast" && p.contactPlayer >= 0 && time - p.contactTime < 2 &&
      players[p.contactPlayer].active)
    event({{"type", "player_pushed_water"},
           {"player", id},
           {"performer", p.contactPlayer},
           {"time", time}});
  event({{"type", "player_died"}, {"player", id}, {"time", time}});
  event({{"type", "death"}, {"player", id}, {"time", time}});
}
void Game::spawnWave(double height, double width, const std::string &pattern,
                     int serial) {
  auto c = curves(scene == "menu" ? 0 : levelFor(distance));
  auto w = std::make_unique<Wave>();
  w->height = height;
  w->width = width;
  w->pattern = pattern;
  w->serial = serial;
  w->expiry = time + 15;
  double x = tubes[leader].entity->body->GetPosition().x,
         y = (height - 1) * .5 - 2.5;
  b2BodyDef bd;
  bd.type = b2_kinematicBody;
  bd.position = {x - 20, y};
  bd.linearVelocity = {
      c.waveSpeed * (mode == "fast" && scene != "menu" ? 1.15 : 1), 0};
  w->body = physics->world.CreateBody(&bd);
  auto node = data.prefabs["Wave"][0];
  auto polygon = component(node, "PolygonCollider2D")["m_Points"]["m_Paths"][0];
  std::vector<Vec> vs;
  for (auto &p : polygon)
    vs.push_back({p["x"].get<double>() * width, p["y"].get<double>() * height});
  b2PolygonShape shape;
  shape.Set(vs.data(), int(vs.size()));
  b2FixtureDef fd;
  fd.shape = &shape;
  fd.isSensor = true;
  w->info = {nullptr, 4, true, ""};
  fd.userData = &w->info;
  w->fixture = w->body->CreateFixture(&fd);
  physics->addFluid(w->fixture, 4294967039u, y + .4 * height,
                    6 * (1 + .15 * c.pressure), 5, 5);
  waves.push_back(std::move(w));
  event({{"type", "wave"},
         {"time", time},
         {"x", x - 20},
         {"y", y},
         {"width", width},
         {"height", height},
         {"nextWait", waveWait}});
  event({{"type", "wave_spawned"},
         {"height", height},
         {"width", width},
         {"pattern", pattern},
         {"time", time}});
}
void Game::createWave() {
  double diff = scene == "menu" ? 0 : levelFor(distance);
  auto c = curves(diff);
  double x = tubes[leader].entity->body->GetPosition().x;
  bool initial = patternIndex < 0;
  if (initial ||
      patternCursor >= int(data.patterns[patternIndex]["sequence"].size())) {
    if (patternIndex >= 0)
      for (auto &p : pending)
        if (p[0] == patternSerial) {
          p[1]["closed"] = true;
          if (p[1]["passed"] == p[1]["total"]) {
            event({{"type", "wave_pattern_completed"},
                   {"pattern", p[1]["id"]},
                   {"time", time}});
            p[1]["completed"] = true;
          }
        }
    std::vector<std::pair<int, double>> options;
    double total = 0;
    for (int i = 0; i < int(data.patterns.size()); ++i) {
      auto &p = data.patterns[i];
      if (p["minLevel"].get<double>() <= diff && i != patternIndex) {
        double weight = 1 + (diff / 1000) * (p["sequence"].size() - 1) * 3;
        options.emplace_back(i, weight);
        total += weight;
      }
    }
    double value = rng.next() * total;
    patternIndex = options.back().first;
    for (auto &[i, w] : options)
      if ((value -= w) < 0) {
        patternIndex = i;
        break;
      }
    patternCursor = 0;
    patternSerial++;
    pending.push_back(Json::array({patternSerial,
                                   {{"id", data.patterns[patternIndex]["id"]},
                                    {"total", 0},
                                    {"passed", 0},
                                    {"closed", false}}}));
    event({{"type", "wave_pattern_started"},
           {"pattern", data.patterns[patternIndex]["id"]},
           {"time", time}});
  }
  auto seq = data.patterns[patternIndex]["sequence"][patternCursor++];
  double height =
             initial
                 ? 2
                 : clamp(rng.uniform(2, c.waveHeight) * seq[0].get<double>(),
                         .5, 11),
         width = initial
                     ? 1
                     : clamp(height * seq[1].get<double>() * rng.uniform(.6, 1),
                             .6, 15);
  nextHeight = height;
  nextWidth = width;
  waveWait =
      std::max(1.5, (seq[2].get<double>() + width * .8) * c.gapScale /
                        (mode == "fast" && scene != "menu" ? pace(diff) : 1));
  waveLastPosition = x;
  spawnWave(height, width, data.patterns[patternIndex]["id"], patternSerial);
  for (auto &p : pending)
    if (p[0] == patternSerial) {
      p[1]["total"] = p[1]["total"].get<int>() + 1;
      if (patternCursor == int(data.patterns[patternIndex]["sequence"].size()))
        p[1]["closed"] = true;
    }
  pending.erase(std::remove_if(pending.begin(), pending.end(),
                               [&](const Json &p) {
                                 return p[0].get<int>() < patternSerial - 24;
                               }),
                pending.end());
}
Entity *Game::spawnObject(int index) {
  if (index < 0)
    index = nextObject;
  auto item = data.original["spawnObjects"][index];
  double x = item["setPos"]["x"], y = item["setPos"]["y"];
  if (x == 0)
    x = item["randomPosX"]["x"] == 0 && item["randomPosX"]["y"] == 0
            ? rng.uniform(20, 40)
            : rng.uniform(item["randomPosX"]["x"], item["randomPosX"]["y"]);
  if (y == 0)
    y = rng.uniform(item["randomPosY"]["x"], item["randomPosY"]["y"]);
  Json pos = {{"x", tubes[distanceTube].entity->body->GetPosition().x - x},
              {"y", y}};
  std::string kind = item["obj"];
  auto e = physics->make(data.prefabs[kind], kind, pos);
  auto ptr = e.get();
  auto v = vector(item["startVelocity"]);
  if (v.x || v.y)
    ptr->body->SetLinearVelocity(v);
  registerEntity(ptr);
  entities.push_back(std::move(e));
  objectTimer = 0;
  auto c = curves(levelFor(distance));
  objectWait =
      std::max(mode == "fast" ? .6 : 0,
               rng.uniform(c.spawnMin, std::max(c.spawnMin + .1, c.spawnMax)) /
                   (mode == "fast" ? pace(levelFor(distance)) : 1));
  nextObject = rng.integer(0, int(data.original["spawnObjects"].size()));
  event({{"type", "object"},
         {"time", time},
         {"index", index},
         {"kind", kind},
         {"position", pos},
         {"nextWait", objectWait}});
  event({{"type", kind == "Shark"   ? "shark_spawned"
                  : kind == "Drone" ? "drone_spawned"
                  : ball(kind)      ? "ball_spawned"
                                    : "hazard_spawned"},
         {"object", ptr->lifecycle["id"]},
         {"time", time}});
  return ptr;
}
void Game::registerEntity(Entity *e, bool dead) {
  e->lifecycle = {{"id", ++lifecycleSerial},
                  {"phase", dead ? "sinking" : "loose"},
                  {"born", time},
                  {"waterSince", nullptr},
                  {"boatSince", nullptr},
                  {"tube", nullptr},
                  {"lastWave", 0},
                  {"contacts", Json::array()},
                  {"distance", distance}};
  if (dead)
    sink(e);
}
void Game::sink(Entity *e) {
  e->lifecycle["phase"] = "sinking";
  for (auto &[id, b] : e->bodies) {
    b->SetGravityScale(.25);
    for (auto f = b->GetFixtureList(); f; f = f->GetNext())
      f->SetSensor(true);
  }
}
void Game::lifecycle(double) {
  for (auto &e : entities) {
    if (e->destroyed || !e->lifecycle.is_object())
      continue;
    auto &s = e->lifecycle;
    auto pos = e->body->GetPosition(), vel = e->body->GetLinearVelocity();
    if (s["phase"] == "sinking") {
      for (auto &[id, b] : e->bodies) {
        auto v = b->GetLinearVelocity();
        b->SetLinearVelocity({v.x, -1.4});
      }
      if (pos.y < std::min(-12., camera.y - camera.size - 3)) {
        physics->destroy(*e);
        if (ball(e->kind))
          event({{"type", "ball_sank"}, {"object", s["id"]}, {"time", time}});
      }
      continue;
    }
    int tube = -1;
    for (int i = 0; i < int(tubes.size()); ++i) {
      auto b = tubes[i].entity->body;
      if (!e->body->GetContactList() ||
          std::abs(pos.x - b->GetPosition().x) >= 1.65 || pos.y <= -3.1 ||
          pos.y >= b->GetPosition().y + 1.8)
        continue;
      bool contact = false;
      for (auto &[id, body] : e->bodies)
        for (auto edge = body->GetContactList(); edge; edge = edge->next)
          if (edge->contact->IsTouching() && edge->other == b)
            contact = true;
      if (contact) {
        tube = i;
        break;
      }
    }
    bool ball_ = ball(e->kind);
    if (ball_ && physics->waterContact(e->body, true))
      s["waveContact"] = time;
    if (tube >= 0) {
      if (s["boatSince"].is_null()) {
        s["boatSince"] = time;
        s["distance"] = distance;
        s["tube"] = tube;
        double gap = pos.x - tubes[tube].entity->body->GetPosition().x;
        s["entrySide"] = (gap > 0) - (gap < 0);
        if (ball_)
          event({{"type", "ball_entered_boat"},
                 {"object", s["id"]},
                 {"time", time}});
      }
      if (ball_) {
        event({{"type", "ball_remained_boat"},
               {"object", s["id"]},
               {"seconds", time - s["boatSince"].get<double>()},
               {"distance", distance - s["distance"].get<double>()},
               {"time", time}});
        double gap = pos.x - tubes[tube].entity->body->GetPosition().x;
        if ((gap > 0) - (gap < 0) != s["entrySide"].get<int>() &&
            std::abs(gap) > .5 && !s.value("crossed", false)) {
          s["crossed"] = true;
          event({{"type", "ball_crossed_boat"},
                 {"object", s["id"]},
                 {"time", time}});
        }
      }
      auto tv = tubes[tube].entity->body->GetLinearVelocity();
      if (time - s["boatSince"].get<double>() >= 15 &&
          std::hypot(vel.x - tv.x, vel.y) < 1 && time >= cleanupUntil &&
          !s.value("cleanupTriggered", false) &&
          int(waves.size()) < curves(levelFor(distance)).maxWaves) {
        spawnWave(8, 8, "cleanup", 0);
        event({{"type", "large_wave_cleanup"}, {"time", time}});
        s["cleanupTriggered"] = true;
        cleanupUntil = time + 20;
        s["lastWave"] = time;
        event({{"type", "boat_cleanup_wave"},
               {"object", s["id"]},
               {"time", time}});
      }
    } else if (!s["boatSince"].is_null()) {
      if (ball_)
        event({{"type", (s.contains("waveContact") &&
                         time - s["waveContact"].get<double>() < 2) ||
                                (s.value("cleanupTriggered", false) &&
                                 time - s["lastWave"].get<double>() < 15)
                            ? "wave_ejected_ball"
                            : "ball_left_boat"},
               {"object", s["id"]},
               {"time", time}});
      s["boatSince"] = s["tube"] = nullptr;
    }
    bool water = tube < 0 && pos.y < -2.9;
    if (water && s["waterSince"].is_null()) {
      s["waterSince"] = time;
      if (ball_)
        event({{"type", "ball_entered_water"},
               {"object", s["id"]},
               {"time", time}});
    }
    if (!water)
      s["waterSince"] = nullptr;
    if (ball_ && vel.Length() > .3) {
      if (!s.contains("movingSince") || s["movingSince"].is_null())
        s["movingSince"] = time;
      event({{"type", "ball_moving"},
             {"object", s["id"]},
             {"seconds", time - s["movingSince"].get<double>()},
             {"time", time}});
    } else
      s["movingSince"] = nullptr;
    if (!s["waterSince"].is_null() && time - s["waterSince"].get<double>() >= 4)
      sink(e.get());
    if (tube < 0 && (std::abs(pos.x - camera.x) > 90 || pos.y < -16))
      physics->destroy(*e);
  }
}
void Game::cameraUpdate(double dt) {
  double tubeX = tubes[distanceTube].entity->body->GetPosition().x;
  if (scene != "menu" && !players.empty()) {
    if (camera.highPlayer < 0 || players[camera.highPlayer].entity->destroyed)
      camera.highPlayer = !living.empty() ? living[0] : int(players.size()) - 1;
    double best =
        players[camera.highPlayer].entity->destroyed
            ? players[camera.highPlayer].entity->lastPosition.y
            : players[camera.highPlayer].entity->body->GetPosition().y;
    for (int id : living)
      if (!players[id].entity->destroyed) {
        double y = players[id].entity->body->GetPosition().y;
        if (y > best) {
          camera.highPlayer = id;
          best = y;
        }
      }
    double h = clamp(best + 1, -3, 6);
    if (h > -2) {
      camera.y = h * .5;
      camera.size = camera.y + 5;
    } else {
      camera.y = -2;
      camera.size = 5;
    }
  }
  double offset = scene == "menu" || mode == "oneBoat" ? 0 : -2.5;
  camera.x = lerp(tubeX + offset, camera.x, dt * 5);
  double target = camera.lastRepeat + (tubeX - camera.lastRepeat) / 1.25;
  camera.backgroundX = lerp(target + offset, camera.backgroundX, dt * 5);
  if (camera.backgroundX - camera.x > 10.6660004) {
    camera.backgroundX = camera.x;
    camera.lastRepeat = tubeX;
  }
}
void Game::pause() {
  if (online) { pauseOverlay = true; held.fill(false); pressed.fill(false); return; }
  if (state == "playing") {
    state = "paused";
    held.fill(false);
    pressed.fill(false);
  }
}
void Game::resume() {
  if (online) { pauseOverlay = false; held.fill(false); pressed.fill(false); return; }
  if (state == "paused") {
    state = "playing";
    held.fill(false);
    pressed.fill(false);
  }
}
Json Game::snapshot() const {
  Json ts = Json::array(), ps = Json::array();
  for (auto &t : tubes) {
    auto p = t.entity->body->GetPosition();
    ts.push_back({{"x", p.x},
                  {"y", p.y},
                  {"speed", t.speed},
                  {"currentSpeed", t.currentSpeed}});
  }
  for (auto &p : players) {
    Vec pos = p.entity->lastPosition, v = p.entity->lastVelocity;
    if (!p.entity->destroyed) {
      pos = p.entity->body->GetPosition();
      v = p.entity->body->GetLinearVelocity();
    }
    ps.push_back(
        {{"id", p.id},
         {"name", p.name},
         {"type", p.type},
         {"streak", p.streak},
         {"active", p.active},
         {"action", p.type == "ai" ? p.ai.pressed : p.id < 4 && held[p.id]},
         {"x", pos.x},
         {"y", pos.y},
         {"vx", v.x},
         {"vy", v.y},
         {"respawns", p.respawns},
         {"respawnAt",
          std::isfinite(p.respawnAt) ? Json(p.respawnAt) : Json(nullptr)}});
  }
  int count = 0;
  for (auto &e : entities)
    if (!e->destroyed)
      count++;
  return {{"mode", mode},
          {"connectionType", online ? "online" : "local"},
          {"scene", scene},
          {"state", state},
          {"time", time},
          {"distance", distance},
          {"difficulty", levelFor(distance)},
          {"worldPressure", curves(levelFor(distance)).pressure},
          {"finalDistance", finalDistance},
          {"result", result},
          {"locale", locale},
          {"rotation", rotation},
          {"camera", {{"x", camera.x}, {"y", camera.y}, {"size", camera.size}}},
          {"tubes", ts},
          {"players", ps},
          {"entities", count},
          {"waves", waves.size()},
          {"particles", particles.size()},
          {"muted", muted}};
}
Json Game::trace() const {
  auto j = snapshot();
  j["impulses"] = physics->impulses;
  j["bodies"] = Json::array();
  for (auto &e : entities)
    if (!e->destroyed)
      for (auto &[id, b] : e->bodies) {
        auto p = b->GetPosition(), v = b->GetLinearVelocity();
        int contacts = 0;
        for (auto c = b->GetContactList(); c; c = c->next)
          if (c->contact->IsTouching())
            contacts++;
        j["bodies"].push_back(
            {{"kind", e->kind},
             {"player", e->player >= 0 ? Json(e->player) : Json(nullptr)},
             {"object",
              e->lifecycle.is_object() ? e->lifecycle.at("id") : Json(nullptr)},
             {"node", id},
             {"x", p.x},
             {"y", p.y},
             {"vx", v.x},
             {"vy", v.y},
             {"angle", b->GetAngle()},
             {"av", b->GetAngularVelocity()},
             {"contacts", contacts}});
      }
  j["rng"] = rng.state;
  return j;
}
} // namespace tj
