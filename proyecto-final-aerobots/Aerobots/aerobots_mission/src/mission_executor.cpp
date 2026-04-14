#include "aerobots_mission/mission_executor.hpp"
#include "aerobots_mission/task_lifecycle_node.hpp"

namespace aerobots_mission
{

MissionExecutor::MissionExecutor(
  rclcpp::Node::SharedPtr node,
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> interaction_node,
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> planning_node,
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> navigation_node,
  std::shared_ptr<rclcpp_lifecycle::LifecycleNode> emergency_node)
: node_(node),
  interaction_node_(interaction_node),
  planning_node_(planning_node),
  navigation_node_(navigation_node),
  emergency_node_(emergency_node),
  current_state_(MissionState::IDLE),
  person_detected_(false),
  emergency_triggered_(false),
  user_lost_(false),
  route_status_("UNKNOWN")
{
  state_pub_ = node_->create_publisher<std_msgs::msg::String>("/mission_state", 10);
  event_pub_ = node_->create_publisher<std_msgs::msg::String>("/mission_event", 10);

  person_detected_sub_ = node_->create_subscription<std_msgs::msg::Bool>(
    "/person_detected", 10,
    [this](const std_msgs::msg::Bool::SharedPtr msg) {
      person_detected_ = msg->data;
    });

  emergency_sub_ = node_->create_subscription<std_msgs::msg::Bool>(
    "/emergency_trigger", 10,
    [this](const std_msgs::msg::Bool::SharedPtr msg) {
      emergency_triggered_ = msg->data;
    });

  user_lost_sub_ = node_->create_subscription<std_msgs::msg::Bool>(
    "/user_lost", 10,
    [this](const std_msgs::msg::Bool::SharedPtr msg) {
      user_lost_ = msg->data;
    });

  route_status_sub_ = node_->create_subscription<std_msgs::msg::String>(
    "/route_status", 10,
    [this](const std_msgs::msg::String::SharedPtr msg) {
      route_status_ = msg->data;
    });
}

void MissionExecutor::initialize()
{
  transition_to(MissionState::IDLE);
}

void MissionExecutor::update()
{
  if (emergency_triggered_ && current_state_ != MissionState::EMERGENCY) {
    publish_event("emergency");
    transition_to(MissionState::EMERGENCY);
    return;
  }

  switch (current_state_) {
    case MissionState::IDLE:
      handle_idle();
      break;
    case MissionState::INTERACTION:
      handle_interaction();
      break;
    case MissionState::PLANNING:
      handle_planning();
      break;
    case MissionState::NAVIGATION:
      handle_navigation();
      break;
    case MissionState::EMERGENCY:
      handle_emergency();
      break;
    case MissionState::RECOVERY:
      handle_recovery();
      break;
    case MissionState::FINAL:
      handle_final();
      break;
  }
}

void MissionExecutor::transition_to(MissionState new_state)
{
  current_state_ = new_state;

  std_msgs::msg::String msg;
  msg.data = state_to_string(new_state);
  state_pub_->publish(msg);

  RCLCPP_INFO(node_->get_logger(), "[FSM] Transition -> %s", msg.data.c_str());

  if (new_state == MissionState::INTERACTION) {
    interaction_node_->configure();
    interaction_node_->activate();
  } else if (new_state == MissionState::PLANNING) {
    planning_node_->configure();
    planning_node_->activate();
  } else if (new_state == MissionState::NAVIGATION) {
    navigation_node_->configure();
    navigation_node_->activate();
  } else if (new_state == MissionState::EMERGENCY) {
    emergency_node_->configure();
    emergency_node_->activate();
  }
}

std::string MissionExecutor::state_to_string(MissionState state) const
{
  switch (state) {
    case MissionState::IDLE: return "IDLE";
    case MissionState::INTERACTION: return "INTERACTION";
    case MissionState::PLANNING: return "PLANNING";
    case MissionState::NAVIGATION: return "NAVIGATION";
    case MissionState::EMERGENCY: return "EMERGENCY";
    case MissionState::RECOVERY: return "RECOVERY";
    case MissionState::FINAL: return "FINAL";
    default: return "UNKNOWN";
  }
}

void MissionExecutor::publish_event(const std::string & event)
{
  std_msgs::msg::String msg;
  msg.data = event;
  event_pub_->publish(msg);
  RCLCPP_INFO(node_->get_logger(), "[FSM] Event -> %s", event.c_str());
}

void MissionExecutor::handle_idle()
{
  if (person_detected_) {
    publish_event("person_detected");
    transition_to(MissionState::INTERACTION);
  }
}

void MissionExecutor::handle_interaction()
{
  auto task_node = std::dynamic_pointer_cast<TaskLifecycleNode>(interaction_node_);
  if (!task_node) {
    return;
  }

  if (task_node->is_task_complete()) {
    interaction_node_->deactivate();
    interaction_node_->cleanup();

    if (task_node->is_task_success()) {
      publish_event("user_option");
      transition_to(MissionState::PLANNING);
    } else {
      transition_to(MissionState::RECOVERY);
    }
  }
}

void MissionExecutor::handle_planning()
{
  auto task_node = std::dynamic_pointer_cast<TaskLifecycleNode>(planning_node_);
  if (!task_node) {
    return;
  }

  if (task_node->is_task_complete()) {
    planning_node_->deactivate();
    planning_node_->cleanup();

    if (task_node->is_task_success()) {
      publish_event("route_calculated");
      transition_to(MissionState::NAVIGATION);
    } else {
      transition_to(MissionState::RECOVERY);
    }
  }
}

void MissionExecutor::handle_navigation()
{
  if (user_lost_) {
    publish_event("user_lost");
    navigation_node_->deactivate();
    navigation_node_->cleanup();
    transition_to(MissionState::RECOVERY);
    return;
  }

  auto task_node = std::dynamic_pointer_cast<TaskLifecycleNode>(navigation_node_);
  if (!task_node) {
    return;
  }

  if (task_node->is_task_complete()) {
    navigation_node_->deactivate();
    navigation_node_->cleanup();

    if (task_node->is_task_success()) {
      publish_event("destination_reached");
      transition_to(MissionState::FINAL);
    } else {
      transition_to(MissionState::RECOVERY);
    }
  }
}

void MissionExecutor::handle_emergency()
{
  auto task_node = std::dynamic_pointer_cast<TaskLifecycleNode>(emergency_node_);
  if (!task_node) {
    return;
  }

  if (task_node->is_task_complete()) {
    emergency_node_->deactivate();
    emergency_node_->cleanup();
    publish_event("emergency_resolved");
    transition_to(MissionState::FINAL);
  }
}

void MissionExecutor::handle_recovery()
{
  publish_event("recovery");
  user_lost_ = false;
  route_status_ = "UNKNOWN";
  transition_to(MissionState::INTERACTION);
}

void MissionExecutor::handle_final()
{
  // Estado terminal o de espera para nueva misión
}

}  // namespace aerobots_mission