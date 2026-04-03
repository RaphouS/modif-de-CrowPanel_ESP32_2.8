#include <lvgl.h>
#include <TFT_eSPI.h>
#include <Arduino.h>
#include <WiFi.h>
#include "ui.h"
#include "com_esp_now.h"

static const uint16_t screenWidth  = 320;
static const uint16_t screenHeight = 240;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[ screenWidth * screenHeight / 8 ];

TFT_eSPI lcd = TFT_eSPI();
uint16_t calData[5] = { 216, 3498, 324, 3534, 1 };

// Variables pour le changement automatique d'écran
static uint8_t currentScreen = 1;
static uint32_t lastScreenChange = 0;
const uint32_t SCREEN_INTERVAL = 15000;

void my_disp_flush( lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p )
{
    uint32_t w = ( area->x2 - area->x1 + 1 );
    uint32_t h = ( area->y2 - area->y1 + 1 );

    lcd.startWrite();
    lcd.setAddrWindow( area->x1, area->y1, w, h );
    lcd.pushColors( ( uint16_t * )&color_p->full, w * h, true );
    lcd.endWrite();

    lv_disp_flush_ready( disp );
}

uint16_t touchX, touchY;
void my_touchpad_read( lv_indev_drv_t * indev_driver, lv_indev_data_t * data )
{
    bool touched = lcd.getTouch( &touchX, &touchY, 600 );
    if ( !touched ) {
        data->state = LV_INDEV_STATE_REL;
    } else {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

void setup()
{
    Serial.begin(115200);
    Serial2.begin(9600);

    lv_init();
    lcd.begin();
    lcd.fillScreen(TFT_BLACK);
    lcd.invertDisplay(false);
    delay(300);

    pinMode(27, OUTPUT);
    digitalWrite(27, HIGH);
    lcd.setRotation(1);
    lcd.setTouch(calData);
    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, screenWidth * screenHeight / 8);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    ui_init();

    // Initialiser le timer au démarrage
    lastScreenChange = millis();

    if (!espnow_init()) {
        Serial.println(F("Erreur: ESP-NOW non initialisé."));
    }
}

void loop()
{
    lv_timer_handler();
    espnow_update_ui();

    // Changement automatique d'écran toutes les 15 secondes
    if (millis() - lastScreenChange >= SCREEN_INTERVAL) {
        lastScreenChange = millis();
        currentScreen++;
        if (currentScreen > 4) currentScreen = 1;

        switch (currentScreen) {
            case 1:
                _ui_screen_change(&ui_Screen1, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_Screen1_screen_init);
                break;
            case 2:
                _ui_screen_change(&ui_Screen2, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_Screen2_screen_init);
                break;
            case 3:
                _ui_screen_change(&ui_Screen3, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_Screen3_screen_init);
                break;
            case 4:
                _ui_screen_change(&ui_Screen4, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_Screen4_screen_init);
                break;
        }
    }

    if (Serial2.available() > 0) {
        String data = Serial2.readStringUntil('\n');
        Serial.print("Données reçues du capteur : ");
        Serial.println(data);
    }

    delay(5);
}