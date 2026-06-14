#include <string>
#include "mqtt_base.hpp"
#include <functional>

using MissionListCallback = std::function<void(nlohmann::json &)>;
static const std::string SERVER_ADDRESS = "mqtt://118.31.104.242:1883";
static const std::string CLIENT_ID = "afshjk231";
static const std::string PASSWORD = "123456";
static const std::string USERNAME = "fly";
static MessageCallback cb;

MqttHandle::MqttHandle() : client(SERVER_ADDRESS, CLIENT_ID),
                                   connOpts()
{
    try
    {
        connOpts.set_password(PASSWORD);
        connOpts.set_user_name(USERNAME);
        client.set_callback(cb);
        client.connect(connOpts)->wait();
    }
    catch (const mqtt::exception &exc)
    {
        std::cerr << "Error: " << exc.what() << std::endl;
    }
}

void MessageCallback::message_arrived(mqtt::const_message_ptr msg)
{
    auto& instance = MqttHandle::get_instance();
    instance.notify(msg);
}

void MqttHandle::mqtt_require_cmd_list(const std::string vehicle_id)
{  
    std::string topic = "/command/" + vehicle_id + "/MS";
    nlohmann::json j;
    j["method"] = "request_missions_list";
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::seconds(3));
}

void MqttHandle::append_mission_from_str(const std::string vehicle_id, const std::string mission_str)
{
    std::string topic = "/command/" + vehicle_id + "/MS";
    auto tok = client.publish(topic, mission_str.data(), mission_str.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}

void MqttHandle::append_mission_from_json(const std::string vehicle_id, nlohmann::json mission_json)
{
    std::string topic = "/command/" + vehicle_id + "/MS";
    nlohmann::json j;
    j["method"] = "append_mission";
    j["mission"] = mission_json;
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}

void MqttHandle::start_mission(const std::string vehicle_id)
{

    std::string topic = "/command/" + vehicle_id + "/MS";
    nlohmann::json j;
    j["method"] = "start";
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}
