#ifndef AEROBOTS_MISSION__TASK_LIFECYCLE_NODE_HPP_
#define AEROBOTS_MISSION__TASK_LIFECYCLE_NODE_HPP_

#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"

namespace aerobots_mission
{

class TaskLifecycleNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  using CallbackReturn =
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;
  using State = rclcpp_lifecycle::State;

  explicit TaskLifecycleNode(
    const std::string & node_name,
    const rclcpp::NodeOptions & options = rclcpp::NodeOptions());

  CallbackReturn on_configure(const State & previous_state) override;
  CallbackReturn on_activate(const State & previous_state) override;
  CallbackReturn on_deactivate(const State & previous_state) override;
  CallbackReturn on_cleanup(const State & previous_state) override;
  CallbackReturn on_shutdown(const State & previous_state) override;

  bool is_task_complete() const;
  bool is_task_success() const;
  void reset_task();

protected:
  virtual bool do_task_work() = 0;
  virtual void do_task_reset() = 0;
  void set_task_complete(bool success);

  rclcpp::TimerBase::SharedPtr timer_;
  bool task_complete_;
  bool task_success_;
  int work_counter_;

private:
  void task_timer_callback();
};

}  // namespace aerobots_mission

#endif