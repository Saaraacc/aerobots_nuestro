#include "aerobots_mission/bt_task_node.hpp"

namespace aerobots_mission
{

BTTaskNode::BTTaskNode(
  const std::string & node_name,
  const rclcpp::NodeOptions & options)
: TaskLifecycleNode(node_name, options),
  last_bt_status_(BT::NodeStatus::IDLE)
{
  this->declare_parameter<std::string>("bt_xml_file", "");
  register_all_bt_nodes(factory_);
}

bool BTTaskNode::do_task_work()
{
  if (!tree_) {
    bt_xml_file_ = this->get_parameter("bt_xml_file").as_string();

    if (bt_xml_file_.empty()) {
      RCLCPP_ERROR(get_logger(), "[%s] bt_xml_file parameter not set!", get_name());
      set_task_complete(false);
      return false;
    }

    try {
      tree_ = std::make_unique<BT::Tree>(factory_.createTreeFromFile(bt_xml_file_));
      RCLCPP_INFO(get_logger(), "[%s] Loaded BT: %s", get_name(), bt_xml_file_.c_str());
    } catch (const std::exception & e) {
      RCLCPP_ERROR(get_logger(), "[%s] Failed to load BT: %s", get_name(), e.what());
      set_task_complete(false);
      return false;
    }
  }

  last_bt_status_ = tree_->tickRoot();

  if (last_bt_status_ == BT::NodeStatus::SUCCESS) {
    set_task_complete(true);
    return true;
  }

  if (last_bt_status_ == BT::NodeStatus::FAILURE) {
    set_task_complete(false);
    return false;
  }

  return false;
}

void BTTaskNode::do_task_reset()
{
  tree_.reset();
  bt_xml_file_.clear();
  last_bt_status_ = BT::NodeStatus::IDLE;
}

}  // namespace aerobots_mission