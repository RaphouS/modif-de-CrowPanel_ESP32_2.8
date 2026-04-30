#pragma once

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <lvgl.h>

typedef struct {
    uint8_t sensor_id;         // 1 = champ, 2 = peigne, 3 = Bureau, 4 = Clem's room
    float temperature;         // Température du capteur
    float humidity;            // Humidité du capteur
    float battery;             // Batterie du capteur
} SensorMessage;

typedef struct soleil_rideaux {
    long timestamp;
    float luminosite;          // en lux
} soleil_rideaux;

extern lv_obj_t * ui_lblTChamp;
extern lv_obj_t * ui_lblHChamp;
extern lv_obj_t * ui_lblTPeigne;
extern lv_obj_t * ui_Label3;
extern lv_obj_t * ui_lblbatChamp;
extern lv_obj_t * ui_lblbatPeigne;

extern long last_timestamp;

bool espnow_init();
void espnow_update_ui();