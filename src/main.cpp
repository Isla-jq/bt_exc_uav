#include <iostream>
#include "mqtt_base.hpp"
#include "json_missions.hpp"

int main() {
    MissonsSetting uav1("uav1");
    uav1.mqtt_connect();
    // ms.mqtt_require_cmd_list("uav1");
    // Mission takeoff;
    // takeoff.missionsType = "MissionsTakeoff";
    // takeoff.datasets["takeoff_relative_altitude"] = 4.0;
    // takeoff.datasets["yaw"] = 1.57;
    // uav1.append_mission(takeoff);
    uav1.append_mission_from_json(missionTakeoffJson);
    uav1.append_mission_from_json(missionLandJson);
    uav1.start_mission();

    return 0;
}