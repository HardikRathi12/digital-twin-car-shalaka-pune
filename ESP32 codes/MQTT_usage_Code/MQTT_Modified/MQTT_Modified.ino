#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>


// WiFi
const char* ssid = "ShalakaDevZone";
const char* password = "HHK92HVK";                                   
// MQTT Broker
const char *mqtt_broker = "broker.hivemq.com";
const char *topic = "car";
const char *subscriber = "hi123";
const char *mqtt_username = "shalaka";
const char *mqtt_password = "Shalaka@123";
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
    // Set software serial baud to 115200;
    Serial.begin(115200);
    // Connecting to a WiFi network
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.println("Connecting to WiFi..");
    }
    Serial.println("Connected to the Wi-Fi network");
    //connecting to a mqtt broker
    client.setServer(mqtt_broker, mqtt_port);
    client.setCallback(callback);
    while (!client.connected()) {
        String client_id = "esp32-client-";
        client_id += String(WiFi.macAddress());
        Serial.printf("The client %s connects to the public MQTT broker\n", client_id.c_str());
        if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
            Serial.println("Public EMQX MQTT broker connected");
        } else {
            Serial.print("failed with state ");
            Serial.print(client.state());
            delay(2000);
        }
    }
    // Publish and subscribe
    client.subscribe(topic);
    client.publish(topic, "Hi, I'm ESP32 ^^");
}

void callback(char *topic, byte *payload, unsigned int length) {
    Serial.print("Message arrived in topic: ");
    Serial.println(topic);
    Serial.print("Message:");
    for (int i = 0; i < length; i++) {
        Serial.print((char) payload[i]);
    }
    Serial.println();
    Serial.println("-----------------------");
}

void loop() {
  int minValue = 0;    // Minimum value of the range
  int maxValue = 99;  // Maximum value of the range
  char msg[20] = {'{','1', '}',',', '{','2','}', ',' ,'{', '3' ,'}'};
 /* // Generate a random integer between minValue (inclusive) and maxValue (exclusive)
  int Value1 = random(minValue, maxValue);
  char msg1[2];
  itoa(Value1, msg1, 2);

  int Value2 = random(minValue, maxValue);
  char msg2[2];
  itoa(Value2, msg2, 2);

  int Value3 = random(minValue, maxValue);
  char msg3[2];
  itoa(Value3, msg3, 2);*/

  client.publish(topic, msg);
  delay(5000);
 
    client.loop();   
}
