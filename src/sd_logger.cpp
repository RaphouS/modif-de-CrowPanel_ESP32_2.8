#include "sd_logger.h"

// Un fichier par capteur
static const char* LOG_FILES[] = {
    "/capteur1.csv",   // sensor_id = 1 (champ)
    "/capteur2.csv",   // sensor_id = 2 (peigne)
    "/capteur3.csv",   // sensor_id = 3 (bureau)
    "/capteur4.csv"    // sensor_id = 4 (Clem's room)
};

static const char* HEADER = "timestamp,temperature_c,humidity_pct,battery_pct";

static void appendFile(fs::FS &fs, const char* path, const char* message) {
    File file = fs.open(path, FILE_APPEND);
    if (!file) {
        Serial.println(F("[SD] Echec de l'ouverture du fichier."));
        return;
    }
    if (file.print(message)) {
        Serial.println(F("[SD] Ecriture réussie."));
    } else {
        Serial.println(F("[SD] Echec de l'écriture."));
    }
    file.close();
}

static bool init_fichier(const char* path) {
    if (!SD.exists(path)) {
        File f = SD.open(path, FILE_WRITE);
        if (f) {
            f.println(HEADER);
            f.close();
            Serial.printf("[SD] Fichier créé : %s\n", path);
        } else {
            Serial.printf("[SD] Impossible de créer : %s\n", path);
            return false;
        }
    }
    return true;
}

bool sd_logger_init() {
    if (!SD.begin(SD_CS_PIN)) {
        Serial.println(F("[SD] Erreur d'initialisation de la carte SD !"));
        return false;
    }

    // Créer les fichiers de chaque capteur si nécessaire
    for (int i = 0; i < 4; i++) {
        if (!init_fichier(LOG_FILES[i])) {
            return false;
        }
    }

    Serial.println(F("[SD] Logger initialisé avec succès."));
    return true;
}

void sd_log(uint8_t sensor_id, float temperature, float humidity, float battery, long timestamp) {
    // sensor_id commence à 1, le tableau à 0
    if (sensor_id < 1 || sensor_id > 4) {
        Serial.printf("[SD] sensor_id invalide : %d\n", sensor_id);
        return;
    }

    const char* path = LOG_FILES[sensor_id - 1];

    char line[64];
    snprintf(line, sizeof(line), "%ld,%.1f,%.1f,%.1f\n",
             timestamp, temperature, humidity, battery);

    appendFile(SD, path, line);
    Serial.printf("[SD] Capteur %d loggé dans %s → %s", sensor_id, path, line);
}