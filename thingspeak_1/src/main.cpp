#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>
#include <MQTT.h>

const char* ssid = "your ssid";
const char* password = "your password";

WiFiClient wifi_istemci;
WiFiClient wifi_istemci2;
MQTTClient mqtt_istemci;

unsigned long kanal_numarasi = 3198718;
//const char *yazma_api_key = "your api key";
const char *okuma_api_key = "your api key";

int no1 = 1082;
int no2 = 1001;

void baglan(){
  while(!mqtt_istemci.connect("Grup16_Erdem", "deneme12345", "your password")){
    Serial.print(".");
    delay(250);
  };
  Serial.println("\nProjeye bağlandı");
   mqtt_istemci.subscribe("Grup16");
}



void setup() {
  Serial.begin(115200); 
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(200);
  };

  Serial.println("Local IP:" + WiFi.localIP().toString());
  ThingSpeak.begin(wifi_istemci);
  mqtt_istemci.begin("deneme12345.cloud.shiftr.io", wifi_istemci2);
}

void loop() {


/*int x_donen = ThingSpeak.writeField(kanal_numarasi, 1, deger, yazma_api_key);
if( x_donen==200)
  Serial.println("Kanala yazma basarili"); 
else 
  Serial.println("Yazma basarisiz");*/
mqtt_istemci.loop();
delay(10);

if(!mqtt_istemci.connected()){
  baglan();
 }

int deger = ThingSpeak.readIntField(kanal_numarasi, 1, okuma_api_key);
float sonuc = ((float)deger * no1) / no2;
mqtt_istemci.publish("Grup16", String(sonuc));
};