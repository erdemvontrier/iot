#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <MQTT.h>

const char *SSID = "your ssid";
const char *password = "your password";

WiFiClient wifi_istemci;
MQTTClient mqtt_istemci;

void baglan()
{
  while (mqtt_istemci.connect("erdem_esp", "iot-2027", "mqtt password") == false)
  {
    Serial.print(".");
    delay(250);
  }
}

  void setup()
  {
    Serial.begin(115200);
    delay(300);
    Serial.println("MQTT Ornegi");
    WiFi.mode(WIFI_STA);        // erişim noktasına bağlanma modu
    WiFi.begin(SSID, password); // wifi'a bağlanma
    while (WiFi.isConnected() == false)
    {
      Serial.print("X");
      delay(50);
    }
    Serial.print("Cep telefonunda alinan IP adresi: ");
    Serial.println(WiFi.localIP());

    mqtt_istemci.begin("mqtt ip", wifi_istemci);
  }

  void loop()
  { 
    mqtt_istemci.loop();
    delay(10);

    if (mqtt_istemci.connected() == false)
      baglan();

    delay(2000);
    mqtt_istemci.publish("ogrenci_no", "student no");
  }

