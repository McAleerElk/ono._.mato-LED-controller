#include <ArtnetESP32.h>
class ArtnetStream {       // The class
  public:             // Access specifier
    static void setup(void);
    static void loop(void);
    static bool recordedFile; 
    static void record(void);
    static void playback();
    static ArtnetESP32 artnet;
    static int countRec;
   
  private:
    static void displayfunction(void);
    static void recordfunction(void);
    static void afterSDread(void);
    
};