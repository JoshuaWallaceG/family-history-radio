#pragma once

#include "config.hpp"
#include <DFRobot_DF1201S.h>

extern DFRobot_DF1201S player;

bool isChannelPotMoving();
void updateVolume();
void updateSeek();
bool updateChannel();
void initializePlayer();