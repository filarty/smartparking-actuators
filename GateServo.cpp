#include "GateServo.h"

void ServoGateService::begin() {
    close();
}

void ServoGateService::open() {
    srv.attach(PIN);
    srv.write(70);
    delay(700);
    srv.detach();
    this->status = OPEN;
}

void ServoGateService::close() {
    srv.attach(PIN);
    srv.write(0);
    delay(700);
    srv.detach();
    this->status = CLOSE;
}

uint8_t ServoGateService::getId() {
    return this->id;
}

GateStatus ServoGateService::getStatus() {
    return this->status;
}