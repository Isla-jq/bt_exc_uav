#include <iostream>
#include "behaviortree_cpp/bt_factory.h"


class Takeoff : public BT::StatefulActionNode
{
public:
  Takeoff(const std::string& name, const BT::NodeConfig& config)
    : BT::StatefulActionNode(name, config) {}
    
  BT::NodeStatus onStart() override
  {
    std::cout << "Takeoff: started" << std::endl;
    return BT::NodeStatus::RUNNING;
  }
  
  BT::NodeStatus onRunning() override
  {
    std::cout << "Takeoff: running" << std::endl;
    return BT::NodeStatus::SUCCESS;
  }
  
  void onHalted() override
  {
    std::cout << "Takeoff: halted" << std::endl;
  }
  
  static BT::PortsList providedPorts()
  {
    return {};
  }
};

class Land : public BT::StatefulActionNode
{
public:
  Land(const std::string& name, const BT::NodeConfig& config)
    : BT::StatefulActionNode(name, config) {}
    
  BT::NodeStatus onStart() override
  {
    std::cout << "Land: started" << std::endl;
    return BT::NodeStatus::RUNNING;
  }
  
  BT::NodeStatus onRunning() override
  {
    std::cout << "Land: running" << std::endl;
    return BT::NodeStatus::SUCCESS;
  }
  
  void onHalted() override
  {
    std::cout << "Land: halted" << std::endl;
  }
  
  static BT::PortsList providedPorts()
  {
    return {};
  }
};


int main()
{

    BT::BehaviorTreeFactory factory;
    factory.registerNodeType<Takeoff>("Takeoff");
    factory.registerNodeType<Land>("Land");

    auto tree = factory.createTreeFromFile("./tree.xml");

    while (tree.tickOnce() == BT::NodeStatus::RUNNING)
    {
        // 可以加一点延时，避免 CPU 跑满
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    // while(true){
    //     while (tree.tickOnce() == BT::NodeStatus::RUNNING) {
    //         std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    //     }
    // }

    return 0;
}