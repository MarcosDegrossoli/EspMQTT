#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// --- Configurações de Rede e Broker ---
const char* ssid = "SuaRedeWiFi";
const char* password = "SenhaDeSuaRede";
const char* mqtt_server = "192.168.15.11"; // Ex: 192.168.1.100

// --- Configurações do Sensor ---
#define DHTPIN 4          // Pino digital onde o DATA do DHT11 está ligado
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  // Conecta no WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Conectado!");

  // Configura o Broker MQTT
  client.setServer(mqtt_server, 1883);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Tentando conectar ao MQTT...");
    // Tenta conectar (Insira usuário e senha se o seu broker exigir)
    if (client.connect("ESP32_Marcos")) { 
      Serial.println("Conectado!");
    } else {
      Serial.print("Falha, rc=");
      Serial.print(client.state());
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

// Lê temperatura e umidade
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  // Verifica se a leitura falhou (NaN = Not a Number)
  if (isnan(t) || isnan(h)) {
    Serial.println("Falha ao ler o sensor DHT!");
    return;
  }

  // Prepara as Strings para o MQTT
  char tempString[8];
  char humString[8];
  dtostrf(t, 1, 2, tempString);
  dtostrf(h, 1, 2, humString);

  // Publica nos tópicos
  client.publish("tu/temperatura", tempString);
  client.publish("tu/umidade", humString);

  // Log no monitor serial para você conferir
  Serial.print("Temp: "); Serial.print(tempString);
  Serial.print(" | Umid: "); Serial.println(humString);

  delay(10000);
}
