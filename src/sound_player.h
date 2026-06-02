#ifndef SOUND_PLAYER_H
#define SOUND_PLAYER_H

#include <Arduino.h>

void sound_init();
void sound_update();
void sound_play(int trackNumber);
void sound_playRelay(int relayIndex, bool state);
void sound_setVolume(int volume);
int  sound_getVolume();
void sound_setMute(bool muted);
bool sound_isMuted();
bool sound_isAvailable();

#endif
