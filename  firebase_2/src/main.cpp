#include <Arduino.h>
#include "WiFi.h"
#include "WiFiClient.h"
#include <MQTT.h>
#include <HTTPClient.h>

#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#define API_KEY "your api key"
#define DATABASE_URL "your url"
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

int erdem = 82;
int mali = 1;
WiFiClient wifi_istemci;
MQTTClient mqtt_istemci;

void baglan(){
  while(!mqtt_istemci.connect("Grup16_Erdem", "deneme12345", "your password")){
    Serial.print(".");
    delay(250);
  };
  Serial.println("\nProjeye bağlandı");
}


//----------------------------------------------
const char* ssid = "your ssid";
const char* password = "your password";


void setup() {
  Serial.begin(115200);
  delay(300);

  WiFi.mode(WIFI_STA);      // istasyon modunda başla, erişim noktasına bağlanma modu
  WiFi.begin(ssid, password);  // wifi a baglanma
  while(WiFi.isConnected()==false)
  {
    Serial.print("X");
    delay(200);
  }
  Serial.print("\nCep telefonunda Alinan IP adresi: ");
  Serial.println(WiFi.localIP());

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  if(Firebase.signUp(&config, &auth, "", ""))
    Serial.println("Firebase login");

  config.token_status_callback = tokenStatusCallback;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  Serial.println("Hazır");

  mqtt_istemci.begin("", wifi_istemci);
}
//-------------------------------------
void loop() {
  
  while(!Firebase.RTDB.getFloat(&fbdo, "Sifre_Grup16")) delay(1000);
  float pass = fbdo.floatData();
  Serial.println(pass);

  float y = pass * (erdem - mali);

  mqtt_istemci.loop();
  delay(10);

  if(!mqtt_istemci.connected()){
    baglan();
  };
  delay(2000);
  mqtt_istemci.publish("/Grup16", String(y));
}