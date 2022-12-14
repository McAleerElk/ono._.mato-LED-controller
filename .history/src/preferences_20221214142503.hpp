#include <Preferences.h>


class Pref{       // The class
  public:             // Access specifier
    static void SaveEEPROM(String);
    static void ReadEEPROM(String);
    static Preferences preferences;
  private:
};