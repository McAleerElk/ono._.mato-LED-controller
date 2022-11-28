#include "artnet_task.h"


#include <ArtnetESP32.h>

#include "FastLED.h"
FASTLED_USING_NAMESPACE

//The following has to be adapted to your specifications
 #define LED_WIDTH 8
 #define LED_HEIGHT 8
 #define NUM_LEDS LED_WIDTH*LED_HEIGHT
#define UNIVERSE_SIZE 170 //my setup is 170 leds per universe no matter if the last universe is not full.
// CRGB leds[NUM_LEDS];

CRGB leds[NUM_LEDS];
ArtnetESP32 artnet;

/*
#define NUM_LEDS        16
#define LEDS_PER_OUT    NUM_LEDS/4
#define LED_TYPE   WS2811
#define COLOR_ORDER   GRB
#define DATA_PIN        5
//#define CLK_PIN       4
#define VOLTS          12
#define MAX_MA       4000
*/
// CRGBArray<NUM_LEDS> leds;



void displayfunction()
{
  if (artnet.frameslues%100==0)
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   FastLED.show();
}


void artnet_setup() {

 Serial.begin(115200);
  
   WiFi.mode(WIFI_STA);

  Serial.printf("Connecting ");
  //WiFi.begin("CasaRoyal", "SpecialDelivery6");
  //WiFi.begin("Waoo4920_4H44","hnpp4498");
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
    // FastLED.addLeds<NEOPIXEL, 12>(leds, NUM_LEDS);
    //FastLED.setMaxPowerInVoltsAndMilliamps( VOLTS, MAX_MA);
    /*    FastLED.addLeds<LED_TYPE,5,COLOR_ORDER>(leds, LEDS_PER_OUT).setCorrection(TypicalLEDStrip);
    FastLED.addLeds<LED_TYPE,12,COLOR_ORDER>(leds, LEDS_PER_OUT, LEDS_PER_OUT).setCorrection(TypicalLEDStrip);
    FastLED.addLeds<LED_TYPE,16,COLOR_ORDER>(leds, LEDS_PER_OUT * 2, LEDS_PER_OUT).setCorrection(TypicalLEDStrip);
    FastLED.addLeds<LED_TYPE,17,COLOR_ORDER>(leds, LEDS_PER_OUT * 3, LEDS_PER_OUT).setCorrection(TypicalLEDStrip);
    */
  FastLED.addLeds<NEOPIXEL, 5>(leds, NUM_LEDS/2);  // Niels muligvis er det disse LED-definitioner du må bruge 
  FastLED.addLeds<NEOPIXEL, 12>(leds, NUM_LEDS/2);

  artnet.setFrameCallback(&displayfunction); //set the function that will be called back a frame has been received
  artnet.setLedsBuffer((uint8_t*)leds); //set the buffer to put the frame once a frame has been received
  artnet.begin(NUM_LEDS,UNIVERSE_SIZE); //configure artnet

}

void artnet_loop() {

  int countloop1 = 1;
  while (countloop1 < 300){
      artnet.readFrame(); //ask to read a full frame
      countloop1++;
  }
  Serial.print("freeze 2 sec");
  delay(2000);
}
