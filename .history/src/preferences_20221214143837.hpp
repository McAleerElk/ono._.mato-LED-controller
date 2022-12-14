#include <Preferences.h>

class Pref{       // The class
  public:             // Access specifier
    static void SaveEEPROM(String);
    static void ReadEEPROM(const char* ,const char* ,int);
    static Preferences preferences;
  private:
};