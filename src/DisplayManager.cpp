#include "DisplayManager.h"

DisplayManager::DisplayManager()
    : _display(128, 64, &Wire, -1), _isAvailable(false) {}

bool DisplayManager::begin() {
    if (_display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        _isAvailable = true;
        _display.clearDisplay();
        _display.setTextColor(WHITE);
        _display.setTextSize(1);
        _display.setCursor(10, 20);
        _display.println(F("SMART DUSTBIN IoT"));
        _display.setCursor(10, 35);
        _display.println(F("System Initialized"));
        _display.display();
        return true;
    }
    return false;
}

void DisplayManager::renderDashboard(float fillPct, float handDist, float wasteDist, bool lidOpen, bool isFull, bool isWarning, const char* ipStr) {
    if (!_isAvailable) return;

    _display.clearDisplay();
    _display.setTextSize(1);
    _display.setTextColor(WHITE);

    // Header
    _display.setCursor(0, 0);
    _display.print(F("SMART DUSTBIN IoT"));
    _display.drawFastHLine(0, 9, 128, WHITE);

    // Fill rate & Status Flag
    _display.setCursor(0, 14);
    _display.print(F("Fill: "));
    _display.print(fillPct, 1);
    _display.print(F("%"));

    _display.setCursor(85, 14);
    if (isFull) _display.print(F("[FULL]"));
    else if (isWarning) _display.print(F("[WARN]"));
    else _display.print(F("[ OK ]"));

    // Progress Bar
    _display.drawRect(0, 25, 128, 9, WHITE);
    int fillW = map((int)fillPct, 0, 100, 0, 124);
    if (fillW > 0) _display.fillRect(2, 27, fillW, 5, WHITE);

    // Lid and Proximity
    _display.setCursor(0, 38);
    _display.print(F("Lid: "));
    _display.print(lidOpen ? F("OPEN (Auto)") : F("CLOSED"));

    _display.setCursor(0, 48);
    _display.print(F("Hand:"));
    _display.print(handDist, 0);
    _display.print(F("cm "));
    _display.print(F("Waste:"));
    _display.print(wasteDist, 0);
    _display.print(F("cm"));

    // IP footer
    _display.setCursor(0, 56);
    _display.print(F("IP: "));
    _display.print(ipStr);

    _display.display();
}
