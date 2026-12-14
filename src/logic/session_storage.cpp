#include "session_storage.h"

#include "constants.h"
#include "save_reader.h"
#include "save_writer.h"

void SessionStorage::Save(int strategy_id, int level,
                          const DifficultyManager& diff, const Field& field,
                          const UnitManager& units, GameView* view,
                          Logger* logger) const {
  SaveWriter writer;
  bool ok = writer.Save(config::kDefaultSaveFile, strategy_id, level, diff,
                        field, units);
  if (view) view->ShowMessage(ok ? "Saved" : "Save error");
  if (logger) {
    logger->Log(ok ? LogLevel::kInfoProgram : LogLevel::kErrorProgram,
                ok ? "Saved" : "Save error");
  }
}

bool SessionStorage::Load(int strategy_id, int& level, DifficultyManager& diff,
                          Field& field, UnitManager& units, GameView* view,
                          Logger* logger) const {
  SaveReader reader;
  bool ok = reader.Load(config::kDefaultSaveFile, strategy_id, level, diff,
                        field, units);
  if (view) view->ShowMessage(ok ? "Loaded" : "Load error");
  if (logger) {
    logger->Log(ok ? LogLevel::kInfoProgram : LogLevel::kErrorProgram,
                ok ? "Loaded" : "Load error");
  }
  return ok;
}

bool SessionStorage::AdvanceLevel(const LevelStrategy& strategy, int& level,
                                  DifficultyManager& diff, Field& field,
                                  UnitManager& units, Logger* logger) const {
  if (!strategy.HasNextLevel(level)) return false;
  ++level;
  units.player().ConsumeEnergy(units.player().max_energy());
  if (diff.ShouldClearStatusesOnNextLevel()) {
    units.player().status_manager().Clear();
  }
  diff.RollModifier();
  if (logger) logger->Log(LogLevel::kInfoGame, "Next level");
  return strategy.LoadLevel(level, diff.StatMultiplier(), field, units);
}
