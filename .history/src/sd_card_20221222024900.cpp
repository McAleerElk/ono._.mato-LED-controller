#include "sd_card.hpp"

File SD_card::myFile;

#define DEBUG
//SD card is wired in MMC configuration. (not SPI) Be mindful of the technique used. Might otherwise give rise to problems (SD.h, for instance)
//The below libraries function - at least to some degree with hpwit 

bool SD_card::sd_card_present=false;

void SD_card::setup_SD_MMC(){
    
    //Initializing SD-card for potential operations (also currently as a mean to try out this git thing thing)
    if(!SD_MMC.begin()){
        #ifdef DEBUG
        Serial.println("Card Mount Failed");
        #endif DEBUG
        SD_card::sd_card_present=false;
    }
    else
    {
        #ifdef DEBUG
        Serial.print("SD_MMC.begin() = true");
        #endif DEBUG
        uint8_t cardType = SD_MMC.cardType();
        if(cardType == CARD_NONE){
            #ifdef DEBUG    
            Serial.println("No SD card attached");
            #endif DEBUG
            SD_card::sd_card_present=false;
        }
        else
        {
            #ifdef DEBUG
            Serial.println("SD card attached of type: ");
            Serial.print(cardType);
            Serial.println();
            #endif DEBUG
            
            SD_card::sd_card_present=true;
        }
    }
}

