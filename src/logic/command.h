#ifndef COMMAND_H_
#define COMMAND_H_

enum class Command {
  kMoveUp,
  kMoveDown,
  kMoveLeft,
  kMoveRight,
  kWait,
  kUseAbility,
  kUseItem,
  kToggleRenderMode,
  kSaveGame,
  kLoadGame,
  kMainMenu,
  kQuit,
  kInvalid
};

#endif
