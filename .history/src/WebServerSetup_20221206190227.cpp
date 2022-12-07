//Webserver
#include <WiFi.h>       // standard library
#include <WebServer.h>  // standard library
#include "SuperMon.h"   // .h file that stores html page code


//Header files
#include <WebServerSetup.h>
#include <artnet_task.h>
#include <sd_card.h>

//#define LOCAL_SSID "Apple Network da6ff7"
//#define LOCAL_PASS "jeanie18"
//#define LOCAL_SSID "McA"
//#define LOCAL_PASS "kodeneret"

#define LOCAL_SSID "TP-Link_44FD"
#define LOCAL_PASS "88713748"
// once  you are read to go live these settings are what you client will connect to
#define AP_SSID "Hackspot" //   "Hackstage <•> HackSpot"
#define AP_PASS "023456789"

// start your defines for pins for sensors, outputs etc.
#define PIN_LED 33     //On board LED

// variables to store measure data and sensor states
int BitsA0 = 0, BitsA1 = 0;
float VoltsA0 = 0, VoltsA1 = 0;
int FanSpeed = 0;
bool LED0 = false; 
bool ArtnetWifiBool;
uint32_t SensorUpdate = 0;
int FanRPM = 0;

//signal intensity variable
signed int rssi;

//SSID name sent to webserver
const char* SSID_forXML; 

// the XML array size needs to be bigger that your maximum expected size. 2048 is way too big for this example
char XML[2048];

// just some buffer holder for char operations
char buf[32];

// variable for the IP reported when you connect to your homes intranet (during debug mode)
IPAddress Actual_IP;

// definitions of your desired intranet created by the ESP32
IPAddress PageIP(192, 168, 1, 1);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress ip; 

// gotta create a server
WebServer server(80);

void pinInit(){
    // turn off led
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED0);
}
// Dette kode er bevaret som brugbart eksempel vi kan bruge senere
// function managed by an .on method to handle slider actions on the web page
// this example will get the passed string called VALUE and conver to a pwm value
// and control the fan speed

void UpdateSlider() {
  String t_state = server.arg("VALUE");
  // conver the string sent from the web page to an int
  FanSpeed = t_state.toInt();
  Serial.print("UpdateSlider"); Serial.println(FanSpeed);
  // now set the PWM duty cycle
  ledcWrite(0, FanSpeed);

  // YOU MUST SEND SOMETHING BACK TO THE WEB PAGE--BASICALLY TO KEEP IT LIVE
  // option 1: send no information back, but at least keep the page live
  // server.send(200, "text/plain", ""); //Send web page
  // option 2: send something back immediately, maybe a pass/fail indication, maybe a measured value
  // here is how you send data back immediately and NOT through the general XML page update code
  FanRPM = map(FanSpeed, 0, 255, 0, 2400);
  strcpy(buf, "");             // i avoid strings at all caost, hence all the code to start with "" in the buffer and build a
  sprintf(buf, "%d", FanRPM);  // %d is signed interger
  sprintf(buf, buf);
  // now send it back
  server.send(200, "text/plain", buf); //Send web page
}

void ProcessButton_0() {
  LED0 = !LED0;
  digitalWrite(PIN_LED, LED0);
  //Serial.print("Button 0 "); Serial.println(LED0);  
    if (LED0) {
    server.send(200, "text/plain", "1"); //Send web page
    }
    else {
    server.send(200, "text/plain", "0"); //Send web page
    }
}

// same notion for processing button_1
void ProcessButton_1() {
  // just a simple way to toggle a LED on/off. Much better ways to do this
  Serial.println("Button 1 press");
  ArtnetWifiBool = !ArtnetWifiBool;
  Serial.print("Button 1 "); Serial.println(LED0);
  server.send(200, "text/plain", ""); //Send web page
}

// code to send the main web page
// PAGE_MAIN is a large char defined in SuperMon.h
void SendWebsite() {
  Serial.println("sending web page");
  server.send(200, "text/html", PAGE_MAIN);
}

void SendXML() {
  // Serial.println("sending xml");
  strcpy(XML, "<?xml version = '1.0'?>\n<Data>\n");
  sprintf(buf, "<IP0>%d</IP0>\n", Actual_IP[0]);
  strcat(XML, buf);
  sprintf(buf, "<IP1>%d</IP1>\n", Actual_IP[1]);
  strcat(XML, buf);
  sprintf(buf, "<IP2>%d</IP2>\n", Actual_IP[2]);
  strcat(XML, buf);
  sprintf(buf, "<IP3>%d</IP3>\n", Actual_IP[3]);
  strcat(XML, buf);
  sprintf(buf, "<SSID>%s</SSID>\n", SSID_forXML); 
  strcat(XML, buf);
  sprintf(buf, "<RSSI>%d</RSSI>\n", rssi);
  strcat(XML, buf);

  // send V
  sprintf(buf, "<V0>%d.%d</V0>\n", (int) (VoltsA0), abs((int) (VoltsA0 * 10)  - ((int) (VoltsA0) * 10)));
  strcat(XML, buf);

  // send b
  sprintf(buf, "<B1>%d</B1>\n", BitsA1);
  strcat(XML, buf);
  // send Volts1
  sprintf(buf, "<V1>%d.%d</V1>\n", (int) (VoltsA1), abs((int) (VoltsA1 * 10)  - ((int) (VoltsA1) * 10)));
  strcat(XML, buf);

  // show led0 status
  if (LED0) {
    strcat(XML, "<LED>1</LED>\n");
  }
  else {
    strcat(XML, "<LED>0</LED>\n");
  }

  if (ArtnetWifiBool) {
    strcat(XML, "<SWITCH>1</SWITCH>\n");
  }
  else {
    strcat(XML, "<SWITCH>0</SWITCH>\n");
  }

  strcat(XML, "</Data>\n");

  Serial.println(XML);   //print the XML code to the serial monitor 
  // Adjustment: use some text editor to get the size then pad and adjust char XML[2048]; above
  server.send(200, "text/xml", XML);
}

// I think I got this code from the wifi example
void printWifiStatus() {

  // print the SSID of the  network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your WiFi shield's IP address:
  ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
  // print where to go in a browser:
  Serial.print("Open http://");
  Serial.println(ip);
}

//functions
int APorWIFI (int state) {
  // if you have this #define USE_INTRANET,  you will connect to your home intranet, again makes debugging easier
  if (state == 1){
    Serial.println("starting server on WiFi");
    SSID_forXML = LOCAL_SSID; 
    WiFi.disconnect();
    WiFi.begin(LOCAL_SSID, LOCAL_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
  }
  Serial.print("IP address: "); Serial.println(WiFi.localIP());
  Actual_IP = WiFi.localIP();
  state = 1;
  }

  if (state == 0){
    Serial.println("starting server as Acces Point");
      SSID_forXML = AP_SSID; 
      WiFi.disconnect(); 
      WiFi.softAP(AP_SSID, AP_PASS);
      delay(100);
      WiFi.softAPConfig(PageIP, gateway, subnet);
      delay(100);
      Actual_IP = WiFi.softAPIP();
      Serial.print("IP address: "); Serial.println(Actual_IP);
      state = 0;
  }
  
  //printWifiStatus();
  // these calls will handle data coming back from your web page
  // this one is a page request, upon ESP getting / string the web page will be sent
  server.on("/", SendWebsite);

  // upon esp getting /XML string, ESP will build and send the XML, this is how we refresh
  // just parts of the web page
  server.on("/xml", SendXML);

  // upon ESP getting /UPDATE_SLIDER string, ESP will execute the UpdateSlider function
  // same notion for the following .on calls
  // add as many as you need to process incoming strings from your web page
  // as you can imagine you will need to code some javascript in your web page to send such strings
  // this process will be documented in the SuperMon.h web page code
  server.on("/UPDATE_SLIDER", UpdateSlider);
  server.on("/BUTTON_0", ProcessButton_0);
  server.on("/BUTTON_1", ProcessButton_1);
  //server.on("/IP", updateIP);

  // finally begin the server
  server.begin();
  return state;
}


 void getRSSI(){
    if ((millis() - SensorUpdate) >= 50) {
    SensorUpdate = millis();
    rssi = WiFi.RSSI();   //Læser signalstyrke, som sendes til webserver
  }
 }

 void HandleClient(){
  server.handleClient();
 }

