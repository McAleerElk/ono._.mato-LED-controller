#include "preferences.hpp"
/*
void Pref_EEPROM::SaveEEPROM(str namespace){
  preferences.begin("credentials", false);
  preferences.putString("ssid", ssid); 
  preferences.putString("password", password);
  preferences.end("credentials", false);
  Serial.println("Network Credentials Saved using Preferences");
}*/
//Preferences Pref::preferences;

//Pref::preferences.begin("System settings", false);  // false means both read/write

//  NOTES  //    
/*

namespace{
  key: value
  password: your_password
}

namespace{
  width: value
  height: your_password
}



*/

/*
void Pref::SaveEEPROM(String key){
  preferences.begin("credentials", false);
  preferences.putString("ssid", ssid); 
  preferences.putString("password", password);
  preferences.end("credentials", false);
  Serial.println("Network Credentials Saved using Preferences");
}
*/

void Pref::ReadEEPROM(const char* namesp, const char* key, int value){
    Pref::preferences.begin(namesp, false);
    unsigned int counter = preferences.getUInt(key, value);
    Pref::preferences.end();
}