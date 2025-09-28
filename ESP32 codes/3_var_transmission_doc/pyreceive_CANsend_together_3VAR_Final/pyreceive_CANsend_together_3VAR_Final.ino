#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>
#include <WiFi.h>

int receivedIntegers ;  // Array to store the integers


CAN_device_t CAN_cfg;               // CAN Config
const int rx_queue_size = 10;       // Receive Queue size
const char* ssid = "ShalakaDevZone";
const char* password = "HHK92HVK";
WiFiServer server(80); // Listen on port 80

void setup() {
  Serial.begin(115200);
  Serial.println("Basic Demo - ESP32-Arduino-CAN");
  CAN_cfg.speed = CAN_SPEED_125KBPS;
  CAN_cfg.tx_pin_id = GPIO_NUM_5;
  CAN_cfg.rx_pin_id = GPIO_NUM_4;
  CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
  // Init CAN Module
  ESP32Can.CANInit();
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin(); // Start the TCP server
  Serial.println("TCP server started");
}

void loop() {
  WiFiClient pyclient = server.available(); 
   char c[17] ; 
   // **always keep i and c[i] one more than required sa last byte is usually "\" to indicate end(think so:])
   int i =0;
   int d1, d2, d3;
   
  if (pyclient) {
    String currentLine = "";
    while (pyclient.connected()) {
      if (pyclient.available()) {
        while(i<17)           //keep 1 extra
        { if(i== 5 || i==11)
          {
          Serial.print(",");
          }
          else{ 
          c[i] = pyclient.read();
          Serial.write(c[i]);  // Output the data to the Serial monitor
          c[i] = c[i] -48;
          }
          i++;}
          pyclient.println("Message received");
          currentLine = "";
      }
    } 
    pyclient.stop();
    printf("\n");
    
     d1 = c[4] + 10*c[3] + 100*c[2] + 1000*c[1] + 10000*c[0] ;
     d2 = c[10] + 10*c[9] + 100*c[8] + 1000*c[7] + 10000*c[6] ;
     d3 = c[16] + 10*c[15] + 100*c[14] + 1000*c[13] + 10000*c[12] ;
   
    Serial.println(d1);
    Serial.println(d2);
    Serial.println(d3);
  }
 
 // CAN_frame_t rx_frame;
    delay(2000);
    CAN_frame_t tx_frame;
    tx_frame.FIR.B.FF = CAN_frame_std;
    tx_frame.MsgID = 0x001;
    tx_frame.FIR.B.DLC = 8;
    tx_frame.data.u8[0] = d1;
    tx_frame.data.u8[1] = d1>>8;
    tx_frame.data.u8[2] = d2;
    tx_frame.data.u8[3] = d2>>8;
    tx_frame.data.u8[4] = d3;
    tx_frame.data.u8[5] = d3>>8;
    ESP32Can.CANWriteFrame(&tx_frame);   
}
