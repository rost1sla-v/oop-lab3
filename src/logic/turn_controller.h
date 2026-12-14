#ifndef TURN_CONTROLLER_H_
#define TURN_CONTROLLER_H_

#include "difficulty_manager.h"
#include "field.h"
#include "game_view.h"
#include "logger.h"
#include "unit_manager.h"

class TurnController {
 private:
  GameView* view_;
  Logger* logger_;
  int abilities_used_;

  void Log(LogLevel lvl, const std::string& msg) const;
  void HandleCollision(UnitManager& units, Robot& initiator, int x,
                       int y) const;
  bool SelectTarget(Field& field, UnitManager& units, Ability& ab, int& tx,
                    int& ty) const;
  void AwardKills(UnitManager& units) const;

 public:
  TurnController() : view_(nullptr), logger_(nullptr), abilities_used_(0) {}
  void set_view(GameView* view) { view_ = view; }
  void set_logger(Logger* logger) { logger_ = logger; }
  void ResetTurn() { abilities_used_ = 0; }

  void TryStepRobot(Field& field, UnitManager& units, Robot& robot, int x,
                    int y) const;
  void MovePlayer(Field& field, UnitManager& units, int dx, int dy) const;
  void UsePlayerAbility(Field& field, UnitManager& units,
                        const DifficultyManager& diff);
  void UsePlayerItem(UnitManager& units) const;
};

#endif
