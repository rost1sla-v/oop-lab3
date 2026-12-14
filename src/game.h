#ifndef GAME_H_
#define GAME_H_

#include "ability_factory.h"
#include "bot_controller.h"
#include "command.h"
#include "constants.h"
#include "difficulty_manager.h"
#include "endless_level_strategy.h"
#include "field.h"
#include "fixed_level_strategy.h"
#include "game_view.h"
#include "input_manager.h"
#include "logger.h"
#include "random_level_strategy.h"
#include "session_storage.h"
#include "turn_controller.h"
#include "unit_manager.h"

template <typename LevelStrategy>
class Game {
 private:
  Field field_;
  UnitManager units_;
  LevelStrategy strategy_;
  DifficultyManager difficulty_;
  AbilityFactory factory_;
  TurnController turn_;
  BotController bots_;
  SessionStorage storage_;
  GameView* view_;
  Logger* logger_;
  int level_;
  bool to_menu_;

  void GrantReward(bool is_initial);
  void ProcessCommand(Command cmd);
  void MakeMove(int dx, int dy);

 public:
  Game(int height, int width, int diff, GameView* view, Logger* logger);
  bool LoadState();
  void Run(const InputManager& input, bool skip_init = false);
};

#endif
