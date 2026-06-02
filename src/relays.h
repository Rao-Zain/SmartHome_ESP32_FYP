#ifndef RELAYS_H
#define RELAYS_H

#include <Arduino.h>

void relays_init();
void relays_toggle(int relayIndex);
void relays_setState(int relayIndex, bool state);
bool relays_getState(int relayIndex);
void relays_saveStates();
void relays_loadStates();
int relays_getActiveCount();

#endif
