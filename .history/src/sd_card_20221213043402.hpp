
#include "FS.h"
#include "SD_MMC.h"


class SD_card {       // The class
  public:             // Access specifier

    static void setup_SD_MMC();

  private:
    static bool sd_card_present;
    static File myFile;
    
};