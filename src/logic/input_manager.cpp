#include "input_manager.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <set>

InputManager::InputManager() { SetDefaultBindings(); }

void InputManager::SetDefaultBindings() {
  key_bindings_ = {{'w', Command::kMoveUp},   {'s', Command::kMoveDown},
                   {'a', Command::kMoveLeft}, {'d', Command::kMoveRight},
                   {'e', Command::kWait},     {'f', Command::kUseAbility},
                   {'i', Command::kUseItem},  {'v', Command::kToggleRenderMode},
                   {'k', Command::kSaveGame}, {'l', Command::kLoadGame},
                   {'m', Command::kMainMenu}, {'q', Command::kQuit}};
}

Command InputManager::ParseCommandName(const std::string& name) const {
  if (name == "MOVE_UP") return Command::kMoveUp;
  if (name == "MOVE_DOWN") return Command::kMoveDown;
  if (name == "MOVE_LEFT") return Command::kMoveLeft;
  if (name == "MOVE_RIGHT") return Command::kMoveRight;
  if (name == "WAIT") return Command::kWait;
  if (name == "USE_ABILITY") return Command::kUseAbility;
  if (name == "USE_ITEM") return Command::kUseItem;
  if (name == "TOGGLE_VIEW") return Command::kToggleRenderMode;
  if (name == "SAVE_GAME") return Command::kSaveGame;
  if (name == "LOAD_GAME") return Command::kLoadGame;
  if (name == "MAIN_MENU") return Command::kMainMenu;
  if (name == "QUIT") return Command::kQuit;
  return Command::kInvalid;
}

bool InputManager::LoadBindingsFromFile(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    SetDefaultBindings();
    return false;
  }

  std::map<char, Command> loaded;
  std::set<Command> assigned_commands;
  std::string cmd_name;
  std::string key_token;

  while (file >> cmd_name >> key_token) {
    Command cmd = ParseCommandName(cmd_name);
    if (cmd == Command::kInvalid || key_token.size() != 1) {
      SetDefaultBindings();
      return false;
    }
    char key = static_cast<char>(
        std::tolower(static_cast<unsigned char>(key_token[0])));
    if (loaded.count(key) > 0 || assigned_commands.count(cmd) > 0) {
      SetDefaultBindings();
      return false;
    }
    loaded[key] = cmd;
    assigned_commands.insert(cmd);
  }

  if (loaded.size() != key_bindings_.size()) {
    SetDefaultBindings();
    return false;
  }

  key_bindings_ = std::move(loaded);
  return true;
}

bool InputManager::IsNumber(const std::string& text) const {
  if (text.empty()) {
    return false;
  }
  for (char ch : text) {
    if (!std::isdigit(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

Command InputManager::GetCommand() const {
  char input;
  if (!(std::cin >> input)) {
    return Command::kQuit;
  }
  char key = static_cast<char>(std::tolower(static_cast<unsigned char>(input)));
  auto it = key_bindings_.find(key);
  if (it != key_bindings_.end()) {
    return it->second;
  }
  return Command::kInvalid;
}

int InputManager::ReadChoice(int min_val, int max_val) const {
  std::string token;
  while (std::cin >> token) {
    if (token == "q" || token == "Q") {
      return -1;
    }
    if (!IsNumber(token)) {
      continue;
    }
    int val = std::stoi(token);
    if (val >= min_val && val <= max_val) {
      return val;
    }
  }
  return -1;
}

char InputManager::ReadActionKey() const {
  char input;
  if (!(std::cin >> input)) {
    return 'q';
  }
  return static_cast<char>(std::tolower(static_cast<unsigned char>(input)));
}
