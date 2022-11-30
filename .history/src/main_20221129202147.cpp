#include <Arduino.h>

#include "artnet_task.h"
#include "config.h"
#include "dmx.h"
// #include "led.h"
#include "sd_card.h"

#define LED 33

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  // led_setup();
  delay(5000);
  artnet_setup();

  digitalWrite(LED, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  // led_loop();
  artnet_loop();
}