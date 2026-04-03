#include "com_esp_now.h"

static volatile bool new_data = false;
static SensorMessage last_msg;

long last_timestamp = 0;

static void on_data_recv(const uint8_t *mac_addr, const uint8_t *data, int data_len)
{
    // Message température/humidité
    if (data_len == sizeof(SensorMessage)) {
        memcpy(&last_msg, data, sizeof(last_msg));
        new_data = true;

        Serial.printf("[ESP-NOW] Reçu capteur %d → T: %.1f°C  H: %.1f%%\n",
                      last_msg.sensor_id,
                      last_msg.temperature_champ,
                      last_msg.humidity_champ);


    // Message luminosité (soleil_rideaux) → on récupère le timestamp
    } else if (data_len == sizeof(soleil_rideaux)) {
        soleil_rideaux sol;
        memcpy(&sol, data, sizeof(sol));
        last_timestamp = sol.timestamp;
        Serial.printf("[ESP-NOW] Timestamp mis à jour : %ld\n", last_timestamp);

    } else {
        Serial.printf("[ESP-NOW] Taille inattendue : %d octets\n", data_len);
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
        if (ui_lblTChamp == NULL || ui_lblHChamp == NULL) return;

        snprintf(buf, sizeof(buf), "%.1f °C", last_msg.temperature_champ);
        lv_label_set_text(ui_lblTChamp, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.humidity_champ);
        lv_label_set_text(ui_lblHChamp, buf);

    } else if (last_msg.sensor_id == 2) {
        if (ui_lblTPeigne == NULL || ui_Label3 == NULL) return;

        snprintf(buf, sizeof(buf), "%.1f °C", last_msg.temperature_champ);
        lv_label_set_text(ui_lblTPeigne, buf);

        snprintf(buf, sizeof(buf), "%.1f %%", last_msg.humidity_champ);
        lv_label_set_text(ui_Label3, buf);
    }
}