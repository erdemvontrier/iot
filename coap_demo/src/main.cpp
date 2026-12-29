#include <Arduino.h>
#include "WiFi.h"
#include "WiFiClient.h"
#include <coap-simple.h>
//----------------------------------------------
const char* SSID="your ssid";
const char* sifre="your password";

WiFiClient wifi_istemci;

WiFiUDP Udp;
Coap coap(Udp);
IPAddress sunucuIP("ip address");

//----------------------------------------------

void cevap_fn(CoapPacket &packet, IPAddress ip, int port){
  char p[packet.payloadlen + 1];
  memcpy(p, packet.payload, packet.payloadlen);
  p[packet.payloadlen] = '\0';
  Serial.print("Alinan veri: ");
  Serial.println(p);
}

void setup() {
  Serial.begin(115200);
  delay(300);

  WiFi.mode(WIFI_STA);      // istasyon modunda başla, erişim noktasına bağlanma modu
  WiFi.begin(SSID, sifre);  // wifi a baglanma
  while(WiFi.isConnected()==false)
  {
    Serial.print("X");
    delay(200);
  }
  Serial.print("\nCep telefonunda Alinan IP adresi: ");
  Serial.println(WiFi.localIP());

  coap.response(cevap_fn);
  coap.start();
}
//-------------------------------------
void loop() {
  coap.get(sunucuIP, COAP_DEFAULT_PORT, "sicaklik");
  delay(1000);
  coap.loop();
}