#include "pixel.hpp"
#include "WebServerSetup.hpp"

FASTLED_USING_NAMESPACE

CRGB leds[NUM_LEDS];

int Pixel::Hue;
int Pixel::Sat;
int Pixel::Val;


uint8_t * Pixel::getHandle(void){
    //return getLedsPointer((uint8_t*) leds);
    return (uint8_t*) leds;
}

void Pixel::setup(void){
    FastLED.addLeds<WS2811, 4, GRB>((CRGB*)leds, LED_WIDTH);
    FastLED.addLeds<WS2811, 12, GRB>((CRGB*)leds, LED_WIDTH, LED_WIDTH);
    FastLED.addLeds<WS2811, 13, GRB>((CRGB*)leds, LED_WIDTH*2, LED_WIDTH);
    FastLED.addLeds<WS2811, 16, GRB>((CRGB*)leds, LED_WIDTH*3, LED_WIDTH);
    FastLED.addLeds<WS2811, 32, GRB>((CRGB*)leds, LED_WIDTH*4, LED_WIDTH);
    FastLED.addLeds<WS2811, 33, GRB>((CRGB*)leds, LED_WIDTH*5, LED_WIDTH);
}

void Pixel::display(void){
    FastLED.show();
}

void Pixel::blackout()
{
    FastLED.clear();
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    FastLED.clear();
}

void Pixel::blueout()
{
    FastLED.clear();
    fill_solid(leds, NUM_LEDS, CRGB::Blue);
    FastLED.show();
    FastLED.clear();
}

void Pixel::HSV()
{
    
    FastLED.clear();
    CHSV color = CHSV(WebServerSetup::doc["H"], WebServerSetup::doc["S"], WebServerSetup::doc["V"]);  //CHSV color = CHSV(Pixel::Hue, Pixel::Sat, Pixel::Val);
    fill_solid(leds, NUM_LEDS, color);
    FastLED.show();
    FastLED.clear();
}



// If I can make doc globally available, I could simply index that and bypass global variables
/*
void Pixel::HSV()
{
    
    FastLED.clear();
    CHSV color = CHSV(doc["H"], doc["S"], doc["V"]);
    fill_solid(leds, NUM_LEDS, color);
    FastLED.show();
    FastLED.clear();
}
*/