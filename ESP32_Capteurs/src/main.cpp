/*
 * OpenLab Air Monitor
 * ESP32 #1 - Station de mesure
 *
 * Fonctionnalités :
 * - Lecture des mesures du BME680
 * - Affichage sur écran LCD I2C
 * - Alerte par LED selon des seuils
 * - Transmission des mesures à une seconde ESP32 via Wi-Fi
 */

 /*
 * Capteurs ajoutables pour une version future :
 *
 * - MQ-2 : détection de fumées et gaz combustibles
 * - Capteur UV
 * - Capteur de particules fines
 *
 * Ces capteurs n'ont pas été implémentés dans cette PoC
 * faute de matériel disponible lors des derniers tests.
 */

#include <Wire.h>
#include <Adafruit_BME680.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,20,4);
#include <HTTPClient.h>
#include <WiFi.h>

// Identifiants du point d'accès Wi-Fi
const char* ssid = "ssid"; // à modifier
const char* password = "password"; // à modifier

Adafruit_BME680 bme;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Broches utilisées
#define BUTTON_PIN 25
#define LED_PIN 26

// Seuils utilisés pour les alertes
const float TEMP_ALERT = 28.0;
const float HUM_ALERT  = 60.0;

void afficherMesures(){
/*
 * Affiche successivement les différentes mesures
 * sur l'écran LCD lorsque l'utilisateur appuie
 * sur le bouton (changement de valeur toutes les 3 secondes).
 */

    lcd.backlight();

    float temperature = bme.temperature;
    float humidity = bme.humidity;
    float pressure = bme.pressure / 100.0;
    float gas = bme.gas_resistance / 1000.0;

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Temperature");

    lcd.setCursor(0,1);
    lcd.print(temperature);
    lcd.print(" C");

    delay(3000);

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Humidite");

    lcd.setCursor(0,1);
    lcd.print(humidity);
    lcd.print(" %");

    delay(3000);

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Pression");

    lcd.setCursor(0,1);
    lcd.print(pressure);
    lcd.print(" hPa");

    delay(3000);

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Gaz");

    lcd.setCursor(0,1);
    lcd.print(gas);
    lcd.print(" kOhm");

    delay(3000);

    lcd.clear();
    lcd.noBacklight();
}


void envoyerMesures()
{
/*
 * Envoie les dernières mesures au serveur web
 * hébergé sur la seconde ESP32.
 */

    HTTPClient http;

    String url =
      "http://ADRESSE_IP_ESP32_SERVEUR/update?" // modifier avec l'adresse IP du serveur
      "temp=" + String(bme.temperature) +
      "&hum=" + String(bme.humidity) +
      "&press=" + String(bme.pressure/100.0) +
      "&gas=" + String(bme.gas_resistance);

    http.begin(url);

    int code = http.GET();

    Serial.print("Code HTTP : ");
    Serial.println(code);

    http.end();
}
   
void setup()
{
/*
 * Initialisation :
 * - port série
 * - bus I2C
 * - écran LCD
 * - capteur BME680
 * - Wi-Fi
 */

    Serial.begin(115200);

    Wire.begin(21,22);

    lcd.init();
    //lcd.backlight();

    if (!bme.begin())
    {
        Serial.println("BME680 introuvable");
        while (1);
    }

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    WiFi.begin(ssid, password);
 
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    
    Serial.println();
    Serial.println("WiFi connecte");
    Serial.println(WiFi.localIP());
}


void loop()
{
/*
 * Boucle principale :
 * - lecture du capteur
 * - gestion des alertes
 * - affichage local
 * - envoi des données au serveur
 */

    if (!bme.performReading())
    {
        Serial.println("Erreur lecture");
        return;
    }

    float temperature = bme.temperature;
    float humidity = bme.humidity;
    float pressure = bme.pressure / 100.0;
    float gas = bme.gas_resistance / 1000.0;

    if(digitalRead(BUTTON_PIN) == HIGH)
    {
        afficherMesures();
        delay(300);
    }

    bool alerte = false;

    if (temperature > TEMP_ALERT)
    {
        alerte = true;

        digitalWrite(LED_PIN, HIGH);
        Serial.println(
            "ALERTE : Temperature trop elevee"
        );
    }   

    if (humidity > HUM_ALERT)
    {
        alerte = true;

        digitalWrite(LED_PIN, HIGH);
        Serial.println(
            "ALERTE : Humidite trop elevee"
        );
    }

        if (!alerte)
    {
        digitalWrite(LED_PIN, LOW);
    }

    Serial.print("Température: ");
    Serial.print(bme.temperature);
    Serial.println(" °C");

    Serial.print("Humidité:: ");
    Serial.print(bme.humidity);
    Serial.println(" %");

    Serial.print("Pression: ");
    Serial.print(bme.pressure);
    Serial.println(" hPa");

    Serial.print("Gaz: ");
    Serial.print(bme.gas_resistance);
    Serial.println(" kOhm");

    envoyerMesures();

    delay(2000);
}
