#include "aerobots_mission/bt_nodes.hpp"
#include <behaviortree_cpp_v3/bt_factory.h>
#include <iostream>
#include <set>

namespace aerobots_mission
{

// ─────────────────────────────────────────────────────────────
//  SaludarUsuario
// ─────────────────────────────────────────────────────────────
BT::NodeStatus SaludarUsuario::tick()
{
  const std::string greeting =
    "¡Hola! Soy tu asistente aeroportuario. Estoy aquí para ayudarte.";
  std::cout << "\n🤖 [ROBOT]: " << greeting << "\n";
  setOutput("greeting_msg", greeting);
  config().blackboard->set("retry_count", 0);
  config().blackboard->set("dialog_failed", false);
  return BT::NodeStatus::SUCCESS;
}

// ─────────────────────────────────────────────────────────────
//  MostrarOpciones
// ─────────────────────────────────────────────────────────────
BT::NodeStatus MostrarOpciones::tick()
{
  std::cout << "\n📋 [ROBOT]: ¿En qué puedo ayudarte?\n"
            << "  [1] Comprar un billete\n"
            << "  [2] Navegar a un destino (puerta, espera, etc.)\n"
            << "  [3] Asistencia en embarque\n"
            << "  [4] Sala de espera\n"
            << "  👉 Escribe tu opción en el topic /aerobots/dialog/user_option\n";
  return BT::NodeStatus::SUCCESS;
}

// ─────────────────────────────────────────────────────────────
//  EsperarRespuesta  (StatefulActionNode — puede tardar varios ticks)
// ─────────────────────────────────────────────────────────────
BT::NodeStatus EsperarRespuesta::onStart()
{
  getInput("timeout_sec", timeout_sec_);
  start_time_ = rclcpp::Clock{}.now();
  std::cout << "⏳ [ROBOT]: Esperando respuesta del usuario (" << timeout_sec_ << "s)...\n";
  return BT::NodeStatus::RUNNING;
}

BT::NodeStatus EsperarRespuesta::onRunning()
{
  std::string choice;
  if (getInput("user_choice", choice) && !choice.empty()) {
    std::cout << "✅ [ROBOT]: Opción recibida: " << choice << "\n";
    return BT::NodeStatus::SUCCESS;
  }

  // Timeout
  auto elapsed = (rclcpp::Clock{}.now() - start_time_).seconds();
  if (elapsed > timeout_sec_) {
    std::cout << "⏰ [ROBOT]: Timeout esperando respuesta.\n";
    return BT::NodeStatus::FAILURE;
  }
  return BT::NodeStatus::RUNNING;
}

void EsperarRespuesta::onHalted()
{
  std::cout << "🛑 [EsperarRespuesta]: Cancelado.\n";
}

// ─────────────────────────────────────────────────────────────
//  ValidarRespuesta
// ─────────────────────────────────────────────────────────────
BT::NodeStatus ValidarRespuesta::tick()
{
  std::string choice;
  if (!getInput("user_choice", choice)) {
    return BT::NodeStatus::FAILURE;
  }

  const std::set<std::string> valid_options = {
    "ticket", "navigate", "board", "waiting",
    "1", "2", "3", "4"
  };

  if (valid_options.count(choice) > 0) {
    std::cout << " [ROBOT]: Opción válida: " << choice << "\n";
    return BT::NodeStatus::SUCCESS;
  }

  std::cout << " [ROBOT]: Opción no reconocida: " << choice << "\n";
  return BT::NodeStatus::FAILURE;
}

// ─────────────────────────────────────────────────────────────
//  RepetirPregunta
// ─────────────────────────────────────────────────────────────
BT::NodeStatus RepetirPregunta::tick()
{
  int retries = 0;
  config().blackboard->get("retry_count", retries);
  retries++;
  config().blackboard->set("retry_count", retries);

  if (retries >= 3) {
    std::cout << " [ROBOT]: Demasiados intentos. Volviendo a estado seguro.\n";
    config().blackboard->set("dialog_failed", true);
    return BT::NodeStatus::FAILURE;
  }

  std::cout << " [ROBOT]: No entendí tu respuesta. Inténtalo de nuevo.\n"
            << "  [1] Comprar billete  [2] Navegar  [3] Embarque  [4] Sala de espera\n";
  return BT::NodeStatus::SUCCESS;
}

void register_all_bt_nodes(BT::BehaviorTreeFactory & factory)
{
  // INTERACTION
  factory.registerNodeType<SaludarUsuario>("SaludarUsuario");
  factory.registerNodeType<MostrarOpciones>("MostrarOpciones");
  factory.registerNodeType<EsperarRespuesta>("EsperarRespuesta");
  factory.registerNodeType<ValidarRespuesta>("ValidarRespuesta");
  factory.registerNodeType<RepetirPregunta>("RepetirPregunta");

  // PLANNING / NAVIGATION
  factory.registerNodeType<CalcularRuta>("CalcularRuta");
  factory.registerNodeType<SeguirRuta>("SeguirRuta");
  factory.registerNodeType<LlegarDestino>("LlegarDestino");

  // SUPERVISION
  factory.registerNodeType<UsuarioCerca>("UsuarioCerca");
  factory.registerNodeType<AvisarUsuario>("AvisarUsuario");
  factory.registerNodeType<EsperarUsuario>("EsperarUsuario");

  // EMERGENCY
  factory.registerNodeType<CancelarTareas>("CancelarTareas");
  factory.registerNodeType<CalcularRutaEmergencia>("CalcularRutaEmergencia");
  factory.registerNodeType<NavegarSalida>("NavegarSalida");
  factory.registerNodeType<ConfirmarLlegada>("ConfirmarLlegada");
}

}  // namespace aerobots_mission