
#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>
#include <Wire.h>
#include <RTClib.h>

RTC_DS1307 rtc;                                              // Create an RTC object
char Week_days[7][12]={"1", "2", "3", "4", "5", "6", "7"}; // Create an array of weekdays
CAN_device_t CAN_cfg;
const int rx_queue_size = 10; 

void setup()
{
  Serial.begin(115200);                                      // Initialize with providing baud rate
  Serial.println("Basic Demo - ESP32-Arduino-CAN");
  CAN_cfg.speed = CAN_SPEED_125KBPS;
  CAN_cfg.tx_pin_id = GPIO_NUM_5;
  CAN_cfg.rx_pin_id = GPIO_NUM_4;
  CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
  // Init CAN Module
  ESP32Can.CANInit();
  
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

void loop() 
{
  DateTime now = rtc.now();                                
  
  Serial.print("Day: ");                                
  Serial.print(Week_days[now.dayOfTheWeek() ]);
  Serial.print(" Current Time: ");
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

  delay(5000);                                              
  CAN_frame_t tx_frame;
    tx_frame.FIR.B.FF = CAN_frame_std;
    tx_frame.MsgID = 0x003;
    tx_frame.FIR.B.DLC = 8;
    tx_frame.data.u8[0] = now.day();
    tx_frame.data.u8[1] = now.month();
    tx_frame.data.u8[2] = now.hour();
    tx_frame.data.u8[3] = now.minute();
    tx_frame.data.u8[4] = now.second();
    tx_frame.data.u8[5] = now.year();
    tx_frame.data.u8[6] = now.year()>>8;
    ESP32Can.CANWriteFrame(&tx_frame);
}
