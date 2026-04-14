#include "aerobots_mission/bt_nodes.hpp"
#include <iostream>
#include <map>

namespace aerobots_mission
{

// Mapa de destinos disponibles (simulado; en real vendrían de un mapa/YAML)
static const std::map<std::string, std::string> DESTINATIONS = {
  {"ticket",   "Zona de facturación T1"},
  {"navigate", "Puerta de embarque B12"},
  {"board",    "Control de seguridad → Puerta A3"},
  {"waiting",  "Sala de espera VIP"},
  {"1",        "Zona de facturación T1"},
  {"2",        "Puerta de embarque B12"},
  {"3",        "Control de seguridad → Puerta A3"},
  {"4",        "Sala de espera VIP"},
};

// ─────────────────────────────────────────────────────────────
//  CalcularRuta
// ─────────────────────────────────────────────────────────────
BT::NodeStatus CalcularRuta::tick()
{
  std::string destination;
  if (!getInput("destination", destination)) {
    // Intentar leer la opción del usuario desde el blackboard
    destination = "navigate";  // fallback
  }

  auto it = DESTINATIONS.find(destination);
  if (it == DESTINATIONS.end()) {
    std::cout << "❌ [NAV]: Destino desconocido: " << destination << "\n";
    setOutput("route_status", std::string("FAILED"));
    return BT::NodeStatus::FAILURE;
  }

  const std::string resolved = it->second;
  std::cout << "🗺️  [NAV]: Ruta calculada hacia → " << resolved << "\n";
  setOutput("route_status", std::string("OK"));

  // Guardar en blackboard para uso posterior
  config().blackboard->set("resolved_destination", resolved);
  return BT::NodeStatus::SUCCESS;
}

// ─────────────────────────────────────────────────────────────
//  SeguirRuta  (StatefulActionNode — simula navegación progresiva)
// ─────────────────────────────────────────────────────────────
BT::NodeStatus SeguirRuta::onStart()
{
  std::string dest;
  
  if (!getInput("destination", dest) || dest.empty()) {
    config().blackboard->get("resolved_destination", dest);
  }

  if (dest.empty()) {
    std::cout << "❌ [NAV]: No hay destino válido para navegar.\n";
    return BT::NodeStatus::FAILURE;
  }

  std::cout << "🚶 [NAV]: Iniciando navegación hacia: " << dest << "\n";
  progress_ = 0.0;
  return BT::NodeStatus::RUNNING;
}

BT::NodeStatus SeguirRuta::onRunning()
{
  progress_ += 0.05;  // Simulación: 5% por tick (100ms × 20 ticks ≈ 2s)

  if (static_cast<int>(progress_ * 100) % 20 == 0) {
    std::cout << "🚶 [NAV]: Progreso: " << static_cast<int>(progress_ * 100) << "%\n";
  }

  if (progress_ >= 1.0) {
    std::cout << "✅ [NAV]: Destino alcanzado.\n";
    return BT::NodeStatus::SUCCESS;
  }
  return BT::NodeStatus::RUNNING;
}

void SeguirRuta::onHalted()
{
  std::cout << "🛑 [NAV]: Navegación cancelada al " << static_cast<int>(progress_ * 100) << "%\n";
  progress_ = 0.0;
}

// ─────────────────────────────────────────────────────────────
//  LlegarDestino
// ─────────────────────────────────────────────────────────────
BT::NodeStatus LlegarDestino::tick()
{
  // En un sistema real, comprobaría la posición del robot vs. pose objetivo
  // Aquí lo manejamos a través del resultado de SeguirRuta en el BT
  std::cout << "🏁 [NAV]: Verificando llegada al destino...\n";
  return BT::NodeStatus::SUCCESS;
}

}  // namespace aerobots_mission