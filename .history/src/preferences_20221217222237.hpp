#include <Preferences.h>

/*
NOTE
ESP32 Save Data Permanently using Preferences Library article at Random Nerd tutorials

Find expalantion on how to clear eeprom namespaces - Preferences.h cannot do this for you

*/

class Pref{       // The class
  public:             // Access specifier
    static Preferences preferences;
    static void SaveEEPROM(const char* ,const char* ,int);
    static void ReadEEPROM(const char* ,const char* ,int);
    
    static const char* namespace_Test;
    static const char* keyTest1;
    static const char* keyTest2;
    static const char* keyTest3;

  private:
    /*static const char width = "width";
    static const char heighth";*/

};