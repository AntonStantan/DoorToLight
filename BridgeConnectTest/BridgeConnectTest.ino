#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "UPCA1FEA8C";
const char* password = "???Strong123Password!!!";
const String hueBridgeIP = "192.168.0.97";
const String hueUsername = "Ie0riKuwojR1XaGXcqXGuZYAw8kFz9TaXPTecEt6";
const String RoomID = "1";

bool light = false;

//connect to Wifi
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
}

void setLightState(bool state) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://" + hueBridgeIP + "/api/" + hueUsername + "/groups/" + RoomID + "/action";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    String payload = state ? "{\"on\":true}" : "{\"on\":false}"; //AI sagt: one-liner statt if-check oder f-string
    int httpResponseCode = http.PUT(payload);
    if (httpResponseCode > 0) { //response code 200-->> success
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else { //response code -1 -->> error
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }
    http.end(); // Free resources
  } else {
    Serial.println("WiFi Disconnected");
  }
}

void setup() {
  Serial.begin(921600);
  Serial.println("hello");
  initWiFi();
  Serial.print("RRSI: ");
  Serial.println(WiFi.RSSI()); //strength of Wifi signal
  // setup for the reed-switch pin
  pinMode(4, INPUT_PULLUP);

}

void loop() {
  int reed_switch = digitalRead(4);

  if (reed_switch == HIGH && light == false) {
    Serial.println("Turning Light ON");
    setLightState(true);
    light = true;
  }

  else if (reed_switch == LOW && light == true) {
    Serial.println("Turning Light OFF");
    setLightState(false);
    light = false;
  }
  delay(1000);

}
