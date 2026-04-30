#pragma once

#include <Arduino.h>
#include "FS.h"
#include <SD.h>
#include <SPI.h>

#define SD_CS_PIN 5

bool sd_logger_init();
void sd_log(uint8_t sensor_id, float temperature, float humidity, float battery, long timestamp);