#include <Arduino.h>
#include <ESP32CAN.h>
#include <CAN_config.h>

CAN_device_t CAN_cfg;               // CAN Config
const int rx_queue_size = 10;       // Receive Queue size

void setup() {
  Serial.begin(115200);
  Serial.println("Basic Demo - ESP32-Arduino-CAN");
  CAN_cfg.speed = CAN_SPEED_125KBPS;
  CAN_cfg.tx_pin_id = GPIO_NUM_5;
  CAN_cfg.rx_pin_id = GPIO_NUM_4;
  CAN_cfg.rx_queue = xQueueCreate(rx_queue_size, sizeof(CAN_frame_t));
  // Init CAN Module
  ESP32Can.CANInit();
}

void loop() {
  int t [9];
  delay(1000);
  CAN_frame_t rx_frame;

  // Receive next CAN frame from queue
  if (xQueueReceive(CAN_cfg.rx_queue, &rx_frame, 3 * portTICK_PERIOD_MS) == pdTRUE) {
      if(rx_frame.MsgID == 3){
   if (rx_frame.FIR.B.FF == CAN_frame_std) 
    {
      printf("\n New standard frame");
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
       Serial.print(" Date: ");                           
       Serial.print(t[0]);                            //Prints current date
       Serial.print('/');
       Serial.print(t[1]);                            // Print current Month
       Serial.print('/');
       Serial.print(t[7]);                            // Print current year
       Serial.print(" Current Time: ");                          
       Serial.print(t[2]);                           // Print currrent Hour
       Serial.print(':');
       Serial.print(t[3]);                           // Print current Minute
       Serial.print(':');
       Serial.print(t[4]);                           // Print current Second
       Serial.println();
      delay(4000);
}
