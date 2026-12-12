# OpenLab Air Monitor

Proof of Concept d'une station connectée de surveillance de la qualité de l'air basée sur deux cartes ESP32.

## Fonctionnalités

    Mesure de la température
    Mesure de l'humidité
    Mesure de la pression atmosphérique
    Mesure de la résistance gaz (BME680)
    Affichage local sur écran LCD I2C
    Alerte visuelle par LED
    Transmission des mesures par Wi-Fi entre deux ESP32
    Tableau de bord Web accessible depuis un navigateur

## Matériel utilisé

    ESP32 x2
    Capteur BME680
    Écran LCD I2C 20x4
    LED
    Bouton poussoir

## Structure du projet

### ESP32_Capteurs

Carte chargée de :

    récupérer les mesures du BME680 ;
    afficher les valeurs sur le LCD ;
    gérer les alertes via une LED ;
    envoyer les mesures à l'ESP32 serveur.

### ESP32_Serveur

Carte chargée de :

    recevoir les mesures envoyées par l'ESP32 capteur ;
    stocker les dernières valeurs reçues ;
    héberger une page Web affichant les mesures en temps réel.

## Configuration

Avant de téléverser les programmes sur les cartes, modifier les identifiants Wi-Fi dans les deux fichiers :

const char* ssid = "ssid";
const char* password = "password";
