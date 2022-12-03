//Libraries
#include <ArtnetWifi.h>
#include <WiFiUdp.h>
#include <FastLED.h>

//Header files
#include <artnet_task.h>
#include <WebServerSetup.h> 


// Artnet
ArtnetWifi artnet;
//bool ArtnetWifiBool;  //if wifi is On or Not

// LED Strip
const int numLeds = 200*4; // Change if your setup has more or less LED's
const int ledsPerStrip = numLeds /4;
const int numberOfChannels = numLeds * 3; // Total number of DMX channels you want to receive (1 led = 3 channels)
#define DATA_PIN1 5 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN2 12 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN3 13 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN4 16 //The data pin that the WS2812 strips are connected to.
CRGB leds[numLeds];

const int startUniverse = 0;
bool sendFrame = 1;
int previousDataLength = 0;

//declare functions before use
void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data);

void artnet_setup(void)
{
  //Artnet setup
  artnet.begin();

  //FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, numLeds);   
  FastLED.addLeds<WS2811, DATA_PIN1, GRB>((CRGB*)leds, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN2, GRB>((CRGB*)leds, ledsPerStrip, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN3, GRB>((CRGB*)leds, ledsPerStrip*2, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN4, GRB>((CRGB*)leds, ledsPerStrip*3, ledsPerStrip);

  //JustTheTest();  // Blink all LED's blue during setup as means of debugging

  // onDmxFrame will execute every time a packet is received by the ESP32
  artnet.setArtDmxCallback(onDmxFrame);
}

void artnet_loop(void)
{
  if (ArtnetWifiBool==true)
    {
    artnet.read();
    }
  // Now turn the LED off, then pause
  if (ArtnetWifiBool==false){}
  /*
    {
      for(int i=0;i<numLeds;i++){
      leds[i] = CRGB::Black;
      FastLED.show(); 
      }
  }*/
}

/*
void Art()
{  
  if (ArtnetWifiBool==true)
    {
    artnet.read();
    }
  // Now turn the LED off, then pause
  /*
  if (ArtnetWifiBool==false)
    {
      for(int i=0;i<numLeds;i++){
      leds[i] = CRGB::Black;
      FastLED.show(); 
      }
    } 
}// end of code
*/

void JustTheTest()
{
  for(int i=0;i<numLeds;i++){
    leds[i] = CRGB::Blue;
  }
  FastLED.show();
  delay(500);
  // Now turn the LED off, then pause
  for(int i=0;i<numLeds;i++){
    leds[i] = CRGB::Black;
  }
  FastLED.show();  
}


void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data)
{
  sendFrame = 1;
  // set brightness of the whole strip 
  if (universe == 15)
  {
    FastLED.setBrightness(  100 ); //data[0]);
  }
  // read universe and put into the right part of the display buffer
  for (int i = 0; i < length / 3; i++)
  {
    int led = i + (universe - startUniverse) * (previousDataLength / 3);
    if (led < numLeds)
    {
      leds[led] = CRGB(data[i * 3], data[i * 3 + 1], data[i * 3 + 2]);
    }
  }
  previousDataLength = length;     
  FastLED.show();
}
