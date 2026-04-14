#ifndef AEROBOTS_MISSION__MISSION_EXECUTOR_HPP_
#define AEROBOTS_MISSION__MISSION_EXECUTOR_HPP_

#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/float32.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"

namespace aerobots_mission
{

enum class MissionState
{
  IDLE,
  INTERACTION,
  PLANNING,
  NAVIGATION,
  EMERGENCY,
  RECOVERY,
  FINAL
};

class MissionExecutor
{
public:
  explicit MissionExecutor(
    rclcpp::Node::SharedPtr node,
    std::shared_ptr<rclcpp_lifecycle::LifecycleNode> interaction_node,
    std::shared_ptr<rclcpp_lifecycle::LifecycleNode> planning_node,
    std::shared_ptr<rclcpp_lifecycle::LifecycleNode> navigation_node,
    std::shared_ptr<rclcpp_lifecycle::LifecycleNode> emergency_node);

  void initialize();
  void update();

private:
  void transition_to(MissionState new_state);
  std::string state_to_string(MissionState state) const;
  void publish_event(const std::string & event);

  void handle_idle();
  void handle_interaction();
  void handle_planning();
  void handle_navigation();
  void handle_emergency();
  void handle_recovery();
  void handle_final();

  rclcpp::Node::SharedPtr node_;

  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> interaction_node_;
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> planning_node_;
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> navigation_node_;
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> emergency_node_;

  MissionState current_state_;

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr state_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr event_pub_;

  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr person_detected_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr emergency_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr user_lost_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr route_status_sub_;

  bool person_detected_;
  bool emergency_triggered_;
  bool user_lost_;
  std::string route_status_;
};

}  // namespace aerobots_mission

#endif