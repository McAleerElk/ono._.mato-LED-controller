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
Preferences Pref::preferences;

//namespace: HSVsave
const char* Pref::namespaceHSV = "HSVsave";
const char* Pref::keyH = "H";
const char* Pref::keyS = "S";
const char* Pref::keyV = "V";

//namespace: ModeBoot
const char* Pref::namespaceModeBoot = "ModeBoot" ;
const char* Pref::ModeBoot = "0";


//function  
void Pref::SaveEEPROM(const char* namesp, const char* key, int value){
  preferences.begin(namesp, false);
  preferences.putUChar(key, value); 
  preferences.end();
  Serial.println("Saved to EEPROM");
  delay (1000);
}

void Pref::ReadEEPROM(const char* namesp, const char* key, int value){
    unsigned char readPref; 
    Pref::preferences.begin(namesp, true);        //Use only read-mode! 
    Serial.print(preferences.getChar(key, readPref));
    Pref::preferences.end();

    Serial.print(readPref);
    Serial.println("Read from EEPROM");
    delay (1000);
}

