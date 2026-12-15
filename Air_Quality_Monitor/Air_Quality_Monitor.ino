#define BLYNK_TEMPLATE_ID "ใส่_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Air Quality Monitor"
#define BLYNK_AUTH_TOKEN "ใส่_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// --------------------
// WiFi
// --------------------
char ssid[] = "PSUWIT WIFI";
char pass[] = "";

// --------------------
// กำหนดขาอุปกรณ์
// --------------------
#define DHTPIN 4
#define DHTTYPE DHT22

#define MQ135_AO 34

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// --------------------
// เกณฑ์ทดลอง MQ135
// ปรับตามค่าที่สอบเทียบจริง
// --------------------
const int AIR_GOOD = 1200;
const int AIR_MEDIUM = 2200;

// --------------------
// อ่านและส่งข้อมูล
// --------------------
void sendSensorData() {

  // อ่าน DHT22
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // ตรวจสอบเซนเซอร์ DHT22
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT22 Error!");
    Blynk.virtualWrite(V4, "DHT22 Error");
    return;
  }

  // อ่านค่า MQ135 จากขา AO
  int airValue = analogRead(MQ135_AO);

  // ประเมินคุณภาพอากาศเบื้องต้น
  String airStatus;

  if (airValue < AIR_GOOD) {
    airStatus = "Good";
  }
  else if (airValue < AIR_MEDIUM) {
    airStatus = "Moderate";
  }
  else {
    airStatus = "Poor";
  }

  // ส่งข้อมูลไป Blynk
  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, airValue);
  Blynk.virtualWrite(V3, airStatus);
  Blynk.virtualWrite(V4, "Sensor Working");

  // แสดงผล Serial Monitor
  Serial.println("====================");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("MQ135 ADC: ");
  Serial.println(airValue);

  Serial.print("Air Quality: ");
  Serial.println(airStatus);
}

// --------------------
// Setup
// --------------------
void setup() {

  Serial.begin(115200);

  // เริ่มต้นเซนเซอร์
  dht.begin();

  // ตั้งค่าการอ่าน ADC
  analogReadResolution(12);
  analogSetPinAttenuation(MQ135_AO, ADC_11db);

  // เชื่อมต่อ WiFi และ Blynk
  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  // ส่งข้อมูลทุก 2 วินาที
  timer.setInterval(2000L, sendSensorData);
}

// --------------------
// Loop
// --------------------
void loop() {

  Blynk.run();
  timer.run();
}
