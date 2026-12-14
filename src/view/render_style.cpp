#include "render_style.h"

RenderStyle::RenderStyle() {
  symbols_ = {{"PLAYER", "P"}, {"ENEMY", "E"}, {"ALLY", "A"},
              {"WALL", "#"},   {"FLOOR", "•"}, {"CURSOR", "x"}};
  colors_ = {{"PLAYER", "\033[97m"},      {"ALLY", "\033[37m"},
             {"ENEMY_STD", "\033[37m"},   {"ENEMY_HL", "\033[31m"},
             {"WALL_STD", "\033[37m"},    {"WALL_HL", "\033[90m"},
             {"FLOOR", "\033[37m"},       {"AREA", "\033[38;5;244m"},
             {"HIGHLIGHT", "\033[93m"},   {"BURN", "\033[38;5;208m"},
             {"SHIELD", "\033[93m"},      {"OVERLOAD", "\033[35m"},
             {"SLOWDOWN", "\033[92m"},    {"ITEM", "\033[36m"},
             {"MULTI_STATUS", "\033[96m"}};
}

std::string RenderStyle::Symbol(const std::string& key) const {
  auto it = symbols_.find(key);
  return (it != symbols_.end()) ? it->second : "?";
}

std::string RenderStyle::Color(const std::string& key) const {
  auto it = colors_.find(key);
  return (it != colors_.end()) ? it->second : "\033[37m";
}

std::string RenderStyle::EnemyColor(RenderMode mode) const {
  return Color(mode == RenderMode::kEnemyHighlight ? "ENEMY_HL" : "ENEMY_STD");
}

std::string RenderStyle::WallColor(RenderMode mode) const {
  return Color(mode == RenderMode::kObstaclesHighlight ? "WALL_HL"
                                                       : "WALL_STD");
}

std::string RenderStyle::StatusColor(StatusType type, int count) const {
  if (count > 1) {
    return Color("MULTI_STATUS");
  }
  switch (type) {
    case StatusType::kBurn:
      return Color("BURN");
    case StatusType::kShield:
      return Color("SHIELD");
    case StatusType::kOverload:
      return Color("OVERLOAD");
    case StatusType::kSlowdown:
      return Color("SLOWDOWN");
    default:
      return Color("ITEM");
  }
}
