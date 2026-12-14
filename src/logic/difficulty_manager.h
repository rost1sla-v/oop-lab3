#ifndef DIFFICULTY_MANAGER_H_
#define DIFFICULTY_MANAGER_H_

#include "game_modifier.h"

class DifficultyManager {
 private:
  int difficulty_level_;
  GameModifier active_modifier_;

 public:
  DifficultyManager();
  void SetDifficulty(int level);
  void RollModifier();
  void SetState(int level, GameModifier modifier);

  int difficulty_level() const { return difficulty_level_; }
  GameModifier active_modifier() const { return active_modifier_; }
  double StatMultiplier() const;
  bool CanUseMoreAbilities(int used_this_turn) const;
  bool ShouldApplyRandomStatus() const;
  bool ShouldClearStatusesOnNextLevel() const;
  bool CanUpgradeAbilities() const;
};

#endif
