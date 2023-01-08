#include <ArtnetESP32.h>
class ArtnetStream {       // The class
  public:             // Access specifier
    static void setup(void);
    static void loop(void);
    static int flag_recordedFile; // 0 = no file, 1 = file,  2 means file has just been recorded and must be ended
    static void record(void);
    static void playback();
    static ArtnetESP32 artnet;
    static int countRec;
   static void startrecord();
   static void endrecord();
  private:
    static void displayfunction(void);
    static void recordfunction(void);
    static void afterSDread(void);
    
};