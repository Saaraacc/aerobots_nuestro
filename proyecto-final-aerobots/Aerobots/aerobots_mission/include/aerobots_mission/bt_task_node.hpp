#ifndef AEROBOTS_MISSION__BT_TASK_NODE_HPP_
#define AEROBOTS_MISSION__BT_TASK_NODE_HPP_

#include <memory>
#include <string>

#include "behaviortree_cpp_v3/bt_factory.h"
#include "aerobots_mission/task_lifecycle_node.hpp"

namespace aerobots_mission
{

void register_all_bt_nodes(BT::BehaviorTreeFactory & factory);

class BTTaskNode : public TaskLifecycleNode
{
public:
  explicit BTTaskNode(
    const std::string & node_name,
    const rclcpp::NodeOptions & options = rclcpp::NodeOptions());

protected:
  bool do_task_work() override;
  void do_task_reset() override;

private:
  std::string bt_xml_file_;
  BT::BehaviorTreeFactory factory_;
  std::unique_ptr<BT::Tree> tree_;
  BT::NodeStatus last_bt_status_;
};

}  // namespace aerobots_mission

#endif