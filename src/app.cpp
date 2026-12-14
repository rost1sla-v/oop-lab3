#include "app.h"

#include <array>
#include <iostream>

#include "console_view.h"
#include "constants.h"
#include "file_logger.h"
#include "game.h"
#include "save_reader.h"

void App::InitLogger() {
  std::array<bool, config::kLogLevelsCount> levels = {false, false, false,
                                                      false};
  std::cout
      << "Log levels (1-InfoProg, 2-InfoGame, 3-ErrProg, 4-ErrGame, 0-End): ";
  int v = 0;
  while (std::cin >> v && v != 0) {
    if (v >= 1 && v <= config::kLogLevelsCount) levels[v - 1] = true;
    if (std::cin.peek() == '\n') break;
  }
  std::cout << "Split logs (1-No, 2-Yes): ";
  int split =
      input_.ReadChoice(config::kBinaryMinOption, config::kBinaryMaxOption);
  if (split == config::kBinaryMaxOption) {
    logger_ = std::make_unique<FileLogger<true>>(levels);
    return;
  }
  logger_ = std::make_unique<FileLogger<false>>(levels);
}

void App::InitViewAndInput() {
  if (!input_.LoadBindingsFromFile(config::kDefaultControlsFile)) {
    std::cout << "[WARN] Default controls loaded.\n";
    logger_->Log(LogLevel::kErrorProgram, "Controls config error");
  }
  std::cout << "Visual style (1-Default, 2-File): ";
  int style =
      input_.ReadChoice(config::kBinaryMinOption, config::kBinaryMaxOption);
  if (style != config::kBinaryMaxOption) {
    view_ = std::make_unique<ConsoleView<RenderStyle>>(input_);
    return;
  }
  auto file_view = std::make_unique<ConsoleView<FileRenderStyle>>(input_);
  if (!file_view->style().LoadFromFile(config::kDefaultVisualFile)) {
    std::cout << "[WARN] Default visual style loaded.\n";
    logger_->Log(LogLevel::kErrorProgram, "Visual config error");
  }
  view_ = std::move(file_view);
}

template <typename Strategy>
void App::RunMode(int diff, bool load_save) {
  Game<Strategy> game(config::kDefaultFieldHeight, config::kDefaultFieldWidth,
                      diff, view_.get(), logger_.get());
  if (load_save && !game.LoadState()) {
    std::cout << "[ERROR] Load failed.\n";
    logger_->Log(LogLevel::kErrorProgram, "Load failed");
    return;
  }
  logger_->Log(LogLevel::kInfoProgram, load_save ? "Game loaded" : "New game");
  game.Run(input_, load_save);
}

void App::LaunchById(int strategy_id, int diff, bool load_save) {
  switch (strategy_id) {
    case config::kFixedStrategyId:
      RunMode<FixedLevelStrategy>(diff, load_save);
      break;
    case config::kRandomStrategyId:
      RunMode<RandomLevelStrategy<config::kRandomLevelsCount>>(diff, load_save);
      break;
    default:
      RunMode<EndlessLevelStrategy>(diff, load_save);
      break;
  }
}

void App::HandleNewGame() {
  std::cout << "Mode (1-Fixed, 2-Random, 3-Endless): ";
  int mode = input_.ReadChoice(config::kMenuMinOption, config::kMenuMaxOption);
  if (mode == -1) return;

  std::cout << "Difficulty (1-Easy, 2-Normal, 3-Hard): ";
  int diff =
      input_.ReadChoice(config::kEasyDifficulty, config::kHardDifficulty);
  LaunchById(mode, diff == -1 ? config::kEasyDifficulty : diff, false);
}

void App::HandleLoadGame() {
  SaveReader reader;
  int id = 0;
  if (!reader.PeekStrategyId(config::kDefaultSaveFile, id)) {
    std::cout << "[ERROR] Invalid save.\n";
    logger_->Log(LogLevel::kErrorProgram, "Invalid save");
    return;
  }
  LaunchById(id, config::kEasyDifficulty, true);
}

void App::Run() {
  InitLogger();
  InitViewAndInput();
  while (true) {
    std::cout << "\n1. New Game | 2. Load Game | 3. Exit: ";
    int ch = input_.ReadChoice(config::kMenuMinOption, config::kMenuMaxOption);
    if (ch == config::kMenuMinOption) {
      HandleNewGame();
    } else if (ch == config::kBinaryMaxOption) {
      HandleLoadGame();
    } else {
      break;
    }
  }
}
