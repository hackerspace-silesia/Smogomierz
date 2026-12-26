//#pragma once
	
#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266httpUpdate.h>
#elif defined ARDUINO_ARCH_ESP32
#include <Update.h>
#include <SPIFFS.h>
#include <ESPmDNS.h>
#endif

#include <ArduinoJson.h> // 6.9.0 or later
#include "smogly_spiffs.h"
#include <FS.h>

static String handle_root_processor(const String& var)
{
  // Serial.println(F("var: ") + var);
  String message;
  message = "";

  if (var == F("{Language}")) {
    message += String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (!AUTOUPDATE_ON) {
    if (need_update) {
      if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
        message += String(WEB_UPDATE_INFO_WARNING);
      }

      if (var == F("{TEXT_FWUPDATEAVALIBLE}")) {
        message += String(TEXT_FWUPDATEAVALIBLE);
      }
      if (var == F("{MANUALUPDATEBUTTON}")) {
        message += "";
      }

      if (var == F("{FWUPDATEBUTTON}")) {
        message += String(WEB_UPDATE_BUTTON_FWUPDATE);
      }
      if (var == F("{TEXT_FWUPDATEBUTTON}")) {
        message += String(TEXT_FWUPDATEBUTTON);
      }

      if (var == F("{AUTOUPDATEONBUTTON}")) {
        message += String(WEB_UPDATE_BUTTON_AUTOUPDATEON);
      }
      if (var == F("{TEXT_AUTOUPDATEONBUTTON}")) {
        message += String(TEXT_AUTOUPDATEONBUTTON);
      }

      if (var == F("{TEXT_AUTOUPDATEWARNING}")) {
        message += String(TEXT_AUTOUPDATEWARNING);
      }

    } else if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
      message += "";
    }
  } else {
    if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
      message += "";
    }
  }

  if (!strcmp(THP_MODEL, "Non")) {
    if (var == F("{WEB_ROOT_PAGE_MEASUREMENTS_THP1")) {
      message += "";
    }
  } else {
    if (var == F("{WEB_ROOT_PAGE_MEASUREMENTS_THP1")) {
      takeTHPMeasurements();
      message += String(WEB_ROOT_PAGE_MEASUREMENTS_THP1);
      message.replace(F("{TEXT_WEATHER}"), String(TEXT_WEATHER));

      if (!strcmp(THP_MODEL, "BME280")) {
        if (checkBmeStatus()) {
            message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
            message.replace(F("{TEXT_HUMIDITY}"), String(TEXT_HUMIDITY));
            message.replace(F("{TEXT_PRESSURE}"), String(TEXT_PRESSURE));
            message.replace(F("{TEXT_DEWPOINT}"), String(TEXT_DEWPOINT));

            message.replace(F("{Temperature}"), String(int(currentTemperature)));
            message.replace(F("{Pressure}"), String(int(currentPressure)));
            message.replace(F("{Humidity}"), String(int(currentHumidity)));
            message.replace(F("{Dewpoint}"), String(currentHumidity > 0 ? int(pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0));
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      } else if (!strcmp(THP_MODEL, "HTU21")) {
        if (checkHTU21DStatus()) {
          message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
          message.replace(F("{TEXT_HUMIDITY}"), String(TEXT_HUMIDITY));
          message.replace(F("{TEXT_DEWPOINT}"), String(TEXT_DEWPOINT));

          message.replace(F("{Temperature}"), String(int(currentTemperature)));
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{Humidity}"), String(int(currentHumidity)));
          message.replace(F("{Dewpoint}"), String(currentHumidity > 0 ? int(pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0));
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      } else if (!strcmp(THP_MODEL, "DHT22")) {
        if (checkDHT22Status()) {
          message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
          message.replace(F("{TEXT_HUMIDITY}"), String(TEXT_HUMIDITY));
          message.replace(F("{TEXT_DEWPOINT}"), String(TEXT_DEWPOINT));

          message.replace(F("{Temperature}"), String(int(currentTemperature)));
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{Humidity}"), String(int(currentHumidity)));
          message.replace(F("{Dewpoint}"), String(currentHumidity > 0 ? int(pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0));
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      } else if (!strcmp(THP_MODEL, "BMP280")) {
        if (checkBmpStatus()) {
          message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
          message.replace(F("{TEXT_PRESSURE}"), String(TEXT_PRESSURE));

          message.replace(F("{Temperature}"), String(int(currentTemperature)));
          message.replace(F("{Pressure}"), String(int(currentPressure)));
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      } else if (!strcmp(THP_MODEL, "SHT1x")) {
        if (checkSHT1xStatus()) {
          message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
          message.replace(F("{TEXT_HUMIDITY}"), String(TEXT_HUMIDITY));
          message.replace(F("{TEXT_DEWPOINT}"), String(TEXT_DEWPOINT));

          message.replace(F("{Temperature}"), String(int(currentTemperature)));
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{Humidity}"), String(int(currentHumidity)));
          message.replace(F("{Dewpoint}"), String(currentHumidity > 0 ? int(pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0));
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      } else if (!strcmp(THP_MODEL, "DS18B20")) {
        if (checkDS18B20Status()) {
          message.replace(F("{TEXT_TEMPERATURE}"), String(TEXT_TEMPERATURE));
          message.replace(F("{Temperature}"), String(int(currentTemperature)));
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        } else {
          message.replace(F("{TEXT_TEMPERATURE}: {Temperature} °C"), "");
          message.replace(F("{TEXT_HUMIDITY}: {Humidity} &#37;"), "");
          message.replace(F("{TEXT_PRESSURE}: {Pressure} hPa"), "");
          message.replace(F("{TEXT_DEWPOINT}: {Dewpoint} °C"), "");
        }
      }

    }
  }

  if (strcmp(DUST_MODEL, "Non")) {
    if (var == F("{WEB_ROOT_PAGE_MEASUREMENTS_AIR}")) {
      message += String(WEB_ROOT_PAGE_MEASUREMENTS_AIR);
      message.replace(F("{TEXT_AIRPOLLUTION}"), String(TEXT_AIRPOLLUTION));

      if (DISPLAY_PM1) {
        message.replace(F("{averagePM1}"), String(averagePM1));
      } else {
        message.replace(F("PM1: {averagePM1} µg/m³"), "");
      }

      if (averagePM25 <= 10) {
        message.replace(F("{colorAveragePM25}"), F("<font color='#61EEE4'>"));
      } else if (averagePM25 > 10 && averagePM25 <= 20) {
        message.replace(F("{colorAveragePM25}"), F("<font color='#5BCAAA'>"));
      } else if (averagePM25 > 20 && averagePM25 <= 25) {
        message.replace(F("{colorAveragePM25}"), F("<font color='#EEE25D'>"));
      } else if (averagePM25 > 25 && averagePM25 <= 50) {
        message.replace(F("{colorAveragePM25}"), F("<font color='#F95459'>"));
      } else if (averagePM25 > 50) {
        message.replace(F("{colorAveragePM25}"), F("<font color='#920736'>"));
      } else {
        message.replace(F("{colorAveragePM25}"), F("<font>"));
      }

      message.replace(F("{averagePM25}"), String(averagePM25) + F("</font>"));

      if (averagePM10 <= 20) {
        message.replace(F("{colorAveragePM10}"), F("<font color='#61EEE4'>"));
      } else if (averagePM10 > 20 && averagePM10 <= 35) {
        message.replace(F("{colorAveragePM10}"), F("<font color='#5BCAAA'>"));
      } else if (averagePM10 > 35 && averagePM10 <= 50) {
        message.replace(F("{colorAveragePM10}"), F("<font color='#EEE25D'>"));
      } else if (averagePM10 > 50 && averagePM10 <= 100) {
        message.replace(F("{colorAveragePM10}"), F("<font color='#F95459'>"));
      } else if (averagePM10 > 100) {
        message.replace(F("{colorAveragePM10}"), F("<font color='#920736'>"));
      } else {
        message.replace(F("{colorAveragePM10}"), F("<font>"));
      }
      message.replace(F("{averagePM10}"), String(averagePM10) + F("</font>"));
    }
  } else {
    if (var == F("{WEB_ROOT_PAGE_MEASUREMENTS_AIR}")) {
      message += "";
    }
  }

  if (var == F("{WEB_ROOT_PAGE_LUFTDATEN_GRAPH}")) {
    if (LUFTDATEN_GRAPH_ON) {
      if (LUFTDATEN_APIID > 0 && strcmp(DUST_MODEL, "Non") != 0) {
        String pmGraph = FPSTR(WEB_ROOT_PAGE_LUFTDATEN_PM_GRAPH);
        pmGraph.replace(F("{NODE_LUFTDATEN_ID}"), String(LUFTDATEN_APIID));
        message += pmGraph;
      }
      if (LUFTDATEN_THP_APIID > 0 && strcmp(THP_MODEL, "Non") != 0) {
        String tempGraph = FPSTR(WEB_ROOT_PAGE_LUFTDATEN_TEMP_GRAPH);
        tempGraph.replace(F("{NODE_LUFTDATEN_THP_ID}"), String(LUFTDATEN_THP_APIID));
        message += tempGraph;

        if (!strcmp(THP_MODEL, "BME280") || !strcmp(THP_MODEL, "HTU21") || !strcmp(THP_MODEL, "DHT22") || !strcmp(THP_MODEL, "SHT1x")) {
          String humiGraph = FPSTR(WEB_ROOT_PAGE_LUFTDATEN_HUMI_GRAPH);
          humiGraph.replace(F("{NODE_LUFTDATEN_THP_ID}"), String(LUFTDATEN_THP_APIID));
          message += humiGraph;
        }
        if (!strcmp(THP_MODEL, "BME280") || !strcmp(THP_MODEL, "BMP280")) {
          String pressGraph = FPSTR(WEB_ROOT_PAGE_LUFTDATEN_PRESS_GRAPH);
          pressGraph.replace(F("{NODE_LUFTDATEN_THP_ID}"), String(LUFTDATEN_THP_APIID));
          message += pressGraph;
        }
      }
    }
  }

  return message;
  message = "";
}

//void handle_root() {
static void handle_root(AsyncWebServerRequest *request) {
  if (DEBUG) {
    Serial.print(F("sizeof(WEB_ROOT_PAGE_ALL): "));
    Serial.println(sizeof(WEB_ROOT_PAGE_ALL)); // sizeof(WEB_ROOT_PAGE_ALL): ~2255
    Serial.print(F("\n"));
  }

  request->send_P(200, "text/html", WEB_ROOT_PAGE_ALL, handle_root_processor);
}

static String _addOption(const String &value, const String &label, const String &srslyValue) {
  String option = FPSTR(WEB_CONFIG_PAGE_ADDOPTION);
  option.replace(F("{value}"), value);
  if (value == srslyValue) {
    option.replace(F("{srslyValue}"), F(" selected>"));
  } else {
    option.replace(F("{srslyValue}"), F(">"));
  }
  option.replace(F("{label}"), label);
  return option;
}

static String _add_FIRST_THP_Option(const String &value, const String &label, const String &srslyValue) {
  String option = FPSTR(WEB_CONFIG_PAGE_ADDOPTION);
  option.replace(F("{value}"), value);
    
  if (strcmp(DUST_MODEL, "Non")) {
    if (String(CONFIG_DUST_TX) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (String(CONFIG_DUST_RX) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (SECOND_THP) {
      if (String(CONFIG_SECOND_THP_SDA) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
      if (String(CONFIG_SECOND_THP_SCL) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
    }
  }
  
  if (value == srslyValue) {
    option.replace(F("{srslyValue}"), F(" selected>"));
  } else {
    option.replace(F("{srslyValue}"), F(">"));
  }
  option.replace(F("{label}"), label);
   
  return option;
}

static String _add_SECOND_THP_Option(const String &value, const String &label, const String &srslyValue) {
  String option = FPSTR(WEB_CONFIG_PAGE_ADDOPTION);
  option.replace(F("{value}"), value);

  if (strcmp(DUST_MODEL, "Non")) {
    if (String(CONFIG_DUST_TX) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (String(CONFIG_DUST_RX) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (strcmp(DUST_MODEL, "Non")) {
      if (String(CONFIG_FIRST_THP_SDA) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
      if (String(CONFIG_FIRST_THP_SCL) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
    }
  }

  if (value == srslyValue) {
    option.replace(F("{srslyValue}"), F(" selected>"));
  } else {
    option.replace(F("{srslyValue}"), F(">"));
  }
  option.replace(F("{label}"), label);
  return option;
}

static String _add_DUST_Option(const String &value, const String &label, const String &srslyValue) {
  String option = FPSTR(WEB_CONFIG_PAGE_ADDOPTION);
  option.replace(F("{value}"), value);

  if (strcmp(THP_MODEL, "Non")) {
    if (String(CONFIG_FIRST_THP_SDA) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (String(CONFIG_FIRST_THP_SCL) == value) {
      option.replace(F("{srslyValue}"), F("disabled>"));
    }
    if (SECOND_THP) {
      if (String(CONFIG_SECOND_THP_SDA) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
      if (String(CONFIG_SECOND_THP_SCL) == value) {
        option.replace(F("{srslyValue}"), F("disabled>"));
      }
    }
  }

  if (value == srslyValue) {
    option.replace(F("{srslyValue}"), F(" selected>"));
  } else {
    option.replace(F("{srslyValue}"), F(">"));
  }
  option.replace(F("{label}"), label);
  return option;
}

static String _addBoolSelect(const String &key, const bool &value) {
  String selectValue = value ? "yes" : "no";
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace("{key}", key);
  input += _addOption("yes", (TEXT_YES), selectValue);
  input += _addOption("no", (TEXT_NO), selectValue);
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _addModelSelect(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  input += _addOption("red", (TEXT_WITHOUTCALIBRATION), value);
  if (!strcmp(THP_MODEL, "BME280")) {
    input += _addOption("white", (TEXT_AUTOMATICCALIBRATION), value);
  }
  if (!strcmp(THP_MODEL, "HTU21")) {
    input += _addOption("white", (TEXT_AUTOMATICCALIBRATION), value);
  }
  if (!strcmp(THP_MODEL, "DHT22")) {
    input += _addOption("white", (TEXT_AUTOMATICCALIBRATION), value);
  }
  if (!strcmp(THP_MODEL, "SHT1x")) {
    input += _addOption("white", (TEXT_AUTOMATICCALIBRATION), value);
  }
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _addTHP_MODELSelect(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  input += _addOption(F("BME280"), F("BME280"), value);
  if (strcmp(PMSENSORVERSION, "PMS-SparkFunBME280")) {
    if (!strcmp(DUST_MODEL, "PMS7003") or !strcmp(DUST_MODEL, "Non")) {
      input += _addOption(F("BME280-SparkFun"), F("BME280-SparkFun"), value);
    }
  }
  input += _addOption(F("SHT1x"), F("SHT1x"), value);
  input += _addOption(F("HTU21"), F("SHT21/HTU21D"), value);
  input += _addOption(F("DHT22"), F("DHT22"), value);
  input += _addOption(F("BMP280"), F("BMP280"), value);

  input += _addOption(F("Non"), (TEXT_WITHOUTSENSOR), value);
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _addDUST_MODELSelect(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  input += _addOption(F("PMS7003"), F("PMS5003/7003"), value);
  input += _addOption(F("SDS011/21"), F("SDS011/21"), value);
  input += _addOption(F("HPMA115S0"), F("HPMA115S0"), value);
  input += _addOption(F("SPS30"), F("SPS30"), value);

  input += _addOption(F("Non"), (TEXT_WITHOUTSENSOR), value);
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _add_FIRST_THP_SDA_SCL_Select(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  if (!strcmp(THP_MODEL, "DS18B20")) {
#ifdef ARDUINO_ARCH_ESP8266
    input += _add_FIRST_THP_Option(F("D5"), F("D5/GPIO14"), value);
#elif defined ARDUINO_ARCH_ESP32
    input += _add_FIRST_THP_Option(F("D5"), F("D5/GPIO5"), value);
#endif
  } else {
#ifdef ARDUINO_ARCH_ESP8266
    input += _add_FIRST_THP_Option(F("D1"), F("D1/GPIO05"), value);
    input += _add_FIRST_THP_Option(F("D2"), F("D2/GPIO04"), value);
    input += _add_FIRST_THP_Option(F("D3"), F("D3/GPIO00"), value);
    input += _add_FIRST_THP_Option(F("D4"), F("D4/GPIO02"), value);
    input += _add_FIRST_THP_Option(F("D5"), F("D5/GPIO14"), value);
    input += _add_FIRST_THP_Option(F("D6"), F("D6/GPIO12"), value);
    input += _add_FIRST_THP_Option(F("D7"), F("D7/GPIO13"), value);
    //input += _addOption(F("D8"), F("D8/GPIO15"), value);
#elif defined ARDUINO_ARCH_ESP32
    input += _add_FIRST_THP_Option(F("D1"), F("D1/GPIO08"), value);
    input += _add_FIRST_THP_Option(F("D2"), F("D2/GPIO02"), value);
    input += _add_FIRST_THP_Option(F("D4"), F("D4/GPIO04"), value);
    input += _add_FIRST_THP_Option(F("D5"), F("D5/GPIO05"), value);
	
    input += _add_FIRST_THP_Option(F("D15"), F("D15/GPIO15"), value);
    input += _add_FIRST_THP_Option(F("D16"), F("D16/GPIO16"), value);
    input += _add_FIRST_THP_Option(F("D17"), F("D17/GPIO17"), value);
    input += _add_FIRST_THP_Option(F("D18"), F("D18/GPIO18"), value);
    input += _add_FIRST_THP_Option(F("D19"), F("D19/GPIO19"), value);
    input += _add_FIRST_THP_Option(F("D21"), F("D21/GPIO21"), value);
    input += _add_FIRST_THP_Option(F("D22"), F("D22/GPIO22"), value);
    input += _add_FIRST_THP_Option(F("D23"), F("D23/GPIO23"), value);
#endif
  }
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _add_SECOND_THP_SDA_SCL_Select(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
#ifdef ARDUINO_ARCH_ESP8266
  input += _add_SECOND_THP_Option(F("D1"), F("D1/GPIO05"), value);
  input += _add_SECOND_THP_Option(F("D2"), F("D2/GPIO04"), value);
  input += _add_SECOND_THP_Option(F("D3"), F("D3/GPIO00"), value);
  input += _add_SECOND_THP_Option(F("D4"), F("D4/GPIO02"), value);
  input += _add_SECOND_THP_Option(F("D5"), F("D5/GPIO14"), value);
  input += _add_SECOND_THP_Option(F("D6"), F("D6/GPIO12"), value);
  input += _add_SECOND_THP_Option(F("D7"), F("D7/GPIO13"), value);
  //input += _addOption(F("D8"), F("D8/GPIO15"), value);
#elif defined ARDUINO_ARCH_ESP32
  input += _add_SECOND_THP_Option(F("D1"), F("D1/GPIO08"), value);
  input += _add_SECOND_THP_Option(F("D2"), F("D2/GPIO02"), value);
  input += _add_SECOND_THP_Option(F("D4"), F("D4/GPIO04"), value);
  input += _add_SECOND_THP_Option(F("D5"), F("D5/GPIO05"), value);

  input += _add_SECOND_THP_Option(F("D15"), F("D15/GPIO15"), value);
  input += _add_SECOND_THP_Option(F("D16"), F("D16/GPIO16"), value);
  input += _add_SECOND_THP_Option(F("D17"), F("D17/GPIO17"), value);
  input += _add_SECOND_THP_Option(F("D18"), F("D18/GPIO18"), value);
  input += _add_SECOND_THP_Option(F("D19"), F("D19/GPIO19"), value);
  input += _add_SECOND_THP_Option(F("D21"), F("D21/GPIO21"), value);
  input += _add_SECOND_THP_Option(F("D22"), F("D22/GPIO22"), value);
  input += _add_SECOND_THP_Option(F("D23"), F("D23/GPIO23"), value);
#endif
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _add_DUST_TX_RX_Select(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  if (!strcmp(DUST_MODEL, "SPS30")) {
	  
    input += _add_DUST_Option(F("D1"), F("D1/GPIO05"), value);
    input += _add_DUST_Option(F("D2"), F("D2/GPIO04"), value);
	
  } else {
#ifdef ARDUINO_ARCH_ESP8266
    input += _add_DUST_Option(F("D1"), F("D1/GPIO05"), value);
    input += _add_DUST_Option(F("D2"), F("D2/GPIO04"), value);
    input += _add_DUST_Option(F("D3"), F("D3/GPIO00"), value);
    input += _add_DUST_Option(F("D4"), F("D4/GPIO02"), value);
    input += _add_DUST_Option(F("D5"), F("D5/GPIO14"), value);
    input += _add_DUST_Option(F("D6"), F("D6/GPIO12"), value);
    input += _add_DUST_Option(F("D7"), F("D7/GPIO13"), value);
    //input += _addOption(F("D8"), F("D8/GPIO15"), value);
#elif defined ARDUINO_ARCH_ESP32
    input += _add_DUST_Option(F("D1"), F("D1/GPIO08"), value);
    input += _add_DUST_Option(F("D2"), F("D2/GPIO02"), value);
    input += _add_DUST_Option(F("D4"), F("D4/GPIO04"), value);
    input += _add_DUST_Option(F("D5"), F("D5/GPIO05"), value);
	
    input += _add_DUST_Option(F("D15"), F("D15/GPIO15"), value);
    input += _add_DUST_Option(F("D16"), F("D16/GPIO16"), value);
    input += _add_DUST_Option(F("D17"), F("D17/GPIO17"), value);
    input += _add_DUST_Option(F("D18"), F("D18/GPIO18"), value);
    input += _add_DUST_Option(F("D19"), F("D19/GPIO19"), value);
    input += _add_DUST_Option(F("D21"), F("D21/GPIO21"), value);
    input += _add_DUST_Option(F("D22"), F("D22/GPIO22"), value);
    input += _add_DUST_Option(F("D23"), F("D23/GPIO23"), value);
#endif
  }
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _addINFLUXDB_VERSIONSelect(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  input += _addOption(F("1"), F("1.x"), value);
  input += _addOption(F("2"), F("2.x"), value);
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _addLanguageSelect(const String &key, const String &value) {
  String input = FPSTR(WEB_CONFIG_PAGE_SELECT);
  input.replace(F("{key}"), key);
  input += _addOption(F("polish"), (TEXT_INTL_PL), value);
  input += _addOption(F("english"), (TEXT_INTL_EN), value);
  input += FPSTR(WEB_CONFIG_PAGE_SELECTEND);
  return input;
}

static String _escapeString (const String &value) {
  String trimmed = value;
  trimmed.trim();
  trimmed.replace(F("&"), F("&amp;"));
  trimmed.replace(F("<"), F("&lt;"));
  trimmed.replace(F(">"), F("&gt;"));
  trimmed.replace(F("\""), F("&quot;"));
  trimmed.replace(F("'"), F("&#39;"));
  return trimmed;
}

static bool _isSameOriginRequest(AsyncWebServerRequest *request) {
  if (request->hasHeader("Sec-Fetch-Site")) {
    String fetchSite = request->getHeader("Sec-Fetch-Site")->value();
    if (fetchSite == F("cross-site")) {
      return false;
    }
  }
  if (request->hasHeader("Origin")) {
    String origin = request->getHeader("Origin")->value();
    String host = request->host();
    if (origin != F("null") && host.length() > 0) {
      String expectedHttp = F("http://") + host;
      String expectedHttps = F("https://") + host;
      if (origin != expectedHttp && origin != expectedHttps) {
        return false;
      }
    }
  }
  return true;
}

static String _addTextInput(const String &key, const String &value, const String &postfix = "") {
  String input = FPSTR(WEB_CONFIG_PAGE_TEXTIMPUT);
  input.replace(F("{key}"), key);
  input.replace(F("{value}"), _escapeString(value));
  input.replace(F("{postfix}"), postfix);
  return input;
}

static String _addMQTTTextInput(const String &key, const String &value, const String &postfix = "") {
  String input = FPSTR(WEB_CONFIG_PAGE_MQTT_TEXTIMPUT);
  input.replace(F("{key}"), key);
  input.replace(F("{value}"), _escapeString(value));
  input.replace(F("{postfix}"), postfix);
  return input;
}

static String _addPasswdInput(const String &key, const String &value, const String &postfix = "") {
  String input = FPSTR(WEB_CONFIG_PAGE_PASSWDINPUT);
  input.replace(F("{key}"), key);
  input.replace(F("{value}"), "");
  input.replace(F("{placeholder}"), value.length() > 0 ? F("********") : F(""));
  input.replace(F("{postfix}"), postfix);
  return input;
}

static String _addIntInput(const String &key, const int &value, const String &postfix = "") {
  String input = FPSTR(WEB_CONFIG_PAGE_INTINPUT);
  input.replace(F("{key}"), key);
  input.replace(F("{value}"), String(value));
  input.replace(F("{postfix}"), postfix);
  return input;
}

static String _addFloatInput(const String &key, const double &value, const int &precision = 6, const String &postfix = "") {
  String input = FPSTR(WEB_CONFIG_PAGE_FLOATINPUT);
  input.replace(F("{key}"), key);
  input.replace(F("{value}"), String(value, precision));
  input.replace(F("{postfix}"), postfix);
  return input;
}

static String _addSubmitDevice() {
  String submitDevice = FPSTR(WEB_CONFIG_PAGE_SUBMIT_DEVICE_BUTTON);
  submitDevice.replace(F("{TEXT_SAVE}"), (TEXT_SAVE));
  return submitDevice;
}

static String _addSubmitServices() {
  String submitServices = FPSTR(WEB_CONFIG_PAGE_SUBMIT_SERVICES_BUTTON);
  submitServices.replace(F("{TEXT_SAVE}"), (TEXT_SAVE));
  return submitServices;
}

static String _addSubmitAdvMQTT() {
  String submitAdvMQTT = FPSTR(WEB_CONFIG_ADVANCED_MQTT_PAGE_SUBMIT_SERVICES_BUTTON);
  submitAdvMQTT.replace(F("{TEXT_SAVE}"), (TEXT_SAVE));
  return submitAdvMQTT;
}

static String _addWiFiErase() {
  String WiFiErase = FPSTR(WEB_CONFIG_PAGE_WIFIERASE);
  WiFiErase.replace(F("{TEXT_ERASEWIFICONFIG}"), (TEXT_ERASEWIFICONFIG));
  return WiFiErase;
}

static String _addRestoreConfig() {
  String RestoreConfig = FPSTR(WEB_CONFIG_PAGE_RESTORECONFIG);
  RestoreConfig.replace(F("{TEXT_RESTORESETTINGS}"), (TEXT_RESTORESETTINGS));
  return RestoreConfig;
}

static String _add_homekit_reset() {
  String homekit_reset = FPSTR(WEB_CONFIG_PAGE_HOMEKIT_RESET);
  homekit_reset.replace(F("{TEXT_PAGE_HOMEKIT_RESET}"), (TEXT_PAGE_HOMEKIT_RESET));
  return homekit_reset;
}

static String handle_config_processor(const String& var)
{
  // Serial.println(F("var: ") + var);
  String message;
  message = "";

  if (var == F("{Language}")) {
    message += String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (var == F("{TEXT_CONFIG_PAGE}")) {
    message += String(TEXT_CONFIG_PAGE);
  }

  if (var == F("{TEXT_CONFIG_INFO_DEVICE_PAGE}")) {
    message += String(TEXT_CONFIG_INFO_DEVICE_PAGE);
  }
  if (var == F("{TEXT_CONFIG_DEVICE_PAGE}")) {
    message += String(TEXT_CONFIG_DEVICE_PAGE);
  }

  if (var == F("{ConfigDeviceButton}")) {
    message += String(WEB_CONFIG_DEVICE_PAGE_BUTTON);
  }
  if (var == F("{ConfigServicesButton}")) {
    message += String(WEB_CONFIG_SERVICES_PAGE_BUTTON);
  }

  if (var == F("{TEXT_CONFIG_INFO_SERVICES_PAGE}")) {
    message += String(TEXT_CONFIG_INFO_SERVICES_PAGE);
  }
  if (var == F("{TEXT_CONFIG_SERVICES_PAGE}")) {
    message += String(TEXT_CONFIG_SERVICES_PAGE);
  }

  if (var == F("{WiFiEraseButton}")) {
    message += (_addWiFiErase());
  }
  if (var == F("{RestoreConfigButton}")) {
    message += (_addRestoreConfig());
  }

  return message;
  message = "";
}

//void handle_config() {
static void handle_config(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (DEBUG) {
    Serial.print(F("sizeof(WEB_CONFIG_PAGE_ALL): "));
    Serial.println(sizeof(WEB_CONFIG_PAGE_ALL)); // sizeof(WEB_CONFIG_PAGE_ALL): ~3282
    Serial.print(F("\n"));
  }

  request->send_P(200, "text/html", WEB_CONFIG_PAGE_ALL, handle_config_processor);
}

static String handle_config_device_processor(const String& var)
{
	// Serial.println(("var: ") + var);
  
  String message;
  message = "";

  if (var == F("{Language}")) {
    message += String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (var == F("{TEXT_CONFIG_DEVICE_PAGE}")) {
    message += String(TEXT_CONFIG_DEVICE_PAGE);
  }
  if (var == F("{TEXT_INSTRUCIONSLINK}")) {
    message += String(TEXT_INSTRUCIONSLINK);
    message.replace(F("{GITHUB_LINK}"), String(GITHUB_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }

  if (var == F("{TEXT_DEVICENAME}")) {
    message += String(TEXT_DEVICENAME);
  }

  if (var == F("{device_name}")) {
    if (DEVICENAME_AUTO) {
      message += _escapeString(String(device_name));
    } else {
      message += (_addTextInput(F("DEVICENAME"), DEVICENAME));
    }
  }

  if (var == F("{TEXT_DEVICENAMEAUTO}")) {
    message += String(TEXT_DEVICENAMEAUTO);
  }
  if (var == F("{DEVICENAME_AUTO}")) {
    message += (_addBoolSelect(F("DEVICENAME_AUTO"), DEVICENAME_AUTO));
  }
  if (var == F("{TEXT_SELECTEDLANGUAGE}")) {
    message += String(TEXT_SELECTEDLANGUAGE);
  }
  if (var == F("{LanguageSelect}")) {
    message += (_addLanguageSelect(F("LANGUAGE"), LANGUAGE));
  }
  
  
  if (var == F("{TEXT_MY_COORDINATESINFO}")) {
    message += String(TEXT_MY_COORDINATESINFO);
    message.replace(F("{LATLONG_LINK}"), String(LATLONG_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }
  if (var == F("{TEXT_MY_LATITUDE}")) {
    message += String(TEXT_MY_LATITUDE);
  }
  if (var == F("{LATITUDE}")) {
    message += (_addFloatInput(F("LATITUDE"), atof(LATITUDE), 6, F("°")));
  }
  if (var == F("{TEXT_MY_LONGITUDE}")) {
    message += String(TEXT_MY_LONGITUDE);
  }
  if (var == F("{LONGITUDE}")) {
    message += (_addFloatInput(F("LONGITUDE"), atof(LONGITUDE), 6, F("°")));
  }
  
  if (var == F("{TEXT_ALTITUDEINFO}")) {
    message += String(TEXT_ALTITUDEINFO);
    message.replace(F("{WSPOLRZEDNE_GPS_LINK}"), String(WSPOLRZEDNE_GPS_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }
  if (var == F("{MYALTITUDE}")) {
    message += (_addIntInput(F("MYALTITUDE"), MYALTITUDE, F("m.n.p.m")));
  }
  
  if (var == F("{TEXT_TEMPHUMIPRESSSENSOR}")) {
    message += String(TEXT_TEMPHUMIPRESSSENSOR);
  }
  if (var == F("{THP_MODELSelect}")) {
    message += (_addTHP_MODELSelect(F("THP_MODEL"), THP_MODEL));
  }
  if (var == F("{TEXT_PMSENSOR}")) {
    message += String(TEXT_PMSENSOR);
  }
  if (var == F("{DUST_MODELSelect}")) {
    message += (_addDUST_MODELSelect(F("DUST_MODEL"), DUST_MODEL));
  }

  if (var == F("{WEB_CONFIG_DEVICE_PAGE_FIRST_TH")) {
    if (strcmp(THP_MODEL, "Non")) {
      message += String(WEB_CONFIG_DEVICE_PAGE_FIRST_THP_PINS);
    } else {
      message += "";
    }
  }

  if (var == F("{THP_MODEL}")) {
    message += String(THP_MODEL);
  }
  if (var == F("{TEXT_FIRST_THP_SDA_SCL}")) {
    message += String(TEXT_FIRST_THP_SDA_SCL);
  }
  if (var == F("{TEXT_FIRST_THP_SDA}")) {
    message += String(TEXT_FIRST_THP_SDA);
  }
  if (var == F("{FIRST_THP_SDA}")) {
    message += (_add_FIRST_THP_SDA_SCL_Select(F("CONFIG_FIRST_THP_SDA"), CONFIG_FIRST_THP_SDA));
  }
  if (var == F("{TEXT_FIRST_THP_SCL}")) {
    if (!strcmp(THP_MODEL, "DHT22") or !strcmp(THP_MODEL, "DS18B20")) {
      message += ("");
    } else {
      message += String(TEXT_FIRST_THP_SCL);
    }
  }
  if (var == F("{FIRST_THP_SCL}")) {
    if (!strcmp(THP_MODEL, "DHT22") or !strcmp(THP_MODEL, "DS18B20")) {
      message += ("");
    } else {
      message += (_add_FIRST_THP_SDA_SCL_Select(F("CONFIG_FIRST_THP_SCL"), CONFIG_FIRST_THP_SCL));
    }
  }

  // SECOND_THP CONFIG
  /*
  if (var == F("{WEB_CONFIG_DEVICE_PAGE_SECOND_T")) {
    if (strcmp(THP_MODEL, "Non")) {
      message += String(WEB_CONFIG_DEVICE_PAGE_SECOND_THP_PINS);
    } else {
      message += ("");
    }
  }
  if (var == F("{TEXT_SECOND_THP}")) {
    message += String(TEXT_SECOND_THP);
  }
  if (var == F("{SECOND_THP}")) {
    message += (_addBoolSelect("SECOND_THP", SECOND_THP));
  }
  
  if (SECOND_THP) {	
   if (var == F("{SECOND_THP_PINS_CONFIG}")) {
      message += String(WEB_CONFIG_DEVICE_PAGE_SECOND_THP_PINS_CONFIG);
    }
  if (var == F("{TEXT_SECOND_THP_SDA_SCL}")) {
    message += String(TEXT_SECOND_THP_SDA_SCL);
  }
  if (var == F("{TEXT_SECOND_THP_SDA}")) {
    message += String(TEXT_SECOND_THP_SDA);
  }
  if (var == F("{SECOND_THP_SDA}")) {
    message += (_add_SECOND_THP_SDA_SCL_Select(F("CONFIG_SECOND_THP_SDA"), CONFIG_SECOND_THP_SDA));
  }
  if (var == F("{TEXT_SECOND_THP_SCL}")) {
    message += String(TEXT_SECOND_THP_SCL);
  }
  if (var == F("{SECOND_THP_SCL}")) {
    message += (_add_SECOND_THP_SDA_SCL_Select(F("CONFIG_SECOND_THP_SCL"), CONFIG_SECOND_THP_SCL));
  }	
}
*/

  if (var == F("{WEB_CONFIG_DEVICE_PAGE_DUST_PIN")) {
	 if (strcmp(DUST_MODEL, "Non")) {
      message += String(WEB_CONFIG_DEVICE_PAGE_DUST_PINS);
    } else {
      message += "";
    }
  }

  if (var == F("{DUST_MODEL}")) {
    message += String(DUST_MODEL);
  }
  if (var == F("{TEXT_DUST_TX_RX}")) {
    message += String(TEXT_DUST_TX_RX);
  }
  if (var == F("{TEXT_DUST_TX}")) {
    message += String(TEXT_DUST_TX);
  }
  if (var == F("{DUST_TX}")) {
    message += (_add_DUST_TX_RX_Select(F("CONFIG_DUST_TX"), CONFIG_DUST_TX));
  }
  if (var == F("{TEXT_DUST_RX}")) {
    message += String(TEXT_DUST_RX);
  }
  if (var == F("{DUST_RX}")) {
    message += (_add_DUST_TX_RX_Select(F("CONFIG_DUST_RX"), CONFIG_DUST_RX));
  }

  if (var == F("{TEXT_FREQUENTMEASUREMENTONOFF}")) {
    message += String(TEXT_FREQUENTMEASUREMENTONOFF);
  }
  if (var == F("{FREQUENTMEASUREMENT_Select}")) {
    message += (_addBoolSelect(F("FREQUENTMEASUREMENT"), FREQUENTMEASUREMENT));
  }
  if (var == F("{TEXT_FREQUENTMEASUREMENTINFO}")) {
    message += String(TEXT_FREQUENTMEASUREMENTINFO);
  }
  if (var == F("{TEXT_MEASUREMENTFREQUENCY}")) {
    message += String(TEXT_MEASUREMENTFREQUENCY);
  }
  if (var == F("{FREQUENTMEASUREMENT_time}")) {
    if (FREQUENTMEASUREMENT == true) {
      message += (_addIntInput(F("DUST_TIME"), DUST_TIME, F("{TEXT_SECONDS}")));
      message.replace(F("{TEXT_SECONDS}"), String(TEXT_SECONDS));
    } else {
      message += (_addIntInput(F("DUST_TIME"), DUST_TIME, F("{TEXT_MINUTES}")));
      message.replace(F("{TEXT_MINUTES}"), String(TEXT_MINUTES));
    }
  }

  if (var == F("{TEXT_AVERAGELASTRESULT}")) {
    message += String(TEXT_AVERAGELASTRESULT);
  }
  if (var == F("{NUMBEROFMEASUREMENTS}")) {
    message += (_addIntInput(F("NUMBEROFMEASUREMENTS"), NUMBEROFMEASUREMENTS, F("{TEXT_PMMEASUREMENTS}")));
    message.replace(F("{TEXT_PMMEASUREMENTS}"), String(TEXT_PMMEASUREMENTS));
  }

  if (var == F("{TEXT_DEEPSLEEPINFO}")) {
#ifdef ARDUINO_ARCH_ESP8266
    message += String(TEXT_DEEPSLEEPINFO);
#elif defined ARDUINO_ARCH_ESP32
    message += String(TEXT_DEEPSLEEPINFO_ESP32);
#endif
    message.replace(F("{INTERFACEWWWONTIME}"), String(int(NUMBEROFMEASUREMENTS) * 2 + 10 ));
    message.replace(F("{SENDING_FREQUENCY}"), String(SENDING_FREQUENCY));
  }
  if (var == F("{DEEPSLEEP_ON}")) {
    message += (_addBoolSelect(F("DEEPSLEEP_ON"), DEEPSLEEP_ON));
  }

  if (var == F("{WEB_CONFIG_DEVICE_SHOWING_PM1}")) {
    if (!strcmp(DUST_MODEL, "PMS7003") or !strcmp(DUST_MODEL, "SPS30")) {
      message += String(WEB_CONFIG_DEVICE_SHOWING_PM1);
    } else {
      message += ("");
    }
  }
  if (var == F("{TEXT_DISPLAYPM1}")) {
    message += String(TEXT_DISPLAYPM1);
  }
  if (var == F("{DISPLAY_PM1}")) {
    message += (_addBoolSelect(F("DISPLAY_PM1"), DISPLAY_PM1));
    message.replace(F("{TEXT_DISPLAYPM1}"), String(TEXT_DISPLAYPM1));
  }

  if (var == F("{TEXT_SECURECONFIGUPDATEPAGE}")) {
    message += String(TEXT_SECURECONFIGUPDATEPAGE);
  }
  if (var == F("{CONFIG_AUTH}")) {
    message += (_addBoolSelect(F("CONFIG_AUTH"), CONFIG_AUTH));
  }
  if (var == F("{TEXT_SECURELOGIN}")) {
    message += String(TEXT_SECURELOGIN);
  }
  if (var == F("{CONFIG_USERNAME}")) {
    message += (_addTextInput(F("CONFIG_USERNAME"), CONFIG_USERNAME));
  }
  if (var == F("{TEXT_SECUREPASSWD}")) {
    message += String(TEXT_SECUREPASSWD);
  }
  if (var == F("{CONFIG_PASSWORD}")) {
    message += (_addPasswdInput(F("CONFIG_PASSWORD"), CONFIG_PASSWORD));
  }

  if (var == F("{TEXT_SECURELOGOUTINFO}")) {
    if (!CONFIG_AUTH) {
      message += ("");
    } else {
      message += String(TEXT_SECURELOGOUTINFO);
    }
  }

  if (var == F("{DEBUG}")) {
    message += (_addBoolSelect(F("DEBUG"), DEBUG));
  }
  if (var == F("{TEXT_CALIBMETHOD}")) {
    message += String(TEXT_CALIBMETHOD);
  }
  if (var == F("{CalibrationModelSelect}")) {
    message += (_addModelSelect(F("MODEL"), MODEL));
  }
  if (var == F("{TEXT_CALIB1}")) {
    message += String(TEXT_CALIB1);
  }
  if (var == F("{calib1}")) {
    message += (String(calib1));
  }
  if (var == F("{TEXT_CALIB2}")) {
    message += String(TEXT_CALIB2);
  }
  if (var == F("{calib2}")) {
    message += (String(calib2));
  }

  if (var == F("{TEXT_SOFTWATEVERSION}")) {
    message += String(TEXT_SOFTWATEVERSION);
  }
  if (var == F("{SOFTWAREVERSION}")) {
    message += String(SOFTWAREVERSION);
  }
  if (var == F("{TEXT_AUTOUPDATEON}")) {
    message += String(TEXT_AUTOUPDATEON);
  }
  
  if (var == F("{AUTOUPDATEON}")) {
    message += (_addBoolSelect(F("AUTOUPDATE_ON"), (AUTOUPDATE_ON)));
  }
  
#ifdef ARDUINO_ARCH_ESP8266
  if (var == F("{WEB_CONFIG_DEVICE_HOMEKIT}")) {
    message += ("");
  }
#elif defined ARDUINO_ARCH_ESP32
  if (var == F("{WEB_CONFIG_DEVICE_HOMEKIT}")) {
    message += String(WEB_CONFIG_DEVICE_HOMEKIT);
  }
  if (var == F("{TEXT_HOMEKIT_SUPPORT}")) {
    message += String(TEXT_HOMEKIT_SUPPORT);
  }
  if (var == F("{HOMEKIT_SUPPORT_ON}")) {
    message += (_addBoolSelect(F("HOMEKIT_SUPPORT"), HOMEKIT_SUPPORT));
  }
  
  if (HOMEKIT_SUPPORT == true and String(homekit_is_paired()) == "1") {
  if (var == F("{WEB_CONFIG_DEVICE_HOMEKIT_RESET")) {
    message += String(WEB_CONFIG_DEVICE_HOMEKIT_RESET_PAIR);
  }
  if (var == F("{TEXT_HOMEKIT_IS_PAIRED}")) {
      // Serial.println(F("homekit_is_paired: ") + String(homekit_is_paired()));
        message += String(TEXT_HOMEKIT_IS_PAIRED);
  }
  if (var == F("{HOMEKIT_PAIRED_RESET}")) {
      // Serial.println(F("homekit_is_paired: ") + String(homekit_is_paired()));
        message += (_add_homekit_reset());
  }
  
}
#endif

if (var == F("{TEXT_UPDATEWARNING}")) {
    message += "";
	/*
  message += (String(TEXT_AUTOUPDATEWARNING));
  message.replace(F("{TEXT_FWUPDATEBUTTON}"), String(TEXT_FWUPDATEBUTTON));
	*/
}

  if (var == F("{WiFiEraseButton}")) {
    message += (_addWiFiErase());
  }
  if (var == F("{RestoreConfigButton}")) {
    message += (_addRestoreConfig());
  }
  if (var == F("{SubmitButton}")) {
    message += (_addSubmitDevice());
  }

  return message;
  message = "";
}

//void _handle_config_device(bool is_success) {
static void handle_config_device(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }

  if (DEBUG) {
    Serial.print(F("sizeof(WEB_CONFIG_DEVICE_PAGE_ALL): "));
    Serial.println(sizeof(WEB_CONFIG_DEVICE_PAGE_ALL)); // sizeof(WEB_CONFIG_DEVICE_PAGE_ALL): ~3781
    Serial.print(F("\n"));
  }

  request->send_P(200, "text/html", WEB_CONFIG_DEVICE_PAGE_ALL, handle_config_device_processor);
}

static String handle_config_services_processor(const String& var)
{
  // Serial.println(F("var: ") + var);
  String message;
  message = "";

  if (var == F("{Language}")) {
    message +=  String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (var == F("{TEXT_CONFIG_SERVICES_PAGE}")) {
    message += String(TEXT_CONFIG_SERVICES_PAGE);
  }

  if (var == F("{TEXT_INSTRUCIONSLINK}")) {
    message += String(TEXT_INSTRUCIONSLINK);
    message.replace(F("{GITHUB_LINK}"), String(GITHUB_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }

  if (var == F("{TEXT_SENDINGINTERVAL}")) {
    message += String(TEXT_SENDINGINTERVAL);
  }
  if (var == F("{SENDING_FREQUENCY}")) {
    if (FREQUENTMEASUREMENT == true) {
      message += _addIntInput(F("SENDING_FREQUENCY"), SENDING_FREQUENCY, F("{TEXT_SECONDS}"));
      message.replace(F("{TEXT_SECONDS}"), String(TEXT_SECONDS));
    } else {
      message += _addIntInput(F("SENDING_FREQUENCY"), SENDING_FREQUENCY, F("{TEXT_MINUTES}"));
      message.replace(F("{TEXT_MINUTES}"), String(TEXT_MINUTES));
    }
  }

  if (var == F("{TEXT_DBSENDINGINTERVAL}")) {
    message += String(TEXT_DBSENDINGINTERVAL);
  }
  if (var == F("{SENDING_DB_FREQUENCY}")) {
    if (FREQUENTMEASUREMENT == true) {
      message += _addIntInput(F("SENDING_DB_FREQUENCY"), SENDING_DB_FREQUENCY, F("{TEXT_SECONDS}"));
      message.replace(F("{TEXT_SECONDS}"), String(TEXT_SECONDS));
    } else {
      message += _addIntInput(F("SENDING_DB_FREQUENCY"), SENDING_DB_FREQUENCY, F("{TEXT_MINUTES}"));
      message.replace(F("{TEXT_MINUTES}"), String(TEXT_MINUTES));
    }
  }

#ifndef DISABLE_SMOGLIST
  if (var == F("{TEXT_SMOGLISTSENDING}")) {
    message += String(TEXT_SMOGLISTSENDING);
    message.replace(F("{SMOGLIST_LINK}"), String(SMOGLIST_LINK));

  }

  if (var == F("{SMOGLIST_ON}")) {
    message += (_addBoolSelect(F("SMOGLIST_ON"), SMOGLIST_ON));
  }
  if (var == F("{TEXT_SMOGLISTINFO}")) {
    message += String(TEXT_SMOGLISTINFO);
  }
  
  if (var == F("{SMOGLIST_COMMENT_BEGIN}")) {
    message += ("");
  }
  
  if (var == F("{SMOGLIST_COMMENT_END}")) {
    message += ("");
  }
#else
  // SMOGLIST_ON = false;
  if (var == F("{SMOGLIST_COMMENT_BEGIN}")) {
    message += ("<!--");
  }
  
  if (var == F("{SMOGLIST_COMMENT_END}")) {
    message += ("-->");
  }
#endif

  if (var == F("{TEXT_LUFTDATENSENDING}")) {
    message += String(TEXT_LUFTDATENSENDING);
    message.replace(F("{LUFTDATEN_LINK}"), String(LUFTDATEN_LINK));
    message.replace(F("{LUFTDATENFORM_LINK}"), String(LUFTDATENFORM_LINK));
  }
  if (var == F("{LUFTDATEN_ON}")) {
    message += (_addBoolSelect(F("LUFTDATEN_ON"), LUFTDATEN_ON));
  }

  if (var == F("{LUFTDATEN_ChipID}")) {
#ifdef ARDUINO_ARCH_ESP8266
    message += (F("smogomierz-") + String(ESP.getChipId()));
#elif defined ARDUINO_ARCH_ESP32
    message += (("smogomierz-") + String((uint32_t)(ESP.getEfuseMac())));
#endif
  }

  if (var == F("{Sensors_Pins_html}")) {
    if (strcmp(THP_MODEL, "Non")) {
      message += String(WEB_CONFIG_SERVICES_THP_SENSOR_PIN);
    } else {
      message += "";
    }
  }
  if (!strcmp(THP_MODEL, "BME280")) {
    if (var == F("{THPSENSOR}")) {
      message += F("BME280");
    }
    if (var == F("{THPXPIN}")) {
      message += F("11");
    }
  } else if (!strcmp(THP_MODEL, "BMP280")) {
    if (var == F("{THPSENSOR}")) {
      message += F("BMP280");
    }
    if (var == F("{THPXPIN}")) {
      message += F("3");
    }
  } else if (!strcmp(THP_MODEL, "HTU21")) {
    if (var == F("{THPSENSOR}")) {
      message += F("HTU21");
    }
    if (var == F("{THPXPIN}")) {
      message += F("7");
    }
  } else if (!strcmp(THP_MODEL, "DHT22")) {
    if (var == F("{THPSENSOR}")) {
      message += F("DHT22");
    }
    if (var == F("{THPXPIN}")) {
      message += F("7");
    }
  } else if (!strcmp(THP_MODEL, "SHT1x")) {
    if (var == F("{THPSENSOR}")) {
      message += F("SHT1x");
    }
    if (var == F("{THPXPIN}")) {
      message += F("12");
    }
  } else if (!strcmp(THP_MODEL, "DS18B20")) {
    if (var == F("{THPSENSOR}")) {
      message += F("DS18B20");
    }
    if (var == F("{THPXPIN}")) {
      message += F("13");
    }
  }

  if (var == F("{Sensors_Pins_html}")) {
    if (strcmp(DUST_MODEL, "Non")) {
      message += String(WEB_CONFIG_SERVICES_DUST_MODEL_SENSOR_PIN);
    } else {
      message += "";
    }
  }
  if (!strcmp(DUST_MODEL, "PMS7003")) {
    if (var == F("{DUSTSENSOR}")) {
      message += F("PMS5003/7003");
    }
    if (var == F("{DUSTXPIN}")) {
      message += F("1");
    }
  } else if (!strcmp(DUST_MODEL, "SDS011/21")) {
    if (var == F("{DUSTSENSOR}")) {
      message += F("SDS011/21");
    }
    if (var == F("{DUSTXPIN}")) {
      message += F("1");
    }
  } else if (!strcmp(DUST_MODEL, "HPMA115S0")) {
    if (var == F("{DUSTSENSOR}")) {
      message += F("HPMA115S0");
    }
    if (var == F("{DUSTXPIN}")) {
      message += F("1");
    }
  } else if (!strcmp(DUST_MODEL, "SPS30")) {
    if (var == F("{DUSTSENSOR}")) {
      message += F("SPS30");
    }
    if (var == F("{DUSTXPIN}")) {
      message += F("1");
    }
  }

  if (var == F("{TEXT_LUFTDATEN_GRAPH_ON}")) {
    message += String(TEXT_LUFTDATEN_GRAPH_ON);
  }
  if (var == F("{LUFTDATEN_GRAPH_ON}")) {
    message += (_addBoolSelect(F("LUFTDATEN_GRAPH_ON"), LUFTDATEN_GRAPH_ON));
  }
  if (var == F("{LUFTDATEN_APIID}")) {
    message += (_addIntInput(F("LUFTDATEN_APIID"), LUFTDATEN_APIID));
  }
  if (var == F("{LUFTDATEN_THP_APIID}")) {
    message += (_addIntInput(F("LUFTDATEN_THP_APIID"), LUFTDATEN_THP_APIID));
  }
  
  if (var == F("{TEXT_AQIECOSENDING}")) {
    message += String(TEXT_AQIECOSENDING);
  }
  if (var == F("{AQI_ECO_ON}")) {
    message += (_addBoolSelect(F("AQI_ECO_ON"), AQI_ECO_ON));
  }
  if (var == F("{TEXT_AQIECOSERVER}")) {
    message += String(TEXT_AQIECOSERVER);
  }
  if (var == F("{AQI_ECO_HOST}")) {
    message += (_addTextInput(F("AQI_ECO_HOST"), AQI_ECO_HOST));
  }
  if (var == F("{TEXT_AQIECOPATH}")) {
    message += String(TEXT_AQIECOPATH);
  }
  if (var == F("{AQI_ECO_PATH}")) {
    message += (_addTextInput(F("AQI_ECO_PATH"), AQI_ECO_PATH));
  }

#ifdef ARDUINO_ARCH_ESP8266
  if (var == F("{ESP_MODEL}")) {
    message += F("ESP8266");
  }
  if (var == F("{AQI_ECO_ChipID}")) {
    message += (String(ESP.getChipId()));
  }
#elif defined ARDUINO_ARCH_ESP32
  if (var == ("{ESP_MODEL}")) {
    message += ("ESP32");
  }
  if (var == ("{AQI_ECO_ChipID}")) {
    message += (String((uint32_t)(ESP.getEfuseMac())));
  }
#endif

#ifdef ARDUINO_ARCH_ESP32
  if (var == F("{TEXT_AIRMONITORSENDING}")) {
    message += String(TEXT_AIRMONITORSENDING);
    char PMSENSORMODEL[16];
    if (!strcmp(DUST_MODEL, "PMS7003") or !strcmp(DUST_MODEL, "Non")) {
      strcpy(PMSENSORMODEL, "PMS7003");
    } else if (!strcmp(DUST_MODEL, "SDS011/21")) {
      strcpy(PMSENSORMODEL, "SDS011");
    } else if (!strcmp(DUST_MODEL, "HPMA115S0")) {
      strcpy(PMSENSORMODEL, "HPMA115S0");
    } else if (!strcmp(DUST_MODEL, "SPS30")) {
      strcpy(PMSENSORMODEL, "SPS30");
    }
    message.replace(F("{PMSENSORMODEL}"), String(PMSENSORMODEL));
    message.replace(F("{AIRMONITOR_LINK}"), String(AIRMONITOR_LINK));
    message.replace(F("{AIRMONITORFORM_LINK}"), String(AIRMONITORFORM_LINK));
    message.replace(F("{TEXT_THEFORM}"), String(TEXT_THEFORM));
    message.replace(F("{TEXT_AIRMONITORCHARTS}"), String(TEXT_AIRMONITORCHARTS));
  }
  if (var == F("{AIRMONITOR_ON}")) {
    message += (_addBoolSelect(F("AIRMONITOR_ON"), AIRMONITOR_ON));
  }
  if (var == F("{TEXT_AIRMONITORCHARTS}")) {
    message += String(TEXT_AIRMONITORCHARTS);
  }
  if (var == F("{AIRMONITOR_GRAPH_ON}")) {
    message += (_addBoolSelect(F("AIRMONITOR_GRAPH_ON"), AIRMONITOR_GRAPH_ON));
  }
  if (var == F("{TEXT_AIRMONITOR_API_KEY}")) {
    message += String(TEXT_AIRMONITOR_API_KEY);
  }
  if (var == F("{AIRMONITOR_API_KEY}")) {
    message += (_addTextInput(F("AIRMONITOR_API_KEY"), AIRMONITOR_API_KEY));
  }
  
  if (var == F("{AIRMONITOR_COMMENT_BEGIN}")) {
    message += ("");
  }
  
  if (var == F("{AIRMONITOR_COMMENT_END}")) {
    message += ("");
  }
#else
  AIRMONITOR_ON = false;
  AIRMONITOR_GRAPH_ON = false;
  // AIRMONITOR_API_KEY = "";
  memset(AIRMONITOR_API_KEY, 0, sizeof(AIRMONITOR_API_KEY));
  if (var == F("{AIRMONITOR_COMMENT_BEGIN}")) {
    message += ("<!--");
  }
  
  if (var == F("{AIRMONITOR_COMMENT_END}")) {
    message += ("-->");
  }
#endif 
  /*
  if (var == F("{TEXT_MY_COORDINATESINFO}")) {
    message += String(TEXT_MY_COORDINATESINFO);
    message.replace(F("{LATLONG_LINK}"), String(LATLONG_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }
  if (var == F("{TEXT_MY_LATITUDE}")) {
    message += String(TEXT_MY_LATITUDE);
  }
  if (var == F("{LATITUDE}")) {
    message += (_addFloatInput(F("LATITUDE"), atof(LATITUDE), 6, F("°")));
  }
  if (var == F("{TEXT_MY_LONGITUDE}")) {
    message += String(TEXT_MY_LONGITUDE);
  }
  if (var == F("{LONGITUDE}")) {
    message += (_addFloatInput(F("LONGITUDE"), atof(LONGITUDE), 6, F("°")));
  }
*/
  if (var == F("{TEXT_THINGSPEAKSENDING}")) {
    message += String(TEXT_THINGSPEAKSENDING);
    message.replace(F("{THINGSPEAK_LINK}"), String(THINGSPEAK_LINK));
  }
  if (var == F("{THINGSPEAK_ON}")) {
    message += (_addBoolSelect(F("THINGSPEAK_ON"), THINGSPEAK_ON));
  }
  if (var == F("{TEXT_THINGSPEAKCHARTS}")) {
    message += String(TEXT_THINGSPEAKCHARTS);
  }
  if (var == F("{THINGSPEAK_GRAPH_ON}")) {
    message += (_addBoolSelect(F("THINGSPEAK_GRAPH_ON"), THINGSPEAK_GRAPH_ON));
  }
  if (var == F("{TEXT_THINGSPEAK_WRITE_API_KEY}")) {
    message += String(TEXT_THINGSPEAK_WRITE_API_KEY);
  }
  if (var == F("{THINGSPEAK_API_KEY}")) {
    message += (_addTextInput(F("THINGSPEAK_API_KEY"), THINGSPEAK_API_KEY));
  }
  if (var == F("{TEXT_THINGSPEAKCHANNELID}")) {
    message += String(TEXT_THINGSPEAKCHANNELID);
  }
  if (var == F("{THINGSPEAK_CHANNEL_ID}")) {
    message += (_addIntInput(F("THINGSPEAK_CHANNEL_ID"), THINGSPEAK_CHANNEL_ID));
  }
  if (var == F("{TEXT_THINGSPEAK_READ_API_KEY}")) {
    message += String(TEXT_THINGSPEAK_READ_API_KEY);
  }
  if (var == F("{THINGSPEAK_READ_API_KEY}")) {
    message += (_addTextInput(F("THINGSPEAK_READ_API_KEY"), THINGSPEAK_READ_API_KEY));
  }

  if (var == F("{TEXT_INFLUXDBSENDING}")) {
    message += String(TEXT_INFLUXDBSENDING);
  }
  if (var == F("{INFLUXDB_ON}")) {
    message += (_addBoolSelect(F("INFLUXDB_ON"), INFLUXDB_ON));
  }
  if (var == F("{TEXT_INFLUXDBVERSION}")) {
    message += String(TEXT_INFLUXDBVERSION);
  }
  if (var == F("{INFLUXDB_VERSION}")) {
    message += (_addINFLUXDB_VERSIONSelect(F("INFLUXDB_VERSION"), INFLUXDB_VERSION));
  }
  if (var == F("{TEXT_INFLUXDBSERVER}")) {
    message += String(TEXT_INFLUXDBSERVER);
  }
  if (var == F("{INFLUXDB_HOST}")) {
    message += (_addTextInput(F("INFLUXDB_HOST"), INFLUXDB_HOST));
  }
  if (var == F("{TEXT_INFLUXDBPORT}")) {
    message += String(TEXT_INFLUXDBPORT);
  }
  if (var == F("{INFLUXDB_PORT}")) {
    message += (_addIntInput(F("INFLUXDB_PORT"), INFLUXDB_PORT));
  }
  if (var == F("{TEXT_INFLUXDBNAME}")) {
    message += String(TEXT_INFLUXDBNAME);
  }
  if (var == F("{INFLUXDB_DATABASE}")) {
    message += ( _addTextInput(F("INFLUXDB_DATABASE"), INFLUXDB_DATABASE));
  }
  if (var == F("{TEXT_INFLUXDBUSER}")) {
    message += String(TEXT_INFLUXDBUSER);
  }
  if (var == F("{INFLUXDB_USER}")) {
    message += (_addTextInput(F("INFLUXDB_USER"), INFLUXDB_USER));
  }
  if (var == F("{TEXT_INFLUXDBPASSWD}")) {
    message += String(TEXT_INFLUXDBPASSWD);
  }
  if (var == F("{INFLUXDB_PASSWORD}")) {
    message += (_addPasswdInput(F("INFLUXDB_PASSWORD"), INFLUXDB_PASSWORD));
  }
  
  // SAVE / RESET / RESTORE SECTION - START
  if (var == F("{AdvancedMQTTConfigButton}")) {
    message += String(ASW_WEB_GOTO_CONFIG_ADVANCED_MQTT_PAGE_BUTTON);
    message.replace(F("{TEXT_CONFIG_ADV_MQTT}"), String(TEXT_CONFIG_ADV_MQTT));
  }
 
  if (var == F("{WiFiEraseButton}")) {
    message += (_addWiFiErase());
  }

  if (var == F("{RestoreConfigButton}")) {
    message += (_addRestoreConfig());
  }

  if (var == F("{SubmitButton}")) {
    message += F("<input type='submit' name='submit2' class='btn btn-outline-danger' value='{TEXT_SAVE}' />");
    message.replace(F("{TEXT_SAVE}"), String(TEXT_SAVE));
  }
  // SAVE / RESET / RESTORE SECTION - END
  
  if (var == F("{INFLUXDB_V2}")) {	  
    if (!strcmp(INFLUXDB_VERSION, "2")) {
	  message += String(WEB_CONFIG_SERVICES_INFLUXDB_VERSION_V2);
      message.replace(F("{TEXT_INFLUXDBORG}"), String(TEXT_INFLUXDBORG));
      message.replace(F("{INFLUXDB_ORG}"), _addTextInput(F("INFLUXDB_ORG"), INFLUXDB_ORG));
      message.replace(F("{TEXT_INFLUXDBBUCKET}"), String(TEXT_INFLUXDBBUCKET));
      message.replace(F("{INFLUXDB_BUCKET}"), _addTextInput(F("INFLUXDB_BUCKET"), INFLUXDB_BUCKET));
      message.replace(F("{TEXT_INFLUXDBTOKEN}"), String(TEXT_INFLUXDBTOKEN));
      message.replace(F("{INFLUXDB_TOKEN}"), _addTextInput(F("INFLUXDB_TOKEN"), INFLUXDB_TOKEN));
    } else {
	  message += "";
    }	
  }
    
  /*
    if (var == F("{TEXT_MQTTSENDING}")) {
     message += (TEXT_MQTTSENDING);
    }
    if (var == F("{MQTT_ON}")) {
     message += (_addBoolSelect(F("MQTT_ON"), MQTT_ON));
    }
    if (var == F("{TEXT_MQTTSERVER}")) {
    message += (TEXT_MQTTSERVER);
    }
    if (var == F("{MQTT_HOST}")) {
    message += (_addTextInput(F("MQTT_HOST"), MQTT_HOST));
    }
    if (var == F("{TEXT_MQTTPORT}")) {
    message += (TEXT_MQTTPORT);
    }
    if (var == F("{MQTT_PORT}")) {
    message += (_addIntInput(F("MQTT_PORT"), MQTT_PORT));
    }
    if (var == F("{TEXT_MQTTUSER}")) {
    message += (TEXT_MQTTUSER);
    }
    if (var == F("{MQTT_USER}")) {
    message += (_addTextInput(F("MQTT_USER"), MQTT_USER));
    }
    if (var == F("{TEXT_MQTTPASSWD}")) {
    message += (TEXT_MQTTPASSWD);
    }
    if (var == F("{MQTT_PASSWORD}")) {
    message += (_addPasswdInput(F("MQTT_PASSWORD"), MQTT_PASSWORD));
    }
  */
  /*
    if (var == F("{TEXT_MQTT_TOPIC_INFO}")) {
    message += (TEXT_MQTT_TOPIC_INFO);
    }
    if (var == F("{TEXT_MQTT_IP_IN_TOPIC}")) {
    message += (TEXT_MQTT_IP_IN_TOPIC);
    }
    if (var == F("{MQTT_IP_IN_TOPIC}")) {
    message += (_addBoolSelect(F("MQTT_IP_IN_TOPIC"), MQTT_IP_IN_TOPIC));
    }
    if (var == F("{TEXT_MQTT_DEVICENAME_IN_TOPIC}")) {
    message += (TEXT_MQTT_DEVICENAME_IN_TOPIC);
    }
    if (var == F("{MQTT_DEVICENAME_IN_TOPIC}")) {
    message += (_addBoolSelect(F("MQTT_DEVICENAME_IN_TOPIC"), MQTT_DEVICENAME_IN_TOPIC));
    }
    if (var == F("{TEXT_MQTT_SLASH_AT_THE_BEGINNIN")) {
    message += (TEXT_MQTT_SLASH_AT_THE_BEGINNING);
    }
    if (var == F("{MQTT_SLASH_AT_THE_BEGINNING}")) {
    message += (_addBoolSelect(F("MQTT_SLASH_AT_THE_BEGINNING"), MQTT_SLASH_AT_THE_BEGINNING));
    }
    if (var == F("{TEXT_MQTT_SLASH_AT_THE_END}")) {
    message += (TEXT_MQTT_SLASH_AT_THE_END);
    }
    if (var == F("{MQTT_SLASH_AT_THE_END}")) {
    message += (_addBoolSelect(F("MQTT_SLASH_AT_THE_END"), MQTT_SLASH_AT_THE_END));
    }
  */
  /*
    if (var == F("{TEXT_TEMP_TOPIC}")) {
    message += (TEXT_TEMPERATURE);
    }
    if (var == F("{MQTT_IP}")) {
    message += (String(WiFi.localIP().toString()));
    }
    if (var == F("{MQTT_DEVICENAME}")) {
    message += (String(device_name));
    }
    if (var == F("{MQTT_TOPIC_TEMP}")) {
    message += (_addMQTTTextInput(F("MQTT_TOPIC_TEMP"), MQTT_TOPIC_TEMP));
    }
    if (var == F("{MQTT_TEMP}")) {
    message += (String(int(currentTemperature)));
    }
  */

  return message;
  message = "";
}

//void _handle_config_services(bool is_success) {
static void handle_config_services(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }

  if (DEBUG) {
    Serial.print(F("sizeof(WEB_CONFIG_SERVICES_PAGE_ALL): "));
    Serial.println(sizeof(WEB_CONFIG_SERVICES_PAGE_ALL)); // sizeof(WEB_CONFIG_SERVICES_PAGE_ALL): 4178
    Serial.print(F("\n"));
  }

  request->send_P(200, "text/html", WEB_CONFIG_SERVICES_PAGE_ALL, handle_config_services_processor);
}

static String handle_adv_mqtt_config_processor(const String& var)
{
  // Serial.println(F("var: ") + var);
  String message;
  message = "";

  if (var == F("{Language}")) {
    message +=  String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (var == F("{TEXT_ADVANCED_MQTT_PAGE}")) {
    message += String(TEXT_CONFIG_ADV_MQTT);
  }
  if (var == F("{TEXT_INSTRUCIONSLINK}")) {
    message += String(TEXT_INSTRUCIONSLINK);
    message.replace(F("{GITHUB_LINK}"), String(GITHUB_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }

  if (var == F("{TEXT_MQTTSENDING}")) {
    message += String(TEXT_MQTTSENDING);
  }
  if (var == F("{MQTT_ON}")) {
    message += (_addBoolSelect(F("MQTT_ON"), MQTT_ON));
  }
  if (var == F("{TEXT_MQTTSERVER}")) {
    message += String(TEXT_MQTTSERVER);
  }
  if (var == F("{MQTT_HOST}")) {
    message += (_addTextInput(F("MQTT_HOST"), MQTT_HOST));
  }
  if (var == F("{TEXT_MQTTPORT}")) {
    message += String(TEXT_MQTTPORT);
  }
  if (var == F("{MQTT_PORT}")) {
    message += (_addIntInput(F("MQTT_PORT"), MQTT_PORT));
  }
  if (var == F("{TEXT_MQTTUSER}")) {
    message += String(TEXT_MQTTUSER);
  }
  if (var == F("{MQTT_USER}")) {
    message += (_addTextInput(F("MQTT_USER"), MQTT_USER));
  }
  if (var == F("{TEXT_MQTTPASSWD}")) {
    message += String(TEXT_MQTTPASSWD);
  }
  if (var == F("{MQTT_PASSWORD}")) {
    message += (_addPasswdInput(F("MQTT_PASSWORD"), MQTT_PASSWORD));
  }

  if (var == F("{TEXT_MQTT_TOPIC_INFO}")) {
    message += String(TEXT_MQTT_TOPIC_INFO);
  }
  if (var == F("{TEXT_MQTT_IP_IN_TOPIC}")) {
    message += String(TEXT_MQTT_IP_IN_TOPIC);
  }
  if (var == F("{MQTT_IP_IN_TOPIC}")) {
    message += (_addBoolSelect(F("MQTT_IP_IN_TOPIC"), MQTT_IP_IN_TOPIC));
  }
  if (var == F("{TEXT_MQTT_DEVICENAME_IN_TOPIC}")) {
    message += String(TEXT_MQTT_DEVICENAME_IN_TOPIC);
  }
  if (var == F("{MQTT_DEVICENAME_IN_TOPIC}")) {
    message += (_addBoolSelect(F("MQTT_DEVICENAME_IN_TOPIC"), MQTT_DEVICENAME_IN_TOPIC));
  }
  if (var == F("{TEXT_MQTT_SLASH_AT_THE_BEGINNIN")) {
    message += String(TEXT_MQTT_SLASH_AT_THE_BEGINNING);
  }
  if (var == F("{MQTT_SLASH_AT_THE_BEGINNING}")) {
    message += (_addBoolSelect(F("MQTT_SLASH_AT_THE_BEGINNING"), MQTT_SLASH_AT_THE_BEGINNING));
  }
  if (var == F("{TEXT_MQTT_SLASH_AT_THE_END}")) {
    message += String(TEXT_MQTT_SLASH_AT_THE_END);
  }
  if (var == F("{MQTT_SLASH_AT_THE_END}")) {
    message += (_addBoolSelect(F("MQTT_SLASH_AT_THE_END"), MQTT_SLASH_AT_THE_END));
  }

 if(MQTT_ON){
  if (var == F("{WEB_CONFIG_ADV_MQTT_PAGE_CONFIG}%")) {
	  /*
    if (!MQTT_SLASH_AT_THE_BEGINNING && MQTT_SLASH_AT_THE_END) {
      message += String(WEB_CONFIG_ADV_MQTT_PAGE_CONFIG1);
    } else if (!MQTT_SLASH_AT_THE_END && MQTT_SLASH_AT_THE_BEGINNING) {
      message += String(WEB_CONFIG_ADV_MQTT_PAGE_CONFIG2);
    } else if (!MQTT_SLASH_AT_THE_END && !MQTT_SLASH_AT_THE_BEGINNING) {
      message += String(WEB_CONFIG_ADV_MQTT_PAGE_CONFIG3);
    } else {
      message += String(WEB_CONFIG_ADV_MQTT_PAGE_CONFIG);
    }
	  */
  }
}

  if (strcmp(THP_MODEL, "Non")) {
    // takeTHPMeasurements();
    if (var == F("{MQTT_TEMP}")) {
      message += (String(int(currentTemperature)));
    }
    if (var == F("{MQTT_TOPIC_TEMP}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_TEMP"), MQTT_TOPIC_TEMP));
    }

    if (var == F("{MQTT_HUMI}")) {
      message += (String(int(currentHumidity)));
    }
    if (var == F("{MQTT_TOPIC_HUMI}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_HUMI"), MQTT_TOPIC_HUMI));
    }
    if (var == F("{MQTT_PRESS}")) {
      message += (String(int(currentPressure)));
    }
    if (var == F("{MQTT_TOPIC_PRESS}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_PRESS"), MQTT_TOPIC_PRESS));
    }
  }

  if (strcmp(DUST_MODEL, "Non")) {
    if (var == F("{MQTT_PM1}")) {
      message += (String(int(averagePM1)));
    }
    if (var == F("{MQTT_TOPIC_PM1}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_PM1"), MQTT_TOPIC_PM1));
    }
    if (var == F("{MQTT_PM25}")) {
      message += (String(int(averagePM25)));
    }
    if (var == F("{MQTT_TOPIC_PM25}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_PM25"), MQTT_TOPIC_PM25));
    }
    if (var == F("{MQTT_PM10}")) {
      message += (String(int(averagePM10)));
    }
    if (var == F("{MQTT_TOPIC_PM10}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_PM10"), MQTT_TOPIC_PM10));
    }

    if (var == F("{MQTT_AIRQUALITY}")) {
      if (averagePM25 <= 10) {
        message += F("EXCELLENT");
      } else if (averagePM25 > 10 && averagePM25 <= 20) {
        message += F("GOOD");
      } else if (averagePM25 > 20 && averagePM25 <= 25) {
        message += F("FAIR");
      } else if (averagePM25 > 25 && averagePM25 <= 50) {
        message += F("INFERIOR");
      } else if (averagePM25 > 50) {
        message += F("POOR");
      } else {
        message += F("UNKNOWN");
      }
    }
    if (var == F("{MQTT_TOPIC_AIRQUALITY}")) {
      message += (_addMQTTTextInput(F("MQTT_TOPIC_AIRQUALITY"), MQTT_TOPIC_AIRQUALITY));
    }

  }

  if (var == F("{TEXT_TEMP_TOPIC}")) {
    message += String(TEXT_TEMPERATURE);
  }
  if (var == F("{TEXT_HUMI_TOPIC}")) {
    message += String(TEXT_HUMIDITY);
  }
  if (var == F("{TEXT_PRESS_TOPIC}")) {
    message += String(TEXT_PRESSURE);
  }
  if (var == F("{TEXT_PM1_TOPIC}")) {
    message += F("PM1");
  }
  if (var == F("{TEXT_PM25_TOPIC}")) {
    message += F("PM2.5");
  }
  if (var == F("{TEXT_PM10_TOPIC}")) {
    message += F("PM10");
  }
  if (var == F("{TEXT_AIRQUALITY_TOPIC}")) {
    message += String(TEXT_AIRQUALITY_TOPIC);
  }

  if (var == F("{MQTT_DEVICENAME_IN_TOPIC}")) {
    if (MQTT_DEVICENAME_IN_TOPIC) {
      message += ((String(device_name) + F("/")));
    } else {
      message += F("");
    }
  }
  if (var == F("{MQTT_IP_IN_TOPIC}")) {
    if (MQTT_IP_IN_TOPIC) {
      message += ((String(WiFi.localIP().toString()) + "/"));
    } else {
      message += F("");
    }
  }

  if (var == F("{RestoreConfigButton}")) {
    message += (_addRestoreConfig());
  }

  if (var == F("{SubmitButton}")) {
    message += F("<input type='submit' name='submit3' class='btn btn-outline-danger' value='{TEXT_SAVE}' />");
    message.replace(F("{TEXT_SAVE}"), String(TEXT_SAVE));
  }
  
  return message;
  message = "";
}

static void handle_adv_mqtt_config(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }

  if (DEBUG) {
    Serial.print(F("sizeof(WEB_CONFIG_ADV_MQTT_PAGE_ALL): "));
    Serial.println(sizeof(WEB_CONFIG_ADV_MQTT_PAGE_ALL)); // sizeof(WEB_CONFIG_ADV_MQTT_PAGE_ALL): 2998
    Serial.print(F("\n"));
  }
  /*
  request->send_P(200, "text/html", WEB_CONFIG_ADV_MQTT_PAGE_ALL, handle_adv_mqtt_config_processor);
}
*/
  String message;
  message = "";

  message += FPSTR(WEB_PAGE_HEADER);
  message.replace(F("{WEB_PAGE_CSS}"), FPSTR(WEB_PAGE_HEADER_CSS));
  message.replace(F("{Language}"), (TEXT_LANG));
  message.replace(F("{CurrentPageTitle}"), (TEXT_CONFIG_PAGE));
  message.replace(F("{IndexPageTitle}"), (TEXT_INDEX_PAGE));
  message.replace(F("{ConfigPageTitle}"), (TEXT_CONFIG_PAGE));
  message.replace(F("{UpdatePageTitle}"), (TEXT_UPDATE_PAGE));

  message += FPSTR(WEB_CONFIG_ADVANCED_MQTT_PAGE_TOP);
  message.replace(F("{TEXT_ADVANCED_MQTT_PAGE}"), (TEXT_CONFIG_ADV_MQTT));

  message.replace(F("{WEB_CONFIG_TOP_PAGE_INFO}"), "");

  message.replace(F("{TEXT_INSTRUCIONSLINK}"), (TEXT_INSTRUCIONSLINK));
  message.replace(F("{GITHUB_LINK}"), String(GITHUB_LINK));
  message.replace(F("{TEXT_HERE}"), (TEXT_HERE));

  message += FPSTR(WEB_CONFIG_ADVANCED_MQTT_PAGE_CONFIG);

  message.replace(F("{TEXT_MQTTSENDING}"), (TEXT_MQTTSENDING));
  message.replace(F("{MQTT_ON}"), _addBoolSelect("MQTT_ON", MQTT_ON));
  message.replace(F("{TEXT_MQTTSERVER}"), (TEXT_MQTTSERVER));
  message.replace(F("{MQTT_HOST}"), _addTextInput("MQTT_HOST", MQTT_HOST));
  message.replace(F("{TEXT_MQTTPORT}"), (TEXT_MQTTPORT));
  message.replace(F("{MQTT_PORT}"), _addIntInput("MQTT_PORT", MQTT_PORT));
  message.replace(F("{TEXT_MQTTUSER}"), (TEXT_MQTTUSER));
  message.replace(F("{MQTT_USER}"), _addTextInput("MQTT_USER", MQTT_USER));
  message.replace(F("{TEXT_MQTTPASSWD}"), (TEXT_MQTTPASSWD));
  message.replace(F("{MQTT_PASSWORD}"), _addPasswdInput("MQTT_PASSWORD", MQTT_PASSWORD));

  message.replace(F("{TEXT_MQTT_TOPIC_INFO}"), (TEXT_MQTT_TOPIC_INFO));

  message.replace(F("{TEXT_MQTT_IP_IN_TOPIC}"), (TEXT_MQTT_IP_IN_TOPIC));
  message.replace(F("{MQTT_IP_IN_TOPIC}"), _addBoolSelect("MQTT_IP_IN_TOPIC", MQTT_IP_IN_TOPIC));

  message.replace(F("{TEXT_MQTT_DEVICENAME_IN_TOPIC}"), (TEXT_MQTT_DEVICENAME_IN_TOPIC));
  message.replace(F("{MQTT_DEVICENAME_IN_TOPIC}"), _addBoolSelect("MQTT_DEVICENAME_IN_TOPIC", MQTT_DEVICENAME_IN_TOPIC));

  message.replace(F("{TEXT_MQTT_SLASH_AT_THE_BEGINNING}"), (TEXT_MQTT_SLASH_AT_THE_BEGINNING));
  message.replace(F("{MQTT_SLASH_AT_THE_BEGINNING}"), _addBoolSelect("MQTT_SLASH_AT_THE_BEGINNING", MQTT_SLASH_AT_THE_BEGINNING));

  message.replace(F("{TEXT_MQTT_SLASH_AT_THE_END}"), (TEXT_MQTT_SLASH_AT_THE_END));
  message.replace(F("{MQTT_SLASH_AT_THE_END}"), _addBoolSelect("MQTT_SLASH_AT_THE_END", MQTT_SLASH_AT_THE_END));

  if (!MQTT_SLASH_AT_THE_BEGINNING) {
    message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"));
    message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"));
    message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"));
    message.replace(F("<b>{TEXT_PM1_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}/{MQTT_PM1}<br />"), F("<b>{TEXT_PM1_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}/{MQTT_PM1}<br />"));
    message.replace(F("<b>{TEXT_PM25_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}/{MQTT_PM25}<br />"), F("<b>{TEXT_PM25_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}/{MQTT_PM25}<br />"));
    message.replace(F("<b>{TEXT_PM10_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}/{MQTT_PM10}<br />"), F("<b>{TEXT_PM10_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}/{MQTT_PM10}<br />"));
    message.replace(F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}/{MQTT_AIRQUALITY}<br />"), F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}/{MQTT_AIRQUALITY}<br />"));
  }

  if (!MQTT_SLASH_AT_THE_END) {
    message.replace(F("{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), F("{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"));
    message.replace(F("{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), F("{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"));
    message.replace(F("{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), F("{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"));
    message.replace(F("{MQTT_TOPIC_PM1}/{MQTT_PM1}<br />"), F("{MQTT_TOPIC_PM1}={MQTT_PM1}<br />"));
    message.replace(F("{MQTT_TOPIC_PM25}/{MQTT_PM25}<br />"), F("{MQTT_TOPIC_PM25}={MQTT_PM25}<br />"));
    message.replace(F("{MQTT_TOPIC_PM10}/{MQTT_PM10}<br />"), F("{MQTT_TOPIC_PM10}={MQTT_PM10}<br />"));
    message.replace(F("{MQTT_TOPIC_AIRQUALITY}/{MQTT_AIRQUALITY}<br />"), F("{MQTT_TOPIC_AIRQUALITY}={MQTT_AIRQUALITY}<br />"));
  }

  if (strcmp(THP_MODEL, "Non")) {
    takeTHPMeasurements();
    if (!strcmp(THP_MODEL, "BME280")) {
      if (checkBmeStatus() == true) {
        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("{MQTT_HUMI}"), String(int(currentHumidity)));
        message.replace(F("{MQTT_TOPIC_HUMI}"), _addMQTTTextInput("MQTT_TOPIC_HUMI", MQTT_TOPIC_HUMI));

        message.replace(F("{MQTT_PRESS}"), String(int(currentPressure)));
        message.replace(F("{MQTT_TOPIC_PRESS}"), _addMQTTTextInput("MQTT_TOPIC_PRESS", MQTT_TOPIC_PRESS));
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from BME280!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }

    if (!strcmp(THP_MODEL, "BMP280")) {
      if (checkBmpStatus() == true) {
        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");

        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");

        message.replace(F("{MQTT_PRESS}"), String(int(currentPressure)));
        message.replace(F("{MQTT_TOPIC_PRESS}"), _addMQTTTextInput("MQTT_TOPIC_PRESS", MQTT_TOPIC_PRESS));
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from BMP280!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }

    if (!strcmp(THP_MODEL, "HTU21")) {
      if (checkHTU21DStatus() == true) {
        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("{MQTT_HUMI}"), String(int(currentHumidity)));
        message.replace(F("{MQTT_TOPIC_HUMI}"), _addMQTTTextInput("MQTT_TOPIC_HUMI", MQTT_TOPIC_HUMI));

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from HTU21!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }

    if (!strcmp(THP_MODEL, "DHT22")) {
      if (checkDHT22Status() == true) {
        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("{MQTT_HUMI}"), String(int(currentHumidity)));
        message.replace(F("{MQTT_TOPIC_HUMI}"), _addMQTTTextInput("MQTT_TOPIC_HUMI", MQTT_TOPIC_HUMI));

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from DHT22!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }

    if (!strcmp(THP_MODEL, "SHT1x")) {
      if (checkDHT22Status() == true) {
        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("{MQTT_HUMI}"), String(int(currentHumidity)));
        message.replace(F("{MQTT_TOPIC_HUMI}"), _addMQTTTextInput("MQTT_TOPIC_HUMI", MQTT_TOPIC_HUMI));

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from SHT1x!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }
    if (!strcmp(THP_MODEL, "DS18B20")) {
      if (checkDS18B20Status()) {

        message.replace(F("{MQTT_TEMP}"), String(int(currentTemperature)));
        message.replace(F("{MQTT_TOPIC_TEMP}"), _addMQTTTextInput("MQTT_TOPIC_TEMP", MQTT_TOPIC_TEMP));

        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      } else {
        if (DEBUG) {
          Serial.println(F("No measurements from DS18B20!\n"));
        }
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
        message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
        message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
        message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
      }
    }
  } else {
    message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
    message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
    message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");
    message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}/{MQTT_TEMP}<br />"), "");
    message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}/{MQTT_HUMI}<br />"), "");
    message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}/{MQTT_PRESS}<br />"), "");

    message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
    message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
    message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
    message.replace(F("<b>{TEXT_TEMP_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_TEMP}={MQTT_TEMP}<br />"), "");
    message.replace(F("<b>{TEXT_HUMI_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_HUMI}={MQTT_HUMI}<br />"), "");
    message.replace(F("<b>{TEXT_PRESS_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PRESS}={MQTT_PRESS}<br />"), "");
  }

  if (strcmp(DUST_MODEL, "Non")) {
    message.replace(F("{MQTT_PM1}"), String(int(averagePM1)));
    message.replace(F("{MQTT_TOPIC_PM1}"), _addMQTTTextInput("MQTT_TOPIC_PM1", MQTT_TOPIC_PM1));
    message.replace(F("{MQTT_PM25}"), String(int(averagePM25)));
    message.replace(F("{MQTT_TOPIC_PM25}"), _addMQTTTextInput("MQTT_TOPIC_PM25", MQTT_TOPIC_PM25));
    message.replace(F("{MQTT_PM10}"), String(int(averagePM10)));
    message.replace(F("{MQTT_TOPIC_PM10}"), _addMQTTTextInput("MQTT_TOPIC_PM10", MQTT_TOPIC_PM10));

    if (averagePM25 <= 10) {
      message.replace(F("{MQTT_AIRQUALITY}"), "EXCELLENT");
    } else if (averagePM25 > 10 && averagePM25 <= 20) {
      message.replace(F("{MQTT_AIRQUALITY}"), "GOOD");
    } else if (averagePM25 > 20 && averagePM25 <= 25) {
      message.replace(F("{MQTT_AIRQUALITY}"), "FAIR");
    } else if (averagePM25 > 25 && averagePM25 <= 50) {
      message.replace(F("{MQTT_AIRQUALITY}"), "INFERIOR");
    } else if (averagePM25 > 50) {
      message.replace(F("{MQTT_AIRQUALITY}"), "POOR");
    } else {
      message.replace(F("{MQTT_AIRQUALITY}"), "UNKNOWN");
    }
    message.replace(F("{MQTT_TOPIC_AIRQUALITY}"), _addMQTTTextInput("MQTT_TOPIC_AIRQUALITY", MQTT_TOPIC_AIRQUALITY));
  } else {
    message.replace(F("<b>{TEXT_PM1_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}/{MQTT_PM1}<br />"), "");
    message.replace(F("<b>{TEXT_PM25_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}/{MQTT_PM25}<br />"), "");
    message.replace(F("<b>{TEXT_PM10_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}/{MQTT_PM10}<br />"), "");
    message.replace(F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}/{MQTT_AIRQUALITY}<br />"), "");
    message.replace(F("<b>{TEXT_PM1_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}/{MQTT_PM1}<br />"), "");
    message.replace(F("<b>{TEXT_PM25_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}/{MQTT_PM25}<br />"), "");
    message.replace(F("<b>{TEXT_PM10_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}/{MQTT_PM10}<br />"), "");
    message.replace(F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}/{MQTT_AIRQUALITY}<br />"), "");

    message.replace(F("<b>{TEXT_PM1_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}={MQTT_PM1}<br />"), "");
    message.replace(F("<b>{TEXT_PM25_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}={MQTT_PM25}<br />"), "");
    message.replace(F("<b>{TEXT_PM10_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}={MQTT_PM10}<br />"), "");
    message.replace(F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>/{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}={MQTT_AIRQUALITY}<br />"), "");
    message.replace(F("<b>{TEXT_PM1_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM1}={MQTT_PM1}<br />"), "");
    message.replace(F("<b>{TEXT_PM25_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM25}={MQTT_PM25}<br />"), "");
    message.replace(F("<b>{TEXT_PM10_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_PM10}={MQTT_PM10}<br />"), "");
    message.replace(F("<b>{TEXT_AIRQUALITY_TOPIC}: </b>{MQTT_IP}{MQTT_DEVICENAME}{MQTT_TOPIC_AIRQUALITY}={MQTT_AIRQUALITY}<br />"), "");
  }

  message.replace(F("{TEXT_TEMP_TOPIC}"), (TEXT_TEMPERATURE));
  message.replace(F("{TEXT_HUMI_TOPIC}"), (TEXT_HUMIDITY));
  message.replace(F("{TEXT_PRESS_TOPIC}"), (TEXT_PRESSURE));
  message.replace(F("{TEXT_PM1_TOPIC}"), "PM1");
  message.replace(F("{TEXT_PM25_TOPIC}"), "PM2.5");
  message.replace(F("{TEXT_PM10_TOPIC}"), "PM10");
  message.replace(F("{TEXT_AIRQUALITY_TOPIC}"), (TEXT_AIRQUALITY_TOPIC));

  if (MQTT_DEVICENAME_IN_TOPIC) {
    message.replace(F("{MQTT_DEVICENAME}"), (String(device_name) + "/"));
  } else {
    message.replace(F("{MQTT_DEVICENAME}"), "");
  }
  if (MQTT_IP_IN_TOPIC) {
    message.replace(F("{MQTT_IP}"), (String(WiFi.localIP().toString()) + "/"));
  } else {
    message.replace(F("{MQTT_IP}"), "");
  }

  message.replace(F("{RestoreConfigButton}"), _addRestoreConfig());
  message.replace(F("{SubmitButton}"), _addSubmitAdvMQTT());
  message += FPSTR(WEB_PAGE_FOOTER);

  if (DEBUG) {
    Serial.print(F("handle_adv_mqtt_config - message.length(): ")); // 18754
    Serial.println(message.length()); // keep it under 20000!
    Serial.print(F("\n"));
  }
  request->send(200, "text/html", message);
  }
 

static bool _parseAsBool(String value) {
  return value == "yes";
}

static void _set_language() {
  if (!strcmp(LANGUAGE, "english")) {
    SELECTED_LANGUAGE = 1;
  } else if (!strcmp(LANGUAGE, "polish")) {
    SELECTED_LANGUAGE = 2;
  } else {
    SELECTED_LANGUAGE = 1;
  }
}

static void _parseAsCString(char* dest, String value, int CStringSize = 255) {
  if (CStringSize <= 0) {
    return;
  }
  value.replace("\r", "");
  value.replace("\n", "");
  strncpy(dest, value.c_str(), CStringSize - 1);
  dest[CStringSize - 1] = '\0';
}

/*
  static void handle_config_device() {
  _handle_config_device(false);
  }

  static void handle_config_services() {
  _handle_config_services(false);
  }
*/

//void handle_config_device_post() {
static void handle_config_device_save(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  unsigned char need_update = 0;

  if (request->hasParam("DEVICENAME_AUTO", true)) {
    DEVICENAME_AUTO = _parseAsBool(request->getParam("DEVICENAME_AUTO", true)->value());
  }

  if (request->hasParam("DEVICENAME", true)) {
    _parseAsCString(DEVICENAME, request->getParam("DEVICENAME", true)->value(), sizeof(DEVICENAME));
  }

  if (request->hasParam("DISPLAY_PM1", true)) {
    DISPLAY_PM1 = _parseAsBool(request->getParam("DISPLAY_PM1", true)->value());
  }

  if (request->hasParam("LANGUAGE", true)) {
    _parseAsCString(LANGUAGE, request->getParam("LANGUAGE", true)->value(), sizeof(LANGUAGE));
    _set_language();
  }
  
  if (request->hasParam("LATITUDE", true)) {
    String latVal = request->getParam("LATITUDE", true)->value();
    latVal.replace(",", ".");
    _parseAsCString(LATITUDE, latVal, sizeof(LATITUDE));
  }

  if (request->hasParam("LONGITUDE", true)) {
    String lonVal = request->getParam("LONGITUDE", true)->value();
    lonVal.replace(",", ".");
    _parseAsCString(LONGITUDE, lonVal, sizeof(LONGITUDE));
  }
  
  if (request->hasParam("MYALTITUDE", true)) {
    MYALTITUDE = (request->getParam("MYALTITUDE", true)->value()).toInt();
  }

  char oldTHP_MODEL[32];
  strncpy(oldTHP_MODEL, THP_MODEL, sizeof(oldTHP_MODEL) - 1);
  oldTHP_MODEL[sizeof(oldTHP_MODEL) - 1] = '\0';
  if (request->hasParam("THP_MODEL", true)) {
    _parseAsCString(THP_MODEL, request->getParam("THP_MODEL", true)->value(), sizeof(THP_MODEL));
  }
  if (strcmp(THP_MODEL, oldTHP_MODEL) and !strcmp(THP_MODEL, "BME280-SparkFun")) {
    need_update = 1;
  }

  char oldDUST_MODEL[32];
  strncpy(oldDUST_MODEL, DUST_MODEL, sizeof(oldDUST_MODEL) - 1);
  oldDUST_MODEL[sizeof(oldDUST_MODEL) - 1] = '\0';
  if (request->hasParam("DUST_MODEL", true)) {
    _parseAsCString(DUST_MODEL, request->getParam("DUST_MODEL", true)->value(), sizeof(DUST_MODEL));
  }

  // DUST Sensor config - START
  if (!strcmp(PMSENSORVERSION, "PMS")) {
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SDS011/21")) {
      need_update = 2;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "HPMA115S0")) {
      need_update = 3;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SPS30")) {
      need_update = 5;
    }
  } else if (!strcmp(PMSENSORVERSION, "SDS")) {
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "HPMA115S0")) {
      need_update = 3;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "PMS7003")) {
      need_update = 4;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SPS30")) {
      need_update = 5;
    }
  } else if (!strcmp(PMSENSORVERSION, "HPMA115S0")) {
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SDS011/21")) {
      need_update = 2;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "PMS7003")) {
      need_update = 4;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SPS30")) {
      need_update = 5;
    }
  } else if (!strcmp(PMSENSORVERSION, "SPS30")) {
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SDS011/21")) {
      need_update = 2;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "HPMA115S0")) {
      need_update = 3;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "PMS7003")) {
      need_update = 4;
    }
  } else if (!strcmp(PMSENSORVERSION, "PMS-SparkFunBME280")) {
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SDS011/21")) {
      need_update = 2;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "HPMA115S0")) {
      need_update = 3;
    }
    if (strcmp(DUST_MODEL, oldDUST_MODEL) and !strcmp(DUST_MODEL, "SPS30")) {
      need_update = 5;
    }
  }
  // DUST Sensor config - END

  if (request->hasParam("CONFIG_FIRST_THP_SDA", true)) {
    _parseAsCString(CONFIG_FIRST_THP_SDA, request->getParam("CONFIG_FIRST_THP_SDA", true)->value(), sizeof(CONFIG_FIRST_THP_SDA));
  }
  if (request->hasParam("CONFIG_FIRST_THP_SCL", true)) {
    _parseAsCString(CONFIG_FIRST_THP_SCL, request->getParam("CONFIG_FIRST_THP_SCL", true)->value(), sizeof(CONFIG_FIRST_THP_SCL));
  }
  
  if (request->hasParam("SECOND_THP", true)) {
    SECOND_THP = _parseAsBool(request->getParam("SECOND_THP", true)->value());
  }
  
  if (request->hasParam("CONFIG_SECOND_THP_SDA", true)) {
    _parseAsCString(CONFIG_SECOND_THP_SDA, request->getParam("CONFIG_SECOND_THP_SDA", true)->value(), sizeof(CONFIG_SECOND_THP_SDA));
  }
  if (request->hasParam("CONFIG_SECOND_THP_SCL", true)) {
    _parseAsCString(CONFIG_SECOND_THP_SCL, request->getParam("CONFIG_SECOND_THP_SCL", true)->value(), sizeof(CONFIG_SECOND_THP_SCL));
  }

  if (request->hasParam("CONFIG_DUST_TX", true)) {
    _parseAsCString(CONFIG_DUST_TX, request->getParam("CONFIG_DUST_TX", true)->value(), sizeof(CONFIG_DUST_TX));
  }
  if (request->hasParam("CONFIG_DUST_RX", true)) {
    _parseAsCString(CONFIG_DUST_RX, request->getParam("CONFIG_DUST_RX", true)->value(), sizeof(CONFIG_DUST_RX));
  }

  if (request->hasParam("FREQUENTMEASUREMENT", true)) {
    FREQUENTMEASUREMENT = _parseAsBool(request->getParam("FREQUENTMEASUREMENT", true)->value());
  }

  if (request->hasParam("DUST_TIME", true)) {
    int dustTimeVal = (request->getParam("DUST_TIME", true)->value()).toInt();
    DUST_TIME = dustTimeVal < 1 ? 1 : (dustTimeVal > 255 ? 255 : dustTimeVal);
  }

  if (request->hasParam("NUMBEROFMEASUREMENTS", true)) {
    int numVal = (request->getParam("NUMBEROFMEASUREMENTS", true)->value()).toInt();
    NUMBEROFMEASUREMENTS = numVal < 1 ? 1 : (numVal > MAX_PM_MEASUREMENTS ? MAX_PM_MEASUREMENTS : numVal);
  }

  if (request->hasParam("DEEPSLEEP_ON", true)) {
    if (FREQUENTMEASUREMENT == false) {
      DEEPSLEEP_ON = _parseAsBool(request->getParam("DEEPSLEEP_ON", true)->value());
    }
  }

  if (request->hasParam("CONFIG_AUTH", true)) {
    CONFIG_AUTH = _parseAsBool(request->getParam("CONFIG_AUTH", true)->value());
  }

  if (request->hasParam("CONFIG_USERNAME", true)) {
    _parseAsCString(CONFIG_USERNAME, request->getParam("CONFIG_USERNAME", true)->value(), sizeof(CONFIG_USERNAME));
  }

  if (request->hasParam("CONFIG_PASSWORD", true)) {
    String passVal = request->getParam("CONFIG_PASSWORD", true)->value();
    if (passVal.length() > 0) {
      _parseAsCString(CONFIG_PASSWORD, passVal, sizeof(CONFIG_PASSWORD));
    }
  }

  if (request->hasParam("DEBUG", true)) {
    DEBUG = _parseAsBool(request->getParam("DEBUG", true)->value());
  }

  if (request->hasParam("MODEL", true)) {
    _parseAsCString(MODEL, request->getParam("MODEL", true)->value(), sizeof(MODEL));
  }

  if (request->hasParam("AUTOUPDATE_ON", true)) {
    AUTOUPDATE_ON = _parseAsBool(request->getParam("AUTOUPDATE_ON", true)->value());
  }

  if (request->hasParam("HOMEKIT_SUPPORT", true)) {
    HOMEKIT_SUPPORT = _parseAsBool(request->getParam("HOMEKIT_SUPPORT", true)->value());
  }

  if (need_update != 0) {
    strcpy(THP_MODEL, "Non");
    strcpy(DUST_MODEL, "Non");
    saveConfig();
    //_handle_config_device(true);
	unsigned char x = 0;
    if (need_update == 1) {
      x = 1; // BME280-SparkFun
    }
    if (need_update == 2) {
      x = 2; // SDS011
    }
    if (need_update == 3) {
      x = 3; // HPMA115S0
    }
    if (need_update == 4) {
      x = 4; // PMSx003
    }
    if (need_update >= 5) {
      x = 5; // SPS30
    }
    if (need_update >= 6) {
      x = 0; // CURRENT SERVERSOFTWARE VERSION
    }
	doUpdate(x);
  }

  if (DEBUG) {
    Serial.println(F("POST DEVICE CONFIG END!!"));
  }

  saveConfig();
  request->redirect("/");
  scheduleReboot();
}

//void handle_config_services_post() {
static void handle_config_services_save(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }

  if (request->hasParam("SENDING_FREQUENCY", true)) {
    int freqVal = (request->getParam("SENDING_FREQUENCY", true)->value()).toInt();
    SENDING_FREQUENCY = freqVal < 1 ? 1 : (freqVal > 255 ? 255 : freqVal);
  }

  if (request->hasParam("SENDING_DB_FREQUENCY", true)) {
    int dbFreqVal = (request->getParam("SENDING_DB_FREQUENCY", true)->value()).toInt();
    SENDING_DB_FREQUENCY = dbFreqVal < 1 ? 1 : (dbFreqVal > 255 ? 255 : dbFreqVal);
  }
  
#ifndef DISABLE_SMOGLIST
  if (request->hasParam("SMOGLIST_ON", true)) {
    SMOGLIST_ON = _parseAsBool(request->getParam("SMOGLIST_ON", true)->value());
  }
#endif
  if (request->hasParam("AQI_ECO_ON", true)) {
    AQI_ECO_ON = _parseAsBool(request->getParam("AQI_ECO_ON", true)->value());
  }

  if (request->hasParam("AQI_ECO_HOST", true)) {
    _parseAsCString(AQI_ECO_HOST, request->getParam("AQI_ECO_HOST", true)->value(), sizeof(AQI_ECO_HOST));
  }

  if (request->hasParam("AQI_ECO_PATH", true)) {
    _parseAsCString(AQI_ECO_PATH, request->getParam("AQI_ECO_PATH", true)->value(), sizeof(AQI_ECO_PATH));
  }
#ifdef ARDUINO_ARCH_ESP32
  if (request->hasParam("AIRMONITOR_API_KEY", true)) {
    _parseAsCString(AIRMONITOR_API_KEY, request->getParam("AIRMONITOR_API_KEY", true)->value(), sizeof(AIRMONITOR_API_KEY));
  }
#endif
  if (request->hasParam("THINGSPEAK_ON", true)) {
    THINGSPEAK_ON = _parseAsBool(request->getParam("THINGSPEAK_ON", true)->value());
  }

  if (request->hasParam("THINGSPEAK_GRAPH_ON", true)) {
    THINGSPEAK_GRAPH_ON = _parseAsBool(request->getParam("THINGSPEAK_GRAPH_ON", true)->value());
  }

  if (request->hasParam("THINGSPEAK_API_KEY", true)) {
    _parseAsCString(THINGSPEAK_API_KEY, request->getParam("THINGSPEAK_API_KEY", true)->value(), sizeof(THINGSPEAK_API_KEY));
  }

  if (request->hasParam("THINGSPEAK_CHANNEL_ID", true)) {
    THINGSPEAK_CHANNEL_ID = (request->getParam("THINGSPEAK_CHANNEL_ID", true)->value()).toInt();
  }

  if (request->hasParam("THINGSPEAK_READ_API_KEY", true)) {
    _parseAsCString(THINGSPEAK_READ_API_KEY, request->getParam("THINGSPEAK_READ_API_KEY", true)->value(), sizeof(THINGSPEAK_READ_API_KEY));
  }

  if (request->hasParam("INFLUXDB_ON", true)) {
    INFLUXDB_ON = _parseAsBool(request->getParam("INFLUXDB_ON", true)->value());
  }

  if (request->hasParam("INFLUXDB_VERSION", true)) {
    _parseAsCString(INFLUXDB_VERSION, request->getParam("INFLUXDB_VERSION", true)->value(), sizeof(INFLUXDB_VERSION));
  }

  if (request->hasParam("INFLUXDB_HOST", true)) {
    _parseAsCString(INFLUXDB_HOST, request->getParam("INFLUXDB_HOST", true)->value(), sizeof(INFLUXDB_HOST));
  }

  if (request->hasParam("INFLUXDB_PORT", true)) {
    INFLUXDB_PORT = (request->getParam("INFLUXDB_PORT", true)->value()).toInt();
  }

  if (request->hasParam("INFLUXDB_DATABASE", true)) {
    _parseAsCString(INFLUXDB_DATABASE, request->getParam("INFLUXDB_DATABASE", true)->value(), sizeof(INFLUXDB_DATABASE));
  }

  if (request->hasParam("INFLUXDB_USER", true)) {
    _parseAsCString(INFLUXDB_USER, request->getParam("INFLUXDB_USER", true)->value(), sizeof(INFLUXDB_USER));
  }

  if (request->hasParam("INFLUXDB_PASSWORD", true)) {
    String passVal = request->getParam("INFLUXDB_PASSWORD", true)->value();
    if (passVal.length() > 0) {
      _parseAsCString(INFLUXDB_PASSWORD, passVal, sizeof(INFLUXDB_PASSWORD));
    }
  }

  if (request->hasParam("INFLUXDB_ORG", true)) {
    _parseAsCString(INFLUXDB_ORG, request->getParam("INFLUXDB_ORG", true)->value(), sizeof(INFLUXDB_ORG));
  }
  if (request->hasParam("INFLUXDB_BUCKET", true)) {
    _parseAsCString(INFLUXDB_BUCKET, request->getParam("INFLUXDB_BUCKET", true)->value(), sizeof(INFLUXDB_BUCKET));
  }
  if (request->hasParam("INFLUXDB_TOKEN", true)) {
    _parseAsCString(INFLUXDB_TOKEN, request->getParam("INFLUXDB_TOKEN", true)->value(), sizeof(INFLUXDB_TOKEN));
  }
#ifdef ARDUINO_ARCH_ESP32
  if (request->hasParam("AIRMONITOR_ON", true)) {
    AIRMONITOR_ON = _parseAsBool(request->getParam("AIRMONITOR_ON", true)->value());
  }
  if (request->hasParam("AIRMONITOR_GRAPH_ON", true)) {
    AIRMONITOR_GRAPH_ON = _parseAsBool(request->getParam("AIRMONITOR_GRAPH_ON", true)->value());
  }
#endif
  
  if (request->hasParam("LUFTDATEN_ON", true)) {
    LUFTDATEN_ON = _parseAsBool(request->getParam("LUFTDATEN_ON", true)->value());
  }
  
  if (request->hasParam("LUFTDATEN_GRAPH_ON", true)) {
    LUFTDATEN_GRAPH_ON = _parseAsBool(request->getParam("LUFTDATEN_GRAPH_ON", true)->value());
  }

  if (request->hasParam("LUFTDATEN_APIID", true)) {
    int pmId = (request->getParam("LUFTDATEN_APIID", true)->value()).toInt();
    LUFTDATEN_APIID = pmId > 0 ? pmId : 0;
  }

  if (request->hasParam("LUFTDATEN_THP_APIID", true)) {
    int thpId = (request->getParam("LUFTDATEN_THP_APIID", true)->value()).toInt();
    LUFTDATEN_THP_APIID = thpId > 0 ? thpId : 0;
  }
  
  
  if (DEBUG) {
    Serial.println(F("POST SERVICES CONFIG END!!"));
	
    // Serial.println("\n\t\t\t LUFTDATEN_ON: " + String(LUFTDATEN_ON) + "\n\n");
	
  }    
  
  saveConfig();
  request->redirect("/");
  scheduleReboot();
}

static void handle_update_progress_cb(AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return;
  }
  if (!_isSameOriginRequest(request)) {
    return;
  }
#ifdef ARDUINO_ARCH_ESP8266
  uint32_t free_space = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
#elif defined ARDUINO_ARCH_ESP32
  uint32_t free_space = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
#endif
  if (!index) {
    Serial.println(F("Start Updating..."));
#ifdef ARDUINO_ARCH_ESP8266
    Update.runAsync(true);
	#endif
    if (!Update.begin(free_space)) {
      Update.printError(Serial);
    }
	//#elif defined ARDUINO_ARCH_ESP32

	//#endif
  }

  if (Update.write(data, len) != len) {
    Update.printError(Serial);
  }

  if (final) {
    if (!Update.end(true)) {
      Update.printError(Serial);
    } else {
      Serial.println(F("Update complete"));
      Serial.println(F("Restart"));
      scheduleReboot();
    }
  }
}

static void handle_update_done(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  request->send(200);
}

static String handle_update_processor(const String& var)
{
  //Serial.println(F("var: ") + var);
  String message;
  message = "";

  if (var == F("{Language}")) {
    message +=  String(TEXT_LANG);
  }

  if (var == F("{WEB_PAGE_CSS}")) {
    message += String(WEB_PAGE_HEADER_CSS);
  }

  if (var == F("{SMOGLY_LOGO_URL}")) {
    message += String(SMOGLY_LOGO_URL);
  }

  if (var == F("{CurrentPageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }
  if (var == F("{IndexPageTitle}")) {
    message += String(TEXT_INDEX_PAGE);
  }
  if (var == F("{ConfigPageTitle}")) {
    message += String(TEXT_CONFIG_PAGE);
  }
  if (var == F("{UpdatePageTitle}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (var == F("{TEXT_UPDATE_PAGE}")) {
    message += String(TEXT_UPDATE_PAGE);
  }

  if (!AUTOUPDATE_ON) {
    if (need_update) {
      if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
        message += String(WEB_UPDATE_INFO_WARNING);
      }

      if (var == F("{TEXT_FWUPDATEAVALIBLE}")) {
        message += String(TEXT_FWUPDATEAVALIBLE);
      }
      if (var == F("{MANUALUPDATEBUTTON}")) {
        message += "";
      }

      if (var == F("{FWUPDATEBUTTON}")) {
        message += String(WEB_UPDATE_BUTTON_FWUPDATE);
      }
      if (var == F("{TEXT_FWUPDATEBUTTON}")) {
        message += String(TEXT_FWUPDATEBUTTON);
      }

      if (var == F("{AUTOUPDATEONBUTTON}")) {
        message += String(WEB_UPDATE_BUTTON_AUTOUPDATEON);
      }
      if (var == F("{TEXT_AUTOUPDATEONBUTTON}")) {
        message += String(TEXT_AUTOUPDATEONBUTTON);
      }

      if (var == F("{TEXT_AUTOUPDATEWARNING}")) {
        message += String(TEXT_AUTOUPDATEWARNING);
      }

      if (var == F("{TEXT_FWUPDATEBUTTON}")) {
        message += String(TEXT_FWUPDATEBUTTON);
      }

    }
    if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
      message += "";
    }
  } else {
    if (var == F("{WEB_UPDATE_INFO_WARNING}")) {
      message += "";
    }
  }

  if (var == F("{TEXT_SUBMITUPDATE}")) {
    message += String(TEXT_SUBMITUPDATE);
  }

  if (var == F("{TEXT_AUTOUPDATEON}")) {
    message += String(TEXT_AUTOUPDATEON);
  }

  if (AUTOUPDATE_ON) {
    if (var == F("{AUTOUPDATEONSTATUS}")) {
      message += String(TEXT_YES);
    }
  } else {
    if (var == F("{AUTOUPDATEONSTATUS}")) {
      message += String(TEXT_NO);
    }
  }

  if (var == F("{TEXT_CURRENTSOFTVERSION}")) {
    message += String(TEXT_CURRENTSOFTVERSION);
  }
  if (var == F("{SOFTWAREVERSION}")) {
    message += _escapeString(String(CURRENTSOFTWAREVERSION) + " " + String(PMSENSORVERSION));
  }

  if (var == F("{TEXT_SERVERSOFTWAREVERSION}")) {
    message += String(TEXT_SERVERSOFTWAREVERSION);
  }
  if (var == F("{SERVERSOFTWAREVERSION}")) {
    message += _escapeString(String(SERVERSOFTWAREVERSION) + " " + String(PMSENSORVERSION));
  }

  if (var == F("{TEXT_LATESTAVAILABLESOFT}")) {
    message += String(TEXT_LATESTAVAILABLESOFT);
    message.replace(F("{SMOGOMIERZRELEASES_LINK}"), String(SMOGOMIERZRELEASES_LINK));
    message.replace(F("{TEXT_HERE}"), String(TEXT_HERE));
  }

  if (var == F("{TEXT_CONNECTEDWIFI}")) {
    message += String(TEXT_CONNECTEDWIFI);
  }
  if (var == F("{WiFiSSID}")) {
    message += _escapeString(String(WiFi.SSID()));
  }

  if (var == F("{TEXT_WIFIRSSI}")) {
    message += String(TEXT_WIFIRSSI);
  }
  if (var == F("{WiFiRSSI}")) {
    message += String(String(int(WiFi.RSSI())) + F(" dBm"));
  }

  if (var == F("{TEXT_WIFIQUALITY}")) {
    message += String(TEXT_WIFIQUALITY);
  }
  if (var == "{WiFiQuality}") {
    short WiFiRSSI = WiFi.RSSI();
    // https://stackoverflow.com/a/15798024
    unsigned char WiFiQuality;
    if (WiFiRSSI <= -100) {
      WiFiQuality = 0;
    } else if (WiFiRSSI >= -50) {
      WiFiQuality = 100;
    } else {
      WiFiQuality = 2 * (WiFiRSSI + 100);
    }
    message += String(String(WiFiQuality) + F(" %"));
  }

  return message;
  message = "";
}

//void handle_update() {            //Handler for the handle_update
static void handle_update(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }

  if (DEBUG) {
    Serial.print(F("sizeof(WEB_UPDATE_PAGE_ALL): "));
    Serial.println(sizeof(WEB_UPDATE_PAGE_ALL)); // sizeof(WEB_UPDATE_PAGE_ALL): 2558
    Serial.print(F("\n"));
  }

  request->send_P(200, "text/html", WEB_UPDATE_PAGE_ALL, handle_update_processor);
}

//void erase_wifi() {
static void erase_wifi(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  Serial.println(F("Erasing Config..."));
#ifdef ARDUINO_ARCH_ESP8266
  ESP.eraseConfig();
#elif defined ARDUINO_ARCH_ESP32
  WiFi.disconnect(false, true);
#endif

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}

//void restore_config() {
static void restore_config(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  Serial.println(F("Restoring default settings..."));
  deleteConfig();

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}

//void fwupdate() {
static void fwupdate(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  unsigned char x = 0;
  doUpdate(x);

  request->redirect("/");
}

static void handle_adv_mqtt_config_save(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  if (DEBUG) {
    Serial.println(F("handle_adv_mqtt_config_save!"));
  }

  if (request->hasParam("MQTT_ON", true)) {
    MQTT_ON = _parseAsBool(request->getParam("MQTT_ON", true)->value());
  }

  if (request->hasParam("MQTT_HOST", true)) {
    _parseAsCString(MQTT_HOST, request->getParam("MQTT_HOST", true)->value(), sizeof(MQTT_HOST));
  }

  if (request->hasParam("MQTT_PORT", true)) {
    MQTT_PORT = (request->getParam("MQTT_PORT", true)->value()).toInt();
  }

  if (request->hasParam("MQTT_USER", true)) {
    _parseAsCString(MQTT_USER, request->getParam("MQTT_USER", true)->value(), sizeof(MQTT_USER));
  }

  if (request->hasParam("MQTT_PASSWORD", true)) {
    String passVal = request->getParam("MQTT_PASSWORD", true)->value();
    if (passVal.length() > 0) {
      _parseAsCString(MQTT_PASSWORD, passVal, sizeof(MQTT_PASSWORD));
    }
  }

  if (request->hasParam("MQTT_IP_IN_TOPIC", true)) {
    MQTT_IP_IN_TOPIC = _parseAsBool(request->getParam("MQTT_IP_IN_TOPIC", true)->value());
  }

  if (request->hasParam("MQTT_DEVICENAME_IN_TOPIC", true)) {
    MQTT_DEVICENAME_IN_TOPIC = _parseAsBool(request->getParam("MQTT_DEVICENAME_IN_TOPIC", true)->value());
  }

  if (request->hasParam("MQTT_SLASH_AT_THE_BEGINNING", true)) {
    MQTT_SLASH_AT_THE_BEGINNING = _parseAsBool(request->getParam("MQTT_SLASH_AT_THE_BEGINNING", true)->value());
  }

  if (request->hasParam("MQTT_SLASH_AT_THE_END", true)) {
    MQTT_SLASH_AT_THE_END = _parseAsBool(request->getParam("MQTT_SLASH_AT_THE_END", true)->value());
  }

  if (request->hasParam("MQTT_TOPIC_TEMP", true)) {
    _parseAsCString(MQTT_TOPIC_TEMP, request->getParam("MQTT_TOPIC_TEMP", true)->value(), sizeof(MQTT_TOPIC_TEMP));
  }

  if (request->hasParam("MQTT_TOPIC_HUMI", true)) {
    _parseAsCString(MQTT_TOPIC_HUMI, request->getParam("MQTT_TOPIC_HUMI", true)->value(), sizeof(MQTT_TOPIC_HUMI));
  }

  if (request->hasParam("MQTT_TOPIC_PRESS", true)) {
    _parseAsCString(MQTT_TOPIC_PRESS, request->getParam("MQTT_TOPIC_PRESS", true)->value(), sizeof(MQTT_TOPIC_PRESS));
  }

  if (request->hasParam("MQTT_TOPIC_PM1", true)) {
    _parseAsCString(MQTT_TOPIC_PM1, request->getParam("MQTT_TOPIC_PM1", true)->value(), sizeof(MQTT_TOPIC_PM1));
  }

  if (request->hasParam("MQTT_TOPIC_PM25", true)) {
    _parseAsCString(MQTT_TOPIC_PM25, request->getParam("MQTT_TOPIC_PM25", true)->value(), sizeof(MQTT_TOPIC_PM25));
  }

  if (request->hasParam("MQTT_TOPIC_PM10", true)) {
    _parseAsCString(MQTT_TOPIC_PM10, request->getParam("MQTT_TOPIC_PM10", true)->value(), sizeof(MQTT_TOPIC_PM10));
  }

  if (request->hasParam("MQTT_TOPIC_AIRQUALITY", true)) {
    _parseAsCString(MQTT_TOPIC_AIRQUALITY, request->getParam("MQTT_TOPIC_AIRQUALITY", true)->value(), sizeof(MQTT_TOPIC_AIRQUALITY));
  }

  if (DEBUG) {
    Serial.println(F("handle_adv_mqtt_config_save CONFIG END!!"));
  }

  saveConfig();

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}

//void autoupdate_on() {
static void autoupdate_on(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  AUTOUPDATE_ON = true;
  saveConfig();

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}

//void handle_api() {
static void handle_api(AsyncWebServerRequest *request) {
  String message;
  StaticJsonDocument<800> jsonBuffer;
  JsonObject json = jsonBuffer.to<JsonObject>();

  json[F("device_name")] = device_name;
  if (strcmp(DUST_MODEL, "Non")) {
    json[F("pm1")] = averagePM1;
    json[F("pm25")] = averagePM25;
    if (!strcmp(DUST_MODEL, "SPS30")) {
      json[F("pm4")] = averagePM4;
    }
    json[F("pm10")] = averagePM10;
  }
  if (strcmp(THP_MODEL, "Non")) {
    takeTHPMeasurements();
  }
  if (!strcmp(THP_MODEL, "BME280")) {
    if (checkBmeStatus()) {
      json[F("temperature")] = float(currentTemperature);
      json[F("pressure")] = int(currentPressure);
      json[F("humidity")] = int(currentHumidity);
      json[F("dewpoint")] = float(currentHumidity > 0 ? (pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0.0);
    }
  }
  if (!strcmp(THP_MODEL, "BMP280")) {
    if (checkBmpStatus()) {
      json[F("temperature")] = float(currentTemperature);
      json[F("pressure")] = int(currentPressure);
    }
  }
  if (!strcmp(THP_MODEL, "HTU21")) {
    if (checkHTU21DStatus()) {
      json[F("temperature")] = float(currentTemperature);
      json[F("humidity")] = int(currentHumidity);
      json[F("dewpoint")] = float(currentHumidity > 0 ? (pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0.0);
    }
  }
  if (!strcmp(THP_MODEL, "DHT22")) {
    if (checkDHT22Status()) {
      json[F("temperature")] = float(currentTemperature);
      json[F("humidity")] = int(currentHumidity);
      json[F("dewpoint")] = float(currentHumidity > 0 ? (pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0.0);
    }
  }
  if (!strcmp(THP_MODEL, "SHT1x")) {
    if (checkSHT1xStatus()) {
      json[F("temperature")] = float(currentTemperature);
      json[F("humidity")] = int(currentHumidity);
      json[F("dewpoint")] = float(currentHumidity > 0 ? (pow((currentHumidity) / 100.0, 0.125) * (112 + 0.9 * (currentTemperature)) + 0.1 * (currentTemperature) - 112) : 0.0);
    }
  }
  if (!strcmp(THP_MODEL, "DS18B20")) {
    if (checkDS18B20Status()) {
      json[F("temperature")] = float(currentTemperature);
    }
  }

  serializeJsonPretty(json, message);
  AsyncWebServerResponse *response = request->beginResponse(200, "application/json", message);
  response->addHeader("Access-Control-Allow-Origin", "*");
  request->send(response);
}

static void homekit_reset(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  Serial.println(F("reset homekit..."));

  String pair_file_name = F("/homekit_pair.dat");
  SPIFFS.remove(pair_file_name);

  request->redirect("/");
}

static void homekit_on(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  Serial.println(F("homekit on..."));

  HOMEKIT_SUPPORT = true;
  saveConfig();

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}

static void homekit_off(AsyncWebServerRequest *request) {
  if (CONFIG_AUTH == true) {
    if (!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
      return request->requestAuthentication();
  }
  if (!_isSameOriginRequest(request)) {
    request->send(403, "text/plain", "Forbidden");
    return;
  }
  Serial.println(F("homekit off..."));

  HOMEKIT_SUPPORT = false;
  saveConfig();

  request->redirect("/");
  Serial.println(F("Restart"));
  scheduleReboot();
}
/*
 static void logout(AsyncWebServerRequest *request) {
    if (CONFIG_AUTH == true) {
        if(!request->authenticate(CONFIG_USERNAME, CONFIG_PASSWORD))
            return request->requestAuthentication();
    }

  Serial.println(F("logout..."));
  request->send(401);
  request->redirect("/");
  }
*/