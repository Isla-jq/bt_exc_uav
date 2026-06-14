#include "uav_base_bt.hpp"
#include "mqtt_base.hpp"
#include "json_missions.hpp"

/* takeoff */
Takeoff::Takeoff(const std::string &name, const BT::NodeConfig &config)
    : BT::StatefulActionNode(name, config)
{
    std::cout << "Takeoff start" << std::endl;
}

BT::NodeStatus Takeoff::onStart()
{
    nlohmann::json MissionsStatus = MQTTMissionsStatus::MissionsStatus;
    if (MissionsStatus == nullptr)
    return BT::NodeStatus::FAILURE;
    MqttHandle &mission = MqttHandle::get_instance();
    mission.append_mission_from_json("uav1", missionTakeoffJson);
    std::cout<<100;
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus Takeoff::onRunning()
{
    nlohmann::json MissionsStatus = MQTTMissionsStatus::MissionsStatus;
    if (MissionsStatus == nullptr)
        return BT::NodeStatus::FAILURE;
        
    std::cout<<MissionsStatus;
    int status_val = MissionsStatus["task_status"]["take_off"]["status"].get<int>();
    switch (status_val)
    {
    case 0:
        return BT::NodeStatus::IDLE;
    case 1:
        return BT::NodeStatus::RUNNING;
    case 2:
        return BT::NodeStatus::SUCCESS;
    case 3:
        return BT::NodeStatus::FAILURE;
    case 4:
        return BT::NodeStatus::SKIPPED;
    default:
        return BT::NodeStatus::FAILURE;
    }
}

void Takeoff::onHalted()
{
    std::cout << "takeoff halt\n";
}

BT::PortsList Takeoff::providedPorts()
{
    return {};
}

/* land */
Land::Land(const std::string &name, const BT::NodeConfig &config)
    : BT::StatefulActionNode(name, config)
{
    std::cout << "Land start" << std::endl;
}

BT::NodeStatus Land::onStart()
{
    nlohmann::json MissionsStatus = MQTTMissionsStatus::MissionsStatus;
    if (MissionsStatus == nullptr)
        return BT::NodeStatus::FAILURE;
    MqttHandle &mission = MqttHandle::get_instance();
    mission.append_mission_from_json("uav1", missionTakeoffJson);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus Land::onRunning()
{
    nlohmann::json MissionsStatus = MQTTMissionsStatus::MissionsStatus;
    if (MissionsStatus == nullptr)
        return BT::NodeStatus::FAILURE;
    MqttHandle &mission = MqttHandle::get_instance();
    mission.append_mission_from_json("uav1", missionLandJson);
    int status_val = MissionsStatus["task_status"]["land"]["status"].get<int>();
    std::cout<<status_val<<std::endl;
    switch (status_val)
    {
    case 0:
        return BT::NodeStatus::IDLE;
    case 1:
        return BT::NodeStatus::RUNNING;
    case 2:
        return BT::NodeStatus::SUCCESS;
    case 3:
        return BT::NodeStatus::FAILURE;
    case 4:
        return BT::NodeStatus::SKIPPED;
    default:
        return BT::NodeStatus::FAILURE;
    }
}

void Land::onHalted()
{
    std::cout << "land halt\n";
}

BT::PortsList Land::providedPorts()
{
    return {};
}