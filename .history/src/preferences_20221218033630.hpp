#include <Preferences.h>

/*
NOTE
ESP32 Save Data Permanently using Preferences Library article at Random Nerd tutorials

Find expalantion on how to clear eeprom namespaces - Preferences.h cannot do this for you

*/

class Pref{       // The class
  public:             // Access specifier
    static Preferences preferences;

    //Fucntions
    static void Boot(); 
    static void SaveEEPROM(const char* ,const char* ,unsigned char);
    static uint8_t ReadEEPROM(const char* ,const char*, const uint8_t );
    
    //Global varaibles
    static bool StoreMode; 
      
    //namespace 
    static const char* namespaceHSV ;
    static const char* keyH;  // uses glo var Hue 
    static const char* keyS;  // uses glo var Sat 
    static const char* keyV;  // uses glo var Val 

    //namespace 
    static const char* namespaceModeBoot ;
    static const char* keyMODE;// uses glo var MODE 

    // NOTE: currently EEPROM is rewritten for EVERY 
    // change. Ideally, this is changed to a seperate  
    // button command in the websever. 

  private:
    /*static const char width = "width";
    static const char heighth";*/

};

/*   NAMESPACES TOPOLOGY
HSVsave {
  H: "Hue"
  S: "Sat"
  V: "Val"
}

ModeBoot {
  MODE: "boolean"

*/