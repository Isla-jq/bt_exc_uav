#pragma once

#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/action_node.h"

class Takeoff : public BT::StatefulActionNode
{
public:
  Takeoff(const std::string& name, const BT::NodeConfig& config);
  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;
  static BT::PortsList providedPorts();
};

class Land : public BT::StatefulActionNode
{
public:
  Land(const std::string& name, const BT::NodeConfig& config);
  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;
  static BT::PortsList providedPorts();
};
