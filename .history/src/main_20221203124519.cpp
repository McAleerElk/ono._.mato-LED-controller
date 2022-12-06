#include <ArtnetESP32.h>

#include "FastLED.h"
FASTLED_USING_NAMESPACE

//The following has to be adapted to your specifications

// LED Strip
const int numLeds = 1000*4; // Change if your setup has more or less LED's
const int ledsPerStrip = numLeds /4;
const int numberOfChannels = numLeds * 3; // Total number of DMX channels you want to receive (1 led = 3 channels)
#define DATA_PIN1 5 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN2 12 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN3 13 //The data pin that the WS2812 strips are connected to.
#define DATA_PIN4 16 //The data pin that the WS2812 strips are connected to.
CRGB leds[numLeds];
#define UNIVERSE_SIZE 170

const int startUniverse = 0;
bool sendFrame = 1;
int previousDataLength = 0;

/*
#define LED_WIDTH 8
#define LED_HEIGHT 8
#define NUM_LEDS LED_WIDTH*LED_HEIGHT
#define UNIVERSE_SIZE 64 //my setup is 170 leds per universe no matter if the last universe is not full.
CRGB leds[NUM_LEDS];

*/
ArtnetESP32 artnet;


void displayfunction()
{
  if (artnet.frameslues%100==0)
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   FastLED.show();
}


void setup() {
 Serial.begin(115200);
   WiFi.mode(WIFI_STA);

    Serial.printf("Connecting ");
     WiFi.begin("TP-Link_44FD","88713748");  

    while (WiFi.status() != WL_CONNECTED) {
      Serial.println(WiFi.status());

        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi connected.");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());

//set up your FastLED to your configuration ps: the more pins the better
    //FastLED.addLeds<NEOPIXEL, 5>(leds, NUM_LEDS);

  FastLED.addLeds<WS2811, DATA_PIN1, GRB>((CRGB*)leds, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN2, GRB>((CRGB*)leds, ledsPerStrip, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN3, GRB>((CRGB*)leds, ledsPerStrip*2, ledsPerStrip);
  FastLED.addLeds<WS2811, DATA_PIN4, GRB>((CRGB*)leds, ledsPerStrip*3, ledsPerStrip);

    artnet.setFrameCallback(&displayfunction); //set the function that will be called back a frame has been received
    artnet.setLedsBuffer((uint8_t*)leds); //set the buffer to put the frame once a frame has been received
    artnet.begin(numLeds,UNIVERSE_SIZE); //configure artnet
}

void loop() {
    artnet.readFrame(); //ask to read a full frame
}