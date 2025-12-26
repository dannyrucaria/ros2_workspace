#ifndef RPG_BOSS_PLUGINS__BOSS_PLUGIN_HPP_
#define RPG_BOSS_PLUGINS__BOSS_PLUGIN_HPP_

#include "rpg_boss_base/boss_base.hpp"
#include "rpg_boss_base/player_base.hpp"
#include <string>
#include <random>


namespace rpg_boss_plugins
{

class RagnarokBoss : public rpg_boss_base::BossBase
{
public:
  RagnarokBoss();

  void initialize(const std::string & name, int health, int damage) override;
  std::string get_name() const override;
  int get_health() const override;
  int get_damage() const override;
  void attack(std::shared_ptr<rpg_boss_base::PlayerBase> player) override;
  void take_damage(int dmg) override;
  bool is_alive() const override;

  void perform_attack();  // declare here

private:
  std::mt19937 rng_;
  std::uniform_int_distribution<int> damage_dist_;
};

class LeviathanBoss : public rpg_boss_base::BossBase
{
public:
  LeviathanBoss();

  void initialize(const std::string & name, int health, int damage) override;
  std::string get_name() const override;
  int get_health() const override;
  int get_damage() const override;
  void attack(std::shared_ptr<rpg_boss_base::PlayerBase> player) override;
  void take_damage(int dmg) override;
  bool is_alive() const override;

  void perform_attack();

private:
  std::mt19937 rng_;
  std::uniform_int_distribution<int> damage_dist_;
};

}  // namespace rpg_boss_plugins

#endif  // RPG_BOSS_PLUGINS__BOSS_PLUGIN_HPP_
