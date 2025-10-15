#include "Command.h"
#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <SoftwareSerial.h>


Command command;


void setup() {
    Serial.begin(115200);
    command.begin();
}

void test() {
    if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');
        const CommandModel commandModel = command.fromJson(cmd);
        command.sendAndResponse(commandModel);
    }
}

void loop() {
    test();
}

