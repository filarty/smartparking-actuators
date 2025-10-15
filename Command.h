#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <ArduinoJson.hpp>


struct CommandModel {
    String deviceName;
    String deviceId;
    String actionName;
    String argument;

    CommandModel(String devName, String devId, String actName, String arg = "")
        : deviceName(devName), deviceId(devId), actionName(actName), argument(arg) {
    }
};

struct CommandResponse {
    String deviceName;
    String deviceId;
    String deviceResponse;

    CommandResponse(String name, String id, String resp)
        : deviceName(name), deviceId(id), deviceResponse(resp) {
    }
};

class Command {
public:
    void sendAndResponse(const CommandModel& commandModel);
    void begin();
    CommandModel fromJson(const String& jsonString);
    void toJson(const CommandResponse& responseModel);
};