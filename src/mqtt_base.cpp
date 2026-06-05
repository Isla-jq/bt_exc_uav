#include <string>
#include "mqtt_base.hpp"
#include <functional>

using MissionListCallback = std::function<void(nlohmann::json&)>;
static const std::string SERVER_ADDRESS = "mqtt://118.31.104.242:1883";
static const std::string CLIENT_ID = "afshjk231";
static const std::string PASSWORD = "123456";
static const std::string USERNAME = "fly";
static MessageCallback cb;

MissonsSetting::MissonsSetting(std::string vehicle_id):
    client(SERVER_ADDRESS, CLIENT_ID),
    vehicle_id(vehicle_id)
    {}
void MissonsSetting::mqtt_connect(){
    try
    {
        connOpts.set_password(PASSWORD);
        connOpts.set_user_name(USERNAME);
        client.set_callback(cb);
        client.connect(connOpts)->wait();
        client.subscribe("/status/" + vehicle_id + "/MS/missionsList", 0)->wait();
    }
    catch(const mqtt::exception &exc)
    {
        std::cerr << "Error: " << exc.what() << std::endl;
    }
}

void MessageCallback::message_arrived(mqtt::const_message_ptr msg){
    std::cout << "Message arrived: '" << msg->get_payload()
                << "' on topic: " << msg->get_topic() << std::endl;
}


void MissonsSetting::mqtt_require_cmd_list() {

    std::string topic = "/command/"+vehicle_id+"/MS";
    nlohmann::json j;
    j["method"] = "request_missions_list";
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::seconds(3));
}

void MissonsSetting::append_mission(const Mission& mission) {
    std::string topic = "/command/"+vehicle_id+"/MS";
    nlohmann::json j;
    j["method"] = "append_mission";
    j["mission"]["missionsType"] = mission.missionsType;
    j["mission"]["datasets"] = mission.datasets;
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}

void MissonsSetting::append_mission_from_str(const std::string mission_str) {
    std::string topic = "/command/"+vehicle_id+"/MS";
    auto tok = client.publish(topic, mission_str.data(), mission_str.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}

void MissonsSetting::append_mission_from_json(nlohmann::json mission_json) {
    std::string topic = "/command/"+vehicle_id+"/MS";
    nlohmann::json j;
    j["method"] = "append_mission";
    j["mission"] = mission_json;
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}

void MissonsSetting::start_mission() {

    std::string topic = "/command/"+vehicle_id+"/MS";
    nlohmann::json j;
    j["method"] = "start";
    const std::string payload(j.dump());
    auto tok = client.publish(topic, payload.data(), payload.size(), 1, false);
    tok->wait();
    std::this_thread::sleep_for(std::chrono::microseconds(500));
}
