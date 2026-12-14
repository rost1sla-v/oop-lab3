#include "difficulty_manager.h"

#include <cstdlib>

#include "constants.h"

DifficultyManager::DifficultyManager()
    : difficulty_level_(config::kEasyDifficulty),
      active_modifier_(GameModifier::kNone) {}

void DifficultyManager::SetDifficulty(int level) {
  if (level < config::kEasyDifficulty || level > config::kHardDifficulty) {
    difficulty_level_ = config::kEasyDifficulty;
  } else {
    difficulty_level_ = level;
  }
  RollModifier();
}

void DifficultyManager::RollModifier() {
  active_modifier_ =
      static_cast<GameModifier>((std::rand() % config::kModifiersCount) + 1);
}

void DifficultyManager::SetState(int level, GameModifier modifier) {
  if (level < config::kEasyDifficulty || level > config::kHardDifficulty) {
    difficulty_level_ = config::kEasyDifficulty;
  } else {
    difficulty_level_ = level;
  }
  active_modifier_ = modifier;
}

double DifficultyManager::StatMultiplier() const {
  switch (difficulty_level_) {
    case config::kNormalDifficulty:
      return config::kNormalStatMultiplier;
    case config::kHardDifficulty:
      return config::kHardStatMultiplier;
    default:
      return config::kEasyStatMultiplier;
  }
}

bool DifficultyManager::CanUseMoreAbilities(int used_this_turn) const {
  if (active_modifier_ == GameModifier::kOneAbilityPerTurn) {
    return used_this_turn < 1;
  }
  return true;
}

bool DifficultyManager::ShouldApplyRandomStatus() const {
  return active_modifier_ == GameModifier::kRandomStatusEachTurn;
}

bool DifficultyManager::ShouldClearStatusesOnNextLevel() const {
  return active_modifier_ != GameModifier::kKeepStatusesBetweenLevels;
}

bool DifficultyManager::CanUpgradeAbilities() const {
  return active_modifier_ != GameModifier::kNoAbilityUpgrades;
}
