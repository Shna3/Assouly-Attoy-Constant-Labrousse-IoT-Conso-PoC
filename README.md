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

    Récupérer les mesures du BME680 ;
    Afficher les valeurs sur le LCD ;
    Gérer les alertes via une LED ;
    Envoyer les mesures à l'ESP32 serveur.

### ESP32_Serveur

Carte chargée de :

    Recevoir les mesures envoyées par l'ESP32 capteur ;
    Stocker les dernières valeurs reçues ;
    Héberger une page Web affichant les mesures en temps réel.

## Configuration

Avant de téléverser les programmes sur les cartes, modifier les identifiants Wi-Fi dans les deux fichiers :

const char* ssid = "ssid";
const char* password = "password";

## Utilisation
- Démarrer l'ESP32 serveur.
- Relever son adresse IP dans le moniteur série.
- Mettre à jour l'adresse IP dans le code de l'ESP32 capteur.
- Démarrer l'ESP32 capteur.
- Ouvrir un navigateur et accéder à l'adresse IP de l'ESP32 serveur pour consulter les mesures.

## Limitations

Cette Proof of Concept implémente uniquement les mesures fournies par le BME680.

Les capteurs suivants, envisagés dans le cahier des charges initial, n'ont pas été implémentés :

- Capteur UV ;
- Capteur de particules fines.

## Évolutions possibles

- Historique des mesures
- Graphiques d'évolution des données
- Intégration de l'API Weatherstack
- Conseils automatiques d'aération
- Notifications par e-mail
- Optimisations énergétiques entre les mesures (Light Sleep / Deep Sleep)
