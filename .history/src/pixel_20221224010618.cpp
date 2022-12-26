#include "pixel.hpp"


//RGBW
#include "FastLED_RGBW.h"



FASTLED_USING_NAMESPACE


CRGBW leds[NUM_LEDS];
CRGB *ledsRGB = (CRGB *) &leds[0];


//CRGB leds[NUM_LEDS];

//Global HSV variables
unsigned char Pixel::Hue;
unsigned char Pixel::Sat;
unsigned char Pixel::Val;

// ??? Fastled magic
uint8_t * Pixel::getHandle(void){
    //return getLedsPointer((uint8_t*) leds);
    return (uint8_t*) ledsRGB;
}

// DEFINE WIDTH CORRECTLY         // 4 & 13 seem totally safe  .... how about 16? 
void Pixel::setup(void){

    FastLED.addLeds<WS2812B, 4, GRB>(ledsRGB, getRGBWsize(NUM_LEDS));
    
    //FastLED.addLeds<WS2812B, 4, GRB>((CRGB*)ledsRGB, getRGBWsize(NUM_LEDS));
    
    
    //FastLED.addLeds<WS2811, 13, GRB>((CRGB*)leds, LED_WIDTH, LED_WIDTH);
    //FastLED.addLeds<WS2811, 16, GRB>((CRGB*)leds, LED_WIDTH*2, LED_WIDTH);
    //FastLED.addLeds<WS2811, 32, GRB>((CRGB*)leds, LED_WIDTH*3, LED_WIDTH);
    //FastLED.addLeds<WS2811, 33, GRB>((CRGB*)leds, LED_WIDTH*4, LED_WIDTH);       // 12 er en fucking killer x_x
    //FastLED.addLeds<WS2811, 33, GRB>((CRGB*)leds, LED_WIDTH*5, LED_WIDTH);
}
// Notes:
// DEFINE Start WIDTH CORRECTLY - or it will fuck the entire ESP. 
// Inputting FEWER universes than defined, freezes ESP.      

// Using SD card: 4, 13, 16, 32 and 33                      (5 pins total)  
// Not using SD card: 2, 4, 13, 14, 15, 16, 32 and 33       (8 pins total)

// FPS is sketchy above 1000 - 1600 leds generally.....
// DMA implementation may be necessary




//This function is begging of Artnet-Config. Clear prior .addLeds definition and rewrite with new specs
void Pixel::clearLEDS()
{
    //FastLED.clearData ();
}

void Pixel::display(void){
    FastLED.show();
}

void Pixel::blackout()
{
    FastLED.clear();
    fill_solid(ledsRGB, NUM_LEDS, CRGB::Black);
    FastLED.show();
    FastLED.clear();
}

void Pixel::blueout()
{
    FastLED.clear();
    fill_solid(ledsRGB, NUM_LEDS, CRGB::Blue);
    FastLED.show();
    FastLED.clear();
}

void Pixel::HSV()
{
    FastLED.clear();
    CHSV color = CHSV(Pixel::Hue, Pixel::Sat, Pixel::Val);
    fill_solid(ledsRGB, NUM_LEDS, color);
    FastLED.show();
    FastLED.clear();
}


void Pixel::rainbow(){
	static uint8_t hue;
	for(int i = 0; i < NUM_LEDS; i++){
		leds[i] = CHSV((i * 256 / NUM_LEDS) + hue, 255, 255);
	}
	FastLED.show();
	hue++;
}
