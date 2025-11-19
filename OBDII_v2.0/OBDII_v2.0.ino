/*
--------------------INFO----------------------
    OBDII v2.0
    Created by EwoShy
    Created on AUG 29, 2024
    Last updated OCT 8, 2024

  ---------------- WARNINGS:
    Use ESP32 library version 2.##.## because of a removed file used
    by CAN.h that is not on version 3.##.## and up.

    The CAN library MIGHT hang if it has issues communicating with the transiver.
    The issue might occur when calling CAN.endPacket();

  ---------------- GPIO pins for TFT displays:
    D0    GPIO --
    D1    GPIO --
    D2    GPIO --
    D3    GPIO --
    D4    GPIO --
    D5    GPIO --
    D6    GPIO --
    D7    GPIO --
    DC    GPIO --
    RST   GPIO *- Connects to EN pin on ESP32
    WR    GPIO --
    RD    GPIO --
    CS    GPIO -- & GPIO --
  
  ---------------- GPIO pins for TFT brightness module:
    OUTPUT GPIO --
  
  ---------------- GPIO pins for SD card:
    MISO  GPIO 19
    MOSI  GPIO 23
    SCLK  GPIO 18
    CS    GPIO --

  ---------------- GPIO pins for TJA module:
    CAN_RX GPIO 4
    CAN_TX GPIO 5
*/

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ DEFINED LIBRARIES
#include <SD.h>               // SparkFun
#include <SPI.h>              // SparkFun
#include <CAN.h>              // Sandeep Mistry
#include <LovyanGFX.hpp>      // Lovyan03
#include "ES.h"               // EwoShy

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ INITIALIZATION FOR DISPLAY 1
class LGFX1 : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9486     _panel_instance;
  lgfx::Bus_Parallel8  _bus_instance;

  public:
    LGFX1(void) {
    {
      auto cfg = _bus_instance.config();    // バス設定用の構造体を取得します。
      cfg.i2s_port = I2S_NUM_0;     // 使用するI2Sポートを選択 (I2S_NUM_0 or I2S_NUM_1) (ESP32のI2S LCDモードを使用します)
      cfg.freq_write = 20000000;    // 送信クロック (最大20MHz, 80MHzを整数で割った値に丸められます)
      cfg.pin_wr = 18;              // WR を接続しているピン番号
      cfg.pin_rd =  2;              // RD を接続しているピン番号
      cfg.pin_rs = 15;              // RS(D/C)を接続しているピン番号
      cfg.pin_d0 = 12;              // D0を接続しているピン番号
      cfg.pin_d1 = 13;              // D1を接続しているピン番号
      cfg.pin_d2 = 26;              // D2を接続しているピン番号
      cfg.pin_d3 = 25;              // D3を接続しているピン番号
      cfg.pin_d4 = 17;              // D4を接続しているピン番号
      cfg.pin_d5 = 16;              // D5を接続しているピン番号
      cfg.pin_d6 = 27;              // D6を接続しているピン番号
      cfg.pin_d7 = 14;              // D7を接続しているピン番号
      _bus_instance.config(cfg);    // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance);      // バスをパネルにセットします。
    }

    {
      auto cfg = _panel_instance.config();    // 表示パネル設定用の構造体を取得します。
      cfg.pin_cs           =    33;  // CSが接続されているピン番号   (-1 = disable)
      cfg.pin_rst          =    32;  // RSTが接続されているピン番号  (-1 = disable)
      cfg.pin_busy         =    -1;  // BUSYが接続されているピン番号 (-1 = disable)
      cfg.panel_width      =   320;  // 実際に表示可能な幅
      cfg.panel_height     =   480;  // 実際に表示可能な高さ
      cfg.offset_x         =     0;  // パネルのX方向オフセット量
      cfg.offset_y         =     0;  // パネルのY方向オフセット量
      cfg.offset_rotation  =     0;  // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel =     8;  // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits  =     1;  // ピクセル以外のデータ読出し前のダミーリードのビット数
      cfg.readable         =  true;  // データ読出しが可能な場合 trueに設定
      cfg.invert           = false;  // パネルの明暗が反転してしまう場合 trueに設定
      cfg.rgb_order        = false;  // パネルの赤と青が入れ替わってしまう場合 trueに設定
      cfg.dlen_16bit       = false;  // 16bitパラレルやSPIでデータ長を16bit単位で送信するパネルの場合 trueに設定
      cfg.bus_shared       =  true;  // SDカードとバスを共有している場合 trueに設定(drawJpgFile等でバス制御を行います)
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ INITIALIZATION FOR DISPLAY 2
class LGFX2 : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9486     _panel_instance;
  lgfx::Bus_Parallel8     _bus_instance;
  lgfx::Touch_FT5x06           _touch_instance;
  lgfx::Light_PWM     _light_instance;

  public:
    LGFX2(void) {
    {
      auto cfg = _bus_instance.config();    // バス設定用の構造体を取得します。
      cfg.i2s_port = I2S_NUM_0;     // 使用するI2Sポートを選択 (I2S_NUM_0 or I2S_NUM_1) (ESP32のI2S LCDモードを使用します)
      cfg.freq_write = 20000000;    // 送信クロック (最大20MHz, 80MHzを整数で割った値に丸められます)
      cfg.pin_wr = 18;              // WR を接続しているピン番号
      cfg.pin_rd =  2;              // RD を接続しているピン番号
      cfg.pin_rs = 15;              // RS(D/C)を接続しているピン番号
      cfg.pin_d0 = 12;              // D0を接続しているピン番号
      cfg.pin_d1 = 13;              // D1を接続しているピン番号
      cfg.pin_d2 = 26;              // D2を接続しているピン番号
      cfg.pin_d3 = 25;              // D3を接続しているピン番号
      cfg.pin_d4 = 17;              // D4を接続しているピン番号
      cfg.pin_d5 = 16;              // D5を接続しているピン番号
      cfg.pin_d6 = 27;              // D6を接続しているピン番号
      cfg.pin_d7 = 14;              // D7を接続しているピン番号
      _bus_instance.config(cfg);    // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance);      // バスをパネルにセットします。
    }

    {
      auto cfg = _panel_instance.config();    // 表示パネル設定用の構造体を取得します。
      cfg.pin_cs           =    33;  // CSが接続されているピン番号   (-1 = disable)
      cfg.pin_rst          =    32;  // RSTが接続されているピン番号  (-1 = disable)
      cfg.pin_busy         =    -1;  // BUSYが接続されているピン番号 (-1 = disable)
      cfg.panel_width      =   320;  // 実際に表示可能な幅
      cfg.panel_height     =   480;  // 実際に表示可能な高さ
      cfg.offset_x         =     0;  // パネルのX方向オフセット量
      cfg.offset_y         =     0;  // パネルのY方向オフセット量
      cfg.offset_rotation  =     0;  // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel =     8;  // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits  =     1;  // ピクセル以外のデータ読出し前のダミーリードのビット数
      cfg.readable         =  true;  // データ読出しが可能な場合 trueに設定
      cfg.invert           = false;  // パネルの明暗が反転してしまう場合 trueに設定
      cfg.rgb_order        = false;  // パネルの赤と青が入れ替わってしまう場合 trueに設定
      cfg.dlen_16bit       = false;  // 16bitパラレルやSPIでデータ長を16bit単位で送信するパネルの場合 trueに設定
      cfg.bus_shared       =  true;  // SDカードとバスを共有している場合 trueに設定(drawJpgFile等でバス制御を行います)
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ DEFINED VALUES
  LGFX1 tft1;                     // Instance of Gustom LGFX for display 2
  LGFX2 tft2;                     // Instance of Gustom LGFX for display 2
  int tftBrigtness = 34;          // Output pin for manually controlling brightness
  const int sdCardCS = NULL;      // CS pin for SD card
  bool sdCardInit = false;        // Use to know SD card state
  uint32_t systemDelay;           // Use to get whole system delay loop
  uint32_t systemDelayPrevious;   // Use to get whole system delay loop
  bool globalLock = false;        // Use to send PID once every 2000ms
  int timeout = 800;              // Use to defined timeout in ms
  uint32_t timePrevious;          // Use to calculate delay
  uint32_t elapsedTime;           // Use to calculate delay
  String timeDelay;               // Use to display delay
  uint64_t timeStopedPrevious = 0;// Use to calculate delay
  String timeStoped;              // Use to display time stoped
  double savedMPG = -1;           // Use to retrive MPG data from SD card
  uint16_t rpm = -1;              // Use to save rpm data
  uint32_t rpmSUM = 0;            // Use to accumulate rpm data
  uint16_t rpmAVG = 0;            // Use to save average rpm data
  uint16_t rpmINDEX = 0;          // Use to calculate average rpm data
  uint16_t rpmMAX = -1;           // Use to save max rpm data
  double kph = -1;                // Use to save mph data
  double mph = -1;                // Use to save mph data
  long double mphSUM = 0;         // Use to accumulate mph data
  double mphAVG = -1;             // Use to save average mph data
  double mphINDEX = 0;            // Use to calculate average mph data
  double mphMAX = -1;             // Use to save max mph data
  double maf = -1;                // Use to save mass air flow data
  double afr = -1;                // Use to save air-fuel ratio data
  double mpg = -1;                // Use to save miles per gallon data
  uint16_t mpgTotalDelay = 0;     // Use to calculate total delay for mpg
  long double mpgSUM = 0;         // Use to accumulate miles per gallon data
  double mpgAVG = 0;              // Use to save average miles per gallon data
  double mpgINDEX = 0;            // Use to calculate average miles per gallon data
  uint16_t load = -1;             // Use to save absolute load value data
  uint16_t fuel = -1;             // Use to save fuel data
  uint16_t cycleFuel = 0;         // Use to calculate cycles of FUEL
  uint16_t cycle = 0;             // Use to calculate cycles
  TaskHandle_t Task1;             // Use to handle CPU assignment tasks on core 0
  TaskHandle_t Task2;             // Use to handle CPU assignment tasks on core 1
  bool canMessageReceived = false;// Use to notify of can message status
  typedef enum{RPM, MPH, AFR, MAF, ALV, FUEL} canbusSate; // CANBUS states
canbusSate canbusCode = RPM;                            // Starting point for CANBUS state

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ ARDUINO MAIN FUNCTIONS
void setup() {
  //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ BOOTUP SCREEN & TFT INITIALIZATION
  pinMode(tftBrigtness, OUTPUT); // Initiate brightness pin
  tft1.init(); tft2.init(); // Initiate communication for display 1 and 2
  tft1.setRotation(3); tft2.setRotation(3); // 3 or ??
  tft1.fillScreen(TFT_BLACK); tft2.fillScreen(TFT_BLACK);
  tft1.setSwapBytes(true); tft2.setSwapBytes(true); // Switch to manually draw on TFT
  tft1.pushImage(160, 85, 150, 150, logo); tft2.pushImage(160, 85, 150, 150, logo); // Push boot image
  tft1.setSwapBytes(false); tft2.setSwapBytes(false); // Switch to back to normal mode on TFT
  tft1.setFont(&fonts::DejaVu40); tft2.setFont(&fonts::DejaVu40); // Set global font

  //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ OTHER INITIALIZATIONS
  Serial.begin(115200); // Start serial port printing for debugging
  if(SD.cardType() != CARD_NONE) { // Check if no SD card is attached
    while(!SD.begin(sdCardCS)){ // Initiate SD card card reading
      Serial.println("Starting SD failed!");
      esp_restart(); // Avoid using this function to not reset the internal timer 'millis();'
    }
    savedMPG = readDataFromSD(); // Read MPG data from SD card
  } else {
    Serial.println("No SD card was no detected!");
  }
  
  CAN.setPins(4, 5); // Set the RX and TX pins for TJA module
  while(!CAN.begin(500E3)) { // Start the CAN bus at 500 kbps
    Serial.println("Starting CAN failed!");
    esp_restart(); // Avoid using this function to not reset the internal timer 'millis();'
  }
  Serial.println("Booted succesfully!");

  //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ DISTRIBUTE TASKS TO CORES
  xTaskCreatePinnedToCore(loopCanBus1, "Task 1", 10000, NULL, 1, &Task1, 0);
  xTaskCreatePinnedToCore(loopCanBus2, "Task 2", 10000, NULL, 1, &Task2, 1);

  //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ MAIN DESIGN OF TFT
  tft1.fillScreen(TFT_BLACK);
  tft2.fillScreen(TFT_BLACK);
  tft2.drawFastHLine(0, 120, 480, TFT_WHITE);
  tft2.drawFastHLine(0, 240, 480, TFT_WHITE);
  tft2.drawFastVLine(100, 240, 480, TFT_WHITE);
  tft2.drawFastVLine(200, 240, 480, TFT_WHITE);
}

void loop() {}

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ MAIN FUNCTIONS NON-TFT FORMATTING
double readDataFromSD() {
  /*
    Function reads data from file 'number.txt' and returns it as a double.
  */

  File dataFile = SD.open("/number.txt");

  if(dataFile) {
    if(dataFile.available()) {
      String savedData = dataFile.readStringUntil('\n');
      Serial.print("Data saved on SD card: "); Serial.println(savedData);
      dataFile.close();
      return savedData.toDouble();
    }

    dataFile.close();
    return NULL;
  } else {
    Serial.println("Error opening file for reading.");
  }
}

void saveDataToSD(double data) {
  /*
    Funtion saves data to a new created 'number.txt' file.
  */

  File dataFile = SD.open("/number.txt", FILE_WRITE);
  
  if (dataFile) {
    dataFile.println(data);
    dataFile.close();
    Serial.print("Data saved on SD card: "); Serial.println(data);
  } else {
    Serial.println("Error opening file for writing.");
  }
}

String getGlobalClock() {
  /*
    Returns the time since the device was turned on in HH:MM:SS format
    using internal millis() function. The variables 'seconds',
    'minutes', and 'hours' are global.

    WARNING: If the device is rebooted, the time will reset.
  */

  uint32_t seconds = millis() / 1000UL;
  uint32_t hours = seconds / 3600;
  uint32_t minutes = (seconds % 3600) / 60;
  seconds = seconds % 60;

  String timerString = "";
  timerString += hours;
  timerString += ":";
  if (minutes < 10) timerString += "0";
  timerString += minutes;
  timerString += ":";
  if (seconds < 10) timerString += "0";
  timerString += seconds;

  return timerString;
}

void calcDelay(bool start) {
  /*
    Calculates the delay between calls and stores the result in a global variable.

    - Pass *true* to start the delay calculation.
    - Pass *false* to end the delay calculation.

    The result in milliseconds is stored in the global variable 'timeDelay'.
    The format is padded with leading zeros to ensure a consistent length.
  */

  if (start) {
    timePrevious = millis();
  } else {
    elapsedTime = millis() - timePrevious;

    if (elapsedTime > 999) {
      timeDelay = "999";
    } else {
      timeDelay = String(elapsedTime);
      timeDelay = (timeDelay.length() == 1) ? "00" + timeDelay : (timeDelay.length() == 2) ? "0" + timeDelay : timeDelay;
    }
  }
}

void stopedTimer(bool start) {
  /*
    Use this function to calculate the elapsed time between calls,
    used mainly for when the car comes to a stop.
    
    - Use *true* to start the time calculation.
    - Use *false* to end the time calculation.

    To retrieve the elapsed time in "MM:SS" format, use the global variable `timeStoped`.
  */

  uint64_t currentSeconds = millis() / 1000UL;

  if (start) {
    uint32_t elapsedTime = currentSeconds - timeStopedPrevious;
    uint32_t minutes = elapsedTime / 60;
    uint32_t seconds = elapsedTime % 60;

    timeStoped = "";
    if (minutes < 10) timeStoped += "0";
    timeStoped += minutes;
    timeStoped += ":";
    if (seconds < 10) timeStoped += "0";
    timeStoped += seconds;
  } else {
    timeStopedPrevious = currentSeconds;
  }
}

void sendCanBusMessage(int code) {
  /*
    Send the desire CANBUS OBDII protocol message.

    There is a .txt file on NOTES where you can see the supported PIDs for
    Honda Accord 2012.

    -Use 1 for RPM
    -Use 2 for MPH
    -Use 3 for Mass Air Flow
    -Use 4 for Air Fuel Ratio
    -Use 5 for Absolute Load Value
    -Use 6 for Fuel Level Tank
  */
  
  if(code == 1) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x0C};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for RPM");
  }
  else if(code == 2) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x0D};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for Speed");
  }
  else if(code == 3) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x10};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for Mass Air Flow");
  } 
  else if(code == 4) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x34};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for Air Fuel Ratio");
  }
  else if(code == 5) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x43};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for Absolute Load Value");
  }
  else if(code == 6) {
    CAN.beginPacket(0x7E0); // OBDII id protocol to request
    uint8_t data[] = {0x02, 0x01, 0x2F};
    CAN.write(data, sizeof(data));
    CAN.endPacket();
    Serial.print("OBDII request sent :: PID for Fuel Level Tank");
  }
  else {
    Serial.println("Unknown PID code provided!!");
  }
}

void readCanBusMessages() {
  /*
    This function read every CANBUS message and filters then according to the different function implemeted.
    You can use this function to retrive data or use it to use automated functions like TFT Brigntness, etc.

                                                         data[0, 1, 2, 3, 4]
                                                         id   0  1  2  3  4
    For OBDII data the structure could be like this -->> 7E8 03 41 0C 12 34

    data[0] is
    data[1] is 
    data[2] is the PID
    data[3-4] is the data

    The function will change canMessageReceived to true if any OBDII data is read.
  */

  int packetSize = CAN.parsePacket();

  if(packetSize) {
    Serial.println("Packet received!"); // Notify if any type of packet was received

    if(!CAN.packetRtr()) { // Read and display thru serial message ID and Data.
      uint8_t data[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
      uint8_t length = 0;
      while(CAN.available()) {
        while(length < 5) {
          data[length++] = (uint8_t)CAN.read();
        }
      }

      Serial.print("CANBUS data ----> ID: "); // Show CANBUS data
      Serial.print(CAN.packetId(), HEX);
      Serial.print(" DATA: ");
      for(int i = 0; i < 5; i++) {
        Serial.print("0x");
        Serial.print(data[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

      if(CAN.packetId() == 0x18DAF111) { // If ID is 0x7E8(OBDII id), then the messages goes thru and returns.
        switch(data[2]) {
          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ RPM
          case 0x0C:{
            rpm = (((data[3] * 256) + data[4]) * 0.25);
            canMessageReceived = true;
            break;
          }

          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ KPH/MPH
          case 0x0D:{
            kph = data[3];
            mph = round(kph * 0.621371);
            canMessageReceived = true;
            break;
          }

          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ MAF
          case 0x10:{
            maf = (((data[3] * 256) + data[4]) * 0.01);
            canMessageReceived = true;
            break;
          }

          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ AFR
          case 0x34:{
            afr = (((data[3] * 256) + data[4]) * 0.000030517578125);
            canMessageReceived = true;
            break;
          }

          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ ALV
          case 0x43:{
            load = (((data[3] * 256) + data[4]) * 100/255);
            canMessageReceived = true;
            break;
          }

          //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ FUEL
          case 0x2F:{
            fuel = (data[3] * 100/255);
            canMessageReceived = true;
            break;
          }
        }
      } else if(CAN.packetId() == 0xFFF) { // If ID matches the light CANBUS ID, then the message goes thru.
        switch(data[0]) {
          case 0xF0:{
            // Case for when front lights go ON and display brightness turns down
            digitalWrite(tftBrigtness, HIGH);
            break;
          }

          case 0xF1:{
            // Case for when front lights go OFF and display brightness turns down
            digitalWrite(tftBrigtness, LOW);
            break;
          }
        }
      }
    } else { // Print any RTR packet/message
      Serial.print("RTR message with id 0x");
      Serial.print(CAN.packetId(), HEX);
      Serial.print(" and requested length ");
      Serial.println(CAN.packetDlc());
    }
  } else {
      /*
        If no data is on the CANBUS line means the car could be off so it turns POWERSAVE mode for 30seconds.
        After 30seconds ESP32 goes to sleep or turns off.

        WARNING: Make implementation so it turns back on either thru another board or by software if possible.

        POWER SAVE mode properies:

        1- Lower Brightness
        2- Puts ESP32 to sleep
      */

    Serial.println("No data on CANBUS lines :("); 
  }
}

//‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ CORE TASK FUNCTIONS
void loopCanBus1(void * parameter) {
  /*
    This function will loop indefinitely and is the responsible for managing the CanBus data controller.

    It has the 'void *parameter' attribute because of the assigning tasks function. No need to provide a value and it can be replaced by 'NULL'.
  */

  for(;;) {
    // Initiate basic system health information
    systemDelayPrevious = millis();

    // Basic data getting looping
    switch(canbusCode) {
      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ RPM
      case RPM:{
        if(!globalLock) {
          sendCanBusMessage(1); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.print("RPM: "); Serial.print(rpm); // Display RPM thru serial
          Serial.println(" :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          rpmMAX = max(rpm, rpmMAX); // Saves the highest rpm
          rpmINDEX++; // Adds 1 to the INDEX
          rpmSUM += rpm; // Sums all rpm data
          rpmAVG = rpmSUM / rpmINDEX; // Divides all rpm data by the amount rpm data
          
          tft2.startWrite();
          tft2.setTextSize(0.6);
          tft2.drawString("RPM", 0, 122); // Display RPM name
          tft2.setTextSize(0.4);
          if(timeDelay.toInt() > 299) {tft2.setTextColor(TFT_RED);}
          else if(timeDelay.toInt() > 249) {tft2.setTextColor(TFT_YELLOW);}
          else {tft2.setTextColor(TFT_WHITE);}
          tft2.drawString(timeDelay, 1, 149); // Display delay counter
          tft2.setTextSize(2.2);
          if(rpm > 2000 && mph > 60) {tft2.setTextColor(TFT_WHITE);}
          else if(rpm > 2500) {tft2.setTextColor(TFT_RED);}
          else if(rpm > 2000) {tft2.setTextColor(TFT_YELLOW);} // Change color according to RPM value
          else {tft2.setTextColor(TFT_WHITE);}
          tft2.drawString(String(rpm), 120, 142); // Display RPM value
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.7);
          tft2.drawString(String(rpmMAX), 410, 122); // Display RPM MAX
          tft2.drawString(String(rpmAVG), 410, 152); // Display RPM AVG
          tft2.endWrite();
          
          canbusCode = MPH; // Switch to next PID
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.println("Time out of " + String(timeout) + "ms for RPM!");
          
          tft2.startWrite();
          tft2.setTextSize(0.6);
          tft2.drawString("RPM", 0, 122); // Display RPM name
          tft2.setTextSize(0.4);
          tft2.setTextColor(TFT_RED);
          tft2.drawString(timeDelay, 1, 149); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(2.2);
          tft2.drawString("----", 120, 142); // Display null value
          tft2.endWrite();

          canbusCode = MPH;
        }
        break;
      }
      
      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ MPH
      case MPH:{
        if(!globalLock) {
          sendCanBusMessage(2); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.print("MPH: "); Serial.print(mph); // Display MPH thru serial
          Serial.println(" :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          (mph <= 5) ? stopedTimer(true) : stopedTimer(false); // Either starts or stops stoped timer
          
          mphMAX = max(mph, mphMAX); // Saves the highest mph
          mphINDEX++; // Adds 1 to the INDEX
          mphSUM += mph; // Sums all mph data
          mphAVG = mphSUM / mphINDEX; // Divides all mph data by the amount mph data
          
          tft2.startWrite();
          tft2.setTextSize(0.6);
          tft2.drawString("MPH", 0, 1); // Display MPH name
          tft2.setTextSize(0.4);
          if(timeDelay.toInt() > 299) {tft2.setTextColor(TFT_RED);}
          else if(timeDelay.toInt() > 249) {tft2.setTextColor(TFT_YELLOW);}
          else {tft2.setTextColor(TFT_WHITE);}
          tft2.drawString(timeDelay, 1, 27); // Display delay counter
          tft2.setTextSize(2.2);
          if(mph > 75) {tft2.setTextColor(TFT_RED);} 
          else if(mph > 70) {tft2.setTextColor(TFT_YELLOW);} // Change color according to RPM value
          tft2.drawString(String(mph), 180, 20); // Display MPH value
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.7);
          tft2.drawString(String(mphMAX), 445, 1); // Display MPH MAX
          tft2.drawString(String(mphAVG), 445, 130); // Display MPH AVG
          tft2.endWrite();
          
          canbusCode = MAF; // Switch to next PID
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.println("Time out of " + String(timeout) + "ms for MPH!");
          
          tft2.startWrite();
          tft2.setTextSize(0.6);
          tft2.drawString("MPH", 0, 1); // Display MPH name
          tft2.setTextSize(0.4);
          tft2.setTextColor(TFT_RED);
          tft2.drawString(timeDelay, 1, 27); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(2.2);
          tft2.drawString("--", 180, 20); // Display null value
          tft2.endWrite();
          
          canbusCode = MAF;
        }
        break;
      }

      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ Air Fuel Ratio
      case AFR:{
        if(!globalLock) {
          sendCanBusMessage(3); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.print("AFR: "); Serial.print(afr); // Display MPG thru serial
          Serial.println("ratio :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          tft2.startWrite();
          tft2.setTextSize(0.4);
          tft2.drawString("AFR", 1, 242);
          tft2.drawString("ratio", 30, 304);
          tft2.setTextSize(0.3);
          if(timeDelay.toInt() > 299) {tft2.setTextColor(TFT_RED);}
          else if(timeDelay.toInt() > 249) {tft2.setTextColor(TFT_YELLOW);}
          else {tft2.setTextColor(TFT_WHITE);}
          tft2.drawString(timeDelay, 78, 242); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.6);
          tft2.drawString(String(afr), 15, 285); // Display AFR
          tft2.endWrite();

          canbusCode = MAF;
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.println("Time out of " + String(timeout) + "ms for AFR!");
          
          tft2.startWrite();
          tft2.setTextSize(0.4);
          tft2.drawString("AFR", 1, 242);
          tft2.drawString("ratio", 30, 304);
          tft2.setTextSize(0.3);
          tft2.setTextColor(TFT_RED);
          tft2.drawString(timeDelay, 78, 242); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.6);
          tft2.drawString("--", 15, 275); // Display AFR
          tft2.endWrite();

          canbusCode = ALV;
        }
        break;
      }

      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ Mass Air Flow
      case MAF:{
        if(!globalLock) {
          sendCanBusMessage(4); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.print("MAF: "); Serial.print(maf); // Display MAF thru serial
          mpg = round((1740.57201778 * kph * afr) / (36 * maf)); // Short formula for MPG, original formula is on notes.txt
          Serial.print("grams/sec :: MPG: "); Serial.print(mpg); // Display MPG thru serial
          Serial.println(" :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          if(mph > 5) { // Calculate mpg average if speed is more than 5 miles.
            mpgINDEX++;
            (mpg > 40) ? mpgSUM += 40 : mpgSUM += mpg; // If mpgAVG is not adding more than 40 for precision.
            mpgAVG = mpgAVG / mpgINDEX;
          }

          tft1.startWrite();
          tft1.setTextSize(0.6);
          tft1.drawString("MPG", 0, 1);
          tft1.setTextSize(0.4);
          if(timeDelay.toInt() > 899) {tft1.setTextColor(TFT_RED);}
          else if(timeDelay.toInt() > 649) {tft1.setTextColor(TFT_YELLOW);}
          else {tft1.setTextColor(TFT_WHITE);}
          tft1.drawString(String(mpgTotalDelay), 1, 27); // Display delay counter
          tft1.setTextSize(3);
          if(mpg > 99) {mpg = 99;} // Change to 99 if over 100
          if(mpg < 11) {tft1.setTextColor(TFT_RED);} // Change color according to MPG value
          else if(mpg < 21) {tft1.setTextColor(TFT_YELLOW);}
          else {tft1.setTextColor(TFT_WHITE);}
          tft1.drawString(String(mpg), 140, 80); // Display MPG
          tft1.setTextColor(TFT_WHITE);
          tft1.setTextSize(1);
          tft1.drawString(String(mpgAVG), 295, 80); // Display average MPG
          tft1.endWrite();

          tft2.startWrite();
          tft2.setTextSize(0.4);
          tft2.drawString("MAF", 102, 242);
          tft2.drawString("grams/sec", 112, 304);
          tft2.setTextSize(0.3);
          if(timeDelay.toInt() > 299) {tft2.setTextColor(TFT_RED);}
          else if(timeDelay.toInt() > 249) {tft2.setTextColor(TFT_YELLOW);}
          else {tft2.setTextColor(TFT_WHITE);}
          tft2.drawString(timeDelay, 178, 242); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.6);
          tft2.drawString(String(maf), 132, 275); // Display MAF
          tft2.endWrite();
          
          mpgTotalDelay = 0;
          if(cycle == cycleFuel) {
            cycleFuel = cycle + 10000; // Custom amount of cycles
            canbusCode = FUEL; // Switch to FUEL PID
          } else {
            canbusCode = ALV; // Switch to next PID, to reset cycle
          }
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          mpgTotalDelay += timeDelay.toInt(); // Add delay for mpgTotalDelay. F(x) = MPH + MAF + AFR
          Serial.println("Time out of " + String(timeout) + "ms for MAF!");
          
          tft1.startWrite();
          tft1.setTextSize(0.6);
          tft1.drawString("MPG", 0, 1);
          tft1.setTextSize(0.4);
          tft1.setTextColor(TFT_RED);
          tft1.drawString(String(mpgTotalDelay), 1, 27); // Display delay counter
          tft1.setTextColor(TFT_WHITE);
          tft1.setTextSize(3);
          tft1.drawString("--", 140, 80); // Display MPG
          tft1.endWrite();

          tft2.startWrite();
          tft2.setTextSize(0.4);
          tft2.drawString("MAF", 102, 242);
          tft2.drawString("grams/sec", 112, 304);
          tft2.setTextSize(0.3);
          tft2.setTextColor(TFT_RED);
          tft2.drawString(timeDelay, 178, 242); // Display delay counter
          tft2.setTextColor(TFT_WHITE);
          tft2.setTextSize(0.6);
          tft2.drawString("--", 132, 275); // Display MAF
          tft2.endWrite();

          mpgTotalDelay = 0;
          canbusCode = ALV;
        }
        break;
      }

      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ ABSOLUTE LOAD VALUE
      case ALV:{
        if(!globalLock) {
          sendCanBusMessage(5); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.print("Absolute load value: "); Serial.print(load); Serial.print("%"); // Display FUEL thru serial
          Serial.println(" :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          tft1.startWrite();
          tft1.setTextSize(0.3);
          tft1.drawString("LOAD", 412, 308); // Display delay counter
          tft1.fillRect(445, 305, -35, -305, TFT_BLACK); // Display empty graph
          int color;
          if(load > 60) {color = TFT_RED;}
          else if(load > 40) {color = TFT_YELLOW;}
          else {color = TFT_GREEN;}
          tft1.fillRect(445, 305, -35, -((load+2)*(320/100)), color); // Display absolute load as graph
          tft1.setTextColor(TFT_BLACK, color);
          tft1.drawString(timeDelay, 417, 293); // Display delay counter
          tft1.setTextColor(TFT_WHITE, TFT_BLACK);
          tft1.endWrite();

          canbusCode = RPM; // Switch to next PID
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.println("Time out of " + String(timeout) + "ms for ALV!");

          tft1.startWrite();
          tft1.drawString("LOAD", 412, 308); // Display delay counter
          tft1.fillRect(445, 305, -35, -((load+2)*(320/100)), TFT_PINK); // Display absolute load as graph
          tft1.setTextColor(TFT_BLACK, TFT_PINK);
          tft1.drawString(timeDelay, 417, 293); // Display delay counter
          tft1.setTextColor(TFT_WHITE, TFT_BLACK);
          tft1.endWrite();
          
          canbusCode = RPM;
        }
        break;
      }

      //‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗‗ FUEL
      case FUEL:{
        if(!globalLock) {
          sendCanBusMessage(6); // PID to send
          calcDelay(true); // Start delay counter
          globalLock = true; // Locks first execution of code
        }

        if(canMessageReceived) {
          canMessageReceived = false;
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.print("FUEL: "); Serial.print(fuel); Serial.println("%"); // Display FUEL thru serial
          Serial.println(" :: Delay: " + timeDelay + "ms"); // Display thru serial delay counter
          
          tft1.startWrite();
          tft1.setTextSize(0.3);
          tft1.drawString("FUEL", 448, 308); // Display delay counter
          tft1.fillRect(480, 305, -35, -305, TFT_BLACK); // Display empty graph
          if(fuel < 31) {tft1.fillRect(480, 305, -35, -((fuel+2)*(320/92)), TFT_RED);} // Display fuel as graph
          else if(fuel < 51) {tft1.fillRect(480, 305, -35, -((fuel+2)*(320/92)), TFT_YELLOW);}
          else {tft1.fillRect(480, 305, -35, -((fuel+2)*(320/92)), TFT_WHITE);}
          tft1.endWrite();

          canbusCode = RPM; // Switch to next PID
        } else if((millis() - timePrevious) > timeout) {
          globalLock = false; // Resets the global counter
          calcDelay(false); // End delay counter
          Serial.println("Time out of " + String(timeout) + "ms for FUEL!");
          canbusCode = RPM;
        }
        break;
      }
    }

    // Basic clock functions
    tft1.startWrite();
    tft1.setTextSize(1.4);
    tft1.drawString(timeStoped, 1, 215); // Stoped timer
    tft1.setTextSize(1.6);
    tft1.drawString(getGlobalClock(), 1, 270); // millis global timer
    tft1.endWrite();

    // Basic system health information
    cycle++;
    systemDelay = millis() - systemDelayPrevious;
    tft2.startWrite();
    tft2.setTextSize(0.4);
    tft2.drawString(String("Loop Delay :: " + String(String(systemDelay) +"ms")), 204, 304);
    tft2.endWrite();
    Serial.print(":>:>:> System health >:>:>\nCycle #"); Serial.println(cycle);
    Serial.print(" :: Delay "); Serial.print(systemDelay); Serial.println("ms");
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

void loopCanBus2(void * parameter) {
  /*
    This function will loop indefinitely and is the responsible for complementaring the 'loopCanBus1' function. 
  
    It has the 'void *parameter' attribute because of the assigning tasks function. No need to provide a value and it can be replaced by 'NULL'.
  */

  for(;;) {
    readCanBusMessages(); // Read CANBUS line
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}