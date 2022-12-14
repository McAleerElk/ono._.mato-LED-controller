
#include "FS.h"
#include "SD_MMC.h"


class sd_card {       // The class
  public:             // Access specifier

    static void setup_SD_MMC();

  private:
    static void displayfunction(void);
    static bool sd_card_present;
    static File myFile;

};