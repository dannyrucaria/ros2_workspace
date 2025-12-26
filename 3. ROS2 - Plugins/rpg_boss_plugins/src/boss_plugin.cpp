#include "rpg_boss_plugins/boss_plugin.hpp"
#include "rpg_boss_base/player_base.hpp"
#include <pluginlib/class_list_macros.hpp>
#include <iostream>

namespace rpg_boss_plugins
{

// -----------------------------
// Ragnarok Boss
// -----------------------------
RagnarokBoss::RagnarokBoss()
  : rng_(std::random_device{}()), damage_dist_(15, 30)
{
  health_ = 150;
  damage_ = 20;
  name_ = "Ragnarok";
}

void RagnarokBoss::initialize(const std::string & name, int health, int damage)
{
  name_ = name;
  health_ = health;
  damage_ = damage;
}

std::string RagnarokBoss::get_name() const { return name_; }
int RagnarokBoss::get_health() const { return health_; }
int RagnarokBoss::get_damage() const { return damage_; }

void RagnarokBoss::attack(std::shared_ptr<rpg_boss_base::PlayerBase> player)
{
  if (!player || !is_alive()) return;
  int dmg = damage_dist_(rng_);
  std::cout << "👹 [Boss " << get_name() << "] attacks " << player->get_name()
            << " for " << dmg << " damage! 🔻" << std::endl;
  player->take_damage(dmg);
}

void RagnarokBoss::take_damage(int dmg)
{
  health_ -= dmg;
  if (health_ < 0) health_ = 0;
  std::cout << "👹 [Boss " << get_name() << "] takes " << dmg 
            << " damage! 💙  Remaining HP: " << health_ << std::endl;
}

bool RagnarokBoss::is_alive() const { return health_ > 0; }

void RagnarokBoss::perform_attack()
{
  int dmg = damage_dist_(rng_);
  std::cout << "👹💥 [Boss " << get_name() << "] unleashes a devastating meteor strike for "
            << dmg << " damage!" << std::endl;
}


// -----------------------------
// Leviathan Boss
// -----------------------------
LeviathanBoss::LeviathanBoss()
  : rng_(std::random_device{}()), damage_dist_(10, 20)
{
  health_ = 120;
  damage_ = 15;
  name_ = "Leviathan";
}

void LeviathanBoss::initialize(const std::string & name, int health, int damage)
{
  name_ = name;
  health_ = health;
  damage_ = damage;
}

std::string LeviathanBoss::get_name() const { return name_; }
int LeviathanBoss::get_health() const { return health_; }
int LeviathanBoss::get_damage() const { return damage_; }

void LeviathanBoss::attack(std::shared_ptr<rpg_boss_base::PlayerBase> player)
{
  if (!player || !is_alive()) return;
  int dmg = damage_dist_(rng_);
  std::cout << "👿 [Boss " << get_name() << "] attacks " << player->get_name()
            << " for " << dmg << " damage! 🔻" << std::endl;
  player->take_damage(dmg);
}

void LeviathanBoss::take_damage(int dmg)
{
  health_ -= dmg;
  if (health_ < 0) health_ = 0;
  std::cout << "👿 [Boss " << get_name() << "] takes " << dmg 
            << " damage! 💙  Remaining HP: " << health_ << std::endl;
}

bool LeviathanBoss::is_alive() const { return health_ > 0; }

void LeviathanBoss::perform_attack()
{
  int dmg = damage_dist_(rng_);
  std::cout << "👿 [Boss " << get_name() << "] summons a tidal wave for "
            << dmg << " damage!" << std::endl;
}

}  // namespace rpg_boss_plugins

PLUGINLIB_EXPORT_CLASS(rpg_boss_plugins::RagnarokBoss, rpg_boss_base::BossBase)
PLUGINLIB_EXPORT_CLASS(rpg_boss_plugins::LeviathanBoss, rpg_boss_base::BossBase)

