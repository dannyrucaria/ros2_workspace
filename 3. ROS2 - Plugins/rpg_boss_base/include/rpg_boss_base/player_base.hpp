#ifndef RPG_BOSS_BASE__PLAYER_BASE_HPP_
#define RPG_BOSS_BASE__PLAYER_BASE_HPP_

#include <string>
#include <memory>
#include <vector>
#include <random>

namespace rpg_boss_base
{

class BossBase; // forward declaration

class PlayerBase
{
public:
  virtual ~PlayerBase() = default;

  // -----------------------------
  // Initialization
  // -----------------------------
  virtual void initialize(const std::string & name, int health, int damage) = 0;

  // -----------------------------
  // Basic getters
  // -----------------------------
  virtual std::string get_name() const = 0;
  virtual int get_health() const = 0;
  virtual int get_damage() const = 0;

  // -----------------------------
  // Combat actions
  // -----------------------------
  // Perform an attack with a chosen skill
  virtual void attack(std::shared_ptr<BossBase> boss, const std::string & skill) = 0;

  // Receive damage
  virtual void take_damage(int dmg) = 0;

  // -----------------------------
  // Skills management
  // -----------------------------
  virtual std::vector<std::string> get_skills() const = 0;

  // -----------------------------
  // Utility
  // -----------------------------
  virtual bool is_alive() const = 0;

protected:
  std::string name_;
  int health_;
  int damage_;
  std::vector<std::string> skills_ = {"Riposte"};  // default skill
};

}  // namespace rpg_boss_base

#endif  // RPG_BOSS_BASE__PLAYER_BASE_HPP_

