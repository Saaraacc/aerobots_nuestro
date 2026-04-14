#include <memory>
#include <string>
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp/executors/multi_threaded_executor.hpp"
#include "ament_index_cpp/get_package_share_directory.hpp"

#include "aerobots_mission/mission_executor.hpp"
#include "aerobots_mission/bt_task_node.hpp"

using namespace std::chrono_literals;

namespace aerobots_mission
{

std::string bt_file(const std::string & file_name)
{
  const auto share_dir =
    ament_index_cpp::get_package_share_directory("aerobots_mission");
  return share_dir + "/bt_trees/" + file_name;
}

}  // namespace aerobots_mission

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  auto mission_node = std::make_shared<rclcpp::Node>("mission_node");

  auto interaction_node =
    std::make_shared<aerobots_mission::BTTaskNode>("interaction_node");
  interaction_node->set_parameter(
    rclcpp::Parameter("bt_xml_file",
    aerobots_mission::bt_file("bt_interaction.xml")));

  auto planning_node =
    std::make_shared<aerobots_mission::BTTaskNode>("planning_node");
  planning_node->set_parameter(
    rclcpp::Parameter("bt_xml_file",
    aerobots_mission::bt_file("bt_planning.xml")));

  auto navigation_node =
    std::make_shared<aerobots_mission::BTTaskNode>("navigation_node");
  navigation_node->set_parameter(
    rclcpp::Parameter("bt_xml_file",
    aerobots_mission::bt_file("bt_navigation.xml")));

  auto emergency_node =
    std::make_shared<aerobots_mission::BTTaskNode>("emergency_node");
  emergency_node->set_parameter(
    rclcpp::Parameter("bt_xml_file",
    aerobots_mission::bt_file("bt_emergency.xml")));

  auto executor_fsm = std::make_shared<aerobots_mission::MissionExecutor>(
    mission_node,
    interaction_node,
    planning_node,
    navigation_node,
    emergency_node
  );

  executor_fsm->initialize();

  rclcpp::executors::MultiThreadedExecutor executor;
  executor.add_node(mission_node);
  executor.add_node(interaction_node->get_node_base_interface());
  executor.add_node(planning_node->get_node_base_interface());
  executor.add_node(navigation_node->get_node_base_interface());
  executor.add_node(emergency_node->get_node_base_interface());

  auto update_timer = mission_node->create_wall_timer(
    100ms,
    [executor_fsm]() {
      executor_fsm->update();
    });

  (void)update_timer;

  executor.spin();
  rclcpp::shutdown();
  return 0;
}