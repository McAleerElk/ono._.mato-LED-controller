#include "artnetStream.hpp"
#include "pixel.hpp"
#include "WebServerSetup.hpp"
//#include "WebServerSetup.hpp"
#include "SD_card.hpp"

#define ARTNET_DEBUG
#define USE_CONFIG

#include <ESPmDNS.h>

int ArtnetStream::countRec; // for counting recording amounts.s.s. just for prototoype
int ArtnetStream::flag_recordedFile = 0;

//timers
uint32_t record_duration=0;

// Enter a MAC address and IP address for your controller below.
// The IP address will be dependent on your local network:

#define UNIVERSE_SIZE 170 //my setup is 170 leds per universe no matter if the last universe is not full.

ArtnetESP32 ArtnetStream::artnet;

void ArtnetStream::displayfunction()
{
  if (ArtnetStream::artnet.frameslues%100==0)
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   Pixel::display();
}

void ArtnetStream::setup() {
  Serial.println("GOT HERE 1");
  ArtnetStream::artnet.setFrameCallback(&displayfunction); //set the function that will be called back a frame has been received
  ArtnetStream::artnet.setframeRecordCallback(&recordfunction); //this is not mandatory
  ArtnetStream::artnet.setreadFromSDCallback(&afterSDread); //show FASTLED stuff
  Serial.println("GOT HERE 2");
  uint8_t* leds = Pixel::getHandle();
  Serial.println("GOT HERE 3");
  ArtnetStream::artnet.setLedsBuffer(leds); //set the buffer to put the frame once a frame has been received
  Serial.println("GOT HERE 4");
  ArtnetStream::artnet.begin(NUM_LEDS,UNIVERSE_SIZE); //configure artnet
  Serial.println("GOT HERE 5");
}

void ArtnetStream::loop() {
    if (WebServerSetup::eth_connected == true){
      ArtnetStream::artnet.readFrame(); //ask to read a full frame
    }
}

void ArtnetStream::startrecord(){
    SD_card::myFile=SD_MMC.open("/filename",FILE_WRITE);
    //artnet.setLedsBuffer((uint8_t*)leds); //set the buffer to put the frame once a frame has been received this is mandatory
    if(SD_card::sd_card_present){
    artnet.startArtnetrecord(SD_card::myFile);
    }else{
      Serial.print("NO SD CARD INSERTED");
      delay(5000); 
    }
}

void ArtnetStream::endrecord(){
    artnet.stopArtnetRecord();
}

void ArtnetStream::record(){
  artnet.readFrameRecord();
}
/*
void ArtnetStream::record(){
  if (!ArtnetStream::flag_recordedFile){
    //Just The Test // Write to function
    if (countRec < 400){
        ArtnetStream::artnet.readFrameRecord();
        countRec++;
    }if (countRec > 400){
      ArtnetStream::artnet.stopArtnetRecord();
      ArtnetStream::flag_recordedFile= true;
      Serial.print("Recording Done");
    }
  }
  //myFile.close();   // important?  Doesn't seem like it!!
}
*/

void ArtnetStream::playback(){
  if (!ArtnetStream::artnet.readNextFrameAndWait(SD_card::myFile))
  {
    record_duration=millis()-record_duration;
    SD_card::myFile.seek(0);
    Serial.printf("duration %ld \n",record_duration);
    record_duration=millis();
  }
}

void ArtnetStream::recordfunction()
{
  if (ArtnetStream::artnet.frameslues%100==0)
  //int counter = millis();
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   //FastLED.show(); //if the array is really big I would not put any FastLED.show() because it takes time
}

void ArtnetStream::afterSDread()
{
FastLED.show();
//Serial.println("Fastled show from SD");
}