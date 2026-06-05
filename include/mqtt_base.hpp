#pragma once
#include <mqtt/async_client.h>
#include "nlohmann/json.hpp"

typedef struct{
    std::string missionsType;
    nlohmann::json datasets;
} Mission;

class MessageCallback : public virtual mqtt::callback {
public:
    void message_arrived(mqtt::const_message_ptr msg) override;
};

class MissonsSetting {
public:
    MissonsSetting(std::string vehicle_id);
    void mqtt_connect();
    void mqtt_require_cmd_list();
    void append_mission(const Mission& mission);
    void append_mission_from_str(const std::string mission_str);
    void append_mission_from_json(nlohmann::json mission_json);
    void start_mission();
    

private:
    mqtt::connect_options connOpts;
    mqtt::async_client client;
    std::string vehicle_id;
};

