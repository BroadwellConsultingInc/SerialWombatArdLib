#include <SerialWombat.h>

/*
  This sketch is designed to allow UART communication with an I2C based Serial Wombat chip.

  It discards any 0x55, ' ' or 'x' initial bytes, then waits until 8 bytes are received,
  sends that as an I2C packet, and then sends the response back to the UART.
*/

SerialWombatChip SWC;
uint8_t i2cAddress = 0;
uint8_t tx[9], rx[8], count;

#define BRIDGE_VERSION_0 2
#define BRIDGE_VERSION_1 2
#define BRIDGE_VERSION_2 61


//#define SW_FAILURE_PIN 8  // If this #define is enabled, this pin will toggle when a 0x40 unit test failure packet is sent
// This is designed for internal unit testing with a specialized PCB board.


void setup() {

#ifdef ARDUINO_ESP8266_GENERIC
  Wire.begin(2, 0); // ESP-01 - SDA GPIO2, SCL GPIO0
#elif defined (ARDUINO_ESP32_DEV)
  #warning ARDUINO_ESP32_DEV selected.  Assuming this is a ESP32-2432S028R Cheap Yellow Display board, so uisng 22 and 27 as SDA and SCL.  If not, edit this line.
  Wire.begin(22,27); // Set custom SDA and SCL pins based on Blue, Yellow wire (different from RandomNerdDisplay example)
#else
  Wire.begin(); 
#endif
#ifdef ESP32
      Wire.setTimeout(50000);
        esp_log_level_set("*", ESP_LOG_NONE);
#else
  Wire.setTimeout(1000);
  #endif
  Serial.begin(115200);

  delay(100);
  Serial.flush();
  count = 0;
  i2cAddress = SWC.find(true);

#ifdef SW_FAILURE_PIN
#warning FAILURE PIN IS ENABLED
  pinMode(SW_FAILURE_PIN, OUTPUT);
#endif



}

uint32_t lastReceive = 0;
#define RECEIVETIMEOUT 2000



void loop() {


  int x =  Serial.read();

  while (x >= 0)
  {
    lastReceive = millis();
    if (count > 0)
    {
      tx[count] = x;
      ++count;
      if (count >= 9)
      {
        if (tx[0] == 0x01)  // Directed at the bridge itself
        {
          switch(tx[1])
          {
            case 1:  // Bridge version
            {
               uint8_t x[8] = {'S','W','B','R',BRIDGE_VERSION_0,BRIDGE_VERSION_1,BRIDGE_VERSION_2,0x55};
               Serial.write(x,8);
            }
            break;
          }

          
        }
        else if (tx[1] != 0x55 && tx[1] != 'x' && tx[1] != ' ')
        {
#ifdef SW_FAILURE_PIN
          if (tx[1] == 0x40)
          {
            digitalWrite(SW_FAILURE_PIN, !digitalRead(SW_FAILURE_PIN));
          }
#endif
          if (tx[0] != 0xFF)
          {
            Wire.beginTransmission(tx[0]);
          }
          else
          {
            Wire.beginTransmission(i2cAddress);
          }
          Wire.write(&tx[1], 8);
          Wire.endTransmission();
          delayMicroseconds(100);
          int bytesReceived = 0;
          if (tx[0] != 0xFF)
          {
            bytesReceived = Wire.requestFrom(tx[0], (uint8_t)8);
          }
          else
          {
            bytesReceived = Wire.requestFrom(i2cAddress, (uint8_t)8);
          }
          count = 0;
          int r = 0;
          if (bytesReceived == 8)
          {
            while (r >= 0 && count < 8)
            {
              r = Wire.read();

              if (r >= 0)
              {
                rx[count] = (uint8_t) r;
                ++count;
              }
              else
              {
                break;
              }
            }

            Serial.write(rx, 8);
          }
          else
          {
            char st[9] = "E65535UU";
            int i;
            for (i = 0; i < 8; ++i)
            {
              Serial.write(st[i]);
            }
          }
        }
        count = 0;
      }
    }
    else
    {
      if (x != 0x55 && x != 'x' && x != ' ')
      {
        tx[count] = x;
        ++count;
      }
    }
    x = Serial.read();
  }
  if (millis() > lastReceive + RECEIVETIMEOUT)
  {
    count = 0;
  }
}
