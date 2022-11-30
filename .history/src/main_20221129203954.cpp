/*
Title: ESP32_WiFi_ART_THREAD_

Date created: 14th of november

Description:
This code outsources the handling of Artnet to CORE 0 while CORE 1 is running the webserver and handles incoming messages. 

Testing: None
Proposals: Test timing between Artnet while running multi-core VERSUS running single core - is there anything gained?

TO DO:
IMPLEMENT DELETION OF TASK IN STEAD OF HAVING STATE MACHINE - CUT POWER INSTEAD OF SENDING PWM TO TURN OFF LED'S

IMPLEMENT UNIVERSAL DELETION / CREATION OF FUNCTIONS AS A FUNCTION ITSELF TO BE CALLED BY LOOP1
*/

#include <Arduino.h>
//Artnet
#include <WiFiUdp.h>
#include <ArtnetWifi.h>
//#include <libdeps/esp32-poe/ArtnetWifi/src/ArtnetWifi.h>
#include <FastLED.h>

//Headers
#include <sd_card.h>
#include <WebServerSetup.h>

// LED Strip
const int numLeds = 64*4; // Change if your setup has more or less LED's
const int ledsPerStrip = numLeds /4;
const int numberOfChannels = numLeds * 3; // Total number of DMX channels you want to receive (1 led = 3 channels)
#define DATA_PIN 12 //The data pin that the WS2812 strips are connected to.
CRGB leds[numLeds];

// Artnet
ArtnetWifi artnet;
const int startUniverse = 0;
bool sendFrame = 1;
int previousDataLength = 0;
int ServerState = 1;  // 0 = access point

void JustTheTest();
void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data);
void Art();

/*
TaskHandle_t Task1;
//Master loop on core 0
void Task1code( void * parameter) {
  for(;;) {
    //Code for task 0 - infinite loop
   // (...)  
    if (ArtnetWifiBool==true){
      artnet.read();
    }
    // Now turn the LED off, then pause
    if (ArtnetWifiBool==false){
      for(int i=0;i<numLeds;i++)
        {
        leds[i] = CRGB::Black;
        }
      FastLED.show();
      }
  }
}
*/

void setup() {

  // standard stuff here
  Serial.begin(115200);
  

  setupSD_MMC();

  pinInit();

  // if your web page or XML are large, you may not get a call back from the web page
  // and the ESP will think something has locked up and reboot the ESP
  // not sure I like this feature, actually I kinda hate it
  // disable watch dog timer 0
  disableCore0WDT();
  // maybe disable watch dog timer 1 if needed
  //  disableCore1WDT();

  APorWIFI(ServerState);  //Serverstate:   0 = AP, 1 = WiFi

  //Artnet setup
  artnet.begin();
  //FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, numLeds);
  FastLED.addLeds<WS2811, 5, GRB>((CRGB*)leds, ledsPerStrip);
  FastLED.addLeds<WS2811, 12, GRB>((CRGB*)leds, ledsPerStrip, ledsPerStrip);
  FastLED.addLeds<WS2811, 13, GRB>((CRGB*)leds, ledsPerStrip*2, ledsPerStrip);
  FastLED.addLeds<WS2811, 16, GRB>((CRGB*)leds, ledsPerStrip*3, ledsPerStrip);
  //Just The Test // Write to function
  JustTheTest();  // Blink all LED's blue during setup as means of debugging
  // onDmxFrame will execute every time a packet is received by the ESP32
  artnet.setArtDmxCallback(onDmxFrame);
  //DNS Stuff for Captive portal. INACTIVE currently
  //dnsServer.start(53, "*", WiFi.softAPIP());  //This starts the DNS server.  The "*" sends any request for port 53 straight to the IP address of the device
  /*
  xTaskCreatePinnedToCore(
      Task1code, // Function to implement the task 
      "Task1", // Name of the task 
      10000,  // Stack size in words 
      NULL,  // Task input parameter 
      0,  // Priority of the task 
      &Task1,  // Task handle. 
      0); // Core where the task should run */
}

void loop() {
  // note that handling the "on" strings from the web page are NOT in the loop
  // that processing is in individual functions all managed by the wifi lib

  getRSSI();
  
  Art();
  HandleClient();
  
  //DNS til captive portal - virker ikke helt endnu.
  //dnsServer.processNextRequest();        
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

void JustTheTest(){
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

void Art(){  
  if (ArtnetWifiBool==true){
    artnet.read();
    }
  // Now turn the LED off, then pause
  if (ArtnetWifiBool==false){
      for(int i=0;i<numLeds;i++){
      leds[i] = CRGB::Black;
      FastLED.show(); 
      }
  } 
}// end of code