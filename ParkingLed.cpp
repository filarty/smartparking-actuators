#include "ParkingLed.h"

ParkingLed::ParkingLed(uint8_t id, PinColor pinColor) {
    this->pinColor = pinColor;
    this->id = id;
    this->status = FREE;
}

uint8_t ParkingLed::getId() {
    return this->id;
}

ParkingStatus ParkingLed::getStatus() {
    return this->status;
}

void ParkingLed::setStatus(ParkingStatus status) {
    switch (status) {
    case FREE:
        setGreen();
        break;

    case OCCUPIED:
        setRed();
        break;

    case RESERVED:
        setYellow();
        break;
    }
    this->status = status;

}

void ParkingLed::begin() {
    pinMode(this->pinColor.green, OUTPUT);
    pinMode(this->pinColor.red, OUTPUT);
    pinMode(this->pinColor.blue, OUTPUT);
    setStatus(FREE);
}

void ParkingLed::setRed() {
    digitalWrite(pinColor.red, HIGH);
    digitalWrite(pinColor.green, LOW);
    digitalWrite(pinColor.blue, LOW);
}

void ParkingLed::setGreen() {
    digitalWrite(pinColor.red, LOW);
    digitalWrite(pinColor.green, HIGH);
    digitalWrite(pinColor.blue, LOW);
}

void ParkingLed::setYellow() {
    digitalWrite(pinColor.red, HIGH);
    digitalWrite(pinColor.green, HIGH);
    digitalWrite(pinColor.blue, LOW);
}