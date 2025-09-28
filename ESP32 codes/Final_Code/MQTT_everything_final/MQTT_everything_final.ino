#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>

// WiFi
const char* ssid = "ShalakaDevZone";                 //wifi ID
const char* password = "HHK92HVK";                   //wifi password       
// MQTT Broker
const char *mqtt_broker = "broker.hivemq.com";        //broker link
const char *topic = "car";                             //topic on whch data has to be published
const char *subscriber = "hi123";                       //can be ramdom or car id if wanted
const char *mqtt_username = "shalaka";
const char *mqtt_password = "Shalaka@123";
const int mqtt_port = 1883;
CAN_device_t CAN_cfg;                           //define CAN object         
const int rx_queue_size = 10; 

WiFiClient espClient;                            //define wifi client
PubSubClient client(espClient);

void setup() {
    // Set software serial baud to 115200;
     Serial.begin(115200);
         CAN_cfg.speed = CAN_SPEED_125KBPS;                        //settting up can communication
         CAN_cfg.tx_pin_id = GPIO_NUM_5;                                   
         CAN_cfg.rx_pin_id = GPIO_NUM_4;
         CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
        // Init CAN Module
         ESP32Can.CANInit();
    // Connecting to a WiFi network
    WiFi.begin(ssid, password);                                 //setting up wifi
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.println("Connecting to WiFi..");
    }
    Serial.println("Connected to the Wi-Fi network");
    //connecting to a mqtt broker
    client.setServer(mqtt_broker, mqtt_port);                 //setting up and connecting to MQTT broker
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
    client.subscribe(topic);                         // sending data if the car is subscribed successfully 

    client.publish(topic, "Hi, I'm ESP32 ^^");
}

void callback(char *topic, byte *payload, unsigned int length) {       //this function lets us know what message is sent to mqtt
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
  int c [7];                               //keep 1 extra,i.e., since we are getting 6 bytes, 7th should be empty to mark end of array
  int d1, d2, d3;
  int t [9];                               // same as c
  int d =0;
  CAN_frame_t rx_frame;                          //start can receive frame

  // Receive next CAN frame from queue
  if (xQueueReceive(CAN_cfg.rx_queue, &rx_frame, 3 * portTICK_PERIOD_MS) == pdTRUE) {
   if(rx_frame.MsgID == 1)             //check if the frame we are receiving is data frame as datat is stored likewise
    {
    if (rx_frame.FIR.B.FF == CAN_frame_std) {
      printf("New standard data frame");
    }
    else {
      printf("New extended frame");
    }

    if (rx_frame.FIR.B.RTR == CAN_RTR) {
      printf(" RTR from 0x%08X, DLC %d\r\n", rx_frame.MsgID,  rx_frame.FIR.B.DLC);  //print frame info
    }
    else {
      printf(" from 0x%08X, DLC %d, Data ", rx_frame.MsgID,  rx_frame.FIR.B.DLC);   //print frame data recived
      for (int i = 0; i < 7; i++) {
      printf("0x%02X, ", rx_frame.data.u8[i]);     
        // c[i] = rx_frame.data.u8[i] - 48;
        c[i] = rx_frame.data.u8[i];
      }
      d1 = c[0] +c[1]*256;                  //combine lower byte and higher byte again to recive orignal value
      d2 = c[2] +c[3]*256;                  //combine lower byte and higher byte again to recive orignal value
      d3 = c[4] +c[5]*256;                 //combine lower byte and higher byte again to recive orignal value

      printf("\n");
      printf("value of d1 is %d" ,d1);             //print the data received
      printf("\n");
       printf("value of d2 is %d" ,d2);
      printf("\n");
       printf("value of d3 is %d" ,d3);
      printf("\n");
    }
   }
    if(rx_frame.MsgID == 2){            //check if the frame beeing recived had if 2 which represents that the data being sent has time parameters
   if (rx_frame.FIR.B.FF == CAN_frame_std) 
    {
      printf("\n New standard time frame");
    }
    else {
      printf("New extended frame");
    }

    if (rx_frame.FIR.B.RTR == CAN_RTR) {
      printf(" RTR from 0x%08X, DLC %d\r\n", rx_frame.MsgID,  rx_frame.FIR.B.DLC);     //print frame information
    }
    else {
      printf(" from 0x%08X, DLC %d, Data ", rx_frame.MsgID,  rx_frame.FIR.B.DLC);
      for (int i = 0; i < 7; i++) {
        printf("0x%02X, ", rx_frame.data.u8[i]);                                   //print data recived in hexadecimal format
        t[i] = rx_frame.data.u8[i] ;
      }
      t[7] = t[5] + t[6]*256;                                                         //combine lower byte and higher byte of the year to receive data
     }
    }
  }
  int oldt ;                                //this is done because if we don't receive data, it will continue to print old data
  if (t[7] < 2099 && t[7] > 2000)
  {oldt = t[7];}
  else{
    t[7] = oldt;}
  Serial.print(" Date: ");                           
  Serial.print(t[0]);                             //Prints  date  received
  Serial.print('/');
  Serial.print(t[1]);                             // Print month received
  Serial.print('/');
  Serial.print(t[7]);                            // Print year received
  Serial.print(" Current Time: ");                           
  Serial.print(t[2]);                             // Print Hour received
  Serial.print(':');
  Serial.print(t[3]);                           // Print Minute received
  Serial.print(':');
  Serial.print(t[4]);                           // Print Second received
  Serial.println();
  delay(2000);

  int s1 = size(d1);                           //use size function to know number of digit in the data that is to be transmitted
  int s2 = size(d2);
  int s3 = size(d3);
  char msg[50], msg1[6], msg2[6], msg3[6];
  itoa(d1, msg1, 10);                   //convert int to char
  itoa(d2, msg2, 10);                   //convert int to char 
  itoa(d3, msg3, 10);                   //convert int to char
  int j =0;
  for(j =0; j < s1; j++)                      // store it in msg that has to be published in form of Jason packet
   {                                           //size is used to know the number of times this loop has to be initiated
   msg[j] = msg1[j];                            //store first value
   }
   msg[s1] = ',';                               //comma to know the end of that value
   delay(500);
   j =0;
   for(j =0; j < s2; j++)                       //size is used to know the number of times this loop has to be initiated
   {
   msg[j +s1+1] = msg2[j];                     //store second value after enough spacing 
   }                                           // do not put extra space as it will be filled with default array value which marks the end of the array
   msg[s1+s2+1] = ',';                         //comma to know the end of value
   delay(500);
   j =0;
   for(j =0; j < s3; j++)                      //size is used to know the number of times this loop has to be initiated
   {
   msg[j + s1 +s2+2] = msg3[j];                //store third value after proper spacing
   }
  delay(500);
  msg[s1+s2+s3+2] = ' ';
  int r = s1 + s2 +s3 - 2;                   //defining new variable to decrease size of code 
  char time [23];
  sprintf(time, "%02d:%02d:%02d on %02d:%02d:%04d", t[2], t[3], t[4], t[0], t[1], t[7]);   //convert time from int to char array
  msg[r+5] =',';                                 //comma after end of all data            the above method cannot be used for msg as msg size is not defined

  j =0;
   for(j =0; j < 23; j++)                                   //store time in msg
   {
   msg[j + r +6] = time[j];
   }

  client.publish(topic, msg);                       //publish data on topic
  delay(2000);
 
    client.loop();   
}

int size(int num)               //size function is used to know the size of data as we need the number of digits that are present in data
{int s = 5;                     //with this size we define the number of repetition of for loop (default size is five)
 if(num > 999 && num < 10000)
 { s= 4;}
 if(num > 99 && num < 1000 )
 {s =3;}
 if(num < 100 && num > 9)
 {s=2;}
 if(num < 10)
 {s=1;}
 return s;  // return the size 
}