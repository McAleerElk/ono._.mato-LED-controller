#include <Preferences.h>



class Pref{       // The class
  public:             // Access specifier
    static Preferences preferences;
    static void SaveEEPROM(const char* ,const char* ,int);
    static void ReadEEPROM(const char* ,const char* ,int);
    
    static const char* nameLedConfig;
    static const char* keyWidth;
    static const char* keyHeight;
  private:
    /*static const char width = "width";
    static const char heighth";*/

};