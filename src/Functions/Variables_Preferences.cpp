#include "Functions/Variables_Preferences.hpp"

#include <Arduino.h>
#include <Preferences.h>

Preferences prefs;



// Lê string da NVS
String getPrefString(const char* partition, const char* key) {
  prefs.begin(partition, true);   // true = somente leitura
  String value = prefs.getString(key, "");
  prefs.end();
  return value;
}

// Escreve string na NVS
void setPrefString(const char* partition, const char* key, const String& value) {
  prefs.begin(partition, false);  // false = leitura/escrita
  prefs.putString(key, value);
  prefs.end();
}

String getID() { return getPrefString("feeder", "id"); }
void setID(const String& value) { setPrefString("feeder", "id", value); }

String getSSID() { return getPrefString("feeder", "ssid"); }
void setSSID(const String& value) { setPrefString("feeder", "ssid", value); }

String getPass() { return getPrefString("feeder", "pass"); }
void setPass(const String& value) { setPrefString("feeder", "pass", value); }

String getSchedule() { return getPrefString("feeder", "schedule"); }
void setSchedule(const String& value) { setPrefString("feeder", "schedule", value); }

String getPortion() { return getPrefString("feeder", "portion"); }
void setPortion(const String& value) { setPrefString("feeder", "portion", value); }

String getTime() { return getPrefString("feeder", "time"); }
void setTime(const String& value) { setPrefString("feeder", "time", value); }



