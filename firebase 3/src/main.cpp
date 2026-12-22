#include <Arduino.h>
#include "WiFi.h"
#include "WiFiClient.h"
#include <HTTPClient.h>

#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#define API_KEY "your api key"
#define DATABASE_URL "your url"
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

WiFiClient wifi_istemci;

//----------------------------------------------
const char* ssid = "your ssid";
const char* password = "your password";

float ip_last_f;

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

  HTTPClient http;
  http.begin("http://checkip.dyndns.org/");
  int http_code = http.GET();

  if(http_code == HTTP_CODE_OK){
    String payload = http.getString();
    Serial.println("Resp:");
    Serial.println(payload);
    int start_index = payload.lastIndexOf(".")+1;
    int end_index = payload.indexOf("<", start_index);
    String ip_last = payload.substring(start_index, end_index);
    Serial.println("IP Last: " + ip_last);
    ip_last_f = ip_last.toFloat();
    Serial.println(ip_last_f);
  } else {
    Serial.println("IP Failed to get");
    Serial.println(http_code);
  }

}
//-------------------------------------
int erdem = 82;
int mali = 1;
void loop() {
  if (Firebase.ready()) {
    if (Firebase.RTDB.getFloat(&fbdo, "Sifre_Grup16")) {
      float pass = fbdo.floatData();
      float y = pass * ip_last_f;

      String sonuc = String(pass) + "-" + String(y) + "-" + String(ip_last_f);
      Serial.println(sonuc);

      // Aynı düğümü bozmamak için farklı bir yola yazıyoruz
      if (Firebase.RTDB.setString(&fbdo, "Sonuc_Grup16", sonuc)) {
        Serial.println("Firebase'e yazildi.");
      } else {
        Serial.println("Yazma hatasi: " + fbdo.errorReason());
      }
    } else {
      Serial.println("Okuma hatasi: " + fbdo.errorReason());
    }
  }
  delay(2000);
}