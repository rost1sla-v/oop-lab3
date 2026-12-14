#ifndef APP_H_
#define APP_H_

#include <memory>

#include "game_view.h"
#include "input_manager.h"
#include "logger.h"

class App {
 private:
  InputManager input_;
  std::unique_ptr<Logger> logger_;
  std::unique_ptr<GameView> view_;

  void InitLogger();
  void InitViewAndInput();
  template <typename Strategy>
  void RunMode(int diff, bool load_save);
  void LaunchById(int strategy_id, int diff, bool load_save);
  void HandleNewGame();
  void HandleLoadGame();

 public:
  void Run();
};

#endif
