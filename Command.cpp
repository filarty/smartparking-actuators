#include "Command.h"
#include "ParkingLed.h"
#include "GateServo.h"

ServoGateService gate;
PinColor led_1 = { 2, 3, 4 };
PinColor led_2 = { 5, 6, 7 };
PinColor led_3 = { 8, 9, 10 };
PinColor led_4 = { 11, 12, 13 };
ParkingLed leds[] = {
    ParkingLed(1, led_1),
    ParkingLed(2, led_2),
    ParkingLed(3, led_3),
    ParkingLed(4, led_4)
};

void Command::begin() {
    gate.begin();

    for (ParkingLed& led : leds) {
        led.begin();
    }
}

void Command::sendAndResponse(const CommandModel& commandModel) {
    if (commandModel.deviceName == "LED") {
        uint8_t deviceId = commandModel.deviceId.toInt();
        for (int i = 0; i < sizeof(leds) / sizeof(leds[0]); i++) {
            if (leds[i].getId() == deviceId) {
                if (commandModel.actionName == "GET_STATUS") {
                    ParkingStatus status = leds[i].getStatus();
                    String ledStatusString;
                    switch (status) {
                    case FREE:
                        ledStatusString = "FREE";
                        break;
                    case OCCUPIED:
                        ledStatusString = "OCCUPIED";
                        break;
                    case RESERVED:
                        ledStatusString = "RESERVED";
                        break;
                    }
                    CommandResponse cr(
                        commandModel.deviceName,
                        commandModel.deviceId,
                        ledStatusString
                    );
                    toJson(cr);
                }
                else if (commandModel.actionName == "SET_STATUS") {
                    String ledStatusString;
                    if (commandModel.argument == "FREE") {
                        leds[i].setStatus(FREE);
                        ledStatusString = "FREE";
                    }
                    else if (commandModel.argument == "OCCUPIED") {
                        leds[i].setStatus(OCCUPIED);
                        ledStatusString = "OCCUPIED";
                    }
                    else if (commandModel.argument == "RESERVED") {
                        leds[i].setStatus(RESERVED);
                        ledStatusString = "RESERVED";
                    }
                    CommandResponse cr(
                        commandModel.deviceName,
                        commandModel.deviceId,
                        ledStatusString
                    );
                    toJson(cr);
                }
            }
        }
    }
    else if (commandModel.deviceName == "GATE") {
        uint8_t deviceId = commandModel.deviceId.toInt();
        if (commandModel.actionName == "GET_STATUS") {
            CommandResponse cr(
                commandModel.deviceName,
                commandModel.deviceId,
                gate.getStatus() == OPEN ? "OPEN" : "CLOSE"
            );
            toJson(cr);
            return;
        }
        else if (commandModel.actionName == "OPEN") {
            gate.open();
        }
        else {
            gate.close();
        }
        CommandResponse cr(
            commandModel.deviceName,
            commandModel.deviceId,
            gate.getStatus() == OPEN ? "OPEN" : "CLOSE");
        toJson(cr);
    }
}

CommandModel Command::fromJson(const String& jsonString) {
    JsonDocument jsonDoc;
    deserializeJson(jsonDoc, jsonString);
    String device = jsonDoc["deviceName"];
    String id = jsonDoc["deviceId"];
    String actionName = jsonDoc["actionName"];
    CommandModel commandModel(device, id, actionName);
    if (jsonDoc["argument"]) {
        String argument = jsonDoc["argument"];
        commandModel.argument = argument;
    }
    return commandModel;
}

void Command::toJson(const CommandResponse& commandResponse) {
    JsonDocument jsonDoc;
    jsonDoc["deviceName"] = commandResponse.deviceName;
    jsonDoc["deviceId"] = commandResponse.deviceId;
    jsonDoc["deviceResponse"] = commandResponse.deviceResponse;
    serializeJson(jsonDoc, Serial);
}