/*
 * OpenLab Air Monitor
 * ESP32 #2 - Serveur Web
 *
 * Fonctionnalités :
 * - Réception des mesures envoyées par l'ESP32 capteur
 * - Stockage des dernières valeurs reçues
 * - Affichage des mesures sur une page web
 */

/*
 * Evolutions possibles :
 *
 * - Historique des mesures
 * - Graphiques (Chart.js)
 * - Intégration de l'API Weatherstack
 * - Conseils d'aération
 * - Notifications e-mail
 * - Stockage persistant des mesures
 */

#include <WiFi.h>
#include <WebServer.h>

// Identifiants du réseau Wi-Fi
const char* ssid = "ssid"; // à modifier
const char* password = "password"; // à modifier

// Serveur HTTP sur le port 80
WebServer server(80);

// Dernières mesures reçues depuis l'ESP32 capteur
float temperature = 0;
float humidity = 0;
float pressure = 0;
float gas = 0;


void handleRoot()
{
/*
 * Génère la page web affichant les dernières mesures.
 * La page est actualisée automatiquement toutes les 5 secondes.
 */

  String page = "";

  page += "<html>";
  page += "<head>";
  page += "<meta http-equiv='refresh' content='5'>";
  page += "<title>OpenLab Air Monitor</title>";
  page += "</head>";

  page += "<body>";
  page += "<h1>OpenLab Air Monitor</h1>";

  page += "<p>Temperature : ";
  page += String(temperature);
  page += " &deg;C</p>";

  page += "<p>Humidite : ";
  page += String(humidity);
  page += " %</p>";

  page += "<p>Pression : ";
  page += String(pressure);
  page += " hPa</p>";

  page += "<p>Gaz : ";
  page += String(gas);
  page += " Ohm</p>";

  page += "</body></html>";

  server.send(200, "text/html", page);
}


void handleUpdate()
{
/*
 * Reçoit les mesures envoyées par la station de mesure
 * via une requête HTTP.
 */

  // Mise à jour des valeurs reçues
  if(server.hasArg("temp"))
    temperature = server.arg("temp").toFloat();

  if(server.hasArg("hum"))
    humidity = server.arg("hum").toFloat();

  if(server.hasArg("press"))
    pressure = server.arg("press").toFloat();

  if(server.hasArg("gas"))
    gas = server.arg("gas").toFloat();

  Serial.println("Nouvelle mesure reçue");

  Serial.print("Température : ");
  Serial.println(temperature);

  server.send(200, "text/plain", "OK");
}


void setup()
{
/*
 * Initialisation :
 * - connexion au Wi-Fi
 * - affichage de l'adresse IP
 * - configuration des routes du serveur
 */

  Serial.begin(115200);

  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connecte");

  Serial.print("IP : ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);

  server.on("/update", handleUpdate);

  server.begin();

  Serial.println("Serveur demarre");
}

void loop()
{
/*
 * Traitement des requêtes HTTP
 */  

  server.handleClient();
}

