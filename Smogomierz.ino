/*
  ESP8266 core for Arduino - 3.0.2 // NodeMCU 1.0; Flash Size: 4MB (FS:1MB OTA:~1019KB)
  Arduino core for the ESP32 - 1.0.6!! // 2.0.0 NOT SUPPORTED!

  Adafruit Unified Sensor - 1.1.4
  DallasTemperature - 3.8.0
*/

// ****** CHOOSE(uncomment) ONLY ONE!!! ******

#define INTL_OLD  // old translataion system
// #define INTL_PL  // polish translataion // EXPERIMENTAL!
// #define INTL_EN  // english translataion // EXPERIMENTAL!

// *******************************************

// ****** CHOOSE(uncomment) ONLY ONE!!! ******

#define DUSTSENSOR_PMS5003_7003_BME280_0x76 // PMS5003 / PMS7003 - BME280_0x76
// #define DUSTSENSOR_PMS5003_7003_BME280_0x77 // PMS5003 / PM§S7003 - BME280_0x77
// #define DUSTSENSOR_SDS011_21 // Nova Fitness SDS011 / SDS021
// #define DUSTSENSOR_HPMA115S0 // Honeywell HPMA115S0
// #define DUSTSENSOR_SPS30 // Sensirion SPS30

// *******************************************

#define ASYNC_WEBSERVER_ON
#define DISABLE_SMOGLIST

/*

   ESP8266

  Podłączenie czujnikow dla ESP8266 NodeMCU:
  BME280/BMP280: VIN - 3V; GND - G; SCL - D4; SDA - D3
  SHT1x: VIN - 3V; GND - G; SCL - D5; DATA/SDA - D6 wymaga rezystora 10k podłaczonego do VCC
  SHT21/HTU21D: VIN - 3V; GND - G; SCL - D5; SDA - D6
  DHT22: VIN - 3V; GND - G; D7
  DS18B20: VIN - 3V; GND - G; D5 - 4.7k Ohm resistor!
  PMS5003/7003: VIN - VIN/5V; GND - G; Zielony/TX - D1; Niebieski/RX - D2
  HPMA115S0: VIN - VIN/5V; GND - G; TX - D1; RX - D2
  SDS011/21: VIN - 5V; GND - G; TX - D1; RX - D2
  Sensirion SPS30: VIN - 5V; GND - G; TX - D1; RX - D2

  Connection of sensors on ESP8266 NodeMCU:
  BME280/BMP280: VIN - 3V; GND - G; SCL - D4; SDA - D3
  SHT1x: VIN - 3V; GND - G; SCL - D5; DATA/SDA - D6 required pull-up resistor 10k to VCC
  SHT21/HTU21D: VIN - 3V; GND - G; SCL - D5; SDA - D6
  DHT22: VIN - 3V; GND - G; D7
  DS18B20: VIN - 3V; GND - G; D5 - 4.7k Ohm resistor!
  PMS5003/7003: VIN - VIN/5V; GND - G; Green/TX - D1; Blue/RX - D2
  HPMA115S0: VIN - VIN/5V; GND - G; TX - D1; RX - D2
  SDS011/21: VIN - 5V; GND - G; TX - D1; RX - D2
  Sensirion SPS30: VIN - 5V; GND - G; TX - D1; RX - D2


   ESP32

  Podłączenie czujnikow dla ESP32:
  BME280/BMP280: VIN - 3V; GND - G; SCL - D17; SDA - D16
  SHT1x: VIN - 3V; GND - G; SCL - D5; DATA/SDA - D6 wymaga rezystora 10k podłaczonego do VCC
  SHT21/HTU21D: VIN - 3V; GND - G; SCL - D5; SDA - D6
  DHT22: VIN - 3V; GND - G; D7
  DS18B20: VIN - 3V; GND - G; D5 - 4.7k Ohm resistor!
  PMS5003/7003: VIN - VIN/5V; GND - G; TX - D5; RX - D4
  HPMA115S0: VIN - VIN/5V; GND - G; TX - D1; RX - D2
  SDS011/21: VIN - 5V; GND - G; TX - D5; RX - D4
  Sensirion SPS30: VIN - 5V; GND - G; TX - D5; RX - D4

  Connection of sensors on ESP32:
  BME280/BMP280: VIN - 3V; GND - G; SCL - D17; SDA - D16
  SHT1x: VIN - 3V; GND - G; SCL - D5; DATA/SDA - D6 required pull-up resistor 10k to VCC
  SHT21/HTU21D: VIN - 3V; GND - G; SCL - D5; SDA - D6
  DHT22: VIN - 3V; GND - G; D7
  DS18B20: VIN - 3V; GND - G; D5 - 4.7k Ohm resistor!
  PMS5003/7003: VIN - VIN/5V; GND - G; TX - D5; RX - D4
  HPMA115S0: VIN - VIN/5V; GND - G; TX - D1; RX - D2
  SDS011/21: VIN - 5V; GND - G; TX - D5; RX - D4
  Sensirion SPS30: VIN - 5V; GND - G; TX - D5; RX - D4
*/

/*
  ESP8266 PMS7003/BME280_0x76 - NodeMCU 1.0 - 1M SPIFFS --- FS:1MB OTA: ~1019KB

  Szkic używa 580548 bajtów (55%) pamięci programu. Maksimum to 1044464 bajtów.
  Zmienne globalne używają 45888 bajtów (56%) pamięci dynamicznej, pozostawiając 36032 bajtów dla zmiennych lokalnych. Maksimum to 81920 bajtów.

  ASYNC_WEBSERVER_ON + INTL_OLD

  Szkic używa 694529 bajtów (66%) pamięci programu. Maksimum to 1044464 bajtów.
  Zmienne globalne używają 46688 bajtów (56%) pamięci dynamicznej, pozostawiając 35232 bajtów dla zmiennych lokalnych. Maksimum to 81920 bajtów.

  Szkic używa 695897 bajtów (66%) pamięci programu. Maksimum to 1044464 bajtów.
  Zmienne globalne używają 46800 bajtów (57%) pamięci dynamicznej, pozostawiając 35120 bajtów dla zmiennych lokalnych. Maksimum to 81920 bajtów.

  Szkic używa 691393 bajtów (66%) pamięci programu. Maksimum to 1044464 bajtów.
  Zmienne globalne używają 46876 bajtów (57%) pamięci dynamicznej, pozostawiając 35044 bajtów dla zmiennych lokalnych. Maksimum to 81920 bajtów.

  ASYNC_WEBSERVER_ON + INTL_PL

  Szkic używa 662541 bajtów (63%) pamięci programu. Maksimum to 1044464 bajtów.
  Zmienne globalne używają 40528 bajtów (49%) pamięci dynamicznej, pozostawiając 41392 bajtów dla zmiennych lokalnych. Maksimum to 81920 bajtów.


  ================================================================================================================================================

  ESP32 Dev Module PMS7003/BME280_0x76 - 1.9MB APP with OTA - 190KB SPIFFS

  Szkic używa 1375786 bajtów (69%) pamięci programu. Maksimum to 1966080 bajtów.
  Zmienne globalne używają 58664 bajtów (17%) pamięci dynamicznej, pozostawiając 269016 bajtów dla zmiennych lokalnych. Maksimum to 327680 bajtów.

  Szkic używa 1377866 bajtów (70%) pamięci programu. Maksimum to 1966080 bajtów.
  Zmienne globalne używają 58656 bajtów (17%) pamięci dynamicznej, pozostawiając 269024 bajtów dla zmiennych lokalnych. Maksimum to 327680 bajtów.

  *** init homekit support:

  Szkic używa 1543130 bajtów (78%) pamięci programu. Maksimum to 1966080 bajtów.
  Zmienne globalne używają 60808 bajtów (18%) pamięci dynamicznej, pozostawiając 266872 bajtów dla zmiennych lokalnych. Maksimum to 327680 bajtów.

  ASYNC_WEBSERVER_ON

  Szkic używa 1477490 bajtów (75%) pamięci programu. Maksimum to 1966080 bajtów.
  Zmienne globalne używają 58976 bajtów (17%) pamięci dynamicznej, pozostawiając 268704 bajtów dla zmiennych lokalnych. Maksimum to 327680 bajtów.

  Szkic używa 1477750 bajtów (75%) pamięci programu. Maksimum to 1966080 bajtów.
  Zmienne globalne używają 59024 bajtów (18%) pamięci dynamicznej, pozostawiając 268656 bajtów dla zmiennych lokalnych. Maksimum to 327680 bajtów.

*/

#include <Arduino.h>
#include "FS.h"
#include <ArduinoJson.h> // 6.9.0 or later
#ifdef ASYNC_WEBSERVER_ON
#include "src/WiFiManager/ESPAsyncWiFiManager.h" // https://github.com/alanswx/ESPAsyncWiFiManager // 5.11.2021
#else
#include "src/WiFiManager/WiFiManager.h" // https://github.com/tzapu/WiFiManager/tree/development // 5.11.2021 DEV
#endif
#ifdef ARDUINO_ARCH_ESP8266
#ifndef DUSTSENSOR_PMS5003_7003_BME280_0x77
#include "src/libs/esp8266/bme280_0x76.h" // https://github.com/zen/BME280_light // CUSTOMIZED! 5.11.2021
#else
#include "src/libs/esp8266/bme280_0x77.h" // https://github.com/zen/BME280_light // CUSTOMIZED! 5.11.2021
#endif
#elif defined ARDUINO_ARCH_ESP32
#include "src/libs/esp32/Adafruit_BME280.h" // https://github.com/Takatsuki0204/BME280-I2C-ESP32 // 5.11.2021
#endif

#include "src/libs/HTU2xD_SHT2x_Si70xx.h" // https://github.com/enjoyneering/HTU2xD_SHT2x_Si70xx // 5.11.2021
#include "src/libs/Adafruit_BMP280.h" // https://github.com/adafruit/Adafruit_BMP280_Library // 5.11.2021
#include "src/libs/SHT1x.h" // https://github.com/practicalarduino/SHT1x // 5.11.2021
#include "src/libs/DHT.h" // https://github.com/adafruit/DHT-sensor-library // 5.11.2021

#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
#include "src/libs/pms.h" // https://github.com/fu-hsi/PMS // 5.11.2021
#elif defined DUSTSENSOR_SDS011_21
#ifdef ARDUINO_ARCH_ESP8266
#include "src/libs/esp8266/SdsDustSensor.h" // SDS011/SDS021 - https://github.com/lewapek/sds-dust-sensors-arduino-library // 5.11.2021
#elif defined ARDUINO_ARCH_ESP32
// #include "src/libs/esp8266/SdsDustSensor.h" // SDS011/SDS021 - https://github.com/lewapek/sds-dust-sensors-arduino-library // 5.11.2021
#include "src/libs/esp32/SDS011.h" // https://github.com/ricki-z/SDS011 // 5.11.2021
#endif
#elif defined DUSTSENSOR_HPMA115S0
#include "src/libs/hpma115S0.h" // https://github.com/hpsaturn/HPMA115S0 // 5.11.2021
#elif defined DUSTSENSOR_SPS30
#include "src/libs/sps30.h" // https://github.com/paulvha/sps30 // CUSTOMIZED! 5.11.2021
#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
#include "src/libs/pms.h" // https://github.com/fu-hsi/PMS // 5.11.2021
#endif

#include "src/smogly_spiffs.h"
#include "config.h"
#include "defaultConfig.h"

#include "src/autoupdate.h"

#ifndef DISABLE_SMOGLIST
#include "src/services/smoglist.h"
#endif
#include "src/services/luftdaten.h"
#ifdef ARDUINO_ARCH_ESP32
#include "src/services/airmonitor.h"
#endif
#include "src/services/thing_speak.h"
#include "src/services/aqieco.h"
#include "src/services/InfluxDbV2.h" // https://github.com/davidgs/ESP8266_Influx_DB_V2 // CUSTOMIZED! 5.11.2021

//        it would be nice to update the InfluxDB library to
// #include "src/services/InfluxDB/InfluxDbClient.h" // https://github.com/tobiasschuerg/InfluxDB-Client-for-Arduino

#ifdef ARDUINO_ARCH_ESP8266 // ESP8266 core for Arduino - 2.6.3 or later
#ifdef ASYNC_WEBSERVER_ON
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#else
#include <ESP8266WebServer.h>
#endif
#include <ESP8266mDNS.h>
#ifndef ASYNC_WEBSERVER_ON
#include <ESP8266HTTPUpdateServer.h>
#endif
#include <SoftwareSerial.h>
#elif defined ARDUINO_ARCH_ESP32 // Arduino core for the ESP32 - 1.0.4-rc1 or later // at 1.0.3 autoupdate doesn't work !!!
#include <WiFi.h>
#include <WiFiClient.h>
#include <ESPmDNS.h>
#ifdef ASYNC_WEBSERVER_ON
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#else
#include <WebServer.h>
#endif
#include <Update.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <time.h>
#include <HardwareSerial.h>
#endif

#include <PubSubClient.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// TEMP/HUMI/PRESS Sensor config - START
// BME280 config
#ifdef ARDUINO_ARCH_ESP8266 // VIN - 3V; GND - G; SCL - D4; SDA - D3
#define ASCII_ESC 27
char bufout[10];
BME280<> BMESensor;
BME280<> BMESensor_2;
#elif defined ARDUINO_ARCH_ESP32 // VIN - 3V; GND - G; SCL - D17; SDA - D16
//#define I2C_SDA = FIRST_THP_SDA
//#define I2C_SCL = FIRST_THP_SCL
Adafruit_BME280 bme((uint8_t)FIRST_THP_SDA, (uint8_t)FIRST_THP_SCL); // I2C -- ONLY THE DEFAULT VALUES WORK
#endif

// BMP280 config
Adafruit_BMP280 bmp; //I2C

// Serial for SHT21/HTU21D config
// HTU21D  myHTU21D(HTU21D_RES_RH12_TEMP14);
HTU2xD_SHT2x_SI70xx ht2x(HTU2xD_SENSOR, HUMD_12BIT_TEMP_14BIT); //sensor type, resolution

// DHT22 config
//#define DHTPIN 13 // D7 on NodeMCU/WeMos board
#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321
DHT dht(FIRST_THP_SDA, DHTTYPE);

// SHT1x – Config
//#define dataPin 14 //D5
//#define clockPin 12 //D6
SHT1x sht1x(FIRST_THP_SDA, FIRST_THP_SCL);

// DS18B20 – Config
//const int DS18B20_WireBus = 14; // D5
//OneWire oneWire(FIRST_THP_SDA);
OneWire oneWire(14);
DallasTemperature DS18B20(&oneWire);
// TEMP/HUMI/PRESS Sensor config - END

// DUST Sensor config - START

#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
//***PMSx003 - START***
#ifdef ARDUINO_ARCH_ESP8266
#ifdef ARDUINO_ESP8266_RELEASE_2_6_0
SoftwareSerial PMS_Serial; // only for esp8266 core 2.6.0
#else
SoftwareSerial PMS_Serial(DUST_TX, DUST_RX); // Change TX - D1 and RX - D2 pins -- esp8266 core 2.6.1 or later
#endif
PMS pms(PMS_Serial);
PMS::DATA data;
#elif defined ARDUINO_ARCH_ESP32
HardwareSerial PMS_Serial(1); // Change TX - D5 and RX - D4 pins
PMS pms(PMS_Serial);
PMS::DATA data;
#endif
//***PMSx003 - END***
#elif defined DUSTSENSOR_SDS011_21
//***SDS0x1 - START***
#ifdef ARDUINO_ARCH_ESP8266
// SDS011/21 config
SdsDustSensor sds(DUST_TX, DUST_RX); // Change TX - D1 and RX - D2 pins
#elif defined ARDUINO_ARCH_ESP32
// SDS011/21 config
HardwareSerial sds_port(2); // Change TX - D5 and RX - D4 pins
SDS011 my_sds;
int err;
float SDSpm25, SDSpm10;
#endif
//***SDS0x1 - END***
#elif defined DUSTSENSOR_HPMA115S0
//***HPMA115S0 - START***
#ifdef ARDUINO_ARCH_ESP8266
SoftwareSerial hpmaSerial(DUST_TX, DUST_RX); // TX/RX – D1/D2
HPMA115S0 hpma115S0(hpmaSerial);
#elif defined ARDUINO_ARCH_ESP32
HardwareSerial hpmaSerial(1); // Change TX - D5 and RX - D4 pins
HPMA115S0 hpma115S0(hpmaSerial);
#endif
unsigned int hpma115S0_pm25, hpma115S0_pm10;
//***HPMA115S0 - END***
#elif defined DUSTSENSOR_SPS30
//***SPS30 - START***
#ifdef ARDUINO_ARCH_ESP8266
#define SP30_COMMS I2C_COMMS
#elif defined ARDUINO_ARCH_ESP32
#define SP30_COMMS SERIALPORT1
#endif
#define SPS30_AUTOCLEANINTERVAL -1
#define SPS30_PERFORMCLEANNOW 1
#define SPS30_DEBUG 0
// function prototypes (sometimes the pre-processor does not create prototypes themself on ESPxx)
void ErrtoMess(char *mess, uint8_t r);
void Errorloop(char *mess, uint8_t r);
void GetDeviceInfo();
bool read_sps30_data();
// create constructor
SPS30 sps30;
float SPS30_PM1, SPS30_PM25, SPS30_PM4, SPS30_PM10;
//***SPS30 - END***
#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
//***PMSx003 - START***
#ifdef ARDUINO_ARCH_ESP8266
#ifdef ARDUINO_ESP8266_RELEASE_2_6_0
SoftwareSerial PMS_Serial; // only for esp8266 core 2.6.0
#else
SoftwareSerial PMS_Serial(DUST_TX, DUST_RX); // Change TX - D1 and RX - D2 pins -- esp8266 core 2.6.1 or later
#endif
PMS pms(PMS_Serial);
PMS::DATA data;
#elif defined ARDUINO_ARCH_ESP32
HardwareSerial PMS_Serial(1); // Change TX - D5 and RX - D4 pins
PMS pms(PMS_Serial);
PMS::DATA data;
#endif
//***PMSx003 - END***
#endif

// DUST Sensor config - END

static char device_name[32];

static bool shouldReboot = false;
static unsigned long rebootTimestamp = 0;
static inline void scheduleReboot() {
  shouldReboot = true;
  rebootTimestamp = millis();
}

static unsigned long DUST_interval = 60UL * 1000UL; // 1 minute
unsigned long previous_DUST_Millis = 0;

static unsigned long SENDING_FREQUENCY_interval = 60UL * 1000UL; // 1 minute
unsigned long previous_SENDING_FREQUENCY_Millis = 0;

static unsigned long SENDING_FREQUENCY_AIRMONITOR_interval = 60UL * 1000UL; // 1 minute
unsigned long previous_SENDING_FREQUENCY_AIRMONITOR_Millis = 0;

static unsigned long SENDING_DB_FREQUENCY_interval = 60UL * 1000UL; // 1 minute
unsigned long previous_SENDING_DB_FREQUENCY_Millis = 0;

static unsigned long TwoSec_interval = 2UL * 1000UL; // 2 second
unsigned long previous_2sec_Millis = 0;

static unsigned long WIFI_RECONNECT_interval = 60UL * 1000UL; // 1 minute
unsigned long previous_WIFI_RECONNECT_Millis = 0;

static unsigned long LUFTDATEN_ID_RETRY_interval = 5UL * 60UL * 1000UL; // 5 minutes
unsigned long previous_LUFTDATEN_ID_RETRY_Millis = 0;

static unsigned long REBOOT_interval = 24UL * 60UL * 60UL * 1000UL; // 24 hours
unsigned long previous_REBOOT_Millis = 0;

static unsigned long THP_CACHE_interval = 10UL * 1000UL; // 10 seconds
unsigned long previous_THP_Millis = 0;
static bool thpValid = false;

// unsigned long time_now_temp = 0;

#define MAX_PM_MEASUREMENTS 60
void averagePMCount(unsigned char count);
#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77) || (!defined(DUSTSENSOR_SDS011_21) && !defined(DUSTSENSOR_HPMA115S0) && !defined(DUSTSENSOR_SPS30))
#define USE_NONBLOCKING_PMS_SLEEP 1
enum PMSSleepState {
  PMS_STATE_IDLE,
  PMS_STATE_WARMUP,
  PMS_STATE_WAIT_READ,
  PMS_STATE_WAIT_INTERVAL
};
static PMSSleepState pmsSleepState = PMS_STATE_IDLE;
static unsigned long pmsStateMillis = 0;
static unsigned char pmsSampleCount = 0;
static unsigned char pmsAttemptCount = 0;
#endif
#ifdef DUSTSENSOR_SPS30
static unsigned short pmMeasurements[MAX_PM_MEASUREMENTS][4];
#else
static unsigned short pmMeasurements[MAX_PM_MEASUREMENTS][3];
#endif

static unsigned char iPM = 0;
static unsigned short averagePM1, averagePM25, averagePM4, averagePM10 = 0;
static float currentTemperature, currentHumidity, currentPressure = 0;
// float currentTemperature_THP1, currentHumidity_THP1, currentPressure_THP1 = 0;
// float currentTemperature_THP2, currentHumidity_THP2, currentPressure_THP2 = 0;
static float calib = 1;

static bool need_update = false;
char SERVERSOFTWAREVERSION[32] = "";
char CURRENTSOFTWAREVERSION[32] = "";

#ifdef ASYNC_WEBSERVER_ON
AsyncWebServer server(80);
#else
#ifdef ARDUINO_ARCH_ESP8266
ESP8266WebServer WebServer(80);
ESP8266HTTPUpdateServer httpUpdater;
#elif defined ARDUINO_ARCH_ESP32
WebServer WebServer(80);
#endif
#endif

WiFiClient espClient;
PubSubClient mqttclient(espClient);

// https://github.com/Yurik72/ESPHap
// HomeKit -- START
#ifdef ARDUINO_ARCH_ESP32
#include <SPIFFS.h>
#endif

#ifdef ARDUINO_ARCH_ESP8266
#include "coredecls.h"
#endif

#ifdef ARDUINO_ARCH_ESP32
extern "C" {
#include "homeintegration.h"  // https://github.com/Yurik72/ESPHap
}
#endif

#ifdef ARDUINO_ARCH_ESP8266
// #include "homekitintegrationcpp.h" // https://github.com/Yurik72/ESPHap/issues/14 << !!!!
#endif

#ifdef ARDUINO_ARCH_ESP32
#include <hapfilestorage/hapfilestorage.hpp>

homekit_service_t* hapservice = {0};
String pair_file_name = "/homekit_pair.dat";

homekit_service_t* homekit_temperature = NULL;
homekit_service_t* homekit_humidity = NULL;
homekit_service_t* homekit_pm10_level = NULL;
homekit_service_t* homekit_pm25_level = NULL;

homekit_characteristic_t*  pm10_level_characteristic = NULL;
homekit_characteristic_t*  pm25_level_characteristic = NULL;

struct device_data_t {
  float homekit_temperature = 22.0;
  float homekit_humidity = 50.0;
  float homekit_pm10_level = 10.0;
  float homekit_pm25_level = 20.0;
};
device_data_t homekit_DeviceData;
#endif
// HomeKit -- END




#ifndef ASYNC_WEBSERVER_ON
WiFiManager wifiManager;
#endif

// check TEMP/HUMI/PRESS Sensor - START
bool checkHTU21DStatus() {
  int temperature_HTU21D_Int = int(ht2x.readTemperature());
  int humidity_HTU21D_Int = int(ht2x.readHumidity());
  if ((temperature_HTU21D_Int == 0 && humidity_HTU21D_Int == 0) || (temperature_HTU21D_Int == 255 && humidity_HTU21D_Int == 255)) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from HTU21D sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from HTU21D sensor!\n"));
#endif
    }
    return false;
  } else {
    return true;
  }
}

bool checkBmeStatus() {
#ifdef ARDUINO_ARCH_ESP8266
  float temperature_BME280 = BMESensor.temperature;
  float pressure_BME280 = BMESensor.seaLevelForAltitude(MYALTITUDE);
  float humidity_BME280 = BMESensor.humidity;
#elif defined ARDUINO_ARCH_ESP32
  float temperature_BME280 = bme.readTemperature();
  float pressure_BME280 = bme.seaLevelForAltitude(MYALTITUDE, (bme.readPressure() / 100.0F));
  float humidity_BME280 = bme.readHumidity();
#endif
  if (isnan(temperature_BME280) || isnan(pressure_BME280) || isnan(humidity_BME280) ||
      (int(temperature_BME280) == 0 && int(pressure_BME280) == 0 && int(humidity_BME280) == 0)) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from BME280 sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from BME280 sensor!\n"));
#endif
    }
    return false;
  } else {
    return true;
  }
}

bool checkBmpStatus() {
  int temperature_BMP_Int = bmp.readTemperature();
  int pressure_BMP_Int = bmp.readPressure();
  if (temperature_BMP_Int == 0 && pressure_BMP_Int == 0) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from BMP280 sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from BMP280 sensor!\n"));
#endif
    }
    return false;
  } else {
    return true;
  }
}

bool checkDHT22Status() {
  int humidity_DHT_Int = dht.readHumidity();
  int temperature_DHT_Int = dht.readTemperature();
  if (humidity_DHT_Int == 0 && temperature_DHT_Int == 0) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from DHT22 sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from DHT22 sensor!\n"));
#endif
    }
    return false;
  } else if (isnan(humidity_DHT_Int) && isnan(temperature_DHT_Int)) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from DHT22 sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from DHT22 sensor!\n"));
#endif
    }
    return false;
  } else {
    return true;
  }
}

bool checkSHT1xStatus() {
  int humidity_SHT1x_Int = sht1x.readHumidity();
  int temperature_SHT1x_Int = sht1x.readTemperatureC();
  if (humidity_SHT1x_Int == 0 && temperature_SHT1x_Int == 0) {
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from SHT1x sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from SHT1x sensor!\n"));
#endif
    }
    return false;
  } else {
    return true;
  }
}

bool checkDS18B20Status() {
  /*
    DS18B20.requestTemperatures();
    int temperature_DS18B20_Int = DS18B20.getTempCByIndex(0);
    if (temperature_DS18B20_Int == -127) {
    if (DEBUG) {
    #ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("No data from DS18B20 sensor!\n"));
    #elif defined ARDUINO_ARCH_ESP32
      Serial.println(("No data from DS18B20 sensor!\n"));
    #endif
    }
    return false;
    } else {
    return true;
    }
  */
  return true;
}
// check TEMP/HUMI/PRESS Sensor - END

void minutesToSeconds() {
  DUST_interval = 1000; // 1 second
  SENDING_FREQUENCY_interval = 1000;
  SENDING_DB_FREQUENCY_interval = 1000;
}

void MQTTreconnect() {
  // Loop until we're reconnected
#ifdef ARDUINO_ARCH_ESP8266
  if (!mqttclient.connected()) {
    Serial.print(F("Attempting MQTT connection..."));
    // Attempt to connect
    //if (mqttclient.connect("ESP8266Client", MQTT_USER, MQTT_PASSWORD)) {
    if (mqttclient.connect(device_name, MQTT_USER, MQTT_PASSWORD)) {
      Serial.println(F("connected"));
    } else {
      Serial.print(F("failed, rc="));
      Serial.print(mqttclient.state());
      Serial.println(F("\n"));
    }
  }
#elif defined ARDUINO_ARCH_ESP32
  if (!mqttclient.connected()) {
    Serial.print(("Attempting MQTT connection..."));
    // Attempt to connect
    //if (mqttclient.connect("ESP8266Client", MQTT_USER, MQTT_PASSWORD)) {
    if (mqttclient.connect(device_name, MQTT_USER, MQTT_PASSWORD)) {
      Serial.println(("connected"));
    } else {
      Serial.print(("failed, rc="));
      Serial.print(mqttclient.state());
      Serial.println(("\n"));
    }
  }
#endif
}

void set_I2C_PINS(String THP_PIN, int i) {
#ifdef ARDUINO_ARCH_ESP8266
  if (i == 1) {
    if (THP_PIN == "D1") {
      FIRST_THP_SDA = 5;
    } else if (THP_PIN == "D2") {
      FIRST_THP_SDA = 4;
    } else if (THP_PIN == "D3") {
      FIRST_THP_SDA = 0;
    } else if (THP_PIN == "D4") {
      FIRST_THP_SDA = 2;
    } else if (THP_PIN == "D5") {
      FIRST_THP_SDA = 14;
    } else if (THP_PIN == "D6") {
      FIRST_THP_SDA = 12;
    } else if (THP_PIN == "D7") {
      FIRST_THP_SDA = 13;
    } else if (THP_PIN == "D8") {
      FIRST_THP_SDA = 15;
    } else if (THP_PIN == "D16") {
      FIRST_THP_SDA = 16;
    } else if (THP_PIN == "D17") {
      FIRST_THP_SDA = 17;
    }
  } else if (i == 2) {
    if (THP_PIN == "D1") {
      FIRST_THP_SCL = 5;
    } else if (THP_PIN == "D2") {
      FIRST_THP_SCL = 4;
    } else if (THP_PIN == "D3") {
      FIRST_THP_SCL = 0;
    } else if (THP_PIN == "D4") {
      FIRST_THP_SCL = 2;
    } else if (THP_PIN == "D5") {
      FIRST_THP_SCL = 14;
    } else if (THP_PIN == "D6") {
      FIRST_THP_SCL = 12;
    } else if (THP_PIN == "D7") {
      FIRST_THP_SCL = 13;
    } else if (THP_PIN == "D8") {
      FIRST_THP_SCL = 15;
    } else if (THP_PIN == "D16") {
      FIRST_THP_SCL = 16;
    } else if (THP_PIN == "D17") {
      FIRST_THP_SCL = 17;
    }
  } else if (i == 3) {
    if (THP_PIN == "D1") {
      SECOND_THP_SDA = 5;
    } else if (THP_PIN == "D2") {
      SECOND_THP_SDA = 4;
    } else if (THP_PIN == "D3") {
      SECOND_THP_SDA = 0;
    } else if (THP_PIN == "D4") {
      SECOND_THP_SDA = 2;
    } else if (THP_PIN == "D5") {
      SECOND_THP_SDA = 14;
    } else if (THP_PIN == "D6") {
      SECOND_THP_SDA = 12;
    } else if (THP_PIN == "D7") {
      SECOND_THP_SDA = 13;
    } else if (THP_PIN == "D8") {
      SECOND_THP_SDA = 15;
    } else if (THP_PIN == "D16") {
      SECOND_THP_SDA = 16;
    } else if (THP_PIN == "D17") {
      SECOND_THP_SDA = 17;
    }
  } else if (i == 4) {
    if (THP_PIN == "D1") {
      SECOND_THP_SCL = 5;
    } else if (THP_PIN == "D2") {
      SECOND_THP_SCL = 4;
    } else if (THP_PIN == "D3") {
      SECOND_THP_SCL = 0;
    } else if (THP_PIN == "D4") {
      SECOND_THP_SCL = 2;
    } else if (THP_PIN == "D5") {
      SECOND_THP_SCL = 14;
    } else if (THP_PIN == "D6") {
      SECOND_THP_SCL = 12;
    } else if (THP_PIN == "D7") {
      SECOND_THP_SCL = 13;
    } else if (THP_PIN == "D8") {
      SECOND_THP_SCL = 15;
    } else if (THP_PIN == "D16") {
      SECOND_THP_SCL = 16;
    } else if (THP_PIN == "D17") {
      SECOND_THP_SCL = 17;
    }
  }
#elif defined ARDUINO_ARCH_ESP32
  if (i == 1) {
    if (THP_PIN == "D1") {
      FIRST_THP_SDA = 8;
    } else if (THP_PIN == "D2") {
      FIRST_THP_SDA = 9;
    } else if (THP_PIN == "D4") {
      FIRST_THP_SDA = 4;
    } else if (THP_PIN == "D5") {
      FIRST_THP_SDA = 5;
    } else if (THP_PIN == "D15") {
      FIRST_THP_SDA = 15;
    } else if (THP_PIN == "D16") {
      FIRST_THP_SDA = 16;
    } else if (THP_PIN == "D17") {
      FIRST_THP_SDA = 17;
    } else if (THP_PIN == "D18") {
      FIRST_THP_SDA = 18;
    } else if (THP_PIN == "D19") {
      FIRST_THP_SDA = 19;
    } else if (THP_PIN == "D21") {
      FIRST_THP_SDA = 21;
    } else if (THP_PIN == "D22") {
      FIRST_THP_SDA = 22;
    } else if (THP_PIN == "D23") {
      FIRST_THP_SDA = 23;
    }
  } else if (i == 2) {
    if (THP_PIN == "D1") {
      FIRST_THP_SCL = 8;
    } else if (THP_PIN == "D2") {
      FIRST_THP_SCL = 9;
    } else if (THP_PIN == "D4") {
      FIRST_THP_SCL = 4;
    } else if (THP_PIN == "D5") {
      FIRST_THP_SCL = 5;
    } else if (THP_PIN == "D15") {
      FIRST_THP_SCL = 15;
    } else if (THP_PIN == "D16") {
      FIRST_THP_SCL = 16;
    } else if (THP_PIN == "D17") {
      FIRST_THP_SCL = 17;
    } else if (THP_PIN == "D18") {
      FIRST_THP_SCL = 18;
    } else if (THP_PIN == "D19") {
      FIRST_THP_SCL = 19;
    } else if (THP_PIN == "D21") {
      FIRST_THP_SCL = 21;
    } else if (THP_PIN == "D22") {
      FIRST_THP_SCL = 22;
    } else if (THP_PIN == "D23") {
      FIRST_THP_SCL = 23;
    }
  } else if (i == 3) {
    if (THP_PIN == "D1") {
      SECOND_THP_SDA = 8;
    } else if (THP_PIN == "D2") {
      SECOND_THP_SDA = 9;
    } else if (THP_PIN == "D4") {
      SECOND_THP_SDA = 4;
    } else if (THP_PIN == "D5") {
      SECOND_THP_SDA = 5;
    } else if (THP_PIN == "D15") {
      SECOND_THP_SDA = 15;
    } else if (THP_PIN == "D16") {
      SECOND_THP_SDA = 16;
    } else if (THP_PIN == "D17") {
      SECOND_THP_SDA = 17;
    } else if (THP_PIN == "D18") {
      SECOND_THP_SDA = 18;
    } else if (THP_PIN == "D19") {
      SECOND_THP_SDA = 19;
    } else if (THP_PIN == "D21") {
      SECOND_THP_SDA = 21;
    } else if (THP_PIN == "D22") {
      SECOND_THP_SDA = 22;
    } else if (THP_PIN == "D23") {
      SECOND_THP_SDA = 23;
    }
  } else if (i == 4) {
    if (THP_PIN == "D1") {
      SECOND_THP_SCL = 8;
    } else if (THP_PIN == "D2") {
      SECOND_THP_SCL = 9;
    } else if (THP_PIN == "D4") {
      SECOND_THP_SCL = 4;
    } else if (THP_PIN == "D5") {
      SECOND_THP_SCL = 5;
    } else if (THP_PIN == "D15") {
      SECOND_THP_SCL = 15;
    } else if (THP_PIN == "D16") {
      SECOND_THP_SCL = 16;
    } else if (THP_PIN == "D17") {
      SECOND_THP_SCL = 17;
    } else if (THP_PIN == "D18") {
      SECOND_THP_SCL = 18;
    } else if (THP_PIN == "D19") {
      SECOND_THP_SCL = 19;
    } else if (THP_PIN == "D21") {
      SECOND_THP_SCL = 21;
    } else if (THP_PIN == "D22") {
      SECOND_THP_SCL = 22;
    } else if (THP_PIN == "D23") {
      SECOND_THP_SCL = 23;
    }
  }
#endif
}

void set_SERIAL_PINS(String DUST_PIN, int i) {
#ifdef ARDUINO_ARCH_ESP8266
  if (i == 1) {
    if (DUST_PIN == "D1") {
      DUST_TX = 5;
    } else if (DUST_PIN == "D2") {
      DUST_TX = 4;
    } else if (DUST_PIN == "D3") {
      DUST_TX = 0;
    } else if (DUST_PIN == "D4") {
      DUST_TX = 2;
    } else if (DUST_PIN == "D5") {
      DUST_TX = 14;
    } else if (DUST_PIN == "D6") {
      DUST_TX = 12;
    } else if (DUST_PIN == "D7") {
      DUST_TX = 13;
    } else if (DUST_PIN == "D8") {
      DUST_TX = 15;
    } else if (DUST_PIN == "D16") {
      DUST_TX = 16;
    } else if (DUST_PIN == "D17") {
      DUST_TX = 17;
    }
  } else if (i == 2) {
    if (DUST_PIN == "D1") {
      DUST_RX = 5;
    } else if (DUST_PIN == "D2") {
      DUST_RX = 4;
    } else if (DUST_PIN == "D3") {
      DUST_RX = 0;
    } else if (DUST_PIN == "D4") {
      DUST_RX = 2;
    } else if (DUST_PIN == "D5") {
      DUST_RX = 14;
    } else if (DUST_PIN == "D6") {
      DUST_RX = 12;
    } else if (DUST_PIN == "D7") {
      DUST_RX = 13;
    } else if (DUST_PIN == "D8") {
      DUST_RX = 15;
    } else if (DUST_PIN == "D16") {
      DUST_RX = 16;
    } else if (DUST_PIN == "D17") {
      DUST_RX = 17;
    }
  }
#elif defined ARDUINO_ARCH_ESP32
  if (i == 1) {
    if (DUST_PIN == "D1") {
      DUST_TX = 8;
    } else if (DUST_PIN == "D2") {
      DUST_TX = 9;
    } else if (DUST_PIN == "D4") {
      DUST_TX = 4;
    } else if (DUST_PIN == "D5") {
      DUST_TX = 5;
    } else if (DUST_PIN == "D15") {
      DUST_TX = 15;
    } else if (DUST_PIN == "D16") {
      DUST_TX = 16;
    } else if (DUST_PIN == "D17") {
      DUST_TX = 17;
    } else if (DUST_PIN == "D18") {
      DUST_TX = 18;
    } else if (DUST_PIN == "D19") {
      DUST_TX = 19;
    } else if (DUST_PIN == "D21") {
      DUST_TX = 21;
    } else if (DUST_PIN == "D22") {
      DUST_TX = 22;
    } else if (DUST_PIN == "D23") {
      DUST_TX = 23;
    }
  } else if (i == 2) {
    if (DUST_PIN == "D1") {
      DUST_RX = 8;
    } else if (DUST_PIN == "D2") {
      DUST_RX = 9;
    } else if (DUST_PIN == "D4") {
      DUST_RX = 4;
    } else if (DUST_PIN == "D5") {
      DUST_RX = 5;
    } else if (DUST_PIN == "D15") {
      DUST_RX = 15;
    } else if (DUST_PIN == "D16") {
      DUST_RX = 16;
    } else if (DUST_PIN == "D17") {
      DUST_RX = 17;
    } else if (DUST_PIN == "D18") {
      DUST_RX = 18;
    } else if (DUST_PIN == "D19") {
      DUST_RX = 19;
    } else if (DUST_PIN == "D21") {
      DUST_RX = 21;
    } else if (DUST_PIN == "D22") {
      DUST_RX = 22;
    } else if (DUST_PIN == "D23") {
      DUST_RX = 23;
    }
  }
#endif
}

// default translation - english
#ifdef INTL_OLD
#include "intl/default_intl.h"
#include "src/translator.h"
#endif

#ifdef INTL_EN
#include "intl/new_default_intl.h"
#endif

#ifdef INTL_PL
#include "intl/new_intl_pl.h"
#endif

// all HTML content
#include "html/html-content.h"
#ifdef ASYNC_WEBSERVER_ON
#include "html/html-root.h"
#include "html/html-config.h"
#include "html/html-config-device.h"
#include "html/html-config-services.h"
#include "html/html-config-adv-mqtt.h"
#include "html/html-update.h"
#endif

// library doesnt support arguments :/
#ifdef ASYNC_WEBSERVER_ON
#include "src/smogly_asyncwebserver.h"
#else
#include "src/smogly_webserver.h"
#endif


void setup() {
  Serial.begin(115200);
  yield();

  fs_setup();
  yield();

  // deleteConfig();
  // yield();

  //temporary solution!
  if (SECOND_THP) {
    strcpy(SECOND_THP_MODEL, THP_MODEL);
  }


#ifdef ARDUINO_ARCH_ESP32
  disableCore0WDT();
  // disableCore1WDT(); // ESP32-solo-1 so only CORE0!
#endif

#ifdef INTL_OLD
  loadtranslation(SELECTED_LANGUAGE);
#endif
  yield();

  set_I2C_PINS(CONFIG_FIRST_THP_SDA, 1);
  set_I2C_PINS(CONFIG_FIRST_THP_SCL, 2);

  set_I2C_PINS(CONFIG_SECOND_THP_SDA, 3);
  set_I2C_PINS(CONFIG_SECOND_THP_SCL, 4);

  set_SERIAL_PINS(CONFIG_DUST_TX, 1);
  set_SERIAL_PINS(CONFIG_DUST_RX, 2);

  // DUST SENSOR setup - START
#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
  if (!strcmp(DUST_MODEL, "PMS7003")) {
#ifdef ARDUINO_ARCH_ESP8266
#ifdef ARDUINO_ESP8266_RELEASE_2_6_0
    PMS_Serial.begin(9600, DUST_TX, DUST_RX); // Change TX - D1 and RX - D2 pins -- only for esp8266 core 2.6.0
#elif defined(SWSERIAL_8N1)
    PMS_Serial.begin(9600, SWSERIAL_8N1, DUST_TX, DUST_RX); // Apply pins loaded from SPIFFS config
#else
    PMS_Serial.begin(9600); //PMSx003 serial -- esp8266 core 2.6.1 or later
#endif
#elif defined ARDUINO_ARCH_ESP32
    PMS_Serial.begin(9600, SERIAL_8N1, DUST_TX, DUST_RX); //PMSx003 serial
#endif
    if (FREQUENTMEASUREMENT == true) {
      pms.wakeUp();
#ifdef ASYNC_WEBSERVER_ON
      yield();
      delay(500);
#else
      delay(500);
#endif
      pms.activeMode();
    } else {
      pms.passiveMode();
#ifdef ASYNC_WEBSERVER_ON
      yield();
      delay(500);
#else
      delay(500);
#endif
      pms.sleep();
    }
  }
#elif defined DUSTSENSOR_SDS011_21
  if (!strcmp(DUST_MODEL, "SDS011/21")) {
#ifdef ARDUINO_ARCH_ESP8266
    sds.begin();  //SDS011/21 sensor begin
#elif defined ARDUINO_ARCH_ESP32
    sds_port.begin(9600, SERIAL_8N1, DUST_TX, DUST_RX);  //SDS011/21 sensor begin
    my_sds.begin(&sds_port);
#endif
    if (FREQUENTMEASUREMENT == true) {
#ifdef ARDUINO_ARCH_ESP8266
      sds.wakeup();
      sds.setQueryReportingMode().toString(); // ensures sensor is in 'query' reporting mode
      sds.setContinuousWorkingPeriod().toString(); // ensures sensor has continuous working period - default but not recommended
#elif defined ARDUINO_ARCH_ESP32
      err = my_sds.read(&SDSpm25, &SDSpm10);
      if (!err) {
        Serial.println(("Data from SDS011!\n"));
      }
#endif
    } else {
#ifdef ARDUINO_ARCH_ESP8266
      sds.setCustomWorkingPeriod(1);
      WorkingStateResult state = sds.sleep();
#elif defined ARDUINO_ARCH_ESP32
      err = my_sds.read(&SDSpm25, &SDSpm10);
      if (!err) {
        Serial.println(("Data from SDS011!\n"));
      }
#endif
    }
  }

#ifdef ASYNC_WEBSERVER_ON
  yield();
#else
  delay(10);
#endif

#elif defined DUSTSENSOR_HPMA115S0
  if (!strcmp(DUST_MODEL, "HPMA115S0")) {
#ifdef ARDUINO_ARCH_ESP8266
    hpmaSerial.begin(9600); //HPMA115S0 serial
#elif defined ARDUINO_ARCH_ESP32
    hpmaSerial.begin(9600, SERIAL_8N1, DUST_TX, DUST_RX); //HPMA115S0 serial
#endif
#ifdef ASYNC_WEBSERVER_ON
    yield();
#else
    delay(100);
#endif
    if (FREQUENTMEASUREMENT == true) {
      hpma115S0.Init();
#ifdef ASYNC_WEBSERVER_ON
      yield();
#else
      delay(100);
#endif
      hpma115S0.EnableAutoSend();
#ifdef ASYNC_WEBSERVER_ON
      yield();
#else
      delay(100);
#endif
      hpma115S0.StartParticleMeasurement();
    } else {
      hpma115S0.Init();
#ifdef ASYNC_WEBSERVER_ON
      yield();
#else
      delay(100);
#endif
      hpma115S0.StopParticleMeasurement();
    }
  }
#ifdef ASYNC_WEBSERVER_ON
  yield();
#else
  delay(10);
#endif
#elif defined DUSTSENSOR_SPS30
  if (!strcmp(DUST_MODEL, "SPS30")) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("Trying to connect to SPS30..."));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("Trying to connect to SPS30..."));
#endif
    // set driver debug level
    sps30.EnableDebugging(SPS30_DEBUG);

    // set pins to use for softserial and Serial1 on ESP32
    if (DUST_TX != 0 && DUST_RX != 0) sps30.SetSerialPin(DUST_RX, DUST_TX);

    // Begin communication channel;
    if (sps30.begin(SP30_COMMS) == false) {
      Errorloop("could not initialize communication channel.", 0);
    }

    // check for SPS30 connection
    if (sps30.probe() == false) {
      Errorloop("could not probe / connect with SPS30.", 0);
    } else {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Detected SPS30."));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Detected SPS30."));
#endif
    }
    // reset SPS30 connection
    if (sps30.reset() == false) {
      Errorloop("could not reset.", 0);
    }

    // read device info
    GetDeviceInfo();

    // do Auto Clean interval
    // SetAutoClean();

    // start measurement
    if (sps30.start() == true) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Measurement started"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Measurement started"));
#endif
    } else {
      Errorloop("Could NOT start measurement", 0);
    }
    // clean now requested
    if (SPS30_PERFORMCLEANNOW) {
      // clean now
      if (sps30.clean() == true) {
#ifdef ARDUINO_ARCH_ESP8266
        if (sps30.clean() == true) {
          Serial.println(F("fan-cleaning manually started\n"));
        } else {
          Serial.println(F("Could NOT manually start fan-cleaning\n"));
        }
#elif defined ARDUINO_ARCH_ESP32
        if (sps30.clean() == true) {
          Serial.println(("fan-cleaning manually started\n"));
        } else {
          Serial.println(("Could NOT manually start fan-cleaning\n"));
        }
#endif
      }
    }

    if (SP30_COMMS == I2C_COMMS) {
      if (sps30.I2C_expect() == 4) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F(" !!! Due to I2C buffersize only the SPS30 MASS concentration is available !!! \n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println((" !!! Due to I2C buffersize only the SPS30 MASS concentration is available !!! \n"));
#endif
      }
    }
  }
#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
  if (!strcmp(DUST_MODEL, "PMS7003")) {
#ifdef ARDUINO_ARCH_ESP8266
#ifdef ARDUINO_ESP8266_RELEASE_2_6_0
    PMS_Serial.begin(9600, DUST_TX, DUST_RX); // Change TX - D1 and RX - D2 pins -- only for esp8266 core 2.6.0
#elif defined(SWSERIAL_8N1)
    PMS_Serial.begin(9600, SWSERIAL_8N1, DUST_TX, DUST_RX); // Apply pins loaded from SPIFFS config
#else
    PMS_Serial.begin(9600); //PMSx003 serial -- esp8266 core 2.6.1 or later
#endif
#elif defined ARDUINO_ARCH_ESP32
    PMS_Serial.begin(9600, SERIAL_8N1, DUST_TX, DUST_RX); //PMSx003 serial
#endif
    if (FREQUENTMEASUREMENT == true) {
      pms.wakeUp();
#ifdef ASYNC_WEBSERVER_ON
      yield();
      delay(500);
#else
      delay(500);
#endif
      pms.activeMode();
    } else {
      pms.passiveMode();
#ifdef ASYNC_WEBSERVER_ON
      yield();
      delay(500);
#else
      delay(500);
#endif
      pms.sleep();
    }
  }
#endif

  yield();
  // DUST SENSOR setup - END

  if (DUST_TIME < 1) {
    DUST_TIME = 1;
  }
  if (NUMBEROFMEASUREMENTS < 1) {
    NUMBEROFMEASUREMENTS = 1;
  } else if (NUMBEROFMEASUREMENTS > MAX_PM_MEASUREMENTS) {
    NUMBEROFMEASUREMENTS = MAX_PM_MEASUREMENTS;
  }
  if (SENDING_FREQUENCY < DUST_TIME) {
    SENDING_FREQUENCY = DUST_TIME;
  }
  if (SENDING_DB_FREQUENCY == 0) {
    SENDING_DB_FREQUENCY = SENDING_FREQUENCY;
  }

  yield();

  if (FREQUENTMEASUREMENT == true) {
    minutesToSeconds();
  }

  if (strcmp(DUST_MODEL, "Non")) {
    DUST_interval = DUST_interval * DUST_TIME;
  }
  if (DEEPSLEEP_ON == true) {
    if (LUFTDATEN_ON or AQI_ECO_ON or AIRMONITOR_ON or SMOGLIST_ON or THINGSPEAK_ON or INFLUXDB_ON or MQTT_ON) {
      SENDING_FREQUENCY_interval = SENDING_FREQUENCY_interval * SENDING_FREQUENCY;
    }
#ifdef ARDUINO_ARCH_ESP32
#define uS_TO_S_FACTOR 1000000ULL  /* Conversion factor for micro seconds to seconds */
#define TIME_TO_SLEEP  int(SENDING_FREQUENCY_interval/1000)        /* Time ESP32 will go to sleep (in seconds) */
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
    Serial.println(("Setup ESP32 to sleep for every ") + String(TIME_TO_SLEEP) + (" Seconds\n"));
#endif
  } else {
    if (LUFTDATEN_ON or AQI_ECO_ON or AIRMONITOR_ON or SMOGLIST_ON) {
      SENDING_FREQUENCY_interval = SENDING_FREQUENCY_interval * SENDING_FREQUENCY;
      if (AIRMONITOR_ON) {
        if (SENDING_FREQUENCY < 3) {
          SENDING_FREQUENCY_AIRMONITOR_interval = SENDING_FREQUENCY_AIRMONITOR_interval * 3; // * 3 -- API restriction - <28 requests per hour
        } else {
          SENDING_FREQUENCY_AIRMONITOR_interval = SENDING_FREQUENCY_AIRMONITOR_interval * SENDING_FREQUENCY;
        }
      }
    }
    if (THINGSPEAK_ON or INFLUXDB_ON or MQTT_ON) {
      SENDING_DB_FREQUENCY_interval = SENDING_DB_FREQUENCY_interval * SENDING_DB_FREQUENCY;
    }
  }
  /*
    Serial.println("SENDING_FREQUENCY: " + String(SENDING_FREQUENCY));
    Serial.println("SENDING_FREQUENCY_AIRMONITOR_interval: " + String(SENDING_FREQUENCY_AIRMONITOR_interval));
    Serial.println("SENDING_FREQUENCY_interval: " + String(SENDING_FREQUENCY_interval));
    Serial.println("DUST_TIME: " + String(DUST_TIME));
    Serial.println("SENDING_DB_FREQUENCY: " + String(SENDING_DB_FREQUENCY));
    Serial.println("");
  */
  yield();

  // TEMP/HUMI/PRESS Sensor seturp - START
  if (!strcmp(THP_MODEL, "BME280")) {
#ifdef ARDUINO_ARCH_ESP8266
    //Wire.begin(0, 2);
    //Wire.begin(FIRST_THP_SDA, FIRST_THP_SCL);
    BMESensor.begin(FIRST_THP_SDA, FIRST_THP_SCL);
    if (SECOND_THP) {
      BMESensor_2.begin(SECOND_THP_SDA, SECOND_THP_SCL);
    }
#elif defined ARDUINO_ARCH_ESP32
    // #define BME280_ADD 0x76
    // bme.begin(BME280_ADD);
    // bme.begin();
    bool bmeStatus = bme.begin();
    if (!bmeStatus) {
      Serial.println("\nCould not find a valid BME280 sensor, check wiring!\n");
    }
#endif
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    //Wire.begin(0, 2);
    Wire.begin(FIRST_THP_SDA, FIRST_THP_SCL);
    bmp.begin();
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    ht2x.begin();
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    dht.begin(FIRST_THP_SDA);
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    DS18B20.begin();
  }

  yield();
  // TEMP/HUMI/PRESS Sensor setup - END

  if (strcmp(THP_MODEL, "Non") != 0) {
    takeTHPMeasurements();
    previous_THP_Millis = millis();
  }

  // get ESP id
  if (DEVICENAME_AUTO) {
#ifdef ARDUINO_ARCH_ESP8266
    snprintf(device_name, sizeof(device_name), "Smogly-%06X", ESP.getChipId());
#elif defined ARDUINO_ARCH_ESP32
    snprintf(device_name, sizeof(device_name), "Smogly-%06X", (uint32_t)(ESP.getEfuseMac() & 0xFFFFFF));
#endif
  } else {
    strncpy(device_name, DEVICENAME, sizeof(device_name) - 1);
    device_name[sizeof(device_name) - 1] = '\0';
  }

#ifdef ARDUINO_ARCH_ESP8266
  Serial.print(F("Device name: "));
#elif defined ARDUINO_ARCH_ESP32
  Serial.print(("Device name: "));
#endif
  Serial.println(device_name);

#ifdef ASYNC_WEBSERVER_ON
  DNSServer dns;
  AsyncWiFiManager wifiManager(&server, &dns);
  wifiManager.setConnectTimeout(15);
  wifiManager.setConfigPortalTimeout(180);
#else
  wifiManager.setCountry("US");
  wifiManager.setConnectTimeout(15);
  wifiManager.setConfigPortalTimeout(180);
#endif

  WiFi.persistent(true);
  WiFi.mode(WIFI_STA);
#ifdef ARDUINO_ARCH_ESP8266
  WiFi.setAutoConnect(true);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.hostname(device_name);
#elif defined ARDUINO_ARCH_ESP32
  WiFi.setHostname(device_name);
#endif
  WiFi.setAutoReconnect(true);

#ifdef ASYNC_WEBSERVER_ON
  bool wifiConnected = wifiManager.autoConnect(device_name, NULL, 3, 2000);
#else
  bool wifiConnected = wifiManager.autoConnect(device_name);
#endif

  if (wifiConnected) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("connected...yeey :)"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("connected...yeey :)"));
#endif
    WiFi.mode(WIFI_STA); // https://github.com/hackerspace-silesia/Smogomierz/issues/47#issue-496810438
    WiFi.setAutoReconnect(true);
#ifdef ARDUINO_ARCH_ESP8266
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
#elif defined ARDUINO_ARCH_ESP32
    WiFi.setSleep(false); // https://github.com/espressif/arduino-esp32/issues/962#issuecomment-522899519
#endif
  } else {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("WiFi connection/portal timed out"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("WiFi connection/portal timed out"));
#endif
    // If saved WiFi credentials exist (e.g. router was temporarily offline after power loss),
    // reboot and retry connecting automatically instead of staying stuck in AP mode.
    if (WiFi.SSID().length() > 0) {
      delay(1000);
      ESP.restart();
    }
#ifndef ASYNC_WEBSERVER_ON
    wifiManager.setConfigPortalBlocking(false);
#endif
  }
#ifdef ASYNC_WEBSERVER_ON
  yield();
#else
  delay(250);
#endif

#ifdef ASYNC_WEBSERVER_ON
#ifdef ARDUINO_ARCH_ESP8266
  Serial.println(F("\nIP Address: ") + String(WiFi.localIP().toString()) + F("\n"));
  Serial.print(F("HTTPServer ready! http://") + String(device_name) + F(".local/\n"));
#elif defined ARDUINO_ARCH_ESP32
  Serial.println(("\nIP Address: ") + String(WiFi.localIP().toString()) + ("\n"));
  Serial.print("HTTPServer ready! http://" + String(device_name) + ".local/\n");
#endif
#endif

  // initialize CURRENTSOFTWAREVERSION for UI display
  {
    String swStr = String(SOFTWAREVERSION);
    int buildIdx = swStr.indexOf("build");
    if (buildIdx > 0) {
      swStr = swStr.substring(0, buildIdx - 1);
    }
    strncpy(CURRENTSOFTWAREVERSION, swStr.c_str(), sizeof(CURRENTSOFTWAREVERSION) - 1);
    CURRENTSOFTWAREVERSION[sizeof(CURRENTSOFTWAREVERSION) - 1] = '\0';
  }

  // check update (only when AUTOUPDATE_ON is enabled)
  if (AUTOUPDATE_ON) {
    unsigned char checkUpdate_x = 0;
    if (checkUpdate(checkUpdate_x) == true) {
      need_update = true;
    } else {
      need_update = false;
    }
  } else {
    need_update = false;
  }

  if (MQTT_ON) {
    mqttclient.setServer(MQTT_HOST, MQTT_PORT);
    mqttclient.setSocketTimeout(2);
  }

  if (INFLUXDB_ON) {

  }

  //  ASYNC_WebServer config - Start
#ifdef ASYNC_WEBSERVER_ON
  server.on("/", HTTP_GET, handle_root);
  server.on("/config", HTTP_GET, handle_config);
  server.on("/config_device_save", HTTP_POST, handle_config_device_save);
  server.on("/config_device", HTTP_GET, handle_config_device);
  server.on("/config_services_save", HTTP_POST, handle_config_services_save);
  server.on("/config_services", HTTP_GET, handle_config_services);
  server.on("/config_adv_mqtt_save", HTTP_POST, handle_adv_mqtt_config_save);
  server.on("/config_adv_mqtt", HTTP_GET, handle_adv_mqtt_config);
  server.on("/update", HTTP_GET, handle_update);
  server.on("/update_done", HTTP_POST, handle_update_done, handle_update_progress_cb);
  server.on("/api", HTTP_GET, handle_api);
  server.on("/erase_wifi", HTTP_GET, erase_wifi);
  server.on("/restore_config", HTTP_GET, restore_config);
  server.on("/fwupdate", HTTP_GET, fwupdate);
  server.on("/autoupdate_on", HTTP_GET, autoupdate_on);
  server.on("/homekit_reset", HTTP_GET, homekit_reset);
  server.on("/homekit_on", HTTP_GET, homekit_on);
  server.on("/homekit_off", HTTP_GET, homekit_off);
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(204);
  });
  //server.on("/logout", HTTP_GET, logout);
  server.onNotFound([](AsyncWebServerRequest *request) {
    request->send(404, "text/plain", "Not found");
  });
#else
  //  WebServer config - Start
  WebServer.on("/", HTTP_GET,  handle_root);
  WebServer.on("/config", HTTP_GET, handle_config);
  WebServer.on("/config_device", HTTP_POST, handle_config_device_post);
  WebServer.on("/config_device", HTTP_GET, handle_config_device);
  WebServer.on("/config_services", HTTP_POST, handle_config_services_post);
  WebServer.on("/config_services", HTTP_GET, handle_config_services);
  WebServer.on("/config_adv_mqtt", HTTP_POST, handle_adv_mqtt_config_post);
  WebServer.on("/config_adv_mqtt", HTTP_GET, handle_adv_mqtt_config);
  WebServer.on("/update", HTTP_GET, handle_update);
  WebServer.on("/api", HTTP_GET, handle_api);
  WebServer.on("/erase_wifi", HTTP_GET, erase_wifi);
  WebServer.on("/restore_config", HTTP_GET, restore_config);
  WebServer.on("/fwupdate", HTTP_GET, fwupdate);
  WebServer.on("/autoupdate_on", HTTP_GET, autoupdate_on);

  WebServer.on("/homekit_reset", HTTP_GET, homekit_reset);
  WebServer.on("/homekit_on", HTTP_GET, homekit_on);
  WebServer.on("/homekit_off", HTTP_GET, homekit_off);

  WebServer.onNotFound(handle_root);

#ifdef ARDUINO_ARCH_ESP8266
  if (CONFIG_AUTH) {
    httpUpdater.setup(&WebServer, "/update", CONFIG_USERNAME, CONFIG_PASSWORD);
  } else {
    httpUpdater.setup(&WebServer, "/update");
  }
#elif defined ARDUINO_ARCH_ESP32
  /*handling uploading firmware file */
  WebServer.on("/update", HTTP_POST, []() {
    if (CONFIG_AUTH && !WebServer.authenticate(CONFIG_USERNAME, CONFIG_PASSWORD)) {
      return WebServer.requestAuthentication();
    }
    WebServer.sendHeader("Connection", "close");
    WebServer.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
    ESP.restart();
  }, []() {
    if (CONFIG_AUTH && !WebServer.authenticate(CONFIG_USERNAME, CONFIG_PASSWORD)) {
      return;
    }
    HTTPUpload& upload = WebServer.upload();
    if (upload.status == UPLOAD_FILE_START) {
      //Serial.printf("Update: %s\n", upload.filename.c_str());
      Serial.print(F("Update: ") + String(upload.filename.c_str()) + F("\n"));
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { //start with max available size
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      /* flashing firmware to ESP*/
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.end(true)) { //true to set the size to the current progress
        //Serial.printf("Update Success: %u\nRebooting...\n", upload.totalSize);
        Serial.print(F("Update Success: ") + String(upload.totalSize) + F("\nRebooting...\n"));
      } else {
        Update.printError(Serial);
      }
    }
  });
#endif
  //  WebServer Config - End
#endif

  // Check if config.h exist in ESP data folder
#ifdef ASYNC_WEBSERVER_ON
  DefaultHeaders::Instance().addHeader("X-Content-Type-Options", "nosniff");
  DefaultHeaders::Instance().addHeader("X-Frame-Options", "SAMEORIGIN");
  DefaultHeaders::Instance().addHeader("Referrer-Policy", "no-referrer");

  server.begin();
#else
  WebServer.begin();
#endif

  MDNS.begin(device_name);

  MDNS.addService("http", "tcp", 80);
#ifdef ARDUINO_ARCH_ESP8266
  Serial.print(F("HTTPServer ready! http://") + String(device_name) + F(".local/\n"));
#elif defined ARDUINO_ARCH_ESP32
  Serial.print("HTTPServer ready! http://" + String(device_name) + ".local/\n");
#endif

#ifdef ASYNC_WEBSERVER_ON
  yield();
#else
  delay(300);
#endif

  // Defer initial Sensor.Community ID lookup by 15s so web UI is immediately responsive after boot.
  if (LUFTDATEN_GRAPH_ON) {
    previous_LUFTDATEN_ID_RETRY_Millis = millis() - (LUFTDATEN_ID_RETRY_interval - 15000UL);
  }

  // HomeKit -- START
#ifdef ARDUINO_ARCH_ESP32
  if (HOMEKIT_SUPPORT) {
#ifdef ARDUINO_ARCH_ESP8266
    // disable_extra4k_at_link_time(); // ?????
#endif
    // delete old keys!
    // SPIFFS.remove(pair_file_name);
    init_hap_storage();
    set_callback_storage_change(storage_changed);
    hap_setbase_accessorytype(homekit_accessory_category_sensor);

    // Setup ID in format "XXXX" (where X is digit or latin capital letter)
    // Used for pairing using QR code
    // default = "SMOG"
    hap_set_device_setupId((char*)"SMOG");

    // default password = "111-11-111"
    hap_set_device_password((char*)HOMEKIT_PASSWORD);

    /// init base properties
    char homekit_id[12];
    char homekit_software_version[8];
    String(device_name).toCharArray(homekit_id, sizeof(homekit_id));
    String swVer = String(SOFTWAREVERSION);
    int buildIdx = swVer.indexOf("build");
    if (buildIdx > 0) {
      swVer = swVer.substring(0, buildIdx - 1);
    }
    swVer.toCharArray(homekit_software_version, sizeof(homekit_software_version));

#ifdef ARDUINO_ARCH_ESP8266
    hap_initbase_accessory_service("Smogly", "Smogly", homekit_id, "Smogly-ESP8266", homekit_software_version);
#else
    hap_initbase_accessory_service("Smogly", "Smogly", homekit_id, "Smogly-ESP32", homekit_software_version);
#endif

    homekit_temperature = hap_add_temperature_service("Temperature");
    homekit_humidity = hap_add_humidity_service("Humidity");

    homekit_pm10_level = hap_add_air_quality_service("PM10");
    homekit_pm25_level = hap_add_air_quality_service("PM2.5");

    pm10_level_characteristic = homekit_service_characteristic_by_type(homekit_pm10_level, HOMEKIT_CHARACTERISTIC_PM10_DENSITY);
    pm25_level_characteristic = homekit_service_characteristic_by_type(homekit_pm25_level, HOMEKIT_CHARACTERISTIC_PM25_DENSITY);

    //and finally init HAP
    hap_init_homekit_server();
  }
#endif
  // HomeKit -- END

}

void loop() {
  /*
    Serial.print(F("========================================\n"));
    Serial.println(F("Free Heap: " + String(ESP.getFreeHeap())));
    Serial.print(F("========================================\n"));
  */

  if (shouldReboot && (millis() - rebootTimestamp >= 500)) {
    ESP.restart();
  }

  if (WiFi.status() != WL_CONNECTED && WiFi.SSID().length() > 0) {
    unsigned long nowWifi = millis();
    if (nowWifi - previous_WIFI_RECONNECT_Millis >= WIFI_RECONNECT_interval) {
      previous_WIFI_RECONNECT_Millis = nowWifi;
      if (DEBUG) {
        Serial.println(F("WiFi disconnected, reconnecting..."));
      }
      WiFi.reconnect();
    }
  }

  if (strcmp(THP_MODEL, "Non") != 0) {
    unsigned long nowThp = millis();
    if (nowThp - previous_THP_Millis >= THP_CACHE_interval) {
      previous_THP_Millis = nowThp;
      takeTHPMeasurements();
    }
  }

  if (LUFTDATEN_GRAPH_ON && WiFi.status() == WL_CONNECTED) {
    bool needDustId = (LUFTDATEN_APIID == 0 && strcmp(DUST_MODEL, "Non") != 0);
    bool needThpId = (LUFTDATEN_THP_APIID == 0 && strcmp(THP_MODEL, "Non") != 0);
    if (needDustId || needThpId) {
      unsigned long nowLuft = millis();
      if (nowLuft - previous_LUFTDATEN_ID_RETRY_Millis >= LUFTDATEN_ID_RETRY_interval) {
        previous_LUFTDATEN_ID_RETRY_Millis = nowLuft;
        getAPIIDFromLuftdaten();
      }
    }
  }

  if (need_update == true && AUTOUPDATE_ON) {
    for (int i = 0; i < 5 ; i++) {
      unsigned char x = 0;
      doUpdate(x);

#ifdef ASYNC_WEBSERVER_ON
      yield();
      delay(1000);

#else
      delay(1000);
#endif

    }
  }

  yield();

  // DUST SENSOR refresh data - START
#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
  if (FREQUENTMEASUREMENT == true && !strcmp(DUST_MODEL, "PMS7003")) {
    pms.read(data);
  }
#elif defined DUSTSENSOR_SDS011_21
#ifdef ARDUINO_ARCH_ESP8266
  if (FREQUENTMEASUREMENT == true) {
    PmResult SDSdata = sds.queryPm();
  }
#endif
#elif defined DUSTSENSOR_HPMA115S0
#elif defined DUSTSENSOR_SPS30
  //read_sps30_data();
#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
  if (FREQUENTMEASUREMENT == true && !strcmp(DUST_MODEL, "PMS7003")) {
    pms.read(data);
  }
#endif
  // DUST SENSOR refresh data - END

#ifndef ASYNC_WEBSERVER_ON
  WebServer.handleClient();
#endif

#ifdef ARDUINO_ARCH_ESP8266
  MDNS.update();
#endif

  if (strcmp(DUST_MODEL, "Non")) {
    unsigned long current_DUST_Millis = millis();
    if (FREQUENTMEASUREMENT == true) {
      if (current_DUST_Millis - previous_DUST_Millis >= DUST_interval) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("\nFREQUENT MEASUREMENT Mode!"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("\nFREQUENT MEASUREMENT Mode!"));
#endif
        }
        pm_calibration();
        takeNormalnPMMeasurements();
        previous_DUST_Millis = millis();
      }
    } else if (DEEPSLEEP_ON == true) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nDeepSleep Mode!"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nDeepSleep Mode!"));
#endif
      }
      takeSleepPMMeasurements();
      yield();

      if (LUFTDATEN_ON or AQI_ECO_ON or AIRMONITOR_ON or SMOGLIST_ON) {
        takeTHPMeasurements();
        sendDataToExternalServices();
#ifdef ARDUINO_ARCH_ESP32
        if (AIRMONITOR_ON) {
          sendDataToAirMonitor(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
        }
#endif
      }
      if (THINGSPEAK_ON or INFLUXDB_ON or MQTT_ON) {
        takeTHPMeasurements();
        sendDataToExternalDBs();
      }

#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Going into deep sleep for ") + String(SENDING_FREQUENCY) + F(" minutes!"));
      Serial.flush();
      ESP.deepSleep((uint64_t)SENDING_FREQUENCY * 60ULL * 1000000ULL); // *1000000 - seconds

      yield();

#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Going to sleep now"));
      Serial.flush();
      esp_deep_sleep_start();
#endif

    } else {
#ifdef USE_NONBLOCKING_PMS_SLEEP
      if (!strcmp(DUST_MODEL, "PMS7003")) {
        if (pmsSleepState == PMS_STATE_IDLE) {
          if (current_DUST_Millis - previous_DUST_Millis >= DUST_interval) {
            if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
              Serial.println(F("\nNormal Mode: waking PM sensor..."));
#elif defined ARDUINO_ARCH_ESP32
              Serial.println(("\nNormal Mode: waking PM sensor..."));
#endif
            }
            pms.wakeUp();
            pmsStateMillis = current_DUST_Millis;
            pmsSleepState = PMS_STATE_WARMUP;
          }
        } else {
          updatePMSSleepCycle();
        }
      } else {
        if (current_DUST_Millis - previous_DUST_Millis >= DUST_interval) {
          takeSleepPMMeasurements();
          previous_DUST_Millis = millis();
        }
      }
#else
      if (current_DUST_Millis - previous_DUST_Millis >= DUST_interval) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("\nNormal Mode!"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("\nNormal Mode!"));
#endif
        }
        takeSleepPMMeasurements();
        previous_DUST_Millis = millis();
      }
#endif
    }
  } else {
    if (DEEPSLEEP_ON == true) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("\nDeepSleep Mode!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("\nDeepSleep Mode!\n"));
#endif
      unsigned long current_2sec_Millis = millis();
      previous_2sec_Millis = millis();
      while (previous_2sec_Millis - current_2sec_Millis <= TwoSec_interval * 10) {
#ifndef ASYNC_WEBSERVER_ON
        WebServer.handleClient();
#endif
        yield();
        previous_2sec_Millis = millis();
      }
      if (LUFTDATEN_ON or AQI_ECO_ON or AIRMONITOR_ON or SMOGLIST_ON) {
        takeTHPMeasurements();
        sendDataToExternalServices();
#ifdef ARDUINO_ARCH_ESP32
        if (AIRMONITOR_ON) {
          sendDataToAirMonitor(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
        }
#endif
      }
      if (THINGSPEAK_ON or INFLUXDB_ON or MQTT_ON) {
        takeTHPMeasurements();
        sendDataToExternalDBs();
      }

      yield();

#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Going into deep sleep for ") + String(SENDING_FREQUENCY) + F(" minutes!"));
      Serial.flush();
      ESP.deepSleep((uint64_t)SENDING_FREQUENCY * 60ULL * 1000000ULL); // *1000000 - seconds
      yield();
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Going to sleep now"));
      Serial.flush();
      esp_deep_sleep_start();
#endif

    }
  }

#ifdef ARDUINO_ARCH_ESP32
  if (AIRMONITOR_ON) {
    unsigned long current_SENDING_FREQUENCY_AIRMONITOR_Millis = millis();

    if (current_SENDING_FREQUENCY_AIRMONITOR_Millis - previous_SENDING_FREQUENCY_AIRMONITOR_Millis >= SENDING_FREQUENCY_AIRMONITOR_interval) {
      takeTHPMeasurements();
      sendDataToAirMonitor(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
      if (DEBUG) {
        Serial.println(("Sending measurement data to the AirMonitor service!\n"));
      }
      previous_SENDING_FREQUENCY_AIRMONITOR_Millis = millis();
    }
  }
#endif

  if (LUFTDATEN_ON or AQI_ECO_ON or SMOGLIST_ON) {
    unsigned long current_SENDING_FREQUENCY_Millis = millis();
    if (current_SENDING_FREQUENCY_Millis - previous_SENDING_FREQUENCY_Millis >= SENDING_FREQUENCY_interval) {
      takeTHPMeasurements();
      sendDataToExternalServices();
      previous_SENDING_FREQUENCY_Millis = millis();
    }
  }

  if (THINGSPEAK_ON or INFLUXDB_ON or MQTT_ON) {
    unsigned long current_SENDING_DB_FREQUENCY_Millis = millis();
    if (current_SENDING_DB_FREQUENCY_Millis - previous_SENDING_DB_FREQUENCY_Millis >= SENDING_DB_FREQUENCY_interval) {
      takeTHPMeasurements();
      sendDataToExternalDBs();
      previous_SENDING_DB_FREQUENCY_Millis = millis();
    }
  }

  unsigned long current_REBOOT_Millis = millis();
  if (current_REBOOT_Millis - previous_REBOOT_Millis >= REBOOT_interval) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("autoreboot..."));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("autoreboot..."));
#endif
    delay(1000);
    previous_REBOOT_Millis = millis();

#ifdef ARDUINO_ARCH_ESP8266
    ESP.restart();
#elif defined ARDUINO_ARCH_ESP32
    ESP.restart();
#endif

    delay(5000);
  }

  /*
    unsigned int current_SENDING_FREQUENCY_Millis = millis();
    if (current_SENDING_FREQUENCY_Millis - previous_SENDING_FREQUENCY_Millis >= SENDING_FREQUENCY_interval) {
    #ifdef ARDUINO_ARCH_ESP32
      if (HOMEKIT_SUPPORT) {
        homekit_DeviceData.homekit_temperature = float(random(-11.00, 45));
        homekit_DeviceData.homekit_humidity = float(random(0.0, 99));
        homekit_DeviceData.homekit_pm10_level = int(random(0, 3000));
        homekit_DeviceData.homekit_pm25_level = int(random(0, 2000));
        notify_hap();
      }
    #endif
      previous_SENDING_FREQUENCY_Millis = millis();
    }
  */

} // loop() - END

void sendDataToExternalServices() {

  if (LUFTDATEN_ON) {
    sendDataToLuftdaten(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Sending measurement data to the LuftDaten service!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Sending measurement data to the LuftDaten service!\n"));
#endif
    }
  }

#ifndef DISABLE_SMOGLIST
  if (SMOGLIST_ON) {
    sendDataToSmoglist(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Sending measurement data to the Smoglist service!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Sending measurement data to the Smoglist service!\n"));
#endif
    }
  }
#endif

  if (AQI_ECO_ON) {
    sendDataToAqiEco(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Sending measurement data to the aqi.eco service!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Sending measurement data to the aqi.eco service!\n"));
#endif
    }
  }

}

void sendDataToExternalDBs() {

  if (MQTT_ON) {
    if (!mqttclient.connected()) {
      MQTTreconnect();
    }
    mqttclient.loop();
  }

  if (THINGSPEAK_ON) {
    sendDataToThingSpeak(currentTemperature, currentPressure, currentHumidity, averagePM1, averagePM25, averagePM4, averagePM10);
    if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
      Serial.println(F("Sending measurement data to the Thingspeak service!\n"));
#elif defined ARDUINO_ARCH_ESP32
      Serial.println(("Sending measurement data to the Thingspeak service!\n"));
#endif
    }
  }

  if (INFLUXDB_ON) {
    InfluxdbV2 influx(INFLUXDB_HOST, INFLUXDB_PORT);
    if (!strcmp(INFLUXDB_VERSION, "2")) {
      influx.setOrg(INFLUXDB_ORG);
      influx.setBucket(INFLUXDB_BUCKET);
      influx.setToken(INFLUXDB_TOKEN);
    }
    if (strlen(INFLUXDB_USER) > 0 && strcmp(INFLUXDB_USER, "username") != 0 && strlen(INFLUXDB_PASSWORD) > 0 && strcmp(INFLUXDB_PASSWORD, "password") != 0) {
      influx.setDbAuth(INFLUXDB_DATABASE, INFLUXDB_USER, INFLUXDB_PASSWORD);
    } else {
      influx.setDb(INFLUXDB_DATABASE);
    }

    InfluxDataV2 row(device_name);
    if (!strcmp(DUST_MODEL, "PMS7003")) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nMeasurements from PMSx003!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nMeasurements from PMSx003!\n"));
#endif
      }
      row.addValue("pm1", averagePM1);
      row.addValue("pm25", averagePM25);
      row.addValue("pm10", averagePM10);
    } else if (!strcmp(DUST_MODEL, "SDS011/21")) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nMeasurements from SDS0x1!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nMeasurements from SDS0x1!\n"));
#endif
      }
      row.addValue("pm1", averagePM1);
      row.addValue("pm25", averagePM25);
      row.addValue("pm10", averagePM10);
    } else if (!strcmp(DUST_MODEL, "HPMA115S0")) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nMeasurements from HPMA115S0!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nMeasurements from HPMA115S0!\n"));
#endif
      }
      row.addValue("pm1", averagePM1);
      row.addValue("pm25", averagePM25);
      row.addValue("pm10", averagePM10);
    } else if (!strcmp(DUST_MODEL, "SPS30")) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nMeasurements from SPS30!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nMeasurements from SPS30!\n"));
#endif
      }
      row.addValue("pm1", averagePM1);
      row.addValue("pm25", averagePM25);
      row.addValue("pm4", averagePM4);
      row.addValue("pm10", averagePM10);
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("\nNo measurements from Dust Sensor!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("\nNo measurements from Dust Sensor!\n"));
#endif
      }
    }
    if (!strcmp(THP_MODEL, "BME280")) {
      if (checkBmeStatus() == true) {
        row.addValue("temperature", (currentTemperature));
        row.addValue("pressure", (currentPressure));
        row.addValue("humidity", (currentHumidity));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BME280!\n"));
#endif
        }
      }
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      if (checkHTU21DStatus() == true) {
        row.addValue("temperature", (currentTemperature));
        row.addValue("humidity", (currentHumidity));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from HTU21D!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from HTU21D!\n"));
#endif
        }
      }
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      if (checkBmpStatus() == true) {
        row.addValue("temperature", (currentTemperature));
        row.addValue("pressure", (currentPressure));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BMP280!\n"));
#endif
        }
      }
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      if (checkDHT22Status() == true) {
        row.addValue("temperature", (currentTemperature));
        row.addValue("humidity", (currentHumidity));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DHT22!\n"));
#endif
        }
      }
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      if (checkSHT1xStatus() == true) {
        row.addValue("temperature", (currentTemperature));
        row.addValue("humidity", (currentHumidity));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from SHT1x!\n"));
#endif
        }
      }
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      if (checkDS18B20Status() == true) {
        row.addValue("temperature", (currentTemperature));
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DS18B20!\n"));
#endif
        }
      }
    }
    if (influx.write(row)) {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Data sent to InfluxDB\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Data sent to InfluxDB\n"));
#endif
      }
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Error sending data to InfluxDB\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Error sending data to InfluxDB\n"));
#endif
      }
    }
  }

  if (MQTT_ON) {
    if (!mqttclient.connected()) {
      MQTTreconnect();
    }
    if (!mqttclient.connected()) {
      return;
    }
    mqttclient.loop();
    char MQTT_DEVICE_NAME[32];
    strncpy(MQTT_DEVICE_NAME, device_name, sizeof(MQTT_DEVICE_NAME) - 1);
    MQTT_DEVICE_NAME[sizeof(MQTT_DEVICE_NAME) - 1] = '\0';
    char MQTT_DEVICE_IPADRESS[32];
    (WiFi.localIP().toString()).toCharArray(MQTT_DEVICE_IPADRESS, 32);
    String MQTT_FINAL_TEMP, MQTT_FINAL_HUMI, MQTT_FINAL_PRESS, MQTT_FINAL_PM1, MQTT_FINAL_PM25, MQTT_FINAL_PM10, MQTT_FINAL_AIRQUALITY;
    if (MQTT_DEVICENAME_IN_TOPIC) {
      MQTT_FINAL_TEMP = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_TEMP);
      MQTT_FINAL_HUMI = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_HUMI);
      MQTT_FINAL_PRESS = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_PRESS);
      MQTT_FINAL_PM1 = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_PM1);
      MQTT_FINAL_PM25 = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_PM25);
      MQTT_FINAL_PM10 = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_PM10);
      MQTT_FINAL_AIRQUALITY = String(MQTT_DEVICE_NAME) + ("/") + String(MQTT_TOPIC_AIRQUALITY);
    } else {
      MQTT_FINAL_TEMP = String(MQTT_TOPIC_TEMP);
      MQTT_FINAL_HUMI = String(MQTT_TOPIC_HUMI);
      MQTT_FINAL_PRESS = String(MQTT_TOPIC_PRESS);
      MQTT_FINAL_PM1 = String(MQTT_TOPIC_PM1);
      MQTT_FINAL_PM25 = String(MQTT_TOPIC_PM25);
      MQTT_FINAL_PM10 = String(MQTT_TOPIC_PM10);
      MQTT_FINAL_AIRQUALITY = String(MQTT_TOPIC_AIRQUALITY);
    }
    if (MQTT_IP_IN_TOPIC) {
      MQTT_FINAL_TEMP = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_TEMP);
      MQTT_FINAL_HUMI = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_HUMI);
      MQTT_FINAL_PRESS = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_PRESS);
      MQTT_FINAL_PM1 = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_PM1);
      MQTT_FINAL_PM25 = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_PM25);
      MQTT_FINAL_PM10 = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_PM10);
      MQTT_FINAL_AIRQUALITY = String(MQTT_DEVICE_IPADRESS) + ("/") + String(MQTT_FINAL_AIRQUALITY);
    }
    if (MQTT_SLASH_AT_THE_BEGINNING) {
      MQTT_FINAL_TEMP = ("/") + String(MQTT_FINAL_TEMP);
      MQTT_FINAL_HUMI = ("/") + String(MQTT_FINAL_HUMI);
      MQTT_FINAL_PRESS = ("/") + String(MQTT_FINAL_PRESS);
      MQTT_FINAL_PM1 = ("/") + String(MQTT_FINAL_PM1);
      MQTT_FINAL_PM25 = ("/") + String(MQTT_FINAL_PM25);
      MQTT_FINAL_PM10 = ("/") + String(MQTT_FINAL_PM10);
      MQTT_FINAL_AIRQUALITY = ("/") + String(MQTT_FINAL_AIRQUALITY);
    } else {
      MQTT_FINAL_TEMP = MQTT_FINAL_TEMP;
      MQTT_FINAL_HUMI = MQTT_FINAL_HUMI;
      MQTT_FINAL_PRESS = MQTT_FINAL_PRESS;
      MQTT_FINAL_PM1 = MQTT_FINAL_PM1;
      MQTT_FINAL_PM25 = MQTT_FINAL_PM25;
      MQTT_FINAL_PM10 = MQTT_FINAL_PM10;
      MQTT_FINAL_AIRQUALITY = MQTT_FINAL_AIRQUALITY;
    }

    if (MQTT_SLASH_AT_THE_END) {
      MQTT_FINAL_TEMP = String(MQTT_FINAL_TEMP) + ("/");
      MQTT_FINAL_HUMI = String(MQTT_FINAL_HUMI) + ("/");
      MQTT_FINAL_PRESS = String(MQTT_FINAL_PRESS) + ("/");
      MQTT_FINAL_PM1 = String(MQTT_FINAL_PM1) + ("/");
      MQTT_FINAL_PM25 = String(MQTT_FINAL_PM25) + ("/");
      MQTT_FINAL_PM10 = String(MQTT_FINAL_PM10) + ("/");
      MQTT_FINAL_AIRQUALITY = String(MQTT_FINAL_AIRQUALITY) + ("/");
    }
    if (strcmp(DUST_MODEL, "Non")) {

      mqttclient.publish((MQTT_FINAL_PM1).c_str(), String(averagePM1).c_str(), true);
      mqttclient.publish((MQTT_FINAL_PM25).c_str(), String(averagePM25).c_str(), true);
      mqttclient.publish((MQTT_FINAL_PM10).c_str(), String(averagePM10).c_str(), true);

      if (averagePM25 <= 10) {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "EXCELLENT", true);
      } else if (averagePM25 > 10 && averagePM25 <= 20) {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "GOOD", true);
      } else if (averagePM25 > 20 && averagePM25 <= 25) {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "FAIR", true);
      } else if (averagePM25 > 25 && averagePM25 <= 50) {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "INFERIOR", true);
      } else if (averagePM25 > 50) {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "POOR", true);
      } else {
        mqttclient.publish((MQTT_FINAL_AIRQUALITY).c_str(), "UNKNOWN", true);
      }
    }

    if (!strcmp(THP_MODEL, "BME280")) {
      if (checkBmeStatus() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
        mqttclient.publish((MQTT_FINAL_HUMI).c_str(), String(currentHumidity).c_str(), true);
        mqttclient.publish((MQTT_FINAL_PRESS).c_str(), String(currentPressure).c_str(), true);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BME280!\n"));
#endif
        }
      }
    }

    if (!strcmp(THP_MODEL, "BMP280")) {
      if (checkBmpStatus() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
        mqttclient.publish((MQTT_FINAL_PRESS).c_str(), String(currentPressure).c_str(), true);
      } else {

        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BMP280!\n"));
#endif
        }
      }
    }

    if (!strcmp(THP_MODEL, "HTU21")) {
      if (checkHTU21DStatus() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
        mqttclient.publish((MQTT_FINAL_HUMI).c_str(), String(currentHumidity).c_str(), true);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from HTU21!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from HTU21!\n"));
#endif
        }
      }
    }

    if (!strcmp(THP_MODEL, "DHT22")) {
      if (checkDHT22Status() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
        mqttclient.publish((MQTT_FINAL_HUMI).c_str(), String(currentHumidity).c_str(), true);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DHT22!\n"));
#endif
        }
      }
    }

    if (!strcmp(THP_MODEL, "SHT1x")) {
      if (checkSHT1xStatus() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
        mqttclient.publish((MQTT_FINAL_HUMI).c_str(), String(currentHumidity).c_str(), true);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from SHT1x!\n"));
#endif
        }
      }
    }

    if (!strcmp(THP_MODEL, "DS18B20")) {
      if (checkDS18B20Status() == true) {
        mqttclient.publish((MQTT_FINAL_TEMP).c_str(), String(currentTemperature).c_str(), true);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DS18B20!\n"));
#endif
        }
      }
    }

    //if (DEEPSLEEP_ON == true) {
    mqttclient.disconnect();
    //}
  }

}

String addSlash(String receivedString, bool frontSlash, bool backSlash) {
  if (frontSlash) {
    if (String(receivedString.charAt(0)) != ("/")) {
      receivedString = "/" + receivedString;
    }
  }
  if (backSlash) {
    if (String(receivedString.charAt(receivedString.length() - 1)) != ("/")) {
      receivedString = receivedString + ("/");
    }
  }
  return receivedString;
}

void takeTHPMeasurements() {
  float currentTemperature_THP1 = 0, currentHumidity_THP1 = 0, currentPressure_THP1 = 0;
  float currentTemperature_THP2 = 0, currentHumidity_THP2 = 0, currentPressure_THP2 = 0;
  bool thp1Valid = false;

  if (!strcmp(THP_MODEL, "BME280")) {

#ifdef ARDUINO_ARCH_ESP8266
    BMESensor.refresh(FIRST_THP_SDA, FIRST_THP_SCL);
#endif
    if (checkBmeStatus() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from BME280!\n"));
#endif
      }
#ifdef ARDUINO_ARCH_ESP8266
      currentTemperature_THP1 = BMESensor.temperature;
      currentPressure_THP1 = BMESensor.seaLevelForAltitude(MYALTITUDE);
      currentHumidity_THP1 = BMESensor.humidity;
#elif defined ARDUINO_ARCH_ESP32
      currentTemperature_THP1 = (bme.readTemperature()); // maybe *0.89 ?
      currentPressure_THP1 = (bme.seaLevelForAltitude(MYALTITUDE, (bme.readPressure() / 100.0F)));
      currentHumidity_THP1 = (bme.readHumidity()); // maybe *0.89 ?
#endif

    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from BME280!\n"));
#endif
      }
    }
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    if (checkHTU21DStatus() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from HTU21!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from HTU21!\n"));
#endif
      }
      currentTemperature_THP1 = ht2x.readTemperature();
      currentHumidity_THP1 = ht2x.readHumidity();
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from HTU21D!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from HTU21D!\n"));
#endif
      }
    }
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    if (checkBmpStatus() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from BMP280!\n"));
#endif
      }
      currentTemperature_THP1 = bmp.readTemperature();
      currentPressure_THP1 = (bmp.readPressure()) / 100;
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from BMP280!\n"));
#endif
      }
    }
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    if (checkDHT22Status() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from DHT22!\n"));
#endif
      }
      currentTemperature_THP1 = dht.readTemperature();
      currentHumidity_THP1 = dht.readHumidity();
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from DHT22!\n"));
#endif
      }
    }
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    if (checkSHT1xStatus() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from SHT1x!\n"));
#endif
      }
      currentTemperature_THP1 = sht1x.readTemperatureC();
      currentHumidity_THP1 = sht1x.readHumidity();
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from SHT1x!\n"));
#endif
      }
    }
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    if (checkDS18B20Status() == true) {
      thp1Valid = true;
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("Measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("Measurements from DS18B20!\n"));
#endif
      }
      DS18B20.requestTemperatures();
      currentTemperature_THP1 = DS18B20.getTempCByIndex(0);
    } else {
      if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
        Serial.println(F("No measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
        Serial.println(("No measurements from DS18B20!\n"));
#endif
      }
    }
  }

  if (SECOND_THP) {
    if (!strcmp(SECOND_THP_MODEL, "BME280")) {
#ifdef ARDUINO_ARCH_ESP8266
      BMESensor_2.refresh(SECOND_THP_SDA, SECOND_THP_SCL);
#endif
      if (checkBmeStatus() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from BME280!\n"));
#endif
        }
#ifdef ARDUINO_ARCH_ESP8266
        currentTemperature_THP2 = BMESensor_2.temperature;
        currentPressure_THP2 = BMESensor_2.seaLevelForAltitude(MYALTITUDE);
        currentHumidity_THP2 = BMESensor_2.humidity;
#elif defined ARDUINO_ARCH_ESP32
        currentTemperature_THP2 = (bme.readTemperature()); // maybe *0.89 ?
        currentPressure_THP2 = (bme.seaLevelForAltitude(MYALTITUDE, (bme.readPressure() / 100.0F)));
        currentHumidity_THP2 = (bme.readHumidity()); // maybe *0.89 ?
#endif
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BME280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BME280!\n"));
#endif
        }
      }
    } else if (!strcmp(SECOND_THP_MODEL, "HTU21")) {
      if (checkHTU21DStatus() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from HTU21!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from HTU21!\n"));
#endif
        }
        currentTemperature_THP2 = ht2x.readTemperature();
        currentHumidity_THP2 = ht2x.readHumidity();
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from HTU21D!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from HTU21D!\n"));
#endif
        }
      }
    } else if (!strcmp(SECOND_THP_MODEL, "BMP280")) {
      if (checkBmpStatus() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from BMP280!\n"));
#endif
        }
        currentTemperature_THP2 = bmp.readTemperature();
        currentPressure_THP2 = (bmp.readPressure()) / 100;
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from BMP280!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from BMP280!\n"));
#endif
        }
      }
    } else if (!strcmp(SECOND_THP_MODEL, "DHT22")) {
      if (checkDHT22Status() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from DHT22!\n"));
#endif
        }
        currentTemperature_THP2 = dht.readTemperature();
        currentHumidity_THP2 = dht.readHumidity();
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DHT22!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DHT22!\n"));
#endif
        }
      }
    } else if (!strcmp(SECOND_THP_MODEL, "SHT1x")) {
      if (checkSHT1xStatus() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from SHT1x!\n"));
#endif
        }
        currentTemperature_THP2 = sht1x.readTemperatureC();
        currentHumidity_THP2 = sht1x.readHumidity();
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from SHT1x!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from SHT1x!\n"));
#endif
        }
      }
    } else if (!strcmp(SECOND_THP_MODEL, "DS18B20")) {
      if (checkDS18B20Status() == true) {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("Measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("Measurements from DS18B20!\n"));
#endif
        }
        DS18B20.requestTemperatures();
        currentTemperature_THP2 = DS18B20.getTempCByIndex(0);
      } else {
        if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
          Serial.println(F("No measurements from DS18B20!\n"));
#elif defined ARDUINO_ARCH_ESP32
          Serial.println(("No measurements from DS18B20!\n"));
#endif
        }
      }
    }
  }

  //temporary solution!
  currentTemperature = currentTemperature_THP1;
  currentHumidity = currentHumidity_THP1;
  currentPressure = currentPressure_THP1;
  thpValid = thp1Valid && !isnan(currentTemperature) && !isnan(currentHumidity) && !isnan(currentPressure);

#ifdef ARDUINO_ARCH_ESP32
  if (HOMEKIT_SUPPORT) {
    homekit_DeviceData.homekit_temperature = currentTemperature;
    homekit_DeviceData.homekit_humidity = currentHumidity;
    notify_hap();
  }
#endif
}

void takeNormalnPMMeasurements() {
  if (iPM >= MAX_PM_MEASUREMENTS) {
    iPM = 0;
  }

#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
  pmMeasurements[iPM][0] = (calib * data.PM_AE_UG_1_0);
  pmMeasurements[iPM][1] = (calib * data.PM_AE_UG_2_5);
  pmMeasurements[iPM][2] = (calib * data.PM_AE_UG_10_0);
#elif defined DUSTSENSOR_SDS011_21
#ifdef ARDUINO_ARCH_ESP8266
  PmResult SDSdata = sds.queryPm();
#ifndef ASYNC_WEBSERVER_ON
  delay(1000);
#endif
  if (SDSdata.isOk()) {
    pmMeasurements[iPM][0] = (calib * 0);
    pmMeasurements[iPM][1] = (calib * SDSdata.pm25);
    pmMeasurements[iPM][2] = (calib * SDSdata.pm10);
  } else {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("\nCould not read values from SDS sensor :( "));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("\nCould not read values from SDS sensor :( "));
#endif
  }
#elif defined ARDUINO_ARCH_ESP32
  err = my_sds.read(&SDSpm25, &SDSpm10);
  if (!err) {
    pmMeasurements[iPM][0] = (calib * 0);
    pmMeasurements[iPM][1] = (calib * SDSpm25);
    pmMeasurements[iPM][2] = (calib * SDSpm10);
  } else {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("\nCould not read values from SDS sensor :( "));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("\nCould not read values from SDS sensor :( "));
#endif
  }
#endif
#elif defined DUSTSENSOR_HPMA115S0
  if (hpma115S0.ReadParticleMeasurement(&hpma115S0_pm25, &hpma115S0_pm10)) {
    if (hpma115S0_pm25 == 0 and hpma115S0_pm10 == 0) {
#ifndef ASYNC_WEBSERVER_ON
      delay(100);
#endif
      hpma115S0.ReadParticleMeasurement(&hpma115S0_pm25, &hpma115S0_pm10);
      pmMeasurements[iPM][0] = (calib * 0);
      pmMeasurements[iPM][1] = (calib * hpma115S0_pm25);
      pmMeasurements[iPM][2] = (calib * hpma115S0_pm10);
    } else {
      pmMeasurements[iPM][0] = (calib * 0);
      pmMeasurements[iPM][1] = (calib * hpma115S0_pm25);
      pmMeasurements[iPM][2] = (calib * hpma115S0_pm10);
    }
  }
#elif defined DUSTSENSOR_SPS30
  read_sps30_data();

  pmMeasurements[iPM][0] = (calib * SPS30_PM1);
  pmMeasurements[iPM][1] = (calib * SPS30_PM25);
  pmMeasurements[iPM][2] = (calib * SPS30_PM10);
  pmMeasurements[iPM][3] = (calib * SPS30_PM4);

#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
  pmMeasurements[iPM][0] = (calib * data.PM_AE_UG_1_0);
  pmMeasurements[iPM][1] = (calib * data.PM_AE_UG_2_5);
  pmMeasurements[iPM][2] = (calib * data.PM_AE_UG_10_0);
#endif

  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\n\nPM measurement number: "));
    Serial.print(iPM);
    Serial.print(F("\nValue of PM1: "));
    Serial.print(pmMeasurements[iPM][0]);
    Serial.print(F("\nValue of PM2.5: "));
    Serial.print(pmMeasurements[iPM][1]);
#ifdef DUSTSENSOR_SPS30
    Serial.print(F("\nValue of PM4: "));
    Serial.print(pmMeasurements[iPM][3]);
#endif
    Serial.print(F("\nValue of PM10: "));
    Serial.println(pmMeasurements[iPM][2]);
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\n\nPM measurement number: "));
    Serial.print(iPM);
    Serial.print(("\nValue of PM1: "));
    Serial.print(pmMeasurements[iPM][0]);
    Serial.print(("\nValue of PM2.5: "));
    Serial.print(pmMeasurements[iPM][1]);
#ifdef DUSTSENSOR_SPS30
    Serial.print(("\nValue of PM4: "));
    Serial.print(pmMeasurements[iPM][3]);
#endif
    Serial.print(("\nValue of PM10: "));
    Serial.println(pmMeasurements[iPM][2]);
#endif

  }
  if (++iPM >= NUMBEROFMEASUREMENTS) {
    averagePM();
    iPM = 0;
  }

}

#ifdef USE_NONBLOCKING_PMS_SLEEP
void updatePMSSleepCycle() {
  unsigned long now = millis();
  switch (pmsSleepState) {
    case PMS_STATE_IDLE:
      return;
    case PMS_STATE_WARMUP:
      if (now - pmsStateMillis >= TwoSec_interval * 5) {
        pms.passiveMode();
        while (PMS_Serial.available()) {
          PMS_Serial.read();
        }
        pmsSampleCount = 0;
        pmsAttemptCount = 0;
        iPM = 0;
        pm_calibration();
        pms.requestRead();
        pmsStateMillis = now;
        pmsSleepState = PMS_STATE_WAIT_READ;
      }
      break;
    case PMS_STATE_WAIT_READ:
      if (pms.read(data)) {
        takeNormalnPMMeasurements();
        pmsSampleCount++;
        pmsAttemptCount++;
        if (pmsSampleCount >= NUMBEROFMEASUREMENTS) {
          if (iPM > 0) {
            averagePMCount(iPM);
            iPM = 0;
          }
          pms.sleep();
          pmsSleepState = PMS_STATE_IDLE;
          previous_DUST_Millis = now;
        } else {
          pmsStateMillis = now;
          pmsSleepState = PMS_STATE_WAIT_INTERVAL;
        }
      } else if (now - pmsStateMillis >= 1000UL) {
        pmsAttemptCount++;
        if (pmsAttemptCount >= NUMBEROFMEASUREMENTS * 3) {
          if (pmsSampleCount > 0 && iPM > 0) {
            averagePMCount(iPM);
            iPM = 0;
          }
          pms.sleep();
          pmsSleepState = PMS_STATE_IDLE;
          previous_DUST_Millis = now;
        } else {
          pmsStateMillis = now;
          pmsSleepState = PMS_STATE_WAIT_INTERVAL;
        }
      }
      break;
    case PMS_STATE_WAIT_INTERVAL:
      if (now - pmsStateMillis >= 1000UL) {
        while (PMS_Serial.available()) {
          PMS_Serial.read();
        }
        pms.requestRead();
        pmsStateMillis = now;
        pmsSleepState = PMS_STATE_WAIT_READ;
      }
      break;
  }
}
#endif

void takeSleepPMMeasurements() {
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning ON PM sensor..."));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning ON PM sensor..."));
#endif
  }

  iPM = 0;
  pm_calibration();

#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77) // PMSx003
  if (!strcmp(DUST_MODEL, "PMS7003")) {
    pms.wakeUp();
    unsigned long wakeupStart = millis();
    while (millis() - wakeupStart < TwoSec_interval * 5) {
#ifndef ASYNC_WEBSERVER_ON
      WebServer.handleClient();
#endif
      yield();
      delay(10);
    }
    pms.passiveMode();
    delay(100);
    while (PMS_Serial.available()) {
      PMS_Serial.read();
    }
  }

  int counterNM1 = 0;
  int attempts = 0;
  int maxAttempts = NUMBEROFMEASUREMENTS * 3;
  while (counterNM1 < NUMBEROFMEASUREMENTS && attempts < maxAttempts) {
    attempts++;
    pms.requestRead();
    if (pms.readUntil(data)) {
      takeNormalnPMMeasurements();
      counterNM1++;
    }
#ifndef ASYNC_WEBSERVER_ON
    WebServer.handleClient();
#endif
    yield();
    if (counterNM1 < NUMBEROFMEASUREMENTS && attempts < maxAttempts) {
      unsigned long sampleWaitStart = millis();
      while (millis() - sampleWaitStart < 1000) {
#ifndef ASYNC_WEBSERVER_ON
        WebServer.handleClient();
#endif
        yield();
        delay(10);
      }
    }
  }
  if (counterNM1 > 0 && iPM > 0) {
    averagePMCount(iPM);
    iPM = 0;
  }
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning OFF PM sensor...\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning OFF PM sensor...\n"));
#endif
  }

  if (!strcmp(DUST_MODEL, "PMS7003")) {
    pms.sleep();
  }
#elif defined DUSTSENSOR_SDS011_21 // SDSx1
  if (!strcmp(DUST_MODEL, "SDS011/21")) {
#ifdef ARDUINO_ARCH_ESP8266
    sds.wakeup();
    sds.setQueryReportingMode().toString(); // ensures sensor is in 'query' reporting mode
    sds.setContinuousWorkingPeriod().toString(); // ensures sensor has continuous working period - default but not recommended
#elif defined ARDUINO_ARCH_ESP32

#endif

#ifndef ASYNC_WEBSERVER_ON
    unsigned int current_2sec_Millis = millis();
    previous_2sec_Millis = millis();
    while (previous_2sec_Millis - current_2sec_Millis <= TwoSec_interval * 10) {
      WebServer.handleClient();
      previous_2sec_Millis = millis();
    }
    previous_2sec_Millis = 0;
#endif
  }

  int counterNM1 = 0;
  while (counterNM1 < NUMBEROFMEASUREMENTS) {
#ifdef ASYNC_WEBSERVER_ON
#ifdef ARDUINO_ARCH_ESP8266
    PmResult SDSdata = sds.queryPm();
#endif
    takeNormalnPMMeasurements();
    counterNM1++;
#else
    unsigned int current_2sec_Millis = millis();
    if (current_2sec_Millis - previous_2sec_Millis >= TwoSec_interval) {
#ifdef ARDUINO_ARCH_ESP8266
      PmResult SDSdata = sds.queryPm();
#elif defined ARDUINO_ARCH_ESP32
#endif
      delay(1000);
      takeNormalnPMMeasurements();
      counterNM1++;
      previous_2sec_Millis = millis();
    }
    WebServer.handleClient();
    delay(10);
#endif
  }
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning OFF PM sensor...\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning OFF PM sensor...\n"));
#endif
  }

  if (!strcmp(DUST_MODEL, "SDS011/21")) {
#ifdef ARDUINO_ARCH_ESP8266
    sds.setCustomWorkingPeriod(1);
    WorkingStateResult state = sds.sleep();
#elif defined ARDUINO_ARCH_ESP32

#endif
  }
#elif defined DUSTSENSOR_HPMA115S0
  if (!strcmp(DUST_MODEL, "HPMA115S0")) {
    hpma115S0.Init();
#ifndef ASYNC_WEBSERVER_ON
    delay(10);
#endif
    hpma115S0.EnableAutoSend();
#ifndef ASYNC_WEBSERVER_ON
    delay(10);
#endif
    hpma115S0.StartParticleMeasurement();

#ifndef ASYNC_WEBSERVER_ON
    unsigned int current_2sec_Millis = millis();
    previous_2sec_Millis = millis();
    while (previous_2sec_Millis - current_2sec_Millis <= TwoSec_interval * 8) {
      WebServer.handleClient();
      delay(10);
      previous_2sec_Millis = millis();
    }
    previous_2sec_Millis = 0;
#endif
  }
  int counterNM1 = 0;
  while (counterNM1 < NUMBEROFMEASUREMENTS) {
#ifdef ASYNC_WEBSERVER_ON
    if (hpma115S0.ReadParticleMeasurement(&hpma115S0_pm25, &hpma115S0_pm10)) {
      takeNormalnPMMeasurements();
      counterNM1++;
    }
#else
    unsigned int current_2sec_Millis = millis();
    if (current_2sec_Millis - previous_2sec_Millis >= TwoSec_interval) {
      if (hpma115S0.ReadParticleMeasurement(&hpma115S0_pm25, &hpma115S0_pm10)) {
        takeNormalnPMMeasurements();
        counterNM1++;
      }
      previous_2sec_Millis = millis();
    }
    WebServer.handleClient();
    delay(10);
#endif
  }
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning OFF PM sensor...\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning OFF PM sensor...\n"));
#endif
  }

  if (!strcmp(DUST_MODEL, "HPMA115S0")) {
    hpma115S0.DisableAutoSend();
#ifndef ASYNC_WEBSERVER_ON
    delay(10);
#endif
    hpma115S0.StopParticleMeasurement();
  }
#elif defined DUSTSENSOR_SPS30
  if (!strcmp(DUST_MODEL, "SPS30")) {

    // WAKE UP SPS30!!
    sps30.wakeup();
#ifndef ASYNC_WEBSERVER_ON
    delay(100);
#endif
    // reset SPS30 connection

    if (sps30.reset() == false) {
      Errorloop((char *) "could not reset.", 0);
    }

#ifndef ASYNC_WEBSERVER_ON
    unsigned int current_2sec_Millis = millis();
    previous_2sec_Millis = millis();
    while (previous_2sec_Millis - current_2sec_Millis <= TwoSec_interval * 8) {
      WebServer.handleClient();
      delay(10);
      previous_2sec_Millis = millis();
    }
    previous_2sec_Millis = 0;
#endif
  }
  int counterNM1 = 0;
  while (counterNM1 < NUMBEROFMEASUREMENTS) {
#ifdef ASYNC_WEBSERVER_ON
    takeNormalnPMMeasurements();
    counterNM1++;
#else
    unsigned int current_2sec_Millis = millis();
    if (current_2sec_Millis - previous_2sec_Millis >= TwoSec_interval) {

      takeNormalnPMMeasurements();
      counterNM1++;

      previous_2sec_Millis = millis();
    }
    WebServer.handleClient();
    delay(10);
#endif
  }
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning OFF PM sensor...\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning OFF PM sensor...\n"));
#endif
  }

  if (!strcmp(DUST_MODEL, "SPS30")) {
    // GO TO SLEEP SPS30!!
    sps30.sleep();
  }
#else // If no dust sensor has been defined - use DUSTSENSOR_PMS5003_7003_BME280_0x76
  if (!strcmp(DUST_MODEL, "PMS7003")) {
    pms.wakeUp();
    unsigned long wakeupStart = millis();
    while (millis() - wakeupStart < TwoSec_interval * 5) {
#ifndef ASYNC_WEBSERVER_ON
      WebServer.handleClient();
#endif
      yield();
      delay(10);
    }
    pms.passiveMode();
    delay(100);
    while (PMS_Serial.available()) {
      PMS_Serial.read();
    }
  }

  int counterNM1 = 0;
  int attempts = 0;
  int maxAttempts = NUMBEROFMEASUREMENTS * 3;
  while (counterNM1 < NUMBEROFMEASUREMENTS && attempts < maxAttempts) {
    attempts++;
    pms.requestRead();
    if (pms.readUntil(data)) {
      takeNormalnPMMeasurements();
      counterNM1++;
    }
#ifndef ASYNC_WEBSERVER_ON
    WebServer.handleClient();
#endif
    yield();
    if (counterNM1 < NUMBEROFMEASUREMENTS && attempts < maxAttempts) {
      unsigned long sampleWaitStart = millis();
      while (millis() - sampleWaitStart < 1000) {
#ifndef ASYNC_WEBSERVER_ON
        WebServer.handleClient();
#endif
        yield();
        delay(10);
      }
    }
  }
  if (counterNM1 > 0 && iPM > 0) {
    averagePMCount(iPM);
    iPM = 0;
  }
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\nTurning OFF PM sensor...\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\nTurning OFF PM sensor...\n"));
#endif
  }

  if (!strcmp(DUST_MODEL, "PMS7003")) {
    pms.sleep();
  }
#endif

}

void pm_calibration() {
  calib1 = 1.0;
  calib2 = 1.0;
  calib = 1.0;

  // Automatic calibration - START
  if (!strcmp(MODEL, "white")) {
    float temp = 20.0;
    float humi = 50.0;
    bool hasTHP = false;

    if (!strcmp(THP_MODEL, "BME280")) {
#ifdef ARDUINO_ARCH_ESP8266
      BMESensor.refresh(FIRST_THP_SDA, FIRST_THP_SCL);
      if (checkBmeStatus()) {
        temp = BMESensor.temperature;
        humi = BMESensor.humidity;
        hasTHP = true;
      }
#elif defined ARDUINO_ARCH_ESP32
      if (checkBmeStatus()) {
        temp = bme.readTemperature();
        humi = bme.readHumidity();
        hasTHP = true;
      }
#endif
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      if (checkHTU21DStatus()) {
        temp = ht2x.readTemperature();
        humi = ht2x.getCompensatedHumidity(temp);
        hasTHP = true;
      }
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      if (checkDHT22Status()) {
        temp = dht.readTemperature();
        humi = dht.readHumidity();
        hasTHP = true;
      }
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      if (checkSHT1xStatus()) {
        temp = sht1x.readTemperatureC();
        humi = sht1x.readHumidity();
        hasTHP = true;
      }
    }

    if (hasTHP && (int(temp) < 5 || int(humi) > 60)) {
      calib1 = float((200.0 - humi) / 150.0);
      if (calib1 < 0.1) {
        calib1 = 0.1;
      }
      calib2 = calib1 / 2.0;
      calib = calib2;
    } else {
      calib = calib1;
    }
  }
  // Automatic calibration - END
}

void averagePM() {
  averagePMCount(NUMBEROFMEASUREMENTS);
}

void averagePMCount(unsigned char count) {
  if (count == 0) {
    return;
  }
  if (count > MAX_PM_MEASUREMENTS) {
    count = MAX_PM_MEASUREMENTS;
  }
  unsigned long sumPM1 = 0;
  unsigned long sumPM25 = 0;
  unsigned long sumPM10 = 0;
#ifdef DUSTSENSOR_SPS30
  unsigned long sumPM4 = 0;
#endif
  for (int i = 0; i < count; i++) {
    sumPM1 += pmMeasurements[i][0];
    sumPM25 += pmMeasurements[i][1];
    sumPM10 += pmMeasurements[i][2];
#ifdef DUSTSENSOR_SPS30
    sumPM4 += pmMeasurements[i][3];
#endif
  }
  averagePM1 = sumPM1 / count;
  averagePM25 = sumPM25 / count;
  averagePM10 = sumPM10 / count;
#ifdef DUSTSENSOR_SPS30
  averagePM4 = sumPM4 / count;
#endif
  if (DEBUG) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("\n"));
    Serial.print(F("========================================"));
    Serial.print(F("\n\nAverage PM1: "));
    Serial.print(averagePM1);
    Serial.print(F("\nAverage PM2.5: "));
    Serial.print(averagePM25);
#ifdef DUSTSENSOR_SPS30
    Serial.print(F("\nAverage PM4: "));
    Serial.print(averagePM4);
#endif
    Serial.print(F("\nAverage PM10: "));
    Serial.print(averagePM10);
    Serial.print(F("\n\n"));
    Serial.print(F("========================================"));
    Serial.print(F("\n"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("\n"));
    Serial.print(("========================================"));
    Serial.print(("\n\nAverage PM1: "));
    Serial.print(averagePM1);
    Serial.print(("\nAverage PM2.5: "));
    Serial.print(averagePM25);
#ifdef DUSTSENSOR_SPS30
    Serial.print(("\nAverage PM4: "));
    Serial.print(averagePM4);
#endif
    Serial.print(("\nAverage PM10: "));
    Serial.print(averagePM10);
    Serial.print(("\n\n"));
    Serial.print(("========================================"));
    Serial.print(("\n"));
#endif
  }

#ifdef ARDUINO_ARCH_ESP32
  if (HOMEKIT_SUPPORT) {
    homekit_DeviceData.homekit_pm10_level = averagePM10;
    homekit_DeviceData.homekit_pm25_level = averagePM25;
    notify_hap();
  }
#endif
}

#ifdef DUSTSENSOR_SPS30
bool read_sps30_data()
{

  static bool header = true;
  uint8_t ret, error_cnt = 0;
  struct sps_values val;

  // loop to get data
  do {

    ret = sps30.GetValues(&val);

    // data might not have been ready
    if (ret == ERR_DATALENGTH) {

      if (error_cnt++ > 3) {
        ErrtoMess("Error during reading values: ", ret);
        return (false);
      }
#ifdef ASYNC_WEBSERVER_ON
      /*
            time_now_temp = millis();
            while (millis() < time_now_temp + 1000) {
              //wait approx. 1000 ms
            }
      */
      yield();
#else
      delay(1000);
#endif
    }

    // if other error
    else if (ret != SPS30_ERR_OK) {
      ErrtoMess("Error during reading values: ", ret);
      return (false);
    }

  } while (ret != SPS30_ERR_OK);


  SPS30_PM1 = val.MassPM1;
  SPS30_PM25 = val.MassPM2;
  SPS30_PM4 = val.MassPM4;
  SPS30_PM10 = val.MassPM10;

  /*
    pmMeasurements[iPM][0] = int(calib * SPS30_PM1);
    pmMeasurements[iPM][1] = int(calib * SPS30_PM25);
    pmMeasurements[iPM][2] = int(calib * SPS30_PM10);
    pmMeasurements[iPM][3] = int(calib * SPS30_PM4);
  */
  return (true);
}

void GetDeviceInfo()
{
  char buf[32];
  uint8_t ret;
  SPS30_version v;

  //try to read serial number
  ret = sps30.GetSerialNumber(buf, 32);
  if (ret == SPS30_ERR_OK) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("Serial number: "));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("Serial number: "));
#endif
    if (strlen(buf) > 0)  Serial.println(buf);
    else Serial.println(("not available"));
  }
  else
    ErrtoMess((char *) "could not get serial number ", ret);

  // try to get product name
  ret = sps30.GetProductName(buf, 32);
  if (ret == SPS30_ERR_OK)  {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("Product name: "));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("Product name: "));
#endif
    if (strlen(buf) > 0)  Serial.println(buf);
    else Serial.println(("not available"));
  }
  else
    ErrtoMess((char *) "could not get product name ", ret);

  // try to get version info
  ret = sps30.GetVersion(&v);
  if (ret != SPS30_ERR_OK) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("Can not read version info"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("Can not read version info"));
#endif
    return;
  }

#ifdef ARDUINO_ARCH_ESP8266
  Serial.print(F("Firmware level: "));
  Serial.print(v.major);
  Serial.print(F("."));
  Serial.println(v.minor);

  if (SP30_COMMS != I2C_COMMS) {
    Serial.print(F("Hardware level: "));
    Serial.println(v.HW_version);

    Serial.print(F("SHDLC protocol: "));
    Serial.print(v.SHDLC_major);
    Serial.print(F("."));
    Serial.println(v.SHDLC_minor);
  }

  Serial.print(F("Library level: "));
  Serial.print(v.DRV_major);
  Serial.print(F("."));
  Serial.println(v.DRV_minor);
#elif defined ARDUINO_ARCH_ESP32
  Serial.print(("Firmware level: "));
  Serial.print(v.major);
  Serial.print(("."));
  Serial.println(v.minor);

  if (SP30_COMMS != I2C_COMMS) {
    Serial.print(("Hardware level: "));
    Serial.println(v.HW_version);

    Serial.print(("SHDLC protocol: "));
    Serial.print(v.SHDLC_major);
    Serial.print(("."));
    Serial.println(v.SHDLC_minor);
  }

  Serial.print(("Library level: "));
  Serial.print(v.DRV_major);
  Serial.print(("."));
  Serial.println(v.DRV_minor);
#endif
}

void SetAutoClean()
{
  uint32_t interval;
  uint8_t ret;

  // try to get interval
  ret = sps30.GetAutoCleanInt(&interval);
  if (ret == SPS30_ERR_OK) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("Current Auto Clean interval: "));
    Serial.print(interval);
    Serial.println(F(" seconds"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("Current Auto Clean interval: "));
    Serial.print(interval);
    Serial.println((" seconds"));
#endif
  }
  else
    ErrtoMess((char *) "could not get clean interval ", ret);

  // only if requested
  if (SPS30_AUTOCLEANINTERVAL == -1) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("No Auto Clean interval change requested"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("No Auto Clean interval change requested"));
#endif
    return;
  }

  // try to set interval
  interval = SPS30_AUTOCLEANINTERVAL;
  ret = sps30.SetAutoCleanInt(interval);
  if (ret == SPS30_ERR_OK) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("Auto Clean interval now set: "));
    Serial.print(interval);
    Serial.println(F(" seconds"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("Auto Clean interval now set: "));
    Serial.print(interval);
    Serial.println((" seconds"));
#endif
  }
  else
    ErrtoMess((char *) "could not set clean interval ", ret);

  // try to get interval
  ret = sps30.GetAutoCleanInt(&interval);
  if (ret == SPS30_ERR_OK) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.print(F("Current Auto Clean interval: "));
    Serial.print(interval);
    Serial.println(F(" seconds"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.print(("Current Auto Clean interval: "));
    Serial.print(interval);
    Serial.println((" seconds"));
#endif
  }
  else
    ErrtoMess((char *) "could not get clean interval ", ret);
}

void Errorloop(char *mess, uint8_t r)
{
  if (r) ErrtoMess(mess, r);
  else Serial.println(mess);
  //Serial.println(F("Program on hold"));
  //for (;;) delay(100000);
}

void ErrtoMess(char *mess, uint8_t r)
{
  char buf[80];
  Serial.print(mess);
  sps30.GetErrDescription(r, buf, 80);
  Serial.println(buf);
}

#endif

// HomeKit -- START
#ifdef ARDUINO_ARCH_ESP32
void init_hap_storage() {
#ifdef ARDUINO_ARCH_ESP8266
  Serial.print(F("init_hap_storage"));
#elif defined ARDUINO_ARCH_ESP32
  Serial.print(("init_hap_storage"));
#endif

#ifdef ARDUINO_ARCH_ESP32
#define FORMAT_SPIFFS_IF_FAILED true
  if (!SPIFFS.begin(FORMAT_SPIFFS_IF_FAILED)) {
    Serial.println(("SPIFFS Mount Failed"));
    return;
  }
#endif

#ifdef ARDUINO_ARCH_ESP8266
  File fsDAT = SPIFFS.open(pair_file_name, "r");
#elif defined ARDUINO_ARCH_ESP32
  File fsDAT = SPIFFS.open(pair_file_name, FILE_READ);
#endif

  if (!fsDAT) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("Failed to read pair.dat"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("Failed to read pair.dat"));
#endif
    return;
  }
  int size = hap_get_storage_size_ex();
  char* buf = new char[size];
  memset(buf, 0xff, size);
  int readed = fsDAT.readBytes(buf, size);
  //Serial.print(F("Readed bytes ->"));
  //Serial.println(readed);
  hap_init_storage_ex(buf, size);
  fsDAT.close();
  delete []buf;

}

void storage_changed(char * szstorage, int size) {
  SPIFFS.remove(pair_file_name);
#ifdef ARDUINO_ARCH_ESP8266
  File fsDAT = SPIFFS.open(pair_file_name, "w+");
#elif defined ARDUINO_ARCH_ESP32
  File fsDAT = SPIFFS.open(pair_file_name, FILE_WRITE);
#endif
  if (!fsDAT) {
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("Failed to open pair.dat"));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(("Failed to open pair.dat"));
#endif
    return;
  }
  fsDAT.write((uint8_t*)szstorage, size);

  fsDAT.close();
}

// HomeKit -- START
void notify_hap() {
  if (homekit_temperature) {
    homekit_characteristic_t * ch_temp = homekit_service_characteristic_by_type(homekit_temperature, HOMEKIT_CHARACTERISTIC_CURRENT_TEMPERATURE);
    if (ch_temp && !isnan(homekit_DeviceData.homekit_temperature) &&  ch_temp->value.float_value != homekit_DeviceData.homekit_temperature ) {
      ch_temp->value.float_value = homekit_DeviceData.homekit_temperature;
      homekit_characteristic_notify(ch_temp, ch_temp->value);
    }
  }

  if (homekit_humidity) {
    homekit_characteristic_t * ch_hum = homekit_service_characteristic_by_type(homekit_humidity, HOMEKIT_CHARACTERISTIC_CURRENT_RELATIVE_HUMIDITY);
    if (ch_hum && !isnan(homekit_DeviceData.homekit_humidity) && ch_hum->value.float_value != homekit_DeviceData.homekit_humidity) {
      ch_hum->value.float_value = homekit_DeviceData.homekit_humidity;
      homekit_characteristic_notify(ch_hum, ch_hum->value);
    }
  }

  if (homekit_pm10_level) {
    HAP_NOTIFY_CHANGES(float, pm10_level_characteristic, homekit_DeviceData.homekit_pm10_level, 0.0)
    homekit_characteristic_t* hc_homekit_pm10_level = homekit_service_characteristic_by_type(homekit_pm10_level, HOMEKIT_CHARACTERISTIC_PM10_DENSITY);
    if ( hc_homekit_pm10_level) {
      uint8_t air_quality_pm10 = pm10_air_quality_level(homekit_DeviceData.homekit_pm10_level, (uint8_t)(* hc_homekit_pm10_level->min_value) + 1, (uint8_t)(* hc_homekit_pm10_level->max_value));
      // Serial.println(F("Noify level:") + String(air_quality_pm10));
      HAP_NOTIFY_CHANGES(int, hc_homekit_pm10_level, air_quality_pm10, 0)
    }
  }

  if (homekit_pm25_level) {
    HAP_NOTIFY_CHANGES(float, pm25_level_characteristic, homekit_DeviceData.homekit_pm25_level, 0.0)
    homekit_characteristic_t* hc_homekit_pm25_level = homekit_service_characteristic_by_type(homekit_pm25_level, HOMEKIT_CHARACTERISTIC_PM25_DENSITY);
    if ( hc_homekit_pm25_level) {
      uint8_t air_quality_pm25 = pm25_air_quality_level(homekit_DeviceData.homekit_pm25_level, (uint8_t)(* hc_homekit_pm25_level->min_value) + 1, (uint8_t)(* hc_homekit_pm25_level->max_value));
      // Serial.println(F("Noify level:") + String(air_quality_pm25));
      HAP_NOTIFY_CHANGES(int, hc_homekit_pm25_level, air_quality_pm25, 0)
    }
  }
}

#define PM25_RANGE_EXCELLENT_LEVEL 20.0
#define PM25_RANGE_POOR_LEVEL 100.0
uint8_t pm25_air_quality_level(float input_value, uint8_t min, uint8_t max) {
  if (input_value < PM25_RANGE_EXCELLENT_LEVEL)
    return min;
  if (input_value > PM25_RANGE_POOR_LEVEL)
    return max;
  return ((int)input_value) / ((PM25_RANGE_POOR_LEVEL - PM25_RANGE_EXCELLENT_LEVEL) / (float)(max - min));
}

#define PM10_RANGE_EXCELLENT_LEVEL 50.0
#define PM10_RANGE_POOR_LEVEL 150.0
uint8_t pm10_air_quality_level(float input_value, uint8_t min, uint8_t max) {
  if (input_value < PM10_RANGE_EXCELLENT_LEVEL)
    return min;
  if (input_value > PM10_RANGE_POOR_LEVEL)
    return max;
  return ((int)input_value) / ((PM10_RANGE_POOR_LEVEL - PM10_RANGE_EXCELLENT_LEVEL) / (float)(max - min));
}
#endif
// HomeKit -- END
