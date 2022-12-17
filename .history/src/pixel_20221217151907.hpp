#include "FastLED.h"

//The following has to be adapted to your specifications
#define LED_WIDTH 140
#define LED_HEIGHT 6
#define NUM_LEDS LED_WIDTH*LED_HEIGHT

class Pixel {         // The class
  public:             // Access specifier
    static uint8_t * getHandle(void);
    static void setup(void);
    static void display(void);

    //Called in OFF mode
    static void blackout(void);

    //Currently called in DMX mode
    static void blueout(void);

    //To be used in standalone mode
    static void HSV(int Hue, int Sat, int Val);

    static int Hue; //Hue 
    static int Sat; //Saturation
    static int Val; //Value


    static typedef struct HSVstruct
    {
      int H;
      int S;
      float V;
    };
};
