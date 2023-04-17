
//#include <Arduino.h>

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5

#include "pixel.hpp"
#include "artnetStream.hpp"
#include "WebServerSetup.hpp"
#include "preferences.hpp"

#include <WebServer.h>  // standard library

#include <SD_card.hpp>

//Timers
uint32_t MODEdebug = 0; // Milliseconds. Print state of state machine once a second

/*********** Function declaration ***********/
void stateMachine();

  
void setup() {
  Serial.begin(115200);
  //delay(2000);                          //Leave time to boot PHY
  //WebServerSetup::setupETH();           //Internet & IP preferences

  WebServerSetup::setup_wireless(1);

  SD_card::setup_SD_MMC();              //SD card
  WebServerSetup::setup_pins();         //Built-In LED pin
  Pixel::setup();                       //FastLED
  ArtnetStream::setup();                //Artnet
  Pref::BootHSV();                      // Load preferences from EEPROM     //turned off
}

void loop() {
  WebServerSetup::HandleClient();     // keeps webserver alive
  stateMachine();                     // Run Statemachine
}

void stateMachine(){
  
switch (WebServerSetup::MODE) {
    case 0:        //Off
      {
        Pixel::blackout();
        break;
      }
    case 1:        //Art
      {
        ArtnetStream::loop();
        break;
      }
    case 2:        //DMX
      {
        Pixel::blueout();           //Placeholder - turn all LEDs blue.
        break;
      }
   case 3:        //Standalone
      {
        Pixel::HSV();               // Uses global variables: Hue Sat Val
        break;
      }  
   case 4:        //Playback 
      {
        ArtnetStream::playback();   
        break;
      } 
   case 5:        //Record
      {
        ArtnetStream::record();
        break;
      }  
    }

    if ((millis() - MODEdebug) >= 1000)       //print MODE once a second for debug purposes. 
    {
      MODEdebug = millis();
      Serial.print("CASE: ");
      Serial.print (WebServerSetup::MODE);
    } 
  }





//************* BUGS **************//
/*

GURU: core 1 panic'ed

error may be related to wrong pixel assignment: Height, Withdh and Fastled.addLEDs. 

FIX: Notes have been added as reminders
*/