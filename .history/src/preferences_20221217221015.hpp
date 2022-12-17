#include <Preferences.h>



class Pref{       // The class
  public:             // Access specifier
    static Preferences preferences;
    static void SaveEEPROM(const char* ,const char* ,int);
    static void ReadEEPROM(const char* ,const char* ,int);
    
    static const char* namespace_Test;
    static const char* keyTest1;
    static const char* keyTest2;
    static const char* keyTest3;

    s
  private:
    /*static const char width = "width";
    static const char heighth";*/

};