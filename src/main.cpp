#include <iostream>
#include "mqtt_base.hpp"
#include "json_missions.hpp"
#include "behaviortree_cpp/bt_factory.h"
#include "uav_base_bt.hpp"

int main()
{
    MqttHandle &mission = MqttHandle::get_instance();
    mission.subscribe_topic(
        "/status/uav1/MS/missionsList",
        "/pub/cross/vars");

    MqttObserver ts{
        .cb = [](mqtt::const_message_ptr msg)
        {
            auto msgs = msg->get_payload_str();
            std::cout << msgs << '\n';
        },
        .topic = "/pub/cross/vars"};
    mission.attach(ts);
    std::this_thread::sleep_for(std::chrono::seconds(30));
    // mission.set_vehicle_by_id("uav1");
    // mission.subscribe_topic();
    // mission.set_vehicle_by_id("uav1");
    // ms.mqtt_require_cmd_list("uav1");
    // Mission takeoff;
    // takeoff.missionsType = "MissionsTakeoff";
    // takeoff.datasets["takeoff_relative_altitude"] = 4.0;
    // takeoff.datasets["yaw"] = 1.57;
    // mission.start_mission();
    // uav1.append_mission(takeoff);
    // mission.append_mission_from_json(missionTakeoffJson);
    // mission.append_mission_from_json(missionLandJson);

    // BT::BehaviorTreeFactory factory;
    // factory.registerNodeType<Takeoff>("Takeoff");
    // factory.registerNodeType<Land>("Land");

    // auto tree = factory.createTreeFromFile("./tree.xml");
    // while(true){
    //     while (tree.tickOnce() == BT::NodeStatus::RUNNING) {
    //         std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    //     }
    // }

    return 0;
}