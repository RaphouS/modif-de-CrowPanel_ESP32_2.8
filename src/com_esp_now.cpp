#include "com_esp_now.h"
#include "sd_logger.h"

static volatile bool new_data = false;
static SensorMessage last_msg;

long last_timestamp = 0;

uint8_t macSupermini[] = {0x50, 0x78, 0x7D, 0x8F, 0xE5, 0x80};

static void on_data_recv(const uint8_t *mac_addr, const uint8_t *data, int data_len)
{
    char macStr[18];
    Serial.print("Bytes received from: ");
    snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
             mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
    Serial.println(macStr);

    if (memcmp(mac_addr, macSupermini, 6) == 0)
    { // adresse MAC du SuperMini
        soleil_rideaux sol;
        memcpy(&sol, data, sizeof(sol));
        last_timestamp = sol.timestamp;
        Serial.print("Timestamp: ");
        Serial.println(sol.timestamp);
    }

    if (data_len == sizeof(SensorMessage))
    { // message température/humidité/batterie
        memcpy(&last_msg, data, sizeof(last_msg));
        new_data = true;

        Serial.printf("[ESP-NOW] Reçu capteur %d → T: %.1f°C  H: %.1f%%  B: %.1f%%\n",
                      last_msg.sensor_id,
                      last_msg.temperature,
                      last_msg.humidity,
                      last_msg.battery);

        if (last_timestamp > 0) {
            sd_log(last_msg.sensor_id,
                   last_msg.temperature,
                   last_msg.humidity,
                   last_msg.battery,
                   last_timestamp);
        } else {
            Serial.println(F("[SD] Log ignoré : timestamp pas encore reçu."));
        }
    }
}

bool espnow_init() {
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println(F("[ESP-NOW] Erreur d'initialisation !"));
        return false;
    }

    esp_now_register_recv_cb(on_data_recv);

    Serial.println(F("[ESP-NOW] Récepteur initialisé avec succès."));
    return true;
}

void espnow_update_ui() {
    if (!new_data) return;
    new_data = false;

    char buf[16];

    if (last_msg.sensor_id == 1) {
        if (ui_lblTChamp == NULL || ui_lblHChamp == NULL || ui_lblbatChamp == NULL) return;

        snprintf(buf, sizeof(buf), "%.1f °C", last_msg.temperature);
        lv_label_set_text(ui_lblTChamp, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.humidity);
        lv_label_set_text(ui_lblHChamp, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.battery);
        lv_label_set_text(ui_lblbatChamp, buf);

    } else if (last_msg.sensor_id == 2) {
        if (ui_lblTPeigne == NULL || ui_Label3 == NULL || ui_lblbatPeigne == NULL) return;

        snprintf(buf, sizeof(buf), "%.1f °C", last_msg.temperature);
        lv_label_set_text(ui_lblTPeigne, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.humidity);
        lv_label_set_text(ui_Label3, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.battery);
        lv_label_set_text(ui_lblbatPeigne, buf);
    }
}