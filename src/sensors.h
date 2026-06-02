#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

void sensors_init();
void sensors_update();

float sensors_getTemperature();
float sensors_getHumidity();
int sensors_getGasLevel();
bool sensors_isDoorOpen();
bool sensors_isGasWarning();
bool sensors_isGasDanger();

#endif
