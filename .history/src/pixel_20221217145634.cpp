#include "pixel.hpp"

FASTLED_USING_NAMESPACE

CRGB leds[NUM_LEDS];

int HSVarray [3]= {};
int Hue = 0;
int Sat = 0;
int Val = 0;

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

void Pixel::HSV(int Hue,int Sat,int Val)
{
    FastLED.clear();
    CHSV color = CHSV(Hue, Sat, Val);
    fill_solid(leds, NUM_LEDS, color);
    FastLED.show();
    FastLED.clear();
}
