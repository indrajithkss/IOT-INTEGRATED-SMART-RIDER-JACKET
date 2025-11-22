#define BLYNK_TEMPLATE_ID           "TMPL3_009CPAy"
#define BLYNK_TEMPLATE_NAME         "Fall Detector"
#define BLYNK_AUTH_TOKEN            "LyyugxRSp1L4wJV2oxAo3XDf196Cz3xj"

char ssid[] = "INDRAJITHK5";
char pass[] = "indru123";

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <TinyGPSPlus.h>

#define SDA_PIN 21
#define SCL_PIN 22

HardwareSerial GPSSerial(2);
TinyGPSPlus gps;
BlynkTimer timer;

float ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0, lux = 0;
float gyroX_zero = 0, gyroY_zero = 0, gyroZ_zero = 0;
bool gyroCalibrated = false;
bool fallDetected = false;
unsigned long fallTime = 0;

// V10 BUTTON → FULL RESTART (100% WORKING)
BLYNK_WRITE(V10) {
  if (param.asInt() == 1) {
    Serial.println(F("\n\nRESTART BUTTON PRESSED → REBOOTING IN 1 SECOND...\n"));
    Blynk.virtualWrite(V10, 0);
    delay(1000);
    ESP.restart();
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("\n\nFALL DETECTOR V12 STARTING..."));

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);
  GPSSerial.begin(9600, SERIAL_8N1, 16, 17);

  WiFi.begin(ssid, pass);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(" OK");

  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();
  Serial.print("Blynk");
  while (!Blynk.connected()) { delay(500); Serial.print("."); }
  Serial.println(" OK");

  initMPU6050();
  initBH1750();
  calibrateGyro();                    // Now only 6 seconds!

  timer.setInterval(800L, sendDataToBlynk);
  timer.setInterval(70L,  checkFallSpike);

  Blynk.virtualWrite(V3, 0);
  Blynk.virtualWrite(V6, "Ready");
  fallDetected = false;

  Serial.println(F("\nSYSTEM READY IN ~10 SECONDS TOTAL!"));
  Serial.println(F("Press V10 anytime to restart + recalibrate\n"));
}

void loop() {
  Blynk.run();
  timer.run();
  while (GPSSerial.available() > 0) gps.encode(GPSSerial.read());
  readMPU6050();
  readBH1750();

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1500) {
    lastPrint = millis();
    float total = abs(gx) + abs(gy) + abs(gz);
    int dark = map(constrain(lux, 0, 500), 0, 500, 100, 0);
    Serial.printf("Lux:%.1f Dark:%d GPS:%s Gyro:%.2f Fall:%s\n",
                  lux, dark, gps.location.isValid()?"YES":"NO", total, fallDetected?"YES":"NO");
  }
}

// 6-SECOND FAST CALIBRATION (300 samples × 20ms = 6 seconds)
void calibrateGyro() {
  Serial.print(F("\nCALIBRATING GYRO (6 sec) – KEEP PERFECTLY STILL "));
  float sumX = 0, sumY = 0, sumZ = 0;
  int samples = 0;

  for (int i = 0; i < 300; i++) {           // 300 × 20ms = 6 seconds
    readMPU6050();
    sumX += gx; sumY += gy; sumZ += gz;
    samples++;
    delay(20);
    if (i % 75 == 0) Serial.print(".");     // Print dot every 1.5 sec
  }

  gyroX_zero = sumX / samples;
  gyroY_zero = sumY / samples;
  gyroZ_zero = sumZ / samples;
  gyroCalibrated = true;

  Serial.println(F(" DONE! GYRO READY\n"));
}

// Rest of functions (unchanged, rock-solid)
void sendDataToBlynk() {
  Blynk.virtualWrite(V2, lux);
  Blynk.virtualWrite(V7, map(constrain(lux, 0, 500), 0, 500, 100, 0));
  if (gps.location.isValid()) {
    Blynk.virtualWrite(V4, gps.location.lat(), 6);
    Blynk.virtualWrite(V5, gps.location.lng(), 6);
  }
}

void checkFallSpike() {
  if (!gyroCalibrated) return;
  static float lastTotal = 0;
  float total = abs(gx) + abs(gy) + abs(gz);
  float spike = total - lastTotal;

  if (spike > 35.0 && !fallDetected) {
    fallDetected = true; fallTime = millis();
    Blynk.virtualWrite(V3, 1);
    String link = gps.location.isValid()
      ? "https://maps.google.com/?q=" + String(gps.location.lat(),6) + "," + String(gps.location.lng(),6)
      : "GPS acquiring...";
    Blynk.virtualWrite(V6, link);
    Blynk.logEvent("fall_detected", "FALL DETECTED! " + link);
    Serial.println(F("\nFALL DETECTED!\n"));
  }

  if (fallDetected && millis() - fallTime > 4000 && total < 12.0) {
    fallDetected = false;
    Blynk.virtualWrite(V3, 0);
  }
  lastTotal = total;
}

void readMPU6050() {
  Wire.beginTransmission(0x68); Wire.write(0x3B);
  if (Wire.endTransmission(false) || Wire.requestFrom(0x68, 14) < 14) return;
  int16_t r[7];
  for (int i = 0; i < 7; i++) r[i] = Wire.read() << 8 | Wire.read();
  ax = r[0]/16384.0; ay = r[1]/16384.0; az = r[2]/16384.0;
  float rawGX = r[4]/131.0, rawGY = r[5]/131.0, rawGZ = r[6]/131.0;
  gx = gyroCalibrated ? rawGX - gyroX_zero : rawGX;
  gy = gyroCalibrated ? rawGY - gyroY_zero : rawGY;
  gz = gyroCalibrated ? rawGZ - gyroZ_zero : rawGZ;
}

void initMPU6050() { writeI2C(0x68, 0x6B, 0x00); delay(100); }
void initBH1750() {
  Wire.beginTransmission(0x23); Wire.write(0x01); Wire.endTransmission(); delay(10);
  Wire.beginTransmission(0x23); Wire.write(0x10); Wire.endTransmission(); delay(100);
}
void readBH1750() {
  lux = 0;
  Wire.requestFrom(0x23, 2);
  if (Wire.available() >= 2) lux = (Wire.read() << 8 | Wire.read()) / 1.2;
}
bool writeI2C(uint8_t a, uint8_t r, uint8_t v) {
  Wire.beginTransmission(a); Wire.write(r); Wire.write(v);
  return Wire.endTransmission() == 0;
}
