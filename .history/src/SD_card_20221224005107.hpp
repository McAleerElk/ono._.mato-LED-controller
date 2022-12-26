
#include "FS.h"
#include "SD_MMC.h"

//SD card is wired in MMC configuration. (not SPI) This saves pins, but has a slower read/write speed
//SD card uses pins: 2, 14 and 15. See PIN overview excel file

class SD_card {       // The class
  public:             // Access specifier
    static void setup_SD_MMC();
    static bool sd_card_present;
    static File myFile;
  private:
};