#include <ESP8266WiFi.h>
#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>

#define Relay1 5  // D1 = GPIO5

// WiFi credentials
#define WLAN_SSID "<nama_wifi>" // ganti sesuai nama hospot atau wifi anda 
#define WLAN_PASS "<password_wifi>" // ganti sesuai password hospot atau wifi anda

// Adafruit IO credentials
#define AIO_SERVER "io.adafruit.com"
#define AIO_SERVERPORT 1883
#define AIO_USERNAME "<username_adafruit>" // ganti username berdasarkan key adafruit anda 
#define AIO_KEY "<key_adafruit>" // ganti berdasarkan key

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// Subscribe to the "project" feed
Adafruit_MQTT_Subscribe Light1_Subscribe = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/<nama_feed>"); // nama feed di adafruit 

void setup() {
  Serial.begin(115200);
  pinMode(Relay1, OUTPUT);
  digitalWrite(Relay1, LOW); // Lampu off saat awal

  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
  Serial.println(WiFi.localIP());

  mqtt.subscribe(&Light1_Subscribe);
}

void loop() {
  MQTT_connect();

  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqtt.readSubscription(5000))) {
    if (subscription == &Light1_Subscribe) {
      Serial.print("Received: ");
      Serial.println((char *)Light1_Subscribe.lastread);
      int state = atoi((char *)Light1_Subscribe.lastread);
      digitalWrite(Relay1, state);
    }
  }

  delay(10);
}

void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) return;

  Serial.print("Connecting to MQTT...");
  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    mqtt.disconnect();
    delay(5000);
    if (--retries == 0) {
      while (1); // stop looping
    }
  }
  Serial.println("MQTT Connected!");
}
