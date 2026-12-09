#pragma once

// Potentiometers
constexpr int REWIND_POT_PIN = 25;
constexpr int CHANNEL_POT_PIN = 33;
constexpr int VOLUME_POT_PIN = 34;

// DFPlayer Pro
constexpr int DFPLAYER_RX_PIN = 16;
constexpr int DFPLAYER_TX_PIN = 17;
constexpr int DFPLAYER_BAUD = 115200;

//Track macros
constexpr int CHANNEL_COUNT = 3;
constexpr char TRACK_1[] = "/latvia.mp3";
constexpr char TRACK_2[] = "/escape.mp3";
constexpr char TRACK_3[] = "/america.mp3";
constexpr char STATIC_TRACK[] = "/static.mp3";

// Seek thresholds
constexpr int SEEK_REVERSE_THRESHOLD = 30;
constexpr int SEEK_FORWARD_THRESHOLD = 70;
constexpr int SEEK_FORWARD_SECONDS = 2;
constexpr int SEEK_REVERSE_SECONDS = 4;
constexpr unsigned long SEEK_INTERVAL = 1000;

// Volume settings
constexpr int MAX_VOLUME = 30;

// Serial debugging
constexpr int SERIAL_BAUD = 115200;


