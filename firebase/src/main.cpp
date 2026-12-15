#include <Arduino.h>
#include "WiFi.h"
#include "WiFiClient.h"
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"
#include <MQTT.h>

#define API_KEY "your api key"
#define DATABASE_URL "your url"
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

//----------------------------------------------
const char* ssid = "your ssid";
const char* password = "your password";

int x;
float y;
WiFiClient wifi_istemci;
MQTTClient mqtt_istemci;

void baglan()
{
  while (mqtt_istemci.connect("Grup16_Erdem", "c205-motor", "your password") == false)
  {
    Serial.print(".");
    delay(250);
 
  }

  Serial.println("Projeye baglandiniz");
  mqtt_istemci.subscribe("C205/Grup16/motor");
}

void msj_geldi(String &konu, String &gelen_veri)
{
  x = gelen_veri.toInt();
  float y_normal = gelen_veri.toFloat();
   y = sqrt(y_normal);
}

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

  mqtt_istemci.begin("c205-motor.cloud.shiftr.io", wifi_istemci);
  mqtt_istemci.onMessage(msj_geldi);

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  if(Firebase.signUp(&config, &auth, "", ""))
    Serial.println("Firebase login");

  config.token_status_callback = tokenStatusCallback; 
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  Serial.println("Hazır");
}
//-------------------------------------
void loop() {

  mqtt_istemci.loop();
    delay(10);

    if (mqtt_istemci.connected() == false)
      baglan();

  Firebase.RTDB.setInt(&fbdo, "/grup16/gelensayi", x);
  Firebase.RTDB.setFloat(&fbdo, "/grup16/sonuc", y);
  delay(2000);
}