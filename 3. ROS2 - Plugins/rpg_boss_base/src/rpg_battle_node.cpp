#include <rclcpp/rclcpp.hpp>
#include <pluginlib/class_loader.hpp>
#include "rpg_boss_base/player_base.hpp"
#include "rpg_boss_base/boss_base.hpp"
#include <algorithm>
#include <iostream>

using namespace std::chrono_literals;

class RPGBattleNode : public rclcpp::Node
{
public:
  RPGBattleNode()
  : Node("rpg_battle_node")
  {
    // 🎨 Print banner
    std::cout << "=================================\n";
    std::cout << " 🔥 RPG BOSS BATTLE SIMULATOR 🔥 \n";
    std::cout << "      Made by Akmal Hakim        \n";
    std::cout << "=================================\n\n";
    
    // Load parameters (plugin names)
    this->declare_parameter<std::string>("player_plugin", "Warrior");
    this->declare_parameter<std::string>("boss_plugin", "Ragnarok_Boss");

    std::string player_plugin, boss_plugin;
    this->get_parameter("player_plugin", player_plugin);
    this->get_parameter("boss_plugin", boss_plugin);

    try {
      // Load plugins
      player_loader_ = std::make_shared<pluginlib::ClassLoader<rpg_boss_base::PlayerBase>>(
        "rpg_boss_plugins", "rpg_boss_base::PlayerBase");

      boss_loader_ = std::make_shared<pluginlib::ClassLoader<rpg_boss_base::BossBase>>(
        "rpg_boss_plugins", "rpg_boss_base::BossBase");

      player_ = player_loader_->createSharedInstance(player_plugin);
      boss_ = boss_loader_->createSharedInstance(boss_plugin);

      player_->initialize("Hero", 2000, 150);
      boss_->initialize("Ragnarok", 10000, 250);

      RCLCPP_INFO(this->get_logger(), "⚡️ Battle started: %s vs %s ⚡️",
        player_->get_name().c_str(), boss_->get_name().c_str());

      run_battle();
    }
    catch (pluginlib::PluginlibException & ex) {
      RCLCPP_ERROR(this->get_logger(), "❌ Failed to load plugin. Error: %s", ex.what());
    }
  }

private:
  void run_battle()
  {
    int round = 1;

    while (rclcpp::ok() && player_->is_alive() && boss_->is_alive()) {
      RCLCPP_INFO(this->get_logger(), "⚜️ ----- Round %d ----- ⚜️", round);

      // --- Player Turn ---
      std::vector<std::string> skills = player_->get_skills();
      std::cout << "🟢 "<< player_->get_name() << " Skillset: ";
      for (const auto& skill : skills) std::cout << skill << ", ";
      std::cout << std::endl;

      std::string chosen_skill;
      while (true) {
        std::cout << "💬 Type a skill and press Enter: ";
        if (!std::getline(std::cin, chosen_skill)) {
          std::cout << "\n⛔️ Input interrupted. Exiting battle...\n";
          return;  // exit run_battle cleanly
        }

        // Trim and convert to lowercase for case-insensitive match
        chosen_skill.erase(std::remove_if(chosen_skill.begin(), chosen_skill.end(), ::isspace), chosen_skill.end());
        std::string chosen_lower = chosen_skill;
        std::transform(chosen_lower.begin(), chosen_lower.end(), chosen_lower.begin(), ::tolower);

        bool valid = false;
        for (auto & skill : skills) {
          std::string skill_lower = skill;
          std::transform(skill_lower.begin(), skill_lower.end(), skill_lower.begin(), ::tolower);
          if (chosen_lower == skill_lower) {
            valid = true;
            break;
          }
        }
        if (valid) break;
        std::cout << "⚠️ Invalid skill! Choose a valid skill.\n";
      }

      player_->attack(boss_, chosen_skill);
      RCLCPP_INFO(this->get_logger(), "⚔️  %s uses %s! 💙  Boss HP: %d",
        player_->get_name().c_str(), chosen_skill.c_str(), boss_->get_health());

      if (!boss_->is_alive()) {
        RCLCPP_INFO(this->get_logger(), "💀  %s has defeated %s!",
          player_->get_name().c_str(), boss_->get_name().c_str());
        break;
      }

      // --- Boss Turn ---
      boss_->attack(player_);
      RCLCPP_INFO(this->get_logger(), "⚔️  %s attacks %s! ❤️  Player HP: %d",
        boss_->get_name().c_str(), player_->get_name().c_str(), player_->get_health());

      if (!player_->is_alive()) {
        RCLCPP_INFO(this->get_logger(), "🏆  %s has been defeated by %s!",
          player_->get_name().c_str(), boss_->get_name().c_str());
        break;
      }

      round++;
      rclcpp::sleep_for(500ms); // small delay for readability
    }
  }

  // Members
  std::shared_ptr<pluginlib::ClassLoader<rpg_boss_base::PlayerBase>> player_loader_;
  std::shared_ptr<pluginlib::ClassLoader<rpg_boss_base::BossBase>> boss_loader_;
  std::shared_ptr<rpg_boss_base::PlayerBase> player_;
  std::shared_ptr<rpg_boss_base::BossBase> boss_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<RPGBattleNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

