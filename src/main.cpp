#include "pico/stdlib.h"
//#include <cmath>
#include <cstdio>
#include <string>
#include "ssd1351.hpp"
#include "strolch.h"
//#include "map.hpp"

constexpr uint TRIG = 14;
constexpr uint ECHO = 15;
constexpr float SCHALL = 343.0f;   // m/s bei ca. 20 °C

// Abstand in cm, -1 bei Timeout
float messeAbstand() {
    gpio_put(TRIG, 1);
    sleep_us(10);
    gpio_put(TRIG, 0);

    // auf Beginn des Echos warten
    absolute_time_t timeout = make_timeout_time_ms(30);
    while (!gpio_get(ECHO)) {
        if (time_reached(timeout)) return -1;
    }
    absolute_time_t start = get_absolute_time();

    // Dauer des Echos messen
    timeout = make_timeout_time_ms(40);
    while (gpio_get(ECHO)) {
        if (time_reached(timeout)) return -1;
    }
    int64_t us = absolute_time_diff_us(start, get_absolute_time());
    
    float s = us * 1e-6f; 
    return s * SCHALL / 2.0f; 
}

int main() {
    stdio_init_all();

    // Pin setup oder so
    gpio_init(TRIG);
    gpio_set_dir(TRIG, GPIO_OUT);
    gpio_init(ECHO);
    gpio_set_dir(ECHO, GPIO_IN);

    // Setup für Display
    SSD1351::Pins pins{18,  19,   17, 20, 21};
                    // sck, mosi, cs, dc, rst
    SSD1351 disp(spi0, pins);
    disp.begin();

    disp.clear(SSD1351::rgb565(0, 0, 0));
    disp.drawImageAlpha(0, 0, 128, 128, Strolch);
    disp.drawString(16, 16, "pico2_w\ndist-disp", SSD1351::rgb565(40, 200, 40));
    disp.show();
    
    sleep_ms(3000);

    while (true) {

        float abstand = messeAbstand();

        // Zeichenkette für Display vorbereiten
        char text[24];
        if (abstand < 0) snprintf(text, sizeof(text), "Kein Echo!");
        else             snprintf(text, sizeof(text), "%.1f cm", abstand * 100);

        // Anzeigen auf Display
        disp.clear(SSD1351::rgb565(0, 0, 0));
        disp.drawString(0, 0, text, SSD1351::rgb565(40, 200, 40));
        disp.show();

        // Anzeigen auf Konsole
        if (abstand < 0) printf("Kein Echo!\n");
        else             printf("Abstand: %.1f cm\n", abstand * 100);

        sleep_ms(60);

    }

    return 0;
}