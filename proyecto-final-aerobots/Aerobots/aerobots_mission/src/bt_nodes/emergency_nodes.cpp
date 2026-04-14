#include "aerobots_mission/bt_nodes.hpp"
#include <iostream>

namespace aerobots_mission
{

BT::NodeStatus CancelarTareas::tick()
{
  std::cout << "🚨 [EMERGENCY]: Cancelando todas las tareas activas...\n";
  return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus CalcularRutaEmergencia::tick()
{
  const std::string exit = "SALIDA_EMERGENCIA_A";
  std::cout << "🚨 [EMERGENCY]: Salida de emergencia calculada → " << exit << "\n";
  setOutput("emergency_exit", exit);
  return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus NavegarSalida::onStart()
{
  std::string exit;
  getInput("emergency_exit", exit);
  std::cout << "🚨 [EMERGENCY]: Navegando a salida → " << exit << "\n";
  progress_ = 0.0;
  return BT::NodeStatus::RUNNING;
}

BT::NodeStatus NavegarSalida::onRunning()
{
  progress_ += 0.1;
  std::cout << "🚨 [EMERGENCY]: Evacuando... " << static_cast<int>(progress_ * 100) << "%\n";

  if (progress_ >= 1.0) {
    return BT::NodeStatus::SUCCESS;
  }
  return BT::NodeStatus::RUNNING;
}

void NavegarSalida::onHalted()
{
  std::cout << "🛑 [NavegarSalida]: Interrumpido.\n";
}

BT::NodeStatus ConfirmarLlegada::tick()
{
  std::cout << "✅ [EMERGENCY]: Usuario en zona segura. Emergencia resuelta.\n";
  return BT::NodeStatus::SUCCESS;
}

}  // namespace aerobots_mission