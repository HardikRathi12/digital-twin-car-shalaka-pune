#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>
#include <WiFi.h>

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
   char c[5] ;
   int i =0;
   
  if (pyclient) {
    String currentLine = "";
    while (pyclient.connected()) {
      if (pyclient.available()) {
        while(i<5)
        { c[i] = pyclient.read();
        Serial.write(c[i]);  
        i++;
        } 
          pyclient.println("Message received");
          currentLine = "";
      }
    } 
    pyclient.stop();
    printf("\n");
  }
    delay(2000);
    CAN_frame_t tx_frame;
    tx_frame.FIR.B.FF = CAN_frame_std;
    tx_frame.MsgID = 0x001;
    tx_frame.FIR.B.DLC = 8;
    tx_frame.data.u8[0] = c[0];
    tx_frame.data.u8[1] = c[1];
    tx_frame.data.u8[2] = c[2];
    tx_frame.data.u8[3] = c[3];
    tx_frame.data.u8[4] = c[4];
    ESP32Can.CANWriteFrame(&tx_frame);   
}
