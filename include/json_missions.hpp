#pragma once

#include <nlohmann/json.hpp>

inline const nlohmann::json missionTakeoffJson = {
    {"missionsType", "MissionsTakeoff"},
    {"datasets", {
        {"takeoff_relative_altitude", 4.0},
        {"yaw", 1.57}
    }}
};

inline const nlohmann::json missionLandJson = {
    {"missionsType", "MissionsLand"},
    {"datasets", {
        {"landing_detection_time", 1},
        {"yaw", nullptr}
    }}
};

inline const nlohmann::json missionQRLandJson = {
    {"missionsType", "MissionsQRLandV2"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsDroneDirectPursuitCarJson = {
    {"missionsType", "MissionsDroneDirectPursuitCar"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsSimpleJson = {
    {"missionsType", "MissionsSimple"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsCarFollowPointJson = {
    {"missionsType", "MissionsCarFollowPoint"},
    {"datasets", {
        {"GNSS_position", {32.1994253, 119.5074, 0.0}},
        {"vehicle_yaw", 0.0}
    }}
};

inline const nlohmann::json missionsCarFollowDroneJson = {
    {"missionsType", "MissionsCarFollowDrone"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsUAVLifecycleActivateJson = {
    {"missionsType", "MissionsUAVLifecycleActivate"},
    {"datasets", nlohmann::json::array()}
};

inline const nlohmann::json missionsLifecycleDeactivateJson = {
    {"missionsType", "MissionsLifecycleDeactivate"},
    {"datasets", nlohmann::json::array()}
};

inline const nlohmann::json missionsUAVFinishedFlagJson = {
    {"missionsType", "MissionsUAVFinishedFlag"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsAddUGVTasksJson = {
    {"missionsType", "MissionsAddUGVTasks"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsHoverJson = {
    {"missionsType", "MissionsHover"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsTractorSimpleJson = {
    {"missionsType", "MissionsTractorSimple"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsCaterpillarRunJson = {
    {"missionsType", "MissionsCaterpillarRun"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsCaterpillarFollowPointJson = {
    {"missionsType", "MissionsCaterpillarFollowPoint"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionsDroneDirectPursuitCaterpillarJson = {
    {"missionsType", "MissionsDroneDirectPursuitCaterpillar"},
    {"datasets", nullptr}
};

inline const nlohmann::json missionAccelerationJson = {
    {"missionsType", "MissionsAcceleration"},
    {"datasets", {
        {"acc_x", 0.5},
        {"duration", 5.0},
        {"yaw", nullptr}
    }}
};

inline const nlohmann::json missionAttitudeJson = {
    {"missionsType", "MissionsAttitude"},
    {"datasets", {
        {"q_d", {1.0, 0.0, 0.0, 0.0}},
        {"thrust_body", {0.0, 0.0, -0.7}},
        {"yaw_sp_move_rate", 0.0}
    }}
};

inline const nlohmann::json missionDTSTLandJson = {
    {"missionsType", "MissionsDTSTLand"},
    {"datasets", nullptr}
};