#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

void wifi_init();
String wifi_getSSID();
String wifi_getIP();
int wifi_getClientCount();

#endif
