#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"

class DisplayManager {
private:
    Adafruit_SSD1306 _display;
    bool _isAvailable;

public:
    DisplayManager();
    bool begin();
    void renderDashboard(float fillPct, float handDist, float wasteDist, bool lidOpen, bool isFull, bool isWarning, const char* ipStr);
};

#endif // DISPLAY_MANAGER_H
