#ifndef RPG_BOSS_PLUGINS__PLAYER_PLUGIN_HPP_
#define RPG_BOSS_PLUGINS__PLAYER_PLUGIN_HPP_

#include "rpg_boss_base/player_base.hpp"
#include "rpg_boss_base/boss_base.hpp"
#include <string>
#include <random>
#include <memory>
#include <iostream>
#include <vector>

namespace rpg_boss_plugins
{

// -----------------------------
// Warrior
// -----------------------------
class Warrior : public rpg_boss_base::PlayerBase
{
public:
  Warrior();

  void initialize(const std::string & name, int health, int damage) override;
  int get_health() const override;
  int get_damage() const override;
  std::string get_name() const override { return name_; }

  // Correct signature
  void attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill) override;
  void take_damage(int dmg) override;
  bool is_alive() const override;

  std::vector<std::string> get_skills() const override;

  void perform_turn();

private:
  std::string name_;
  int health_;
  int damage_;
  std::mt19937 rng_;
  std::uniform_int_distribution<int> roll_dist_;
};

// -----------------------------
// Mage
// -----------------------------
class Mage : public rpg_boss_base::PlayerBase
{
public:
  Mage();

  void initialize(const std::string & name, int health, int damage) override;
  int get_health() const override;
  int get_damage() const override;
  std::string get_name() const override { return name_; }

  void attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill) override;
  void take_damage(int dmg) override;
  bool is_alive() const override;

  std::vector<std::string> get_skills() const override;

  void perform_turn();

private:
  std::string name_;
  int health_;
  int damage_;
  std::mt19937 rng_;
  std::uniform_int_distribution<int> roll_dist_;
};

// -----------------------------
// Archer
// -----------------------------
class Archer : public rpg_boss_base::PlayerBase
{
public:
  Archer();

  void initialize(const std::string & name, int health, int damage) override;
  int get_health() const override;
  int get_damage() const override;
  std::string get_name() const override { return name_; }

  void attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill) override;
  void take_damage(int dmg) override;
  bool is_alive() const override;

  std::vector<std::string> get_skills() const override;

  void perform_turn();

private:
  std::string name_;
  int health_;
  int damage_;
  std::mt19937 rng_;
  std::uniform_int_distribution<int> roll_dist_;
};

}  // namespace rpg_boss_plugins

#endif  // RPG_BOSS_PLUGINS__PLAYER_PLUGIN_HPP_

