#include "artnetStream.hpp"
#include "pixel.hpp"
#include "WebServerSetup.hpp"
//#include "WebServerSetup.hpp"
#include "SD_card.hpp"

//#define ARTNET_DEBUG
//#define USE_CONFIG

#include <ESPmDNS.h>
#include <ArtnetESP32.h>

bool ArtnetStream::recordedFile = false;

//timers
uint32_t record_duration=0;



// Enter a MAC address and IP address for your controller below.
// The IP address will be dependent on your local network:

#define UNIVERSE_SIZE 170 //my setup is 170 leds per universe no matter if the last universe is not full.

ArtnetESP32 artnet;

void ArtnetStream::displayfunction()
{
  if (artnet.frameslues%100==0)
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   Pixel::display();
}

void ArtnetStream::setup() {

  artnet.setFrameCallback(&displayfunction); //set the function that will be called back a frame has been received
  artnet.setframeRecordCallback(&recordfunction); //this is not mandatory
  artnet.setreadFromSDCallback(&afterSDread); //show FASTLED stuff

  uint8_t* leds = Pixel::getHandle();
  artnet.setLedsBuffer(leds); //set the buffer to put the frame once a frame has been received

  artnet.begin(NUM_LEDS,UNIVERSE_SIZE); //configure artnet
}

void ArtnetStream::loop() {
    if (WebServerSetup::eth_connected == true){
      artnet.readFrame(); //ask to read a full frame
    }
}


void ArtnetStream::record(){
  if (!ArtnetStream::recordedFile){
    SD_card::myFile=SD_MMC.open("/filename",FILE_WRITE);
    if(SD_card::sd_card_present)
    {  
      artnet.startArtnetrecord(SD_card::myFile);
    }       
    //Just The Test // Write to function
    int countRec = 0;
    while (countRec < 400){
    artnet.readFrameRecord();
    countRec++;
    }
    artnet.stopArtnetRecord();
    ArtnetStream::recordedFile= true;
    Serial.print("Recording Done");
  }
  //myFile.close();   // important?  Doesn't seem like it!!
}

void ArtnetStream::playback(){

    
  if(SD_card::sd_card_present)
  {
    if (!artnet.readNextFrameAndWait(SD_card::myFile))
    {
      record_duration=millis()-record_duration;
      SD_card::myFile.seek(0);
      Serial.printf("duration %ld \n",record_duration);
      record_duration=millis();
    }
  }
  //myFile.close();   // important?  Doesn't seem like it!!
}

void ArtnetStream::recordfunction()
{
  if (artnet.frameslues%100==0)
  //int counter = millis();
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   Serial.print("Recording");
   //FastLED.show(); //if the array is really big I would not put any FastLED.show() because it takes time
}

void ArtnetStream::afterSDread()
{
FastLED.show();
  Serial.println("Fastled show from SD");
}
