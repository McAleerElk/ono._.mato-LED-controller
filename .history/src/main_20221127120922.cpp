#include <Arduino.h>

#include "artnet_task.h"
#include "config.h"
#include "dmx.h"
// #include "led.h"
#include "sd_card.h"

#define LED 33

//Function declarations (before using them in setup or loop)
void JustTheTest();  // This function blinks all LED's blue - as a means to test wiring before you might start to think it's a coding problem
void setupSD_MMC();  //from sd_card.cpp. Initializes SD_MMC card or print

void setup() {
  //setupSD_MMC();
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  // led_setup();
  delay(5000);
  artnet_setup();
  digitalWrite(LED, HIGH);
  JustTheTest();  //Blink all LEDS with fastled
}

void loop() {
  // put your main code here, to run repeatedly:
  // led_loop();
  artnet_loop();
}


void JustTheTest()
{
  Serial.println("Use if it suits your workflow");
  //Needs prior declarations to not cause code errors.

  /*
  int numLeds = 64; 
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
  */
}