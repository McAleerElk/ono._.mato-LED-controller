
//#include <Arduino.h>

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5

#include "pixel.hpp"
#include "artnetStream.hpp"
#include "WebServerSetup.hpp"
#include "preferences.hpp"

//Libs
#include <WebServer.h>  // standard library
//#include <FastLED.h>

//Header files
#include <SD_card.hpp>

int ServerState = 2;  // 0 = softAP //1 = wifi //Etherne = off
int modeState = 0; 

//
uint32_t record_duration2=0;
File myFile;

//Timers
uint32_t MODEdebug = 0; // Milliseconds. run through state machine once a second to print 

/*********** Function declaration ***********/
void stateMachine();

void setup() {
  Serial.begin(115200);
  delay(500);
  WebServerSetup::setup_wireless(ServerState);  //Serverstate:   0 = AP, 1 = WiFi, 2 = off
  SD_card::setup_SD_MMC();
  WebServerSetup::setup_pins();  
  Pixel::setup();
  ArtnetStream::setup();
  //disableCore0WDT(); //related to artnet ?? No I think actually webserver

  Pref::Boot();   // 



}

void loop() {
  WebServerSetup::HandleClient();     // keeps webserver alive
  stateMachine(); 
}

void stateMachine(){
switch (WebServerSetup::MODE) {
    case 0:
      {
        //Serial.println("CASE 0"); //Off¨
        //Pixel::blackout();
        Pixel::clearLEDS();
        break;
      }
    case 1:
      {
        //Serial.println("CASE 1"); //Art
        ArtnetStream::loop();
        break;
      }
    case 2:
      {
        //DMX
        Pixel::blueout();
        break;
      }
   case 3:
      {
        //Standalone 
        Pixel::HSV(); // Uses global variables Hue Sat Val -- Not Ideal
        break;
      }  
   case 4:
      {
        //Playback
        ArtnetStream::playback();
        break;
      } 
   case 5:
      {
        //Record
        ArtnetStream::record();
        break;
      }  
    } 

    if ((millis() - MODEdebug) >= 1000) 
    {
      MODEdebug = millis();
      Serial.print("CASE: "+ WebServerSetup::MODE);
      //Print from preferences: 
      uint8_t lol = 0;
      lol = Pref::ReadEEPROM(Pref::namespaceHSV, Pref::keyH, lol);
      Serial.print("Const char* read, lol = ");
      Serial.println(lol);
    }
  }
