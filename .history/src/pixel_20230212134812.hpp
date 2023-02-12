#include "FastLED.h"

//The following has to be adapted to your specifications
#define LED_WIDTH  64*4             // WIDTH is the amount of LEDS per output
#define LED_HEIGHT 1            //    HEIGHT is the length of each output     
                                //REMEMBER TO CORRECTLY CHANGE FASTLED DEFINITIONS based on this
#define NUM_LEDS LED_WIDTH*LED_HEIGHT

class Pixel {         // The class
  public:             // Access specifier
    static uint8_t * getHandle(void);
    static void setup(void);
    static void display(void);

    //for reconfiguring leds
    static void clearLEDS();
    static int StartUni;
    static int TotalLedAmount;
    static int S;
    /**********************/

    //Called in OFF modeAA3
    static void blackout(void);

    //Currently called in DMX mode
    static void blueout(void);  

    //To be used in standalone HSV mode
    static void HSV();
    static unsigned char Hue; //Hue 
    static unsigned char Sat; //Saturation
    static unsigned char Val; //Value   // value between 0 and 255
};