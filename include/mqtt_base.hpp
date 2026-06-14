#pragma once
#include <mqtt/async_client.h>
#include "nlohmann/json.hpp"
#include <vector>

using mqtt_callback = std::function<void(mqtt::const_message_ptr msg)>;

struct MqttObserver
{
    mqtt_callback cb;
    std::string topic;
};

class MessageCallback : public virtual mqtt::callback
{
public:
    void message_arrived(mqtt::const_message_ptr msg) override;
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
            if (obs->topic == msg->get_topic())
            {
                obs->cb(msg);
            }
        }
    }

    void mqtt_require_cmd_list(const std::string vehicle_id);
    void append_mission_from_str(const std::string vehicle_id, const std::string mission_str);
    void append_mission_from_json(const std::string vehicle_id, nlohmann::json mission_json);
    void start_mission(const std::string vehicle_id);

    template <typename... Topic>
    void subscribe_topic(Topic... topics)
    {
        (client.subscribe(topics, 1)->wait(), ...);
    }

    MqttHandle(const MqttHandle &) = delete;
    void operator=(const MqttHandle &) = delete;

    static MqttHandle &get_instance()
    {
        static MqttHandle mh;
        return mh;
    }

private:
    mqtt::connect_options connOpts;
    mqtt::async_client client;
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
