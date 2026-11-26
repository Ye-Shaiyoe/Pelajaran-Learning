#include <ArduinoJson.h>
#include <Firebase.h>
#include "rahasia.h"
#include <DHT.h>

Firebase fb(REFERENCE_URL);
DHT dht(DHTPIN,DHTTYPE);

void setup() {
  Serial.begin(115200);
  internet();
  dht.begin();
  //membuat doc json
  JsonDocument doc_led;
  doc_led["led_red"] = 0;
  doc_led["led_green"] = 0;
  doc_led["led_blue"] = 0;
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  String output;
  doc_led.shrinkToFit();
  serializeJson(doc_led, output); // teknik resialisasi(pengemasan)

  fb.setJson("LED", output);
  
}

void loop() {
  delay(1000);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (!isnan(temp) && !isnan(hum)) {
    kirim_dht(temp, hum);
  }
  baca_led();
}

void baca_led() {
  String raw;
  int status = fb.getJson("LED", raw);   // hasil masuk ke raw

  if (status != 200) {                   // biasanya 200 = sukses
    Serial.print("Gagal ambil LED, status: ");
    Serial.println(status);
    return;
  }

  JsonDocument doc_led;
  DeserializationError err = deserializeJson(doc_led, raw);
  if (err) {
    Serial.print("Gagal parse LED: ");
    Serial.println(err.c_str());
    return;
  }

  digitalWrite(LED_RED,   doc_led["led_red"]   | 0);
  digitalWrite(LED_GREEN, doc_led["led_green"] | 0);
  digitalWrite(LED_BLUE,  doc_led["led_blue"]  | 0);
}

void internet() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  
  WiFi.disconnect();
    delay(1000);

    Serial.println();
    Serial.println();
    Serial.print("Connecting to: ");
    Serial.println(WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        Serial.print("-");
        delay(500);
    }

    Serial.println();
    Serial.println("WiFi Connected");
    Serial.println();
}
void kirim_dht(float temp, float hum) {
  //membuat doc json
  JsonDocument doc_dht;
  doc_dht["tempterature"] = temp;
  doc_dht["humidity"] = hum;

  String output;
  doc_dht.shrinkToFit();
  serializeJson(doc_dht, output); // teknik resialisasi(pengemasan)

  fb.setJson("DHT", output);
}
