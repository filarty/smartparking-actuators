#pragma once

#include <Arduino.h>

enum ParkingStatus {
    OCCUPIED,
    FREE,
    RESERVED
};

struct PinColor {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

class ParkingLed {
private:
    uint8_t id;
    PinColor pinColor;
    ParkingStatus status;
    void setRed();
    void setGreen();
    void setYellow();
public:
    ParkingLed(uint8_t id, PinColor pinColor);
    ParkingStatus getStatus();
    void setStatus(ParkingStatus status);
    uint8_t getId();
    void begin();
};