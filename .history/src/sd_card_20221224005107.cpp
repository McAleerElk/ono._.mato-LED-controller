#include "sd_card.hpp"

//SD card is wired in MMC configuration. (not SPI) This saves pins, but has a slower read/write speed
//SD card uses pins: 2, 14 and 15. See PIN overview excel file

File SD_card::myFile;

#define DEBUG

bool SD_card::sd_card_present=false;

void SD_card::setup_SD_MMC(){
    
    //Initializing SD-card for potential operations (also currently as a mean to try out this git thing thing)
    if(!SD_MMC.begin()){
        #ifdef DEBUG
        Serial.println("Card Mount Failed");
        #endif 
        SD_card::sd_card_present=false;
    }
    else
    {
        #ifdef DEBUG
        Serial.print("SD_MMC.begin() = true");
        #endif 
        uint8_t cardType = SD_MMC.cardType();
        if(cardType == CARD_NONE){
            #ifdef DEBUG    
            Serial.println("No SD card attached");
            #endif
            SD_card::sd_card_present=false;
        }
        else
        {
            #ifdef DEBUG
            Serial.print("SD card attached of type: ");
            Serial.print(cardType);
            Serial.println();
            #endif
            
            SD_card::sd_card_present=true;
        }
    }
}

