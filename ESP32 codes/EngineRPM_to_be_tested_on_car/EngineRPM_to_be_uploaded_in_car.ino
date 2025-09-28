// This examples queries the engine RPM (OBD-II PID 0x0c) once a seconds and
// prints the value to the serial monitor
//
#include <CAN.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>
#include <RTClib.h>

// Most cars support 11-bit adddress, others (like Honda),
// require 29-bit (extended) addressing, set the next line
// to true to use extended addressing
const bool useStandardAddressing = true;
const char* ssid = "ShalakaDevZone";                            //wifi id
const char* password = "HHK92HVK";                             //wifi password       
// MQTT Broker
const char *mqtt_broker = "broker.hivemq.com";                     //broker link
const char *topic = "car";                                         //topic to be subscribed
const char *subscriber = "hi123";                                  //subscriber can be anything random or car id
const char *mqtt_username = "shalaka";
const char *mqtt_password = "Shalaka@123";
const int mqtt_port = 1883;
CAN_device_t CAN_cfg;               
unsigned long previousMillis = 0;   
const int interval = 1000;          
const int rx_queue_size = 10; 

WiFiClient espClient;
PubSubClient client(espClient);

RTC_DS1307 rtc; 

void setup() {
  Serial.begin(115200);

  Serial.println("CAN OBD-II engine RPM");

  // start the CAN bus at 500 kbps
  if (!CAN.begin(500E3)) {   
    Serial.println("Starting CAN failed!");
    while (1);
  }

  // add filter to only receive the CAN bus ID's we care about
  if (useStandardAddressing) {
    CAN.filter(0x7e8);
  } else {
    CAN.filterExtended(0x18daf110);
  }
  WiFi.begin(ssid, password);                                  //check wifi connectivity
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.println("Connecting to WiFi..");
    }
    Serial.println("Connected to the Wi-Fi network");
    //connecting to a mqtt broker
    client.setServer(mqtt_broker, mqtt_port);                 //setting up MQTT plarform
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
    client.subscribe(topic);                                            // send a message if connected successfully
    client.publish(topic, "Hi, I'm ESP32 ^^");

    if (!rtc.begin())                                          // Initialize the RTC
  {                                        
    Serial.println("Couldn't find RTC");                     // Display Error message if RTC not found
    
    while (1);
  }
  if (!rtc.isrunning())                                      // Condition to check if the RTC is running
  {
    Serial.println("RTC is NOT running, setting the time!"); // If RTC not running, display Error mesage
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));          // Post power loss or change in device take time being read by RTC. After power ON take 
                                                             // time that RTC has read. Alternatively, set a specific date & time
                                                             // rtc.adjust(DateTime(2024, 6, 12, 15, 0, 0)); 
  }
}

void callback(char *topic, byte *payload, unsigned int length) {                   //used to know what message is being sent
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
  DateTime now = rtc.now();                                        //define RTC object
  int c[8];
  Serial.print(" Current Time: ");                                  //prit current time
  Serial.print(now.year(), DEC);                             
  Serial.print('/');
  Serial.print(now.month(), DEC);                          
  Serial.print('/');
  Serial.print(now.day(), DEC);                            
  Serial.print(" ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);                           
  Serial.print(':');
  Serial.print(now.second(), DEC);                        
  Serial.println();
  if (useStandardAddressing) {
    CAN.beginPacket(0x7df, 8);
  } else {
    CAN.beginExtendedPacket(0x18db33f1, 8);
  }
  CAN.write(0x02); // number of additional bytes
  CAN.write(0x01); // show current data
  CAN.write(0x0c); // engine RPM
  CAN.endPacket();

  // wait for response
  while (CAN.parsePacket() == 0 ||
         CAN.read() < 3 ||          // correct length
         CAN.read() != 0x41 ||      // correct mode
         CAN.read() != 0x0c);       // correct PID

  int rpm = ((CAN.read() * 256.0) + CAN.read()) / 4.0;
  c[0] = now.hour();                                             //store hour
  c[1] = now.minute();                                          //store minute
  c[2] = now.second();                                           //store second
  c[3] = now.day();                                               //store day
  c[4] = now.month();                                             //store month
  c[5] = now.year();                                              //store year
  Serial.print("Engine RPM = ");
  Serial.println(rpm);
  delay(1000);
  char time [23];
  sprintf(time, "%02d:%02d:%02d on %02d:%02d:%04d", c[0], c[1], c[2], c[3], c[4], c[5]);
  char msg1 [5];                                  //convert the digits of rpm into array of characters as mqtt platform only take characters
  itoa (rpm, msg1, 10);
  char msg [30];                                 //increase if you increase number of varibales.
  int j =0;
  for(j =0; j < 23; j++)                       //store time in the final message array that is to be sent
   {
   msg[j] = time[j];                            
   }
  msg[23] = ' ';                                     //a unit space between time and data
   j =0;
   for(j =0; j < 5; j++)                              
   {
   msg[j + 24] = msg[j];                          //store the value of rpm into message
   }
  client.publish(topic, msg);                    //publish the message on the topic
  delay(2000);                                  
  client.loop(); 
}

