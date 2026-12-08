#include <Arduino.h>
#include "WiFi.h"
#include "WiFiClient.h"
#include <WiFiUdp.h>
#include <coap-simple.h>
//----------------------------------------------
const char *SSID = "your ssid";
const char *sifre = "your password";

WiFiClient wifi_istemci;
WiFiUDP udp;
Coap coap(udp);
//----------------------------------------------
void sicaklik_fonk(CoapPacket &packet, IPAddress ip, int port)
{   
  Serial.println("Sicaklik istendi. ");
  int temp = random(18,35);
  String temp_metin = String(temp);
  coap.sendResponse(ip, port, packet.messageid, temp_metin.c_str(), temp_metin.length(), COAP_CONTENT, COAP_TEXT_PLAIN, packet.token, packet.tokenlen);
  Serial.println("Sicaklik gonderildi.");
}

//----------------------------------------------

void setup()
{
  Serial.begin(115200);
  delay(300);

  WiFi.mode(WIFI_STA);     // istasyon modunda başla, erişim noktasına bağlanma modu
  WiFi.begin(SSID, sifre); // wifi a baglanma
  while (WiFi.isConnected() == false)
  {
    Serial.print("X");
    delay(200);
  }
  Serial.print("Modemden Alinan IP adresi: ");
  Serial.println(WiFi.localIP());

  coap.server(sicaklik_fonk, "sicaklik");
  coap.start();
}
//-------------------------------------
void loop()
{
    delay(1000);
    coap.loop();
}