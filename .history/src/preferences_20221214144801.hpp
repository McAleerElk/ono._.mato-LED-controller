#include <Preferences.h>


const char width = "width";
const char height = "width";


class Pref{       // The class
  public:             // Access specifier
    static void SaveEEPROM(String);
    static void ReadEEPROM(const char* ,const char* ,int);
    static Preferences preferences;
  private:
    /*static const char width = "width";
    static const char heighth";*/

};