#include <WiFi.h> //
#include <DNSServer.h> //
#include <ESPAsyncWebServer.h> //
#include <HTTPClient.h> //
#include <ArduinoJson.h> //
#include <Wire.h> //
#include <Adafruit_BMP085.h> //
#include <Preferences.h> //
#include <ESPmDNS.h>

// --- CONFIGURACIÓN DE HARDWARE ---
#define PIN_RESET 18    // Pin para borrar credenciales
#define MQ7_PIN 35 
#define MQ135_PIN 34 
#define LED_PIN 19 

// --- OBJETOS ---
AsyncWebServer server(80);
DNSServer dnsServer;
Preferences prefs;
Adafruit_BMP085 bmp;

// --- VARIABLES GLOBALES ---
struct Config {
  String ssid;
  String password;
  String serverUrl; // Puede ser IP o .local
  String apiKey;
  String sensorId;
} userConfig;

bool modoConfig = false;
unsigned long ultimoEnvio = 0;
const unsigned long intervaloEnvio = 10000; // 5 min

// --- PROTOTIPOS ---
void setupCaptivePortal();
void cargarConfig();
void borrarConfig();
void ejecutarCicloLecturaEnvio();

void setup() {
  Serial.begin(115200);
  pinMode(PIN_RESET, INPUT_PULLDOWN); 
  pinMode(LED_PIN, OUTPUT);

  // 1. Verificar Higiene de Configuración (Pin 18)
  if (digitalRead(PIN_RESET) == HIGH) {
    Serial.println("!!! PIN 18 ACTIVO: Borrando configuración...");
    borrarConfig();
    // Flash rápido de aviso
    for(int i=0; i<10; i++){ digitalWrite(LED_PIN, !digitalRead(LED_PIN)); delay(100); }
  }

  // 2. Cargar parámetros de la memoria NVS
  cargarConfig();

  // 3. Decidir si entrar en Modo Configuración o Modo Normal
  if (userConfig.ssid == "" || digitalRead(PIN_RESET) == HIGH) {
    modoConfig = true;
    setupCaptivePortal();
  } else {
    Serial.println("Iniciando conexión a: " + userConfig.ssid);
    WiFi.begin(userConfig.ssid.c_str(), userConfig.password.c_str());
  }

  // Inicializar Sensores (BMP180)
  if (!bmp.begin()) Serial.println("✗ Error BMP180");
  analogSetAttenuation(ADC_11db);
}

void loop() {
  if (modoConfig) {
    dnsServer.processNextRequest();
    return; // No hace nada más si está configurando
  }

  // Reconexión automática
  if (WiFi.status() != WL_CONNECTED && millis() > 10000) {
    static unsigned long ultimaReconexion = 0;
    if(millis() - ultimaReconexion > 30000) {
      Serial.println("Intentando reconectar WiFi...");
      WiFi.begin(userConfig.ssid.c_str(), userConfig.password.c_str());
      ultimaReconexion = millis();
    }
  }

  // Lógica de envío
  unsigned long ahora = millis();
  if (ahora - ultimoEnvio >= intervaloEnvio && WiFi.status() == WL_CONNECTED) {
    ejecutarCicloLecturaEnvio();
    ultimoEnvio = ahora;
  }
}

// --- FUNCIONES DE MEMORIA (NVS) ---
void cargarConfig() {
  prefs.begin("iot-config", true);
  userConfig.ssid = prefs.getString("ssid", "");
  userConfig.password = prefs.getString("pass", "");
  userConfig.serverUrl = prefs.getString("server", "http://192.168.100.24:8000/api/sensor-data");
  userConfig.apiKey = prefs.getString("api", "");
  userConfig.sensorId = prefs.getString("id", "N-3T");
  prefs.end();
}

void borrarConfig() {
  prefs.begin("iot-config", false);
  prefs.clear();
  prefs.end();
}

// --- CAPTIVE PORTAL ---
void setupCaptivePortal() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP("CONFIG_SENSOR_ESP32");
  dnsServer.start(53, "*", WiFi.softAPIP());

  Serial.println("Portal de configuración activo: CONFIG_SENSOR_ESP32");

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = "<html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
    html += "<style>body{font-family:sans-serif; padding:20px;} input{display:block; width:100%; margin:10px 0; padding:10px;}</style></head><body>";
    html += "<h2>Configuración de Sensor</h2><form action='/save' method='POST'>";
    html += "SSID WiFi: <input name='ssid' placeholder='Nombre de red'>";
    html += "Password: <input name='pass' type='password'>";
    html += "Servidor (IP o .local): <input name='server' value='192.168.100.24:8000'>";
    html += "Sensor ID (SupaBase): <input name='id' placeholder='Ej: N-3T'>";
    html += "API Key: <input name='api'>";
    html += "<input type='submit' value='Guardar y Reiniciar' style='background:#07c; color:white; border:none;'>";
    html += "</form></body></html>";
    request->send(200, "text/html", html);
  });

  server.on("/save", HTTP_POST, [](AsyncWebServerRequest *request){
    prefs.begin("iot-config", false);
    if(request->hasParam("ssid", true)) prefs.putString("ssid", request->getParam("ssid", true)->value());
    if(request->hasParam("pass", true)) prefs.putString("pass", request->getParam("pass", true)->value());
    if(request->hasParam("server", true)) prefs.putString("server", request->getParam("server", true)->value());
    if(request->hasParam("id", true)) prefs.putString("id", request->getParam("id", true)->value());
    if(request->hasParam("api", true)) prefs.putString("api", request->getParam("api", true)->value());
    prefs.end();
    
    request->send(200, "text/plain", "Configuracion guardada. Reiniciando...");
    delay(2000);
    ESP.restart();
  });

  server.begin();
}

// --- LÓGICA DE SENSORES Y ENVÍO ---
void ejecutarCicloLecturaEnvio() {
  digitalWrite(LED_PIN, HIGH);
  
  // Lecturas
  float t_int = temperatureRead();
  float t_bmp = bmp.readTemperature();
  float pres = bmp.readPressure() / 100.0F;
  float alt = bmp.readAltitude();
  int co = analogRead(MQ7_PIN);
  int co2 = analogRead(MQ135_PIN);

  // Preparar URL (Soporte mDNS simplificado)
  // Si no empieza con http, lo agregamos
  String finalUrl = userConfig.serverUrl;
  if(!finalUrl.startsWith("http")) finalUrl = "http://" + finalUrl;
  if(!finalUrl.endsWith("/api/sensor-data")) finalUrl += "/api/sensor-data";

  HTTPClient http;
  http.begin(finalUrl);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-API-KEY", userConfig.apiKey);

  JsonDocument doc;
  doc["sensor_id"] = userConfig.sensorId;
  doc["t_int"] = t_int;
  doc["pres"] = pres;
  doc["t_bmp"] = t_bmp;
  doc["alt"] = alt;
  doc["co"] = co;
  doc["co2"] = co2;

  String jsonStr;
  serializeJson(doc, jsonStr);
  
  int res = http.POST(jsonStr);
  Serial.printf("Envio a %s -> Status: %d\n", finalUrl.c_str(), res);
  
  http.end();
  digitalWrite(LED_PIN, LOW);
}
