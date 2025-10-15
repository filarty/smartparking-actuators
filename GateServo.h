#pragma once
#include <Arduino.h>
#include <Servo.h>

#define PIN A5

enum GateStatus {
    OPEN,
    CLOSE
};

class ServoGateService {

private:
    Servo srv;
    uint8_t id = 1;
    GateStatus status = CLOSE;

public:
    ServoGateService() {};
    void open();
    void close();
    void begin();
    GateStatus getStatus();
    uint8_t getId();
};


