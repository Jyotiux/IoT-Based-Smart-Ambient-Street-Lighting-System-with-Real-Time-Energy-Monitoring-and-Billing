#include <WiFi.h>
#include <PubSubClient.h>

// ========== LDR & LED PINS ==========
#define LDR_PIN 34

#define LED1_PIN 4
#define LED2_PIN 14
#define LED3_PIN 27
#define LED4_PIN 26

// ========== WiFi Credentials ==========
const char* ssid = "desktop13";
const char* password = "123456789";

// ========== MQTT Broker ==========
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* mqtt_username = "admin";
const char* mqtt_password = "public";

// ========== MQTT Topics ==========
const char* mqtt_topic_ldr = "JK/Sensors/LDR";
const char* mqtt_topic_leds = "JK/Sensors/LEDs";
const char* mqtt_topic_condition = "JK/Sensors/Condition";

WiFiClient espClient;
PubSubClient client(espClient);

// ========== WiFi Setup ==========
void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

// ========== MQTT Reconnect ==========
void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("ESP32_LDR", mqtt_username, mqtt_password)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  pinMode(LED4_PIN, OUTPUT);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  int ldrValue = analogRead(LDR_PIN);
  int ledCount = 0;
  const char* condition;

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // ===== CASE 1: Very Bright (0–1000) =====
  if (ldrValue <= 1000) {
    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    digitalWrite(LED3_PIN, LOW);
    digitalWrite(LED4_PIN, LOW);

    ledCount = 0;
    condition = "Very Bright";
  }
  // ===== CASE 2: Medium Light (1001–4000) =====
  else if (ldrValue <= 4000) {
    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, HIGH);
    digitalWrite(LED3_PIN, LOW);
    digitalWrite(LED4_PIN, HIGH);

    ledCount = 2;
    condition = "Medium Light";
  }
  // ===== CASE 3: Very Dark (>4000) =====
  else {
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, HIGH);
    digitalWrite(LED3_PIN, HIGH);
    digitalWrite(LED4_PIN, HIGH);

    ledCount = 4;
    condition = "Very Dark";
  }

  // ===== Publish MQTT Data =====
  char ldrMsg[8];
  itoa(ldrValue, ldrMsg, 10);

  char ledMsg[4];
  itoa(ledCount, ledMsg, 10);

  client.publish(mqtt_topic_ldr, ldrMsg);
  client.publish(mqtt_topic_leds, ledMsg);
  client.publish(mqtt_topic_condition, condition);

  Serial.print("Published LDR: ");
  Serial.println(ldrMsg);
  Serial.print("LEDs ON: ");
  Serial.println(ledMsg);
  Serial.print("Condition: ");
  Serial.println(condition);

  delay(1000);
}
