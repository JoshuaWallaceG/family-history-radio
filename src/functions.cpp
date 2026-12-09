#include "header.hpp"


bool isChannelPotMoving() {
    static int lastPotValue = analogReadMilliVolts(CHANNEL_POT_PIN);
    static unsigned long lastMovementTime = 0;
    static unsigned long lastSampleTime = 0;
    static bool moving = false;

    const int movementThreshold = 50;       // mV
    const unsigned long settlingTime = 200; // ms
    const unsigned long sampleInterval = 20; // ms

    unsigned long now = millis();

    if (now - lastSampleTime >= sampleInterval) {
        lastSampleTime = now;

        int currentPotValue = analogReadMilliVolts(CHANNEL_POT_PIN);

        if (abs(currentPotValue - lastPotValue) >= movementThreshold) {
            lastPotValue = currentPotValue;
            lastMovementTime = now;
            moving = true;
        }
    }

    if (now - lastMovementTime >= settlingTime) {
        moving = false;
    }

    return moving;
}


bool updateChannel() {
    static const char* currentTrack = nullptr;
    static int currentChannel = -1;
    static uint16_t savedPositions[CHANNEL_COUNT] = {0};

    const char* targetTrack;
    int targetChannel = -1;

    // Determine target track
    if (isChannelPotMoving()) {
        targetTrack = STATIC_TRACK;
    } else {
        int potValue = analogRead(CHANNEL_POT_PIN);
        int channel = map(potValue, 0, 4096, 0, CHANNEL_COUNT);

        targetChannel = channel;

        switch (channel) {
            case 0:
                targetTrack = TRACK_1;
                break;

            case 1:
                targetTrack = TRACK_2;
                break;

            case 2:
                targetTrack = TRACK_3;
                break;

            default:
                targetTrack = STATIC_TRACK;
                targetChannel = -1;
                break;
        }
    }
    static unsigned long lastDebugTime = 0;
    if (millis() - lastDebugTime >= 500) {
        Serial.printf("Target: %s | Channel ADC: %d\n",
                    targetTrack,
                    analogRead(CHANNEL_POT_PIN));

        lastDebugTime = millis();
    }

    // Change track if necessary
    if (currentTrack != targetTrack) {

        // Save previous channel position
        if (currentChannel != -1) {
            savedPositions[currentChannel] = player.getCurTime();
        }

        // Play target track
        if (player.playSpecFile(targetTrack)) {
            currentTrack = targetTrack;
            currentChannel = targetChannel;

            // Restore playback position
            if (currentChannel != -1) {
                player.setPlayTime(savedPositions[currentChannel]);
            }

            // Enable looping AFTER selecting the file
            if (player.setPlayMode(player.SINGLECYCLE)) {
                Serial.println("Loop mode enabled.");
            } else {
                Serial.println("Failed to enable loop mode.");
            }
        }
    }


    return currentChannel != -1;
}

void updateVolume() {
    static int lastVolume = -1;

    int potValue = analogRead(VOLUME_POT_PIN);
    int volume = map(potValue, 0, 4095, 0, MAX_VOLUME);

    if (volume != lastVolume) {
        player.setVol(volume);
        lastVolume = volume;
    }
}


void updateSeek() {
    static unsigned long lastSeekTime = 0;

    int potValue = analogRead(REWIND_POT_PIN);
    int position = map(potValue, 0, 4095, 0, 100);

    // Neutral zone
    if (position > SEEK_REVERSE_THRESHOLD &&
        position < SEEK_FORWARD_THRESHOLD) {
        return;
    }

    // Prevent excessive UART commands
    if (millis() - lastSeekTime < SEEK_INTERVAL) {
        return;
    }

    int currentTime = player.getCurTime();

    // Rewind
    if (position <= SEEK_REVERSE_THRESHOLD) {
        if (currentTime > 0) {
            int targetTime = max(0, currentTime - SEEK_REVERSE_SECONDS);

            player.setPlayTime(targetTime);
        }
    }

    // Fast-forward
    else if (position >= SEEK_FORWARD_THRESHOLD) {
        int totalTime = player.getTotalTime();

        int targetTime = currentTime + SEEK_FORWARD_SECONDS;

        if (totalTime > 0 && targetTime < totalTime) {
            player.setPlayTime(targetTime);
        }
    }

    lastSeekTime = millis();
}


void initializePlayer() {
    Serial2.begin(
        DFPLAYER_BAUD,
        SERIAL_8N1,
        DFPLAYER_RX_PIN,
        DFPLAYER_TX_PIN
    );

    while (!player.begin(Serial2)) {
        Serial.println("DFPlayer initialization failed.");
        delay(1000);
    }

    player.setPrompt(false);

    player.switchFunction(player.MUSIC);
    delay(2000);

    player.enableAMP();
    player.setPlayMode(player.SINGLECYCLE);

    updateVolume();

    Serial.println("DFPlayer initialized.");
}