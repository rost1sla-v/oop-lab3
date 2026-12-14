#include "save_writer.h"

#include "constants.h"

void SaveWriter::WriteRobot(std::ofstream& out, const Robot& robot) const {
  const auto& abilities = robot.ability_manager().abilities();
  out << abilities.size() << " ";
  for (const auto& ab : abilities) {
    out << static_cast<int>(ab->type()) << " " << ab->level() << " ";
  }
  const auto& statuses = robot.status_manager().statuses();
  out << statuses.size() << " ";
  for (const auto& st : statuses) {
    out << static_cast<int>(st->type()) << " ";
  }
}

void SaveWriter::WriteMeta(std::ofstream& out, int strategy_id, int level_num,
                           const DifficultyManager& difficulty) const {
  out << config::kSaveTagMeta << " " << strategy_id << " " << level_num << " "
      << difficulty.difficulty_level() << " "
      << static_cast<int>(difficulty.active_modifier()) << "\n";
}

void SaveWriter::WritePlayer(std::ofstream& out,
                             const PlayerRobot& player) const {
  out << config::kSaveTagPlayer << " " << player.x() << " " << player.y() << " "
      << player.rank() << " " << player.current_health() << " "
      << player.current_energy() << " ";
  WriteRobot(out, player);
  out << player.inventory()->size() << " ";
  for (const auto& item : player.inventory()->items()) {
    out << static_cast<int>(item->type()) << " ";
  }
  out << "\n";
}

void SaveWriter::WriteField(std::ofstream& out, const Field& field) const {
  out << config::kSaveTagField << " " << field.width() << " " << field.height()
      << "\n";
  for (int y = 0; y < field.height(); ++y) {
    for (int x = 0; x < field.width(); ++x) {
      const Cell& cell = const_cast<Field&>(field).GetCellModifiable(x, y);
      out << (cell.is_accessible() ? 1 : 0) << " " << cell.statuses().size()
          << " ";
      for (const auto& st : cell.statuses()) {
        out << static_cast<int>(st->type()) << " ";
      }
      out << "\n";
    }
  }
}

void SaveWriter::WriteBots(std::ofstream& out, const UnitManager& units) const {
  const auto& bots = const_cast<UnitManager&>(units).bots();
  out << config::kSaveTagBots << " " << bots.size() << "\n";
  for (const Robot& b : bots) {
    out << (b.is_enemy() ? 1 : 0) << " " << b.x() << " " << b.y() << " "
        << b.max_health() << " " << b.current_health() << " "
        << b.attack_damage() << " " << b.max_energy() << " "
        << b.current_energy() << " ";
    WriteRobot(out, b);
    out << "\n";
  }
}

bool SaveWriter::Save(const std::string& filename, int strategy_id,
                      int level_num, const DifficultyManager& difficulty,
                      const Field& field, const UnitManager& units) const {
  std::ofstream out(filename);
  if (!out.is_open()) {
    return false;
  }
  WriteMeta(out, strategy_id, level_num, difficulty);
  WritePlayer(out, units.player());
  WriteField(out, field);
  WriteBots(out, units);
  return out.good();
}
