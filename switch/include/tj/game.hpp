#pragma once
#include "tj/physics.hpp"
namespace tj {
struct Slot {
  std::string type = "human", name, aiDifficulty = "medium", profile;
  bool defaultName = true;
  int color = 0, streak = 0;
  Json backup;
};
struct AI {
  std::string difficulty = "medium";
  RNG rng;
  double nextDecision = 0, bias = 0, biasUntil = 0;
  bool pressed = false;
  int decisions = 0, presses = 0;
  AI(std::string d, uint32_t seed);
  bool active(class Game &, struct Player &);
};
struct Player {
  Entity *entity;
  int id;
  std::string name, type, profile;
  Json skin, pants;
  AI ai;
  bool active = true, enabled = false, showName = true, ready = false;
  int streak = 0, respawns = 0, lastSurvival = -1, lastHumanSecond = -1;
  double respawnAt = INFINITY, aliveSince = 0, protectedUntil = 0,
         contactTime = -INFINITY;
  int contactPlayer = -1;
  Player(Entity *e, int i, const Slot &s, Json skin, Json pants, uint32_t seed)
      : entity(e), id(i), name(s.name), type(s.type), profile(s.profile),
        skin(std::move(skin)), pants(std::move(pants)),
        ai(s.aiDifficulty, seed), streak(s.streak) {
    ready = type == "ai";
  }
};
struct Tube {
  Entity *entity;
  bool adjust;
  double speed, currentSpeed = 0, extraSpeed = 0, splashTime = 0, lineAngle = 0,
                lineLength = 20, lineHeight = 0;
  Vec lineOffset;
  int target = -1;
};
struct Wave {
  const unsigned long long visualId=visualIdentity();
  b2Body *body;
  b2Fixture *fixture;
  double height, width, expiry;
  std::string pattern;
  int serial;
  bool passed = false;
  FixtureInfo info;
};
struct Particle {
  double x, y, vx, vy, size, end;
};
struct Camera {
  double x = 0, y = -1, size = 5, backgroundX = 0, lastRepeat = 0;
  int highPlayer = -1;
};
class Game {
public:
  const Data &data;
  Storage &storage;
  RNG rng, splashRng;
  Achievements achievements;
  std::unique_ptr<Physics> physics;
  std::vector<std::unique_ptr<Entity>> entities;
  std::vector<Tube> tubes;
  std::vector<Player> players;
  std::vector<int> living;
  std::vector<std::unique_ptr<Wave>> waves;
  std::vector<Particle> particles;
  std::vector<Slot> setup;
  Camera camera;
  Json settings, events = Json::array(), result = nullptr,
                 finalDistance = nullptr, humanCutoff = nullptr,
                 pending = Json::array();
  std::string scene = "menu", state = "title", mode = "classic", roundId,
              locale = "en";
  static constexpr bool online=false, remoteView=false; // offline edition: shared simulation branches are unreachable
  bool pauseOverlay=false;
  std::vector<std::string> ownedProfiles, connectedProfiles;
  std::map<std::string, bool> networkInput;
  bool gameOver = false, testMode = false, touch = false, muted = false;
  double time = 0, distance = 0, validDistance = 0, winnerTime = INFINITY,
         aiOnlySince = INFINITY, cleanupUntil = 0;
  int winner = -1, rotation = 0, distanceTube = 0, leader = 0, nextObject = 0,
      lifecycleSerial = 0, eventSequence = 0, lastAchievementMeter = -1,
      networkWaves = 0, networkTeams = 0;
  double objectTimer = 0, objectWait = 5, waveLastPosition = 0, waveWait = 0,
         nextHeight = 2, nextWidth = 1;
  int patternIndex = -1, patternCursor = 0, patternSerial = 0;
  double accumulator = 0;
  std::function<void()> beforeVisualStep; // read-only presentation observer; absent in probes
  std::array<bool, 4> held{}, pressed{};
  std::function<void(const std::string &)> audioEvent = [](auto &) {};
  Game(const Data &, Storage &, uint32_t seed = entropy32());
  void build(bool menu);
  void menu();
  void chooseCount(int);
  bool chooseMode(const std::string &);
  bool toggleAI(int);
  int freeColor(int, int) const;
  bool setSetupColor(int, int);
  bool start();
  void ready(int);
  bool scaled() const;
  void frame(double);
  void fixed(double);
  void update(double);
  void die(int);
  void removePlayer(int);
  void event(Json, bool authoritative = false);
  void splash(double, double);
  void spawnWave(double, double, const std::string &, int);
  void createWave();
  Entity *spawnObject(int = -1);
  void registerEntity(Entity *, bool dead = false);
  void sink(Entity *);
  void lifecycle(double);
  void cameraUpdate(double);
  Vec boatSpawn(int, int, bool center = false) const;
  void tint(Player &);
  Json snapshot() const;
  Json trace() const;
  void pause();
  void resume();
};
} // namespace tj
