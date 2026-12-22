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
IPAddress sunucu_IP_si(); //ip address
int port_no = 5683;
int no1 = 1001;
int no2 = 1082;
int total = no1 + no2;
//----------------------------------------------
void sicaklik_fonk(CoapPacket &packet, IPAddress ip, int port)
{   
  Serial.println("Sicaklik istendi. ");

  String total_metin = String(total);
  coap.sendResponse(ip, port, packet.messageid, total_metin.c_str());
  Serial.println("Sayi gonderildi.");
}
//----------------------------------------------
void cevap_geldi(CoapPacket &packet, IPAddress ip, int port) {
  Serial.println("Gelen sayi degeri: ");

  char p[packet.payloadlen + 1];
  memcpy(p, packet.payload, packet.payloadlen);
  p[packet.payloadlen] = '\0';

  Serial.println(p);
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

  coap.response(cevap_geldi);
  coap.start();
}
//-------------------------------------
void loop()
{
    Serial.println("Veri isteniyor");
    delay(3000);
    coap.get(sunucu_IP_si,port_no, "sayi"); 
    coap.loop();
}
