# CrowPanel ESP32 2.8" TFT

Ce projet est une interface graphique personnalisée pour ESP32 utilisant un écran TFT 2.8" avec le framework LVGL.

## 📋 Description

CrowPanel ESP32 est un projet basé sur la carte Denky32 qui utilise un écran TFT 2.8" avec des capacités tactiles. Le projet utilise la bibliothèque LVGL pour créer une interface graphique utilisateur moderne et réactive.

## 🛠️ Matériel requis

- Carte ESP32 (Denky32)
- Écran TFT 2.8" (320x240 pixels)
- Connexion USB pour le téléversement et le débogage

## 📚 Bibliothèques utilisées

- LVGL v8.3.6 - Framework graphique
- TFT_eSPI - Pilote pour l'écran TFT
- Arduino Framework pour ESP32

## ⚙️ Configuration

### Prérequis

1. [Visual Studio Code](https://code.visualstudio.com/)
2. [PlatformIO](https://platformio.org/install/ide?install=vscode)

### Installation

1. Clonez ce dépôt
2. Ouvrez le projet dans VSCode avec PlatformIO
3. Installez les dépendances requises

## 🚀 Compilation et téléversement

1. Connectez votre ESP32 via USB
2. Dans PlatformIO :
   - Utilisez la commande "Build" pour compiler le projet
   - Utilisez la commande "Upload" pour téléverser le programme sur l'ESP32

## 📡 Configuration de la communication

- Port série principal : 115200 baud
- Port série 2 : 9600 baud

## 🎨 Caractéristiques de l'écran

- Résolution : 320x240 pixels
- Orientation : Paysage (Rotation 1)
- Calibration tactile préconfigurée
- Rétroéclairage contrôlé via la broche GPIO 27

## 🔧 Structure du projet

```
├── include/          # Fichiers d'en-tête
├── lib/             # Bibliothèques
│   └── TFT_eSPI/    # Configuration TFT
├── src/             # Code source
│   ├── main.cpp     # Programme principal
│   └── ui/          # Fichiers de l'interface utilisateur
└── platformio.ini   # Configuration PlatformIO
```

## 📝 Notes de développement

- L'interface utilisateur est créée avec LVGL
- Le buffer d'affichage est configuré pour 1/8 de la résolution totale de l'écran
- L'écran tactile est configuré avec des valeurs de calibration prédéfinies
- Le rétroéclairage est activé par défaut au démarrage

## 🤝 Contribution

N'hésitez pas à contribuer au projet en soumettant des pull requests ou en signalant des problèmes dans la section Issues.

## 📄 Licence

Ce projet est sous licence libre. N'hésitez pas à l'utiliser et à le modifier selon vos besoins.