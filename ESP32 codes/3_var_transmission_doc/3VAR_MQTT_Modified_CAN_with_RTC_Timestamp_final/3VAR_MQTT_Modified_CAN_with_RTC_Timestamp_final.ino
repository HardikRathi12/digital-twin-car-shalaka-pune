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

int c [7]; //keep 1 extra
int d1, d2, d3;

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
   int c [7]; //keep 1 extra
  int d1, d2, d3;
  int t [9];
  int d =0;
  CAN_frame_t rx_frame;

  unsigned long currentMillis = millis();

  // Receive next CAN frame from queue
  if (xQueueReceive(CAN_cfg.rx_queue, &rx_frame, 3 * portTICK_PERIOD_MS) == pdTRUE) {
   if(rx_frame.MsgID == 1)
    {
    if (rx_frame.FIR.B.FF == CAN_frame_std) {
      printf("New standard data frame");
    }
    else {
      printf("New extended frame");
    }

    if (rx_frame.FIR.B.RTR == CAN_RTR) {
      printf(" RTR from 0x%08X, DLC %d\r\n", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
    }
    else {
      printf(" from 0x%08X, DLC %d, Data ", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
      for (int i = 0; i < 7; i++) {
      printf("0x%02X, ", rx_frame.data.u8[i]);     
        // c[i] = rx_frame.data.u8[i] - 48;
        c[i] = rx_frame.data.u8[i];
      }
      d1 = c[0] +c[1]*256;
      d2 = c[2] +c[3]*256;
      d3 = c[4] +c[5]*256;      
     // d = c[4] + 10*c[3] + 100*c[2] + 1000*c[1] + 10000*c[0] ;
      printf("\n");
      printf("value of d1 is %d" ,d1);
      printf("\n");
       printf("value of d2 is %d" ,d2);
      printf("\n");
       printf("value of d3 is %d" ,d3);
      printf("\n");
    }
   }
    if(rx_frame.MsgID == 2){
   if (rx_frame.FIR.B.FF == CAN_frame_std) 
    {
      printf("\n New standard time frame");
    }
    else {
      printf("New extended frame");
    }

    if (rx_frame.FIR.B.RTR == CAN_RTR) {
      printf(" RTR from 0x%08X, DLC %d\r\n", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
    }
    else {
      printf(" from 0x%08X, DLC %d, Data ", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
      for (int i = 0; i < 7; i++) {
        printf("0x%02X, ", rx_frame.data.u8[i]);
        t[i] = rx_frame.data.u8[i] ;
      }
      t[7] = t[5] + t[6]*256;
     }
    }
  }
  int oldt ; 
  if (t[7] < 2099 && t[7] > 2000)
  {oldt = t[7];}
  else{
    t[7] = oldt;}
  Serial.print(" Date: ");                           
  Serial.print(t[0]);                             //Prints current date
  Serial.print('/');
  Serial.print(t[1]);                            // Print current Month
  Serial.print('/');
  Serial.print(t[7]);                              // Print current year
  Serial.print(" Current Time: ");                           
  Serial.print(t[2]);                             // Print currrent Hour
  Serial.print(':');
  Serial.print(t[3]);                           // Print current Minute
  Serial.print(':');
  Serial.print(t[4]);                           // Print current Second
  Serial.println();
  delay(2000);

  int s1 = size(d1);
  int s2 = size(d2);
  int s3 = size(d3);
  char msg[50], msg1[6], msg2[6], msg3[6];
  itoa(d1, msg1, 10);
  itoa(d2, msg2, 10);
  itoa(d3, msg3, 10);
  int j =0;
  for(j =0; j < s1; j++)
   {
   msg[j] = msg1[j];
   }
   msg[s1] = ',';
   delay(500);
   j =0;
   for(j =0; j < s2; j++)
   {
   msg[j +s1+1] = msg2[j];
   }
   msg[s1+s2+1] = ',';
   delay(500);
   j =0;
   for(j =0; j < s3; j++)
   {
   msg[j + s1 +s2+2] = msg3[j];
   }
  delay(500);
  msg[s1+s2+s3+2] = ' ';
  int r = s1 + s2 +s3 - 2; 
  char time [23];
  sprintf(time, "%02d:%02d:%02d on %02d:%02d:%04d", t[2], t[3], t[4], t[0], t[1], t[7]);
  msg[r+5] =',';
 /* msg[r+1] = 'I';
  msg[r+2] = 'M';
  msg[r+3] = 'E';
  msg[r+4] = ':';
  msg[r+5] = ' ';*/

  j =0;
   for(j =0; j < 23; j++)
   {
   msg[j + r +6] = time[j];
   }

  client.publish(topic, msg);
  delay(2000);
 
    client.loop();   
}

int size(int num)
{int s = 5;
 if(num > 999 && num < 10000)
 { s= 4;}
 if(num > 99 && num < 1000 )
 {s =3;}
 if(num < 100 && num > 9)
 {s=2;}
 if(num < 10)
 {s=1;}
 return s;
}