// 

#pragma once
#include "esphome.h"

// -----------------------------------------------------------------------
// render_wifi
// Draws wifi signal icon in (x, y) position
// -----------------------------------------------------------------------
// wifi_0..wifi_4, no_wifi and wifi_signal_db are declared by ESPHome in main.cpp before this header is included

void renderWifi(esphome::display::Display& it, int x, int y,
                 esphome::wifi::WiFiComponent* wifiPtr)
{
    constexpr int rssi_thresholds[] = {-90, -75, -60, -45}; // RSSI thresholds for signal strength levels
    
    if (wifiPtr->is_connected()) {
        int rssi = (int)wifi_signal_db->state;
        if      (rssi > rssi_thresholds[3]) it.image(x, y, wifi_4);
        else if (rssi > rssi_thresholds[2]) it.image(x, y, wifi_3);
        else if (rssi > rssi_thresholds[1]) it.image(x, y, wifi_2);
        else if (rssi > rssi_thresholds[0]) it.image(x, y, wifi_1);
        else                                it.image(x, y, wifi_0);
    } else {
        it.image(x, y, no_wifi);
    }
}
void renderWifiClr(esphome::display::Display& it, int x, int y,
                 esphome::wifi::WiFiComponent* wifiPtr, esphome::Color color)
{
    constexpr int rssi_thresholds[] = {-90, -75, -60, -45};

    if (wifiPtr->is_connected()) {
        int rssi = (int)wifi_signal_db->state;
        if      (rssi > rssi_thresholds[3]) it.image(x, y, wifi_4,   color);
        else if (rssi > rssi_thresholds[2]) it.image(x, y, wifi_3,   color);
        else if (rssi > rssi_thresholds[1]) it.image(x, y, wifi_2,   color);
        else if (rssi > rssi_thresholds[0]) it.image(x, y, wifi_1,   color);
        else                                it.image(x, y, wifi_0,   color);
    } else {
        it.image(x, y, no_wifi, color);
    }
}
