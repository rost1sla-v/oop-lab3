#ifndef GAME_MODIFIER_H_
#define GAME_MODIFIER_H_

enum class GameModifier {
  kNone,
  kOneAbilityPerTurn,
  kRandomStatusEachTurn,
  kKeepStatusesBetweenLevels,
  kNoAbilityUpgrades
};

#endif
