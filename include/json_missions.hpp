#include <nlohmann/json.hpp>

nlohmann::json missionTakeoffJson = {
    {"missionsType", "MissionsTakeoff"},
    {"datasets", {
        {"takeoff_relative_altitude", 4.0},
        {"yaw", 1.57}
    }}
};

nlohmann::json missionLandJson = {
    {"missionsType", "MissionsLand"},
    {"datasets", {
        {"landing_detection_time", 1},
        {"yaw", nullptr}
    }}
};

nlohmann::json missionQRLandJson = {
    {"missionsType", "MissionsQRLandV2"},
    {"datasets", nullptr}
};

nlohmann::json missionsDroneDirectPursuitCarJson = {
    {"missionsType", "MissionsDroneDirectPursuitCar"},
    {"datasets", nullptr}
};

nlohmann::json missionsSimpleJson = {
    {"missionsType", "MissionsSimple"},
    {"datasets", nullptr}
};

nlohmann::json missionsCarFollowPointJson = {
    {"missionsType", "MissionsCarFollowPoint"},
    {"datasets", {
        {"GNSS_position", {32.1994253, 119.5074, 0.0}},
        {"vehicle_yaw", 0.0}
    }}
};

nlohmann::json missionsCarFollowDroneJson = {
    {"missionsType", "MissionsCarFollowDrone"},
    {"datasets", nullptr}
};

nlohmann::json missionsUAVLifecycleActivateJson = {
    {"missionsType", "MissionsUAVLifecycleActivate"},
    {"datasets", nlohmann::json::array()}
};

nlohmann::json missionsLifecycleDeactivateJson = {
    {"missionsType", "MissionsLifecycleDeactivate"},
    {"datasets", nlohmann::json::array()}
};

nlohmann::json missionsUAVFinishedFlagJson = {
    {"missionsType", "MissionsUAVFinishedFlag"},
    {"datasets", nullptr}
};

nlohmann::json missionsAddUGVTasksJson = {
    {"missionsType", "MissionsAddUGVTasks"},
    {"datasets", nullptr}
};

nlohmann::json missionsHoverJson = {
    {"missionsType", "MissionsHover"},
    {"datasets", nullptr}
};

nlohmann::json missionsTractorSimpleJson = {
    {"missionsType", "MissionsTractorSimple"},
    {"datasets", nullptr}
};

nlohmann::json missionsCaterpillarRunJson = {
    {"missionsType", "MissionsCaterpillarRun"},
    {"datasets", nullptr}
};

nlohmann::json missionsCaterpillarFollowPointJson = {
    {"missionsType", "MissionsCaterpillarFollowPoint"},
    {"datasets", nullptr}
};

nlohmann::json missionsDroneDirectPursuitCaterpillarJson = {
    {"missionsType", "MissionsDroneDirectPursuitCaterpillar"},
    {"datasets", nullptr}
};

nlohmann::json missionAccelerationJson = {
    {"missionsType", "MissionsAcceleration"},
    {"datasets", {
        {"acc_x", 0.5},
        {"duration", 5.0},
        {"yaw", nullptr}
    }}
};

nlohmann::json missionAttitudeJson = {
    {"missionsType", "MissionsAttitude"},
    {"datasets", {
        {"q_d", {1.0, 0.0, 0.0, 0.0}},
        {"thrust_body", {0.0, 0.0, -0.7}},
        {"yaw_sp_move_rate", 0.0}
    }}
};

nlohmann::json missionDTSTLandJson = {
    {"missionsType", "MissionsDTSTLand"},
    {"datasets", nullptr}
};