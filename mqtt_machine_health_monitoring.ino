
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <math.h>

const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

#define DHTPIN 4
#define DHTTYPE DHT22
#define LED_PIN 2
#define BUZZER_PIN 5

const float TEMP_THRESHOLD = 35.0;
const float VIBRATION_THRESHOLD = 12.0;

DHT dht(DHTPIN, DHTTYPE);
Adafruit_MPU6050 mpu;


void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");

    if (client.connect("ESP32_MachineHealth_4721")) {
      Serial.println("Connected to HiveMQ!");
    } else {
      Serial.print("Failed, state = ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  
  WiFi.begin("Wokwi-GUEST", "", 6);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());

 
  client.setServer(mqtt_server, 1883);
  Serial.println("MQTT Server Configured!");


  dht.begin();

  Wire.begin(21, 22);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) {
      delay(10);
    }
  }

  Serial.println("Machine Health Monitoring Started!");
}

void loop() {
  // MQTT Connection
  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  delay(2000);


  float temp = dht.readTemperature();

 
  sensors_event_t a, g, temp_mpu;
  mpu.getEvent(&a, &g, &temp_mpu);

  if (isnan(temp)) {
    Serial.println("DHT22 reading failed!");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.println(" °C");
  }


  Serial.print("Acceleration X: ");
  Serial.println(a.acceleration.x);

  Serial.print("Acceleration Y: ");
  Serial.println(a.acceleration.y);

  Serial.print("Acceleration Z: ");
  Serial.println(a.acceleration.z);


  float totalAcceleration = sqrt(
    a.acceleration.x * a.acceleration.x +
    a.acceleration.y * a.acceleration.y +
    a.acceleration.z * a.acceleration.z
  );

  Serial.print("Total Acceleration: ");
  Serial.println(totalAcceleration);

  
  String topic = "ece2027/machinehealth/data";

  String payload = "{\"temperature\":";
  payload += isnan(temp) ? "null" : String(temp);
  payload += ",\"acceleration\":";
  payload += String(totalAcceleration);
  payload += "}";

  if (client.publish(topic.c_str(), payload.c_str())) {
    Serial.println("MQTT Data Published Successfully!");
  } else {
    Serial.println("MQTT Publish Failed!");
  }

  
  bool temperatureAlert =
    !isnan(temp) && temp > TEMP_THRESHOLD;

  bool vibrationAlert =
    totalAcceleration > VIBRATION_THRESHOLD;

  if (temperatureAlert || vibrationAlert) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 2000);

    Serial.println(
      "WARNING: Machine Abnormal Condition Detected!"
    );
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    Serial.println("Machine Condition: NORMAL");
  }

  Serial.println("-----------------------------");
}
