#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <WiFiClient.h>
#include <ESP8266HTTPClient.h>
#elif defined ARDUINO_ARCH_ESP32
#include <WiFi.h>
#include <WiFiClient.h>
#include <HTTPClient.h>
#endif

#include <ArduinoJson.h>
#include "../../config.h"

const char *luftdatenAPIHOST PROGMEM = "api.luftdaten.info";
const char *luftdatenAPIURL PROGMEM = "/v1/push-sensor-data/";
const uint16_t luftdatenAPIPort PROGMEM = 80;

const char *madavideAPIHOST PROGMEM = "api-rrd.madavi.de";
const char *madavideAPIURL PROGMEM = "/data.php";
const uint16_t madavideAPIPort PROGMEM = 80;

String receivedLuftdatenAPIJSON;

#ifdef ARDUINO_ARCH_ESP8266
// Luftdaten.info - https://luftdaten.info
void sendDUSTLuftdatenJson(JsonObject& json) {
  WiFiClient client;
  client.setTimeout(2000);
  Serial.print(F("\nconnecting to "));
  Serial.println(luftdatenAPIHOST);

  if (!client.connect(luftdatenAPIHOST, luftdatenAPIPort)) {
    Serial.println(F("connection failed"));
    return;
  }
  client.println(F("POST ") + String(luftdatenAPIURL) + F(" HTTP/1.1"));
  client.println(F("Host: ") + String(luftdatenAPIHOST));
  client.println(F("Content-Type: application/json"));
  client.println(F("X-PIN: 1"));
#ifdef ARDUINO_ARCH_ESP8266
  client.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print(F("Content-Length: "));
  client.println(measureJson(json));
  client.println(F("Connection: close"));
  client.println();
  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println(F("POST ") + String(luftdatenAPIURL) + F(" HTTP/1.1"));
    Serial.println(F("Host: ") + String(luftdatenAPIHOST));
    Serial.println(F("Content-Type: application/json"));
    Serial.println(F("X-PIN: 1"));
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print(F("Content-Length: "));
    Serial.println(measureJson(json));
    Serial.println(F("Connection: close"));
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println(F("\n"));
    Serial.println(line);
  }
  client.stop();
}

void sendTHPLuftdatenJson(JsonObject& json) {
  WiFiClient client;
  client.setTimeout(2000);
  Serial.print(F("\nconnecting to "));
  Serial.println(luftdatenAPIHOST);

  if (!client.connect(luftdatenAPIHOST, luftdatenAPIPort)) {
    Serial.println(F("connection failed"));
    return;
  }
  client.println(F("POST ") + String(luftdatenAPIURL) + F(" HTTP/1.1"));
  client.println(F("Host: ") + String(luftdatenAPIHOST));
  client.println(F("Content-Type: application/json"));
  if (!strcmp(THP_MODEL, "BME280")) {
    client.println(F("X-PIN: 11"));
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    client.println(F("X-PIN: 3"));
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    client.println(F("X-PIN: 7"));
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    client.println(F("X-PIN: 7"));
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    client.println(F("X-PIN: 12"));
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    client.println(F("X-PIN: 13"));
  }

#ifdef ARDUINO_ARCH_ESP8266
  client.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print(F("Content-Length: "));
  client.println(measureJson(json));
  client.println(F("Connection: close"));
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println(F("POST ") + String(luftdatenAPIURL) + F(" HTTP/1.1"));
    Serial.println(F("Host: ") + String(luftdatenAPIHOST));
    Serial.println(F("Content-Type: application/json"));
    if (!strcmp(THP_MODEL, "BME280")) {
      Serial.println(F("X-PIN: 11"));
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      Serial.println(F("X-PIN: 3"));
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      Serial.println(F("X-PIN: 7"));
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      Serial.println(F("X-PIN: 7"));
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      Serial.println(F("X-PIN: 12"));
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      Serial.println(F("X-PIN: 13"));
    }
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print(F("Content-Length: "));
    Serial.println(measureJson(json));
    Serial.println(F("Connection: close"));
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println(F("\n"));
    Serial.println(line);
  }
  client.stop();
}

void sendDUSTDatatoLuftdaten(unsigned short & averagePM1, unsigned short & averagePM25, unsigned short & averagePM10) {
  if (strcmp(DUST_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json[F("software_version")] = F("Smogomierz_") + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray(F("sensordatavalues"));
    if (!strcmp(DUST_MODEL, "PMS7003")) {
      JsonObject P0 = sensordatavalues.createNestedObject();
      P0[F("value_type")] = F("P0");
      P0[F("value")] = averagePM1;
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1[F("value_type")] = F("P1");
      P1[F("value")] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2[F("value_type")] = F("P2");
      P2[F("value")] = averagePM25;
    } else {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1[F("value_type")] = F("P1");
      P1[F("value")] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2[F("value_type")] = F("P2");
      P2[F("value")] = averagePM25;
    }
    sendDUSTLuftdatenJson(json);
  }
}

void sendTHPDatatoLuftdaten(float & currentTemperature, float & currentPressure, float & currentHumidity) {
  if (strcmp(THP_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json[F("software_version")] = F("Smogomierz_") + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray(F("sensordatavalues"));
    if (!strcmp(THP_MODEL, "BME280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure[F("value_type")] = F("pressure");
      pressure[F("value")] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure[F("value_type")] = F("pressure");
      pressure[F("value")] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
    }
    sendTHPLuftdatenJson(json);
  }
}

// Madavi.de - https://www.madavi.de/sensor/graph.php
void sendDUSTMadavideJson(JsonObject& json) {
  WiFiClient client;
  client.setTimeout(2000);
  Serial.print(F("\nconnecting to "));
  Serial.println(madavideAPIHOST);

  if (!client.connect(madavideAPIHOST, madavideAPIPort)) {
    Serial.println(F("connection failed"));
    return;
  }
  client.println(F("POST ") + String(madavideAPIURL) + F(" HTTP/1.1"));
  client.println(F("Host: ") + String(madavideAPIHOST));
  client.println(F("Content-Type: application/json"));
  client.println(F("X-PIN: 1"));
#ifdef ARDUINO_ARCH_ESP8266
  client.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print(F("Content-Length: "));
  client.println(measureJson(json));
  client.println(F("Connection: close"));
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println(F("POST ") + String(madavideAPIURL) + F(" HTTP/1.1"));
    Serial.println(F("Host: ") + String(madavideAPIHOST));
    Serial.println(F("Content-Type: application/json"));
    Serial.println(F("X-PIN: 1"));
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print(F("Content-Length: "));
    Serial.println(measureJson(json));
    Serial.println(F("Connection: close"));
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println(F("\n"));
    Serial.println(line);
  }
  client.stop();
}

void sendTHPMadavideJson(JsonObject& json) {
  WiFiClient client;
  client.setTimeout(2000);
  Serial.print(F("\nconnecting to "));
  Serial.println(madavideAPIHOST);

  if (!client.connect(madavideAPIHOST, madavideAPIPort)) {
    Serial.println(F("connection failed"));
    return;
  }
  client.println(F("POST ") + String(madavideAPIURL) + F(" HTTP/1.1"));
  client.println(F("Host: ") + String(madavideAPIHOST));
  client.println(F("Content-Type: application/json"));
  if (!strcmp(THP_MODEL, "BME280")) {
    client.println(F("X-PIN: 11"));
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    client.println(F("X-PIN: 3"));
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    client.println(F("X-PIN: 7"));
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    client.println(F("X-PIN: 7"));
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    client.println(F("X-PIN: 12"));
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    client.println(F("X-PIN: 13"));
  }
#ifdef ARDUINO_ARCH_ESP8266
  client.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print(F("Content-Length: "));
  client.println(measureJson(json));
  client.println(F("Connection: close"));
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println(F("POST ") + String(madavideAPIURL) + F(" HTTP/1.1"));
    Serial.println(F("Host: ") + String(madavideAPIHOST));
    Serial.println(F("Content-Type: application/json"));
    if (!strcmp(THP_MODEL, "BME280")) {
      Serial.println(F("X-PIN: 11"));
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      Serial.println(F("X-PIN: 3"));
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      Serial.println(F("X-PIN: 7"));
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      Serial.println(F("X-PIN: 7"));
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      Serial.println(F("X-PIN: 12"));
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      Serial.println(F("X-PIN: 13"));
    }
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println(F("X-Sensor: smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println(F("X-Sensor: smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print(F("Content-Length: "));
    Serial.println(measureJson(json));
    Serial.println(F("Connection: close"));
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println(F("\n"));
    Serial.println(line);
  }
  client.stop();
}

void sendDUSTDatatoMadavide(unsigned short & averagePM1, unsigned short & averagePM25, unsigned short & averagePM10) {
  if (strcmp(DUST_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json[F("software_version")] = F("Smogomierz_") + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray(F("sensordatavalues"));
    if (!strcmp(DUST_MODEL, "PMS7003")) {
      JsonObject P0 = sensordatavalues.createNestedObject();
      P0[F("value_type")] = F("PMS_P0");
      P0[F("value")] = averagePM1;
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1[F("value_type")] = F("PMS_P1");
      P1[F("value")] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2[F("value_type")] = F("PMS_P2");
      P2[F("value")] = averagePM25;
    } else if (!strcmp(DUST_MODEL, "SDS011/21")) {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1[F("value_type")] = F("SDS_P1");
      P1[F("value")] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2[F("value_type")] = F("SDS_P2");
      P2[F("value")] = averagePM25;
    } else if (!strcmp(DUST_MODEL, "HPMA115S0")) {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1[F("value_type")] = F("HPM_P1");
      P1[F("value")] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2[F("value_type")] = F("HPM_P2");
      P2[F("value")] = averagePM25;
    }
    sendDUSTMadavideJson(json);
  }
}

void sendTHPDatatoMadavide(float & currentTemperature, float & currentPressure, float & currentHumidity) {
  if (strcmp(THP_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json[F("software_version")] = F("Smogomierz_") + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray(F("sensordatavalues"));
    if (!strcmp(THP_MODEL, "BME280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure[F("value_type")] = F("pressure");
      pressure[F("value")] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure[F("value_type")] = F("pressure");
      pressure[F("value")] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity[F("value_type")] = F("humidity");
      humidity[F("value")] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature[F("value_type")] = F("temperature");
      temperature[F("value")] = String(currentTemperature);
    }
    sendTHPMadavideJson(json);
  }
}
#elif defined ARDUINO_ARCH_ESP32
// Luftdaten.info - https://luftdaten.info
void sendDUSTLuftdatenJson(JsonObject& json) {
  WiFiClient client;
  Serial.print("\nconnecting to ");
  Serial.println(luftdatenAPIHOST);

  if (!client.connect(luftdatenAPIHOST, luftdatenAPIPort)) {
    Serial.println("connection failed");
    delay(1000);
    return;
  }
  delay(100);
  client.println("POST " + String(luftdatenAPIURL) + " HTTP/1.1");
  client.println("Host: " + String(luftdatenAPIHOST));
  client.println("Content-Type: application/json");
  client.println("X-PIN: 1");
#ifdef ARDUINO_ARCH_ESP8266
  client.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print("Content-Length: ");
  client.println(measureJson(json));
  client.println("Connection: close");
  client.println();
  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println("POST " + String(luftdatenAPIURL) + " HTTP/1.1");
    Serial.println("Host: " + String(luftdatenAPIHOST));
    Serial.println("Content-Type: application/json");
    Serial.println("X-PIN: 1");
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print("Content-Length: ");
    Serial.println(measureJson(json));
    Serial.println("Connection: close");
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println("\n");
    Serial.println(line);
  }
  client.stop();
}

void sendTHPLuftdatenJson(JsonObject& json) {
  WiFiClient client;
  Serial.print("\nconnecting to ");
  Serial.println(luftdatenAPIHOST);

  if (!client.connect(luftdatenAPIHOST, luftdatenAPIPort)) {
    Serial.println("connection failed");
    delay(1000);
    return;
  }
  delay(100);
  client.println("POST " + String(luftdatenAPIURL) + " HTTP/1.1");
  client.println("Host: " + String(luftdatenAPIHOST));
  client.println("Content-Type: application/json");
  if (!strcmp(THP_MODEL, "BME280")) {
    client.println("X-PIN: 11");
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    client.println("X-PIN: 3");
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    client.println("X-PIN: 7");
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    client.println("X-PIN: 7");
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    client.println("X-PIN: 12");
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    client.println("X-PIN: 13");
  }

#ifdef ARDUINO_ARCH_ESP8266
  client.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print("Content-Length: ");
  client.println(measureJson(json));
  client.println("Connection: close");
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println("POST " + String(luftdatenAPIURL) + " HTTP/1.1");
    Serial.println("Host: " + String(luftdatenAPIHOST));
    Serial.println("Content-Type: application/json");
    if (!strcmp(THP_MODEL, "BME280")) {
      Serial.println("X-PIN: 11");
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      Serial.println("X-PIN: 3");
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      Serial.println("X-PIN: 7");
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      Serial.println("X-PIN: 7");
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      Serial.println("X-PIN: 12");
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      Serial.println("X-PIN: 13");
    }
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print("Content-Length: ");
    Serial.println(measureJson(json));
    Serial.println("Connection: close");
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println("\n");
    Serial.println(line);
  }
  client.stop();
}

void sendDUSTDatatoLuftdaten(unsigned short & averagePM1, unsigned short & averagePM25, unsigned short & averagePM10) {
  if (strcmp(DUST_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json["software_version"] = "Smogomierz_" + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray("sensordatavalues");
    if (!strcmp(DUST_MODEL, "PMS7003")) {
      JsonObject P0 = sensordatavalues.createNestedObject();
      P0["value_type"] = "P0";
      P0["value"] = averagePM1;
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1["value_type"] = "P1";
      P1["value"] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2["value_type"] = "P2";
      P2["value"] = averagePM25;
    } else {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1["value_type"] = "P1";
      P1["value"] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2["value_type"] = "P2";
      P2["value"] = averagePM25;
    }
    sendDUSTLuftdatenJson(json);
  }
}

void sendTHPDatatoLuftdaten(float & currentTemperature, float & currentPressure, float & currentHumidity) {
  if (strcmp(THP_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json["software_version"] = "Smogomierz_" + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray("sensordatavalues");
    if (!strcmp(THP_MODEL, "BME280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure["value_type"] = "pressure";
      pressure["value"] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure["value_type"] = "pressure";
      pressure["value"] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
    }
    sendTHPLuftdatenJson(json);
  }
}

// Madavi.de - https://www.madavi.de/sensor/graph.php
void sendDUSTMadavideJson(JsonObject& json) {
  WiFiClient client;
  Serial.print("\nconnecting to ");
  Serial.println(madavideAPIHOST);

  if (!client.connect(madavideAPIHOST, madavideAPIPort)) {
    Serial.println("connection failed");
    delay(1000);
    return;
  }
  delay(100);
  client.println("POST " + String(madavideAPIURL) + " HTTP/1.1");
  client.println("Host: " + String(madavideAPIHOST));
  client.println("Content-Type: application/json");
  client.println("X-PIN: 1");
#ifdef ARDUINO_ARCH_ESP8266
  client.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print("Content-Length: ");
  client.println(measureJson(json));
  client.println("Connection: close");
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println("POST " + String(madavideAPIURL) + " HTTP/1.1");
    Serial.println("Host: " + String(madavideAPIHOST));
    Serial.println("Content-Type: application/json");
    Serial.println("X-PIN: 1");
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print("Content-Length: ");
    Serial.println(measureJson(json));
    Serial.println("Connection: close");
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println("\n");
    Serial.println(line);
  }
  client.stop();
}

void sendTHPMadavideJson(JsonObject& json) {
  WiFiClient client;
  Serial.print("\nconnecting to ");
  Serial.println(madavideAPIHOST);

  if (!client.connect(madavideAPIHOST, madavideAPIPort)) {
    Serial.println("connection failed");
    delay(1000);
    return;
  }
  delay(100);
  client.println("POST " + String(madavideAPIURL) + " HTTP/1.1");
  client.println("Host: " + String(madavideAPIHOST));
  client.println("Content-Type: application/json");
  if (!strcmp(THP_MODEL, "BME280")) {
    client.println("X-PIN: 11");
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    client.println("X-PIN: 3");
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    client.println("X-PIN: 7");
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    client.println("X-PIN: 7");
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    client.println("X-PIN: 12");
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    client.println("X-PIN: 13");
  }
#ifdef ARDUINO_ARCH_ESP8266
  client.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
  client.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
  client.print("Content-Length: ");
  client.println(measureJson(json));
  client.println("Connection: close");
  client.println();

  serializeJson(json, client);

  String line = client.readStringUntil('\r');
  // TODO: Support wrong error (!= 200)

  if (DEBUG) {
    Serial.println();
    Serial.println("POST " + String(madavideAPIURL) + " HTTP/1.1");
    Serial.println("Host: " + String(madavideAPIHOST));
    Serial.println("Content-Type: application/json");
    if (!strcmp(THP_MODEL, "BME280")) {
      Serial.println("X-PIN: 11");
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      Serial.println("X-PIN: 3");
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      Serial.println("X-PIN: 7");
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      Serial.println("X-PIN: 7");
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      Serial.println("X-PIN: 12");
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      Serial.println("X-PIN: 13");
    }
#ifdef ARDUINO_ARCH_ESP8266
    Serial.println("X-Sensor: smogomierz-" + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    Serial.println("X-Sensor: smogomierz-" + String((uint32_t)(ESP.getEfuseMac())));
#endif
    Serial.print("Content-Length: ");
    Serial.println(measureJson(json));
    Serial.println("Connection: close");
    Serial.println();
    serializeJsonPretty(json, Serial);
    Serial.println("\n");
    Serial.println(line);
  }
  client.stop();
}

void sendDUSTDatatoMadavide(unsigned short & averagePM1, unsigned short & averagePM25, unsigned short & averagePM10) {
  if (strcmp(DUST_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json["software_version"] = "Smogomierz_" + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray("sensordatavalues");
    if (!strcmp(DUST_MODEL, "PMS7003")) {
      JsonObject P0 = sensordatavalues.createNestedObject();
      P0["value_type"] = "PMS_P0";
      P0["value"] = averagePM1;
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1["value_type"] = "PMS_P1";
      P1["value"] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2["value_type"] = "PMS_P2";
      P2["value"] = averagePM25;
    } else if (!strcmp(DUST_MODEL, "SDS011/21")) {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1["value_type"] = "SDS_P1";
      P1["value"] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2["value_type"] = "SDS_P2";
      P2["value"] = averagePM25;
    } else if (!strcmp(DUST_MODEL, "HPMA115S0")) {
      JsonObject P1 = sensordatavalues.createNestedObject();
      P1["value_type"] = "HPM_P1";
      P1["value"] = averagePM10;
      JsonObject P2 = sensordatavalues.createNestedObject();
      P2["value_type"] = "HPM_P2";
      P2["value"] = averagePM25;
    }
    sendDUSTMadavideJson(json);
  }
}

void sendTHPDatatoMadavide(float & currentTemperature, float & currentPressure, float & currentHumidity) {
  if (strcmp(THP_MODEL, "Non")) {
    StaticJsonDocument<600> jsonBuffer;
    JsonObject json = jsonBuffer.to<JsonObject>();
    json["software_version"] = "Smogomierz_" + String(SOFTWAREVERSION);
    JsonArray sensordatavalues = json.createNestedArray("sensordatavalues");
    if (!strcmp(THP_MODEL, "BME280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure["value_type"] = "pressure";
      pressure["value"] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "BMP280")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject pressure = sensordatavalues.createNestedObject();
      pressure["value_type"] = "pressure";
      pressure["value"] = String(currentPressure * 100); //hPa -> Pa
    } else if (!strcmp(THP_MODEL, "HTU21")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DHT22")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "SHT1x")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
      JsonObject humidity = sensordatavalues.createNestedObject();
      humidity["value_type"] = "humidity";
      humidity["value"] = String(currentHumidity);
    } else if (!strcmp(THP_MODEL, "DS18B20")) {
      JsonObject temperature = sensordatavalues.createNestedObject();
      temperature["value_type"] = "temperature";
      temperature["value"] = String(currentTemperature);
    }
    sendTHPMadavideJson(json);
  }
}
#endif

static bool matchesDustSensorType(const String &sensorType) {
#if defined(DUSTSENSOR_PMS5003_7003_BME280_0x76) || defined(DUSTSENSOR_PMS5003_7003_BME280_0x77)
  return sensorType == "PMS7003" || sensorType == "PMS5003" || sensorType == "PMS1003" || sensorType == "PMS3003";
#elif defined DUSTSENSOR_SDS011_21
  return sensorType == "SDS011" || sensorType == "SDS021";
#elif defined DUSTSENSOR_HPMA115S0
  return sensorType == "HPM" || sensorType == "HPMA115S0";
#elif defined DUSTSENSOR_SPS30
  return sensorType == "SPS30";
#else
  return sensorType == "PMS7003" || sensorType == "PMS5003";
#endif
}

static bool matchesThpSensorType(const String &sensorType) {
  if (!strcmp(THP_MODEL, "BME280")) {
    return sensorType == "BME280";
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    return sensorType == "BMP280" || sensorType == "BMP180";
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    return sensorType == "HTU21D" || sensorType == "HTU21";
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    return sensorType == "DHT22";
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    return sensorType == "SHT10" || sensorType == "SHT11" || sensorType == "SHT15" || sensorType == "SHT1x";
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    return sensorType == "DS18B20";
  }
  return false;
}

struct BufferedStreamReader {
  Stream &stream;
  uint8_t buf[128];
  size_t pos = 0;
  size_t len = 0;

  explicit BufferedStreamReader(Stream &s) : stream(s) {}

  int read() {
    if (pos >= len) {
      int avail = stream.available();
      if (avail > 0) {
        size_t want = (size_t)avail < sizeof(buf) ? (size_t)avail : sizeof(buf);
        len = stream.readBytes(buf, want);
      } else {
        len = stream.readBytes(buf, 1);
      }
      pos = 0;
      if (len == 0) {
        return -1;
      }
    }
    return buf[pos++];
  }

  size_t readBytes(char *buffer, size_t length) {
    size_t total = 0;
    while (total < length) {
      if (pos < len) {
        size_t avail = len - pos;
        size_t toCopy = (length - total < avail) ? (length - total) : avail;
        memcpy(buffer + total, buf + pos, toCopy);
        pos += toCopy;
        total += toCopy;
      } else if (length - total >= sizeof(buf)) {
        size_t n = stream.readBytes(buffer + total, length - total);
        total += n;
        if (n == 0) break;
      } else {
        int c = read();
        if (c < 0) break;
        buffer[total++] = (char)c;
      }
    }
    return total;
  }
};

bool getLuftdatenJSON(float targetLat, float targetLon) {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  // Sensor.Community rounds public coordinates to 3 decimals (~110m);
  // query a small +-0.002 deg box (~200m) and pick the closest matching sensor.
  const float delta = 0.002f;
  String url_string = "http://data.sensor.community/airrohr/v1/filter/box=" +
                      String(targetLat - delta, 4) + "," +
                      String(targetLon - delta, 4) + "," +
                      String(targetLat + delta, 4) + "," +
                      String(targetLon + delta, 4);

  if (DEBUG) {
    Serial.println(F("\nWaiting for Sensor.Community API data: ") + url_string);
  }

#ifdef ARDUINO_ARCH_ESP8266
  WiFiClient client;
  client.setTimeout(2000);
#endif
  HTTPClient http;
  http.setTimeout(2500);
  http.useHTTP10(true);
#ifdef ARDUINO_ARCH_ESP8266
  if (!http.begin(client, url_string)) {
    return false;
  }
#elif defined ARDUINO_ARCH_ESP32
  if (!http.begin(url_string)) {
    return false;
  }
#endif

  int httpCode = http.GET();
  if (httpCode != 200) {
    http.end();
    if (DEBUG) {
      Serial.println("\nReceived httpCode: " + String(httpCode));
    }
    return false;
  }

  StaticJsonDocument<192> filter;
  filter[0]["sensor"]["id"] = true;
  filter[0]["sensor"]["sensor_type"]["name"] = true;
  filter[0]["location"]["latitude"] = true;
  filter[0]["location"]["longitude"] = true;

  BufferedStreamReader reader(http.getStream());
  DynamicJsonDocument doc(2048);
  DeserializationError err = deserializeJson(doc, reader, DeserializationOption::Filter(filter));
  http.end();

  if (err) {
    if (DEBUG) {
      Serial.print(F("Luftdaten JSON parse error: "));
      Serial.println(err.c_str());
    }
    return false;
  }

  JsonArray json = doc.as<JsonArray>();
  bool findDust = (LUFTDATEN_APIID == 0 && strcmp(DUST_MODEL, "Non") != 0);
  bool findThp = (LUFTDATEN_THP_APIID == 0 && strcmp(THP_MODEL, "Non") != 0);

  float bestDustDist = 1e9f;
  float bestThpDist = 1e9f;
  int foundDustId = 0;
  int foundThpId = 0;

  for (size_t i = 0; i < json.size(); i++) {
    int sensorId = json[i]["sensor"]["id"] | 0;
    if (sensorId <= 0) {
      continue;
    }
    String sensorType = json[i]["sensor"]["sensor_type"]["name"] | "";
    float sLat = atof(json[i]["location"]["latitude"] | "0");
    float sLon = atof(json[i]["location"]["longitude"] | "0");
    float dLat = sLat - targetLat;
    float dLon = sLon - targetLon;
    float distSq = dLat * dLat + dLon * dLon;

    if (findDust && matchesDustSensorType(sensorType) && distSq < bestDustDist) {
      bestDustDist = distSq;
      foundDustId = sensorId;
    }
    if (findThp && matchesThpSensorType(sensorType) && distSq < bestThpDist) {
      bestThpDist = distSq;
      foundThpId = sensorId;
    }
  }

  if (findDust && foundDustId > 0) {
    LUFTDATEN_APIID = foundDustId;
  }
  if (findThp && foundThpId > 0) {
    LUFTDATEN_THP_APIID = foundThpId;
  }

  if (DEBUG) {
    Serial.print(F("LUFTDATEN_APIID (PM): "));
    Serial.println(LUFTDATEN_APIID);
    Serial.print(F("LUFTDATEN_THP_APIID (THP): "));
    Serial.println(LUFTDATEN_THP_APIID);
  }
  return true;
}

void sendDataToLuftdaten(float & currentTemperature, float & currentPressure, float & currentHumidity, unsigned short & averagePM1, unsigned short & averagePM25, unsigned short & averagePM4, unsigned short & averagePM10) {
  if (!(LUFTDATEN_ON) || WiFi.status() != WL_CONNECTED) {
    return;
  }
  sendDUSTDatatoLuftdaten(averagePM1, averagePM25, averagePM10);
  sendTHPDatatoLuftdaten(currentTemperature, currentPressure, currentHumidity);
  delay(10);
  sendDUSTDatatoMadavide(averagePM1, averagePM25, averagePM10);
  sendTHPDatatoMadavide(currentTemperature, currentPressure, currentHumidity);
}

void getAPIIDFromLuftdaten() {
  bool needDust = (LUFTDATEN_APIID == 0 && strcmp(DUST_MODEL, "Non") != 0);
  bool needThp = (LUFTDATEN_THP_APIID == 0 && strcmp(THP_MODEL, "Non") != 0);
  if (!needDust && !needThp) {
    return;
  }
  if (getLuftdatenJSON(atof(LATITUDE), atof(LONGITUDE)) == true) {
    if (DEBUG) {
      Serial.println(F("Luftdaten API data received!\n"));
    }
  } else {
    if (DEBUG) {
      Serial.println(F("Luftdaten API connection error!\n"));
    }
  }
}
