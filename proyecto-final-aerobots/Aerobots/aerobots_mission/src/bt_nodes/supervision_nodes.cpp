#include "aerobots_mission/bt_nodes.hpp"
#include <iostream>

namespace aerobots_mission
{

BT::NodeStatus UsuarioCerca::tick()
{
  double max_dist = 2.5;
  getInput("max_distance", max_dist);

  double user_dist = 0.0;
  config().blackboard->get("user_distance", user_dist);

  if (user_dist <= max_dist) {
    return BT::NodeStatus::SUCCESS;
  }

  std::cout << "⚠️  [SUPERVISION]: Usuario demasiado lejos ("
            << user_dist << "m > " << max_dist << "m)\n";
  return BT::NodeStatus::FAILURE;
}

BT::NodeStatus AvisarUsuario::tick()
{
  std::cout << "📢 [ROBOT]: ¡Por favor, sígueme! No te quedes atrás.\n";
  return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus EsperarUsuario::onStart()
{
  start_time_ = rclcpp::Clock{}.now();
  int wait = 5;
  getInput("wait_sec", wait);
  std::cout << "⏳ [SUPERVISION]: Esperando al usuario (" << wait << "s)...\n";
  return BT::NodeStatus::RUNNING;
}

BT::NodeStatus EsperarUsuario::onRunning()
{
  int wait_sec = 5;
  getInput("wait_sec", wait_sec);

  double user_dist = 0.0;
  config().blackboard->get("user_distance", user_dist);
  if (user_dist <= 2.5) {
    std::cout << "✅ [SUPERVISION]: Usuario de vuelta al rango.\n";
    config().blackboard->set("user_lost", false);
    return BT::NodeStatus::SUCCESS;
  }

  auto elapsed = (rclcpp::Clock{}.now() - start_time_).seconds();
  if (elapsed >= wait_sec) {
    std::cout << "⏰ [SUPERVISION]: Timeout. Usuario perdido → señal USER_LOST.\n";
    config().blackboard->set("user_lost", true);
    return BT::NodeStatus::FAILURE;
  }
  return BT::NodeStatus::RUNNING;
}

void EsperarUsuario::onHalted()
{
  std::cout << "🛑 [EsperarUsuario]: Cancelado.\n";
}

}  // namespace aerobots_mission