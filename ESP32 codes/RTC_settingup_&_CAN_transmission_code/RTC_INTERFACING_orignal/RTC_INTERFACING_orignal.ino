/*NAME: Tejankur Tatkare
 *DESCRIPTION: Following program is interfacing of RTC with ESP32
 *EMAIL: tejankur.tatkare@shalaka.com
 */
#include <Wire.h>
#include <RTClib.h>

RTC_DS1307 rtc;                                              // Create an RTC object
char Week_days[7][12]={"Sunday", "Monday", "Tuesday", "Wednsday", "Thursday", "Friday", "Saturday"}; // Create an array of weekdays

void setup()
{
  Serial.begin(115200);                                      // Initialize with providing baud rate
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
  DateTime now = rtc.now();                                  // Get the current time from DS1307
  // Print the current time to the serial monitor
  Serial.print("Day: ");                                     // Print current Day
  Serial.print(Week_days[now.dayOfTheWeek() ]);
  Serial.print(" Current Time: ");                            // Print message current Time
  Serial.print(now.year(), DEC);                             // Print current Year
  Serial.print('/');
  Serial.print(now.month(), DEC);                            // Print current Month
  Serial.print('/');
  Serial.print(now.day(), DEC);                              // Print current Day
  Serial.print(" ");
  Serial.print(now.hour(), DEC);                             // Print currrent Hour
  Serial.print(':');
  Serial.print(now.minute(), DEC);                           // Print current Minute
  Serial.print(':');
  Serial.print(now.second(), DEC);                           // Print current Second
  Serial.println();                                          

  delay(5000);                                               // Wait for 5 seconds before the next loop
}
