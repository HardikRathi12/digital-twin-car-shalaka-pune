#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>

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
CAN_device_t CAN_cfg;               
unsigned long previousMillis = 0;   
const int interval = 1000;          
const int rx_queue_size = 10; 

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
    // Set software serial baud to 115200;
     Serial.begin(115200);
         CAN_cfg.speed = CAN_SPEED_125KBPS;
         CAN_cfg.tx_pin_id = GPIO_NUM_5;
         CAN_cfg.rx_pin_id = GPIO_NUM_4;
         CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
        // Init CAN Module
         ESP32Can.CANInit();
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
   int c [5];
  int d =0;
  CAN_frame_t rx_frame;

  unsigned long currentMillis = millis();

  // Receive next CAN frame from queue
  if (xQueueReceive(CAN_cfg.rx_queue, &rx_frame, 3 * portTICK_PERIOD_MS) == pdTRUE) {

    if (rx_frame.FIR.B.FF == CAN_frame_std) {
      printf("New standard frame");
    }
    else {
      printf("New extended frame");
    }

    if (rx_frame.FIR.B.RTR == CAN_RTR) {
      printf(" RTR from 0x%08X, DLC %d\r\n", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
    }
    else {
      printf(" from 0x%08X, DLC %d, Data ", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
      for (int i = 0; i < 5; i++) {
        printf("0x%02X, ", rx_frame.data.u8[i]);
        c[i] = rx_frame.data.u8[i] - 48;
      }
      d = c[4] + 10*c[3] + 100*c[2] + 1000*c[1] + 10000*c[0] ;
      printf("\n");
      printf("value of d is %d", d);
      printf("\n");
    }
  }
  char msg1[6];
  itoa(d, msg1, 10);
  Serial.println(msg1);

  client.publish(topic, msg1);
  delay(2000);
 
    client.loop();   
}
