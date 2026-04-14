#include "aerobots_mission/task_lifecycle_node.hpp"

namespace aerobots_mission
{

TaskLifecycleNode::TaskLifecycleNode(
  const std::string & node_name,
  const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode(node_name, options),
  task_complete_(false),
  task_success_(false),
  work_counter_(0)
{
}

TaskLifecycleNode::CallbackReturn
TaskLifecycleNode::on_configure(const State &)
{
  RCLCPP_INFO(get_logger(), "[%s] Configuring...", get_name());
  reset_task();
  return CallbackReturn::SUCCESS;
}

TaskLifecycleNode::CallbackReturn
TaskLifecycleNode::on_activate(const State &)
{
  RCLCPP_INFO(get_logger(), "[%s] Activating...", get_name());

  timer_ = this->create_wall_timer(
    std::chrono::milliseconds(100),
    std::bind(&TaskLifecycleNode::task_timer_callback, this));

  return CallbackReturn::SUCCESS;
}

TaskLifecycleNode::CallbackReturn
TaskLifecycleNode::on_deactivate(const State &)
{
  RCLCPP_INFO(get_logger(), "[%s] Deactivating...", get_name());
  timer_.reset();
  return CallbackReturn::SUCCESS;
}

TaskLifecycleNode::CallbackReturn
TaskLifecycleNode::on_cleanup(const State &)
{
  RCLCPP_INFO(get_logger(), "[%s] Cleaning up...", get_name());
  timer_.reset();
  reset_task();
  return CallbackReturn::SUCCESS;
}

TaskLifecycleNode::CallbackReturn
TaskLifecycleNode::on_shutdown(const State &)
{
  RCLCPP_INFO(get_logger(), "[%s] Shutting down...", get_name());
  timer_.reset();
  return CallbackReturn::SUCCESS;
}

bool TaskLifecycleNode::is_task_complete() const
{
  return task_complete_;
}

bool TaskLifecycleNode::is_task_success() const
{
  return task_success_;
}

void TaskLifecycleNode::reset_task()
{
  task_complete_ = false;
  task_success_ = false;
  work_counter_ = 0;
  do_task_reset();
}

void TaskLifecycleNode::set_task_complete(bool success)
{
  task_complete_ = true;
  task_success_ = success;
}

void TaskLifecycleNode::task_timer_callback()
{
  if (task_complete_) {
    return;
  }

  work_counter_++;

  const bool finished_successfully = do_task_work();
  if (task_complete_) {
    return;
  }

  if (finished_successfully) {
    set_task_complete(true);
  }
}

}  // namespace aerobots_mission