#include "visual.h"

#include <iostream>

template <typename Style>
Visual<Style>::Visual()
    : mode_(RenderMode::kStandard),
      highlight_x_(config::kNoHighlight),
      highlight_y_(config::kNoHighlight),
      cursor_x_(config::kNoHighlight),
      cursor_y_(config::kNoHighlight),
      teleport_range_(0) {}

template <typename Style>
std::string Visual<Style>::Wrap(const std::string& color,
                                const std::string& sym) const {
  return color + sym + "\033[0m";
}

template <typename Style>
void Visual<Style>::ToggleMode() {
  int next = (static_cast<int>(mode_) + 1) % config::kRenderModesCount;
  mode_ = static_cast<RenderMode>(next);
}

template <typename Style>
void Visual<Style>::SetHighlight(int x, int y) {
  highlight_x_ = x;
  highlight_y_ = y;
}

template <typename Style>
void Visual<Style>::SetTeleportOverlay(int range, int cursor_x, int cursor_y) {
  teleport_range_ = range;
  cursor_x_ = cursor_x;
  cursor_y_ = cursor_y;
}

template <typename Style>
void Visual<Style>::ClearOverlays() {
  highlight_x_ = config::kNoHighlight;
  highlight_y_ = config::kNoHighlight;
  cursor_x_ = config::kNoHighlight;
  cursor_y_ = config::kNoHighlight;
  teleport_range_ = 0;
}

template <typename Style>
std::string Visual<Style>::GetStatusName(StatusType type) const {
  switch (type) {
    case StatusType::kSlowdown:
      return "Slowdown";
    case StatusType::kOverload:
      return "Overload";
    case StatusType::kBurn:
      return "Burn";
    case StatusType::kShield:
      return "Shield";
    case StatusType::kAttackBoost:
      return "Attack Boost";
    default:
      return "Item";
  }
}

template <typename Style>
std::string Visual<Style>::GetModeName() const {
  switch (mode_) {
    case RenderMode::kEnemyHighlight:
      return "Enemy Highlight";
    case RenderMode::kObstaclesHighlight:
      return "Obstacles Highlight";
    case RenderMode::kStatusCell:
      return "Status Cells";
    default:
      return "Standard";
  }
}

template <typename Style>
std::string Visual<Style>::GetRobotText(const UnitManager& units,
                                        const Robot* robot, int x,
                                        int y) const {
  std::string sym = style_.Symbol(robot->is_enemy() ? "ENEMY" : "ALLY");
  if (highlight_x_ == x && highlight_y_ == y) {
    return Wrap(style_.Color("HIGHLIGHT"), sym);
  }
  if (robot == &units.player()) {
    return Wrap(style_.Color("PLAYER"), style_.Symbol("PLAYER"));
  }
  for (const auto& st : robot->status_manager().statuses()) {
    if (st->type() == StatusType::kBurn) {
      return Wrap(style_.Color("BURN"), sym);
    }
  }
  return Wrap(
      robot->is_enemy() ? style_.EnemyColor(mode_) : style_.Color("ALLY"), sym);
}

template <typename Style>
std::string Visual<Style>::GetCellText(const Field& field,
                                       const UnitManager& units, int x,
                                       int y) const {
  if (cursor_x_ == x && cursor_y_ == y) {
    return Wrap(style_.Color("PLAYER"), style_.Symbol("CURSOR"));
  }
  if (!field.IsAccessible(x, y)) {
    return Wrap(style_.WallColor(mode_), style_.Symbol("WALL"));
  }
  const Robot* robot = const_cast<UnitManager&>(units).GetRobot(x, y);
  if (robot != nullptr) {
    return GetRobotText(units, robot, x, y);
  }
  std::string floor_sym = style_.Symbol("FLOOR");
  if (teleport_range_ > 0 &&
      field.GetDistance(units.player().x(), units.player().y(), x, y) <=
          teleport_range_) {
    return Wrap(style_.Color("AREA"), floor_sym);
  }
  const Cell& cell = const_cast<Field&>(field).GetCellModifiable(x, y);
  if (mode_ == RenderMode::kStatusCell && cell.has_statuses()) {
    return Wrap(style_.StatusColor(cell.statuses()[0]->type(),
                                   static_cast<int>(cell.statuses().size())),
                floor_sym);
  }
  return Wrap(style_.Color("FLOOR"), floor_sym);
}

template <typename Style>
void Visual<Style>::PrintStats(const PlayerRobot& player) const {
  std::cout << "\n=== PLAYER STATS ===\n"
            << "HP: " << player.current_health() << "/" << player.max_health()
            << " | EN: " << player.current_energy() << "/"
            << player.max_energy() << " | ATK: " << player.attack_damage()
            << " | Rank: " << player.rank() << " | View: " << GetModeName()
            << "\nStatuses: ";
  const auto& statuses = player.status_manager().statuses();
  if (statuses.empty()) {
    std::cout << "None\n\n";
    return;
  }
  for (size_t i = 0; i < statuses.size(); ++i) {
    std::cout << GetStatusName(statuses[i]->type())
              << (i + 1 < statuses.size() ? ", " : "");
  }
  std::cout << "\n\n";
}

template <typename Style>
void Visual<Style>::Render(const Field& field, const UnitManager& units) const {
  PrintStats(units.player());
  for (int y = 0; y < field.height(); ++y) {
    for (int x = 0; x < field.width(); ++x) {
      std::cout << GetCellText(field, units, x, y) << ' ';
    }
    std::cout << "\n";
  }
  if (mode_ == RenderMode::kStatusCell) {
    std::cout << "Legend: "
              << Wrap(style_.StatusColor(StatusType::kBurn, 1), "Burn") << " | "
              << Wrap(style_.StatusColor(StatusType::kShield, 1), "Shield")
              << " | "
              << Wrap(style_.StatusColor(StatusType::kOverload, 1), "Overload")
              << " | "
              << Wrap(style_.StatusColor(StatusType::kSlowdown, 1), "Slowdown")
              << " | "
              << Wrap(style_.StatusColor(StatusType::kItemPresence, 1), "Item")
              << " | "
              << Wrap(style_.StatusColor(StatusType::kBurn, 2), "2 Statuses")
              << "\n";
  }
  std::cout << "\nControls: W/A/S/D (move), E (pass), F (ability), I "
               "(inventory), V (view), K (save), L (load), M (menu), Q "
               "(quit)\nEnter move: ";
}

template <typename Style>
void Visual<Style>::ShowGameOver(bool is_victory) const {
  std::cout << "\n====================\n"
            << (is_victory ? "   VICTORY! All levels completed.\n"
                           : "   GAME OVER! Your robot was destroyed.\n")
            << "====================\n";
}

template class Visual<RenderStyle>;
template class Visual<FileRenderStyle>;
