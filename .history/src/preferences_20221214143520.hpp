#include <Preferences.h>

class Pref{       // The class
  public:             // Access specifier
    static void SaveEEPROM(String);
    static void ReadEEPROM(String,String,int);
    static Preferences preferences;
  private:
};