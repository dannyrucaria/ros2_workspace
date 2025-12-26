#include "rpg_boss_plugins/player_plugin.hpp"
#include "rpg_boss_base/boss_base.hpp"
#include <pluginlib/class_list_macros.hpp>
#include <iostream>
#include <algorithm>

namespace rpg_boss_plugins
{

// -----------------------------
// Warrior
// -----------------------------
Warrior::Warrior()
  : health_(100), damage_(15), rng_(std::random_device{}()), roll_dist_(1, 100)
{
  skills_ = {"Slash", "PowerStrike", "Heal", "Riposte"};
}

void Warrior::initialize(const std::string & name, int health, int damage)
{
  name_ = name;
  health_ = health;
  damage_ = damage;
}

int Warrior::get_health() const { return health_; }
int Warrior::get_damage() const { return damage_; }

std::vector<std::string> Warrior::get_skills() const
{
  return skills_;
}

void Warrior::attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill)
{
  if (!boss || !is_alive()) return;

  int actual_damage = damage_;
  
  if (skill == "Slash") {
    // Normal attack
  } else if (skill == "PowerStrike") {
    actual_damage += 300;
    std::cout << name_ << " uses Power Strike! Extra damage! 💥\n";
  } else if (skill == "Heal") {
    health_ += 30;
    std::cout << name_ << " heals for 30 HP! ❣️\n";
    return; // healing turn, no boss damage
  } else if (skill == "Riposte") {
    actual_damage += 10; // bonus damage for Riposte
    std::cout << name_ << " performs Riposte! 🛡\n";
  } else {
    std::cout << name_ << " tried an unknown skill, doing normal attack!\n";
  }

  int crit_roll = roll_dist_(rng_);
  if (crit_roll > 90) {
    actual_damage *= 2;
    std::cout << name_ << " lands a CRITICAL hit!\n";
  }

  boss->take_damage(actual_damage);
  std::cout << name_ << " attacks " << boss->get_name()
            << " for " << actual_damage << " damage.\n";
}

void Warrior::take_damage(int dmg)
{
  health_ -= dmg;
  if (health_ < 0) health_ = 0;
}

bool Warrior::is_alive() const { return health_ > 0; }

void Warrior::perform_turn()
{
  std::cout << name_ << "'s turn (Warrior special attack!)\n";
}


// -----------------------------
// Mage
// -----------------------------
Mage::Mage()
  : health_(70), damage_(25), rng_(std::random_device{}()), roll_dist_(1, 100)
{
  skills_ = {"Fireball", "Ice Spike", "Heal", "Riposte"};
}

void Mage::initialize(const std::string & name, int health, int damage)
{
  name_ = name;
  health_ = health;
  damage_ = damage;
}

int Mage::get_health() const { return health_; }
int Mage::get_damage() const { return damage_; }

std::vector<std::string> Mage::get_skills() const
{
  return skills_;
}

void Mage::attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill)
{
  if (!boss || !is_alive()) return;

  int actual_damage = damage_;
  
  if (skill == "Fireball") {
    actual_damage += 20;
    std::cout << name_ << " casts Fireball! 🔥\n";
  } else if (skill == "Ice Spike") {
    actual_damage += 15;
    std::cout << name_ << " casts Ice Spike! ❄️\n";
  } else if (skill == "Heal") {
    health_ += 75;
    std::cout << name_ << " heals for 75 HP! ❤️\n";
    return;
  } else if (skill == "Riposte") {
    actual_damage += 10;
    std::cout << name_ << " performs Riposte! 🛡\n";
  } else {
    std::cout << name_ << " tried an unknown skill, doing normal attack!\n";
  }

  int crit_roll = roll_dist_(rng_);
  if (crit_roll > 80) {
    actual_damage += 10;
    std::cout << name_ << " casts a POWERFUL spell!\n";
  }

  boss->take_damage(actual_damage);
  std::cout << name_ << " attacks " << boss->get_name()
            << " for " << actual_damage << " damage.\n";
}

void Mage::take_damage(int dmg)
{
  health_ -= dmg;
  if (health_ < 0) health_ = 0;
}

bool Mage::is_alive() const { return health_ > 0; }

void Mage::perform_turn()
{
  std::cout << name_ << "'s turn (Mage casts magic!)\n";
}


// -----------------------------
// Archer
// -----------------------------
Archer::Archer()
  : health_(80), damage_(20), rng_(std::random_device{}()), roll_dist_(1, 100)
{
  skills_ = {"ArrowShot", "MultiShot", "Heal", "Riposte"};
}

void Archer::initialize(const std::string & name, int health, int damage)
{
  name_ = name;
  health_ = health;
  damage_ = damage;
}

int Archer::get_health() const { return health_; }
int Archer::get_damage() const { return damage_; }

std::vector<std::string> Archer::get_skills() const
{
  return skills_;
}

void Archer::attack(std::shared_ptr<rpg_boss_base::BossBase> boss, const std::string & skill)
{
  if (!boss || !is_alive()) return;

  int actual_damage = damage_;
  
  if (skill == "ArrowShot") {
    // normal attack
  } else if (skill == "MultiShot") {
    actual_damage += 20;
    std::cout << name_ << " uses Multi Shot!\n";
  } else if (skill == "Heal") {
    health_ += 20;
    std::cout << name_ << " heals for 20 HP!\n";
    return;
  } else if (skill == "Riposte") {
    actual_damage += 10;
    std::cout << name_ << " performs Riposte!\n";
  } else {
    std::cout << name_ << " tried an unknown skill, doing normal attack!\n";
  }

  int crit_roll = roll_dist_(rng_);
  if (crit_roll > 85) {
    actual_damage += 15;
    std::cout << name_ << " fires a CRITICAL arrow!\n";
  }

  boss->take_damage(actual_damage);
  std::cout << name_ << " attacks " << boss->get_name()
            << " for " << actual_damage << " damage.\n";
}

void Archer::take_damage(int dmg)
{
  health_ -= dmg;
  if (health_ < 0) health_ = 0;
}

bool Archer::is_alive() const { return health_ > 0; }

void Archer::perform_turn()
{
  std::cout << name_ << "'s turn (Archer shoots arrows!)\n";
}

} // namespace rpg_boss_plugins

// -----------------------------
// Register with pluginlib
// -----------------------------
PLUGINLIB_EXPORT_CLASS(rpg_boss_plugins::Warrior, rpg_boss_base::PlayerBase)
PLUGINLIB_EXPORT_CLASS(rpg_boss_plugins::Mage, rpg_boss_base::PlayerBase)
PLUGINLIB_EXPORT_CLASS(rpg_boss_plugins::Archer, rpg_boss_base::PlayerBase)

