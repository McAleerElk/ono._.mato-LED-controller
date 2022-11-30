//#include <ArtnetWifi.h>
void artnet_setup(void);
void artnet_loop(void);
void Art();
void JustTheTest();
void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data);

extern ArtnetWifi artnet;
