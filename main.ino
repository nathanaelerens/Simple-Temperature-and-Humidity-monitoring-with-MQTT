#include <DHT.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#define dhtpin 14
#define dhttype DHT22

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqttServer = "broker.hivemq.com";
const char* temp_topic = "nathan/temp";
const char* humid_topic = "nathan/humid";
const char* ClientId = "ESP32-Wokwi";
float temp, humid;
DHT dht(dhtpin, dhttype);
WiFiClient esp32client;
PubSubClient client(esp32client);

// LCD dengan alamat 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- WIFI ----------------
void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// ---------------- MQTT ----------------
void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
  if (client.connect(ClientId)) {
    Serial.println("Connected to MQTT");
  } else {
    Serial.print("Failed, rc=");
    Serial.print(client.state());
    Serial.println(" — retry in 5 seconds");
    delay(5000);
      }
    }
  }


void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();
  setup_wifi();
  client.setServer(mqttServer, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  humid = dht.readHumidity();
  temp = dht.readTemperature();
  if (isnan(humid) || isnan(temp)) {
    Serial.println("Error membaca sensor DHT!");
  return;
    }
// ---------------- CLASSIFICATION ----------------
  String tempStatus;
  if (temp < 20) tempStatus = "Cold";
  else if (temp <= 30) tempStatus = "Normal";
  else tempStatus = "Hot";
  String humidStatus;
  if (humid < 40) humidStatus = "Dry";
  else if (humid <= 70) humidStatus = "Comfort";
  else humidStatus = "Humid";
// ---------------- MQTT PUBLISH ----------------
  char tempStr[10];
  char humidStr[10];
  dtostrf(temp, 2, 2, tempStr);
  dtostrf(humid, 2, 2, humidStr);
  client.publish(temp_topic, tempStr);
  client.publish(humid_topic, humidStr);
  Serial.print("Temp: ");
  Serial.print(tempStr);
  Serial.print(" | Humid: ");
  Serial.println(humidStr);
// ---------------- LCD DISPLAY ----------------
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempStr);
  lcd.print("C ");
  lcd.print(tempStatus);
  lcd.setCursor(0, 1);
  lcd.print("H:");
  lcd.print(humidStr);
  lcd.print("% ");
  lcd.print(humidStatus);
  delay(5000);
}

