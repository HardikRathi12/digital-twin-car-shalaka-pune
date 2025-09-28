#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>
#include <WiFi.h>
#include <RTClib.h>

RTC_DS1307 rtc;                                            // Create an RTC object
CAN_device_t CAN_cfg;                                      // CAN Config
const int rx_queue_size = 10;                              // Receive Queue size
const char* ssid = "ShalakaDevZone";                       //wifi id
const char* password = "HHK92HVK";                         //wifi password
WiFiServer server(80);                                      // Listen on port 80

  int d1, d2, d3; //must be global or as new loop starts we will loose this values
  int t[7];     //variables to store time

void setup() {
  Serial.begin(115200);
  Serial.println("Basic Demo - ESP32-Arduino-CAN");                         //setting up CAN communication
  CAN_cfg.speed = CAN_SPEED_125KBPS;    //fixed set-up pins
  CAN_cfg.tx_pin_id = GPIO_NUM_5;
  CAN_cfg.rx_pin_id = GPIO_NUM_4;
  CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
  // Init CAN Module
  ESP32Can.CANInit();
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {        //checking wifi connections
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin(); // Start the TCP server
  Serial.println("TCP server started");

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
                                                             // the time must be adjusted every few days as it can get delayed due to wakening of battery.
  }
}

void loop() {
 DateTime now = rtc.now();                                  //create RTC object

  Serial.print("Current Time: ");                          //printing current date and time
  Serial.print(now.year(), DEC);                           //printing year
  Serial.print('/');
  Serial.print(now.month(), DEC);                          //printing month
  Serial.print('/');
  Serial.print(now.day(), DEC);                            //printing day
  Serial.print(" ");
  Serial.print(now.hour(), DEC);                          //printing hour
  Serial.print(':');
  Serial.print(now.minute(), DEC);                        //printing minute
  Serial.print(':');
  Serial.print(now.second(), DEC);                        //printing second
  Serial.println();      
  delay(2000);             
  WiFiClient pyclient = server.available();                           //create a wifi client to receive wifi data
   char c[17] ; 
   // **always keep i and c[i] one more than required sa last byte is usually "\" to indicate end
   int i =0;
   
  if (pyclient) {                                                  //if data is available then start the loop
    String currentLine = "";
    while (pyclient.connected()) {
      if (pyclient.available()) {
        while(i<16)           //keep 1 extra
        {  
          c[i] = pyclient.read();                                                   
          Serial.write(c[i]);  // Output the data to the Serial monitor
          if(c[i]<60)                     
          {c[i] = c[i] -48;}                   // if it is a number then it is stored in it's ascii value so we subtract 48 (ascii of 0) to get orignal value
          else{c[i] = c[i] - 55;}              // if it is a alphabet then we subtract 55 (ascii of A is -65 + 10 i.e., hexadecimal of A) to get the value
          i++;}
          pyclient.println("Message received");
          currentLine = "";
      }
    } 
    pyclient.stop();           //end of data collection set
    printf("\n");

  }
 // if (c[1] = 4){ 
    if (c[4] == 0 && c[5] == 12)                            //check if it's engine rpm and then apply formula likewise
    { d1 = ((c[6]*16+c[7])*256 + c[8]*16 + c[9])/4;}         
 // }

 // if ( c[1] =3){
    if (c[4] == 0 && c[5] == 13)           // check for vehicle speed and apply respective formula
    { d2 = c[6]*16 + c[7];}
    if (c[4] == 0 && c[5] == 5)                //check for engine coolant temperature and apply respective formula
    { d3 = c[6]*16 + c[7] - 40;}
    
 //   }
    t[0] = now.second();           //store time and date parameters at time of data collection 
    t[1] = now.minute();
    t[2] = now.hour();
    t[3] = now.day();
    t[4] = now.month();
    t[5] = now.year();
     //d1 = c[4] + 10*c[3] + 100*c[2] + 1000*c[1] + 10000*c[0] ;          used in earlier models not necessary now
     //d2 = c[10] + 10*c[9] + 100*c[8] + 1000*c[7] + 10000*c[6] ;
     //d3 = c[16] + 10*c[15] + 100*c[14] + 1000*c[13] + 10000*c[12] ;
   
    Serial.println(d1);
    Serial.println(d2);
    Serial.println(d3);
 
 // CAN_frame_t rx_frame;
    delay(2000);                                  
    CAN_frame_t tx_frame;                                 
    tx_frame.FIR.B.FF = CAN_frame_std;
    tx_frame.MsgID = 0x001;                            // 1st can frame for sending data
    tx_frame.FIR.B.DLC = 8;                                  
    tx_frame.data.u8[0] = d1;                         // lower byte of d1
    tx_frame.data.u8[1] = d1>>8;                      // higher byte of d1
    tx_frame.data.u8[2] = d2;                          //lower byte of d2
    tx_frame.data.u8[3] = d2>>8;                       //higher byte of d2
    tx_frame.data.u8[4] = d3;                         //lower byte of d3
    tx_frame.data.u8[5] = d3>>8;                      // higer byte of d3
    ESP32Can.CANWriteFrame(&tx_frame);   

    tx_frame.FIR.B.FF = CAN_frame_std;
    tx_frame.MsgID = 0x002;                     //2nd can frame for sending time
    tx_frame.FIR.B.DLC = 8;                 
    tx_frame.data.u8[0] = t[3];                     //sending date
    tx_frame.data.u8[1] = t[4];                    //sending month
    tx_frame.data.u8[2] = t[2];                      //sending hour
    tx_frame.data.u8[3] = t[1];                     // sending minute
    tx_frame.data.u8[4] = t[0];                    // sending second
    tx_frame.data.u8[5] = t[5];                   //sending lower byte of year
    tx_frame.data.u8[6] = t[5] >> 8;            //sending higher byte of year
    ESP32Can.CANWriteFrame(&tx_frame);
}
