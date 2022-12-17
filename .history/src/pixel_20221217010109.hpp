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
    static void blackout(void);
    static void blueout(void);
};
