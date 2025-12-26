#ifndef RPG_BOSS_BASE__BOSS_BASE_HPP_
#define RPG_BOSS_BASE__BOSS_BASE_HPP_

#include <string>
#include <memory>
#include <random>

namespace rpg_boss_base
{

class PlayerBase; // forward declaration

class BossBase
{
public:
  virtual ~BossBase() = default;

  // Initialization
  virtual void initialize(const std::string & name, int health, int damage) = 0;

  // Basic getters
  virtual std::string get_name() const = 0;
  virtual int get_health() const = 0;
  virtual int get_damage() const = 0;

  // Combat actions
  virtual void attack(std::shared_ptr<PlayerBase> player) = 0;
  virtual void take_damage(int dmg) = 0;

  // Utility
  virtual bool is_alive() const = 0;

protected:
  std::string name_;
  int health_;
  int damage_;
};

}  // namespace rpg_boss_base

#endif  // RPG_BOSS_BASE__BOSS_BASE_HPP_

