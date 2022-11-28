#include "sd_card.h"

//SD card is wired in MMC configuration. (not SPI) Be mindful of the technique used. Might otherwise give rise to problems (SD.h, for instance)
//The below libraries function - at least to some degree with hpwit 

#include "FS.h"
#include "SD_MMC.h"
//#define DEBUG

bool sd_card_present=false;

sd_card::sd_card() {}

void sd_card::setupSD_MMC{
    //Initializing SD-card for potential operations (also currently as a mean to try out this git thing thing)
    if(!SD_MMC.begin()){
        #ifdef DEBUG
        Serial.println("Card Mount Failed");
        #endif 
        sd_card_present=false;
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
            sd_card_present=false;
        }
        else
        {
            #ifdef DEBUG
            Serial.println("SD card attached of type: ");
            #endif
            Serial.println(cardType);
            sd_card_present=true;
        }
    }
}
