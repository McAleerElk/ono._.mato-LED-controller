#include "preferences.hpp"
#include "pixel.hpp"
#include "WebServerSetup.hpp"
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

const uint8_t defaultValue =0; 

bool Pref::StoreMode = false; 

//namespace: HSVsave
const char* Pref::namespaceHSV = "HSVsave";
const char* Pref::keyH = "H";
const char* Pref::keyS = "S";
const char* Pref::keyV = "V";

//namespace: ModeBoot
const char* Pref::namespaceModeBoot = "ModeBoot" ;
const char* Pref::keyMODE = "MODE";

//function  
void Pref::SaveEEPROM(const char* namesp, const char* key, unsigned char value){
  preferences.begin(namesp, false);
  preferences.putUChar(key, value); 
  preferences.end();
  //Serial.println("Saved to EEPROM");
}

uint8_t Pref::ReadEEPROM(const char* namesp, const char* key,  const uint8_t defaultValue){
    uint8_t val;
    Pref::preferences.begin(namesp, true);        //Use only read-mode! 
    val = Pref::preferences.getUChar(key, defaultValue);  
    Pref::preferences.end();
    return val;
}


void Pref::BootHSV(){
  uint8_t lol = 0;
  Pixel::Hue = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyH, lol);
  Pixel::Sat = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyS, lol);
  Pixel::Val = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyV, lol);
  
  //Only set MODE if function is ON.
  /*
  if (Pref::StoreMode == true){
      WebServerSetup::MODE = Pref::ReadEEPROM(Pref::namespaceModeBoot, Pref::keyMODE, lol);
  }else{
    WebServerSetup::MODE = 0; 
  }
  */
  Serial.println("READ rom EEPROM to variables");
}

/*void Pref::BootMODE(){
  uint8_t lol = 0;
  //Only set MODE if function is ON.
  if (Pref::StoreMode == true){
      WebServerSetup::MODE = Pref::ReadEEPROM(Pref::namespaceModeBoot, Pref::keyMODE, lol);
  }else{
    WebServerSetup::MODE = 0; 
  }
  Serial.println("READ rom EEPROM to variables");
}
*/

void Pref::BootIP(){
  uint8_t lol = 0;
  Pixel::StaticIP1 = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyH, lol);
  Pixel::StaticIP2 = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyS, lol);
  Pixel::StaticIP3 = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyV, lol);
  Pixel::StaticIP4 = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyV, lol);
  
  Pixel::Hue = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyH, lol);
  Pixel::Sat = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyS, lol);
  Pixel::Val = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyV, lol);
  
  Pixel::Hue = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyH, lol);
  Pixel::Sat = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyS, lol);
  Pixel::Val = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyV, lol);
  

}