#include <Arduino.h>
#include "header.hpp"

DFRobot_DF1201S player;

void setup() {
    Serial.begin(SERIAL_BAUD);

    // Potentiometers
    pinMode(REWIND_POT_PIN, INPUT);
    pinMode(CHANNEL_POT_PIN, INPUT);
    pinMode(VOLUME_POT_PIN, INPUT);

    // ADC configuration
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);

    // Audio initialization
    initializePlayer();
}

void loop() {
    bool isChannelSelected = updateChannel();

    updateVolume();

    if (isChannelSelected) {
        //updateSeek();
    }
}