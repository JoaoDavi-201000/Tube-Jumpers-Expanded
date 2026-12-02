#include "tj/core.hpp"
#include <ctime>
#include <iomanip>
#include <regex>
#include <sstream>
namespace tj {
std::string bindProfile(Storage &storage, const std::string &id,
                        const std::string &name, int color, int index) {
  auto rows = storage.read("tubejumpers.expanded.profiles", Json::array());
  Json valid = Json::array();
  std::regex uuid("[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-"
                  "[0-9a-fA-F]{12}");
  if (rows.is_array())
    for (auto &p : rows) {
      if (!p.is_object() || !p.contains("id") || !p["id"].is_string() ||
          !p.contains("displayName") || !p["displayName"].is_string())
        continue;
      if (std::regex_match(p["id"].get<std::string>(), uuid) &&
          validateName(p["displayName"].get<std::string>())["ok"].get<bool>())
        valid.push_back(p);
      if (valid.size() == 32)
        break;
    }
  int selected = -1;
  for (size_t i = 0; i < valid.size(); ++i) {
    auto &p = valid[i];
    if (!id.empty() ? p["id"] == id
                    : p.contains("localIndex") && p["localIndex"] == index &&
                          p["displayName"] == name) {
      selected = int(i);
      break;
    }
  }
  if (selected < 0) {
    std::string generated = id;
    if (!std::regex_match(generated, uuid)) {
      std::array<unsigned char, 16> bytes{};
      auto random=[] {return entropy32();};
      for (auto &b : bytes)
        b = static_cast<unsigned char>(random());
      bytes[6] = (bytes[6] & 15) | 64;
      bytes[8] = (bytes[8] & 63) | 128;
      std::ostringstream stream;
      stream << std::hex << std::setfill('0');
      for (size_t i = 0; i < bytes.size(); ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10)
          stream << '-';
        stream << std::setw(2) << int(bytes[i]);
      }
      generated = stream.str();
    }
    std::time_t now = std::time(nullptr);
    char timestamp[40];
    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ",
                  std::gmtime(&now));
    valid.push_back({{"id", generated},
                     {"displayName", name},
                     {"preferredColor", color},
                     {"localIndex", index},
                     {"createdAt", timestamp}});
    selected = int(valid.size()) - 1;
  }
  valid[selected]["displayName"] = name;
  valid[selected]["preferredColor"] = color;
  auto result = valid[selected]["id"].get<std::string>();
  while (valid.size() > 32)
    valid.erase(valid.begin());
  storage.write("tubejumpers.expanded.profiles", valid);
  return result;
}
} // namespace tj
