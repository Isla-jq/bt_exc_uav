#pragma once
#include <mqtt/async_client.h>
#include "nlohmann/json.hpp"
#include <vector>

typedef struct
{
    std::string missionsType;
    nlohmann::json datasets;
} Mission;

class MessageCallback : public virtual mqtt::callback
{
public:
    void message_arrived(mqtt::const_message_ptr msg) override;
};
class MqttObserver
{
public:
    virtual void update(mqtt::const_message_ptr msg) = 0;
};

class MqttSubject
{
public:
    virtual void notify(mqtt::const_message_ptr msg) = 0;
    virtual void attach(MqttObserver &observer) = 0;
    virtual void detach(MqttObserver &observer) = 0;
};

class MqttHandle : public MqttSubject
{
public:
    MqttHandle();
    void attach(MqttObserver &observer) override
    {
        if (!ObserverAlmostExist(observer))
        {
            observers_.push_back(&observer);
        }
    }
    void detach(MqttObserver &observer) override
    {
        std::erase(observers_, &observer);
    }
    void notify(mqtt::const_message_ptr msg) override
    {
        for (auto *obs : observers_)
        {
            obs->update(msg);
        }
    }

    void mqtt_require_cmd_list();
    void append_mission(const Mission &mission);
    void append_mission_from_str(const std::string mission_str);
    void append_mission_from_json(nlohmann::json mission_json);
    void start_mission();
    void subscribe_topic();
    void set_vehicle_by_id(std::string vehicle_id);
    
    MqttHandle(const MqttHandle &) = delete;
    void operator=(const MqttHandle &) = delete;
    
    static MqttHandle& get_instance() {
        static MqttHandle mh;
        return mh;
    }
    
    private:
    mqtt::connect_options connOpts;
    mqtt::async_client client;
    std::string vehicle_id;
    std::vector<MqttObserver *> observers_;
    bool ObserverAlmostExist(MqttObserver &observer)
    {
        return std::find(observers_.begin(), observers_.end(), &observer) != observers_.end();
    }
};


class MQTTMissionsStatus
{
public:
    inline static nlohmann::json MissionsStatus;
};

// extern MissonsSetting mission;