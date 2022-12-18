#include <Preferences.h>

/*
NOTE
ESP32 Save Data Permanently using Preferences Library article at Random Nerd tutorials

Find expalantion on how to clear eeprom namespaces - Preferences.h cannot do this for you

*/

class Pref{       // The class
  public:             // Access specifier
    static Preferences preferences;
    static void SaveEEPROM(const char* ,const char* ,unsigned char);
    static void ReadEEPROM(const char* ,const char*,     const char*);
    
    //namespace 
    static const char* namespaceHSV ;
    static const char* keyH;
    static const char* keyS;
    static const char* keyV;

    //namespace 
    static const char* namespaceModeBoot ;
    static const char* ModeBoot;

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

HSVsave {
  H: "Hue"
  S: "Sat"
  V: "Val"
}



*/