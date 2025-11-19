/*
--------------------INFO----------------------
    Created by EwoShy
    Created on SEP 5, 2024
    Last updated OCT 4, 2024

    This sketch is used for testing purposes together with the OBDII v2.0
*/

#include <CAN.h>

uint64_t timePrevious; // Use to calculate delay
uint64_t cycle = 0;

void setup() {
  Serial.begin(115200); // Start serial for debbuging
  pinMode(2, OUTPUT); // Use led to know when packet received

  CAN.setPins(4, 5); // Set the RX and TX pins for TJA module
  if (!CAN.begin(500E3)) { // start the CAN bus at 500 kbps
    Serial.println("Starting CAN failed!");
    ESP.restart(); // Restart esp32 if not initiated
  }
  Serial.println("Booted succesfully!");
}

void loop() {
  /*
    Loop is used to swap between main functions.
  */
  
  loop1();
}

void loop1() {
  /*
    Loop listens for any messages on CANBUS lines and reponds back accordilly.
  */

  timePrevious = millis();
  int packetSize = CAN.parsePacket();
  
  if(packetSize) {
    Serial.println("Received packet!!");
    digitalWrite(2, HIGH); delay(20);
    digitalWrite(2, LOW);

    uint8_t data[3] = {0x00, 0x00, 0x00};
    uint8_t length = 0;
    while(CAN.available()) {
      data[length++] = (uint8_t)CAN.read();
    }

    if(CAN.packetId() == 0x7E0) {
      Serial.print("Data recognized!!\nID: "); Serial.println(CAN.packetId(), HEX);
      Serial.print("Data: ");
      for(int i = 0; i < 3; i++) {
        Serial.print("0x");
        Serial.print(data[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

      switch(data[2]) {
        //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ RPM
        case 0x0C:{
          CAN.beginExtendedPacket(0x18DAF111);
          CAN.write(0x04);
          CAN.write(0x41);
          CAN.write(0x0C);
          CAN.write(0x12);
          CAN.write(0x34);
          CAN.endPacket();
          Serial.println("OBDII data for RPM sent! ");
          break;
        }

        //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ SPEED
        case 0x0D:{
          CAN.beginExtendedPacket(0x18DAF111);
          CAN.write(0x03);
          CAN.write(0x41);
          CAN.write(0x0D);
          CAN.write(0x12);
          CAN.endPacket();
          Serial.println("OBDII data for KPH sent!");
          break;
        }

        //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ MAF
        case 0x10:{
          CAN.beginExtendedPacket(0x18DAF111);
          CAN.write(0x04);
          CAN.write(0x41);
          CAN.write(0x10);
          CAN.write(0x12);
          CAN.write(0x34);
          CAN.endPacket();
          Serial.println("OBDII data for MAF sent! ");
          break;
        }

        //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ FUEL
        case 0x2F:{
          CAN.beginExtendedPacket(0x18DAF111);
          CAN.write(0x03);
          CAN.write(0x41);
          CAN.write(0x2F);
          CAN.write(0x12);
          CAN.endPacket();
          Serial.println("OBDII data for FUEL sent! ");
          break;
        } 

        default: Serial.println("Not matching PID was recognized!");
      }
    } else {
      Serial.print("Data NOT recognized!!\nID: "); Serial.println(CAN.packetId());
      Serial.print("Data: ");
      for(int i = 0; i < 3; i++) {
        Serial.print("0x");
        Serial.print(data[i], HEX);
        Serial.print(" ");
      }
      Serial.println();
    }
  }

  Serial.print("Cycle #"); Serial.print(cycle);
  Serial.print(" delay: "); Serial.print(millis() - timePrevious);
  Serial.println("ms");
  cycle++;
}

void loop2() {
  /*
    Testing loop
  */

  Serial.print("Sending packet ... ");
  uint8_t data[] = {0x02, 0x01, 0x0D}; // Correct way to declare an array
  CAN.beginPacket(0x7E0); // OBDII ID protocol to request
  CAN.write(data, sizeof(data)); // Use sizeof to get the correct size
  //CAN.write(0x02);
  //CAN.write(0x01);
  //CAN.write(0x0D);
  CAN.endPacket();
  Serial.println("done");
}
