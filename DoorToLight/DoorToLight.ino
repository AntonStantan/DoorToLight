#include <WiFi.h>
#include <HTTPClient.h>
#include "pitches.h"
#include "secrets.h"

int melody[] = {
  NOTE_B4, NOTE_B5, NOTE_FS5, NOTE_DS5,
  NOTE_B5, NOTE_FS5, NOTE_DS5, NOTE_C5,
  NOTE_C6, NOTE_G6, NOTE_E6, NOTE_C6, NOTE_G6, NOTE_E6,
  
  NOTE_B4, NOTE_B5, NOTE_FS5, NOTE_DS5, NOTE_B5,
  NOTE_FS5, NOTE_DS5, NOTE_DS5, NOTE_E5, NOTE_F5,
  NOTE_F5, NOTE_FS5, NOTE_G5, NOTE_G5, NOTE_GS5, NOTE_A5, NOTE_B5
};

int noteDurations[] = {
  16, 16, 16, 16,
  32, 16, 8, 16,
  16, 16, 16, 32, 16, 8,
  
  16, 16, 16, 16, 32,
  16, 8, 32, 32, 32,
  32, 32, 32, 32, 32, 16, 8
};
int totalNotes = sizeof(melody) / sizeof(melody[0]);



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

    for (int thisNote = 0; thisNote < totalNotes; thisNote++) {
        int noteDuration = 2000 / noteDurations[thisNote];
        tone(25, melody[thisNote], noteDuration);

        int pauseBetweenNotes = noteDuration * 1.30;
        delay(pauseBetweenNotes);
        noTone(25);
    }
    light = true;
  }

  else if (reed_switch == LOW && light == true) {
    Serial.println("Turning Light OFF");
    setLightState(false);
    light = false;
  }
  delay(500);

}
