#pragma once

#include <behaviortree_cpp_v3/bt_factory.h>
#include <behaviortree_cpp_v3/action_node.h>
#include <behaviortree_cpp_v3/condition_node.h>
#include <rclcpp/rclcpp.hpp>

namespace aerobots_mission
{

// ─────────────────────────────
// INTERACTION
// ─────────────────────────────
class SaludarUsuario : public BT::SyncActionNode {
public:
  SaludarUsuario(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::OutputPort<std::string>("greeting_msg") };
  }

  BT::NodeStatus tick() override;
};

class MostrarOpciones : public BT::SyncActionNode {
public:
  MostrarOpciones(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() { return {}; }

  BT::NodeStatus tick() override;
};

class EsperarRespuesta : public BT::StatefulActionNode {
public:
  EsperarRespuesta(const std::string & name, const BT::NodeConfiguration & config)
  : BT::StatefulActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return {
      BT::InputPort<int>("timeout_sec"),
      BT::OutputPort<std::string>("user_choice")
    };
  }

  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;

private:
  rclcpp::Time start_time_;
  int timeout_sec_;
};

class ValidarRespuesta : public BT::ConditionNode {
public:
  ValidarRespuesta(const std::string & name, const BT::NodeConfiguration & config)
  : BT::ConditionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<std::string>("user_choice") };
  }

  BT::NodeStatus tick() override;
};

class RepetirPregunta : public BT::SyncActionNode {
public:
  RepetirPregunta(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<int>("retry_count") };
  }

  BT::NodeStatus tick() override;
};

// ─────────────────────────────
// PLANNING + NAVIGATION
// ─────────────────────────────
class CalcularRuta : public BT::SyncActionNode {
public:
  CalcularRuta(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return {
      BT::InputPort<std::string>("destination"),
      BT::OutputPort<std::string>("route_status")
    };
  }

  BT::NodeStatus tick() override;
};

class SeguirRuta : public BT::StatefulActionNode {
public:
  SeguirRuta(const std::string & name, const BT::NodeConfiguration & config)
  : BT::StatefulActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<std::string>("destination") };
  }

  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;

private:
  double progress_ = 0.0;
};

class LlegarDestino : public BT::SyncActionNode {
public:
  LlegarDestino(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() { return {}; }

  BT::NodeStatus tick() override;
};

// ─────────────────────────────
// SUPERVISION
// ─────────────────────────────
class UsuarioCerca : public BT::ConditionNode {
public:
  UsuarioCerca(const std::string & name, const BT::NodeConfiguration & config)
  : BT::ConditionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<double>("max_distance") };
  }

  BT::NodeStatus tick() override;
};

class AvisarUsuario : public BT::SyncActionNode {
public:
  AvisarUsuario(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() { return {}; }

  BT::NodeStatus tick() override;
};

class EsperarUsuario : public BT::StatefulActionNode {
public:
  EsperarUsuario(const std::string & name, const BT::NodeConfiguration & config)
  : BT::StatefulActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<int>("wait_sec") };
  }

  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;

private:
  rclcpp::Time start_time_;
};

// ─────────────────────────────
// EMERGENCY
// ─────────────────────────────
class CancelarTareas : public BT::SyncActionNode {
public:
  CancelarTareas(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() { return {}; }

  BT::NodeStatus tick() override;
};

class CalcularRutaEmergencia : public BT::SyncActionNode {
public:
  CalcularRutaEmergencia(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::OutputPort<std::string>("emergency_exit") };
  }

  BT::NodeStatus tick() override;
};

class NavegarSalida : public BT::StatefulActionNode {
public:
  NavegarSalida(const std::string & name, const BT::NodeConfiguration & config)
  : BT::StatefulActionNode(name, config) {}

  static BT::PortsList providedPorts() {
    return { BT::InputPort<std::string>("emergency_exit") };
  }

  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;

private:
  double progress_ = 0.0;
};

class ConfirmarLlegada : public BT::SyncActionNode {
public:
  ConfirmarLlegada(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config) {}

  static BT::PortsList providedPorts() { return {}; }

  BT::NodeStatus tick() override;
};

} // namespace aerobots_mission

void register_all_bt_nodes(BT::BehaviorTreeFactory & factory);