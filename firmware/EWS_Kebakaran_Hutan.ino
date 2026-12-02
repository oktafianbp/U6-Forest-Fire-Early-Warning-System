/*
  =========================================================================
  Sistem EWS (Early Warning System) Kebakaran Hutan
  -------------------------------------------------------------------------
  Tugas Akhir - Sistem Mitigasi Bencana
  Muhammad Daffa Aqil   (21524008)
  Oktafian Bayu Prakosa (21524065)

  Deskripsi:
  Sistem mendeteksi tanda-tanda awal kebakaran hutan menggunakan 3 sensor:
    - Flame Sensor  -> mendeteksi keberadaan api (radiasi inframerah)
    - DHT11         -> memantau suhu & kelembaban udara
    - MQ-135        -> mendeteksi gas berbahaya (CO/CO2)
  Data diproses oleh ESP32, ditampilkan di OLED, dan memicu LED + buzzer
  sebagai peringatan lokal. (Integrasi IoT/Blynk dapat ditambahkan di
  bagian TODO di bawah.)

  PERBAIKAN dari draft sebelumnya:
  1. Menambahkan #include <Adafruit_GFX.h> (wajib untuk Adafruit_SSD1306).
  2. Memperbaiki display.begin(...) - konstanta SSD1306_BLACK tidak valid,
     diganti dengan SSD1306_SWITCHCAPVCC (mode power OLED yang benar).
  3. Menambahkan reset eksplisit buzzer (noTone) saat kondisi normal agar
     tidak ada nada yang "menggantung" dari tone() sebelumnya.
  4. Menambahkan komentar kalibrasi ambang batas (threshold) supaya lebih
     mudah disesuaikan dengan kondisi lingkungan nyata.
  5. Merapikan penamaan variabel & urutan kode agar konsisten.
  =========================================================================
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

// ---------------------- Pin definitions ----------------------
#define FIRE_SENSOR_PIN        34   // Flame sensor analog out (input only pin / VP)
#define TEMP_SENSOR_PIN         13  // DHT11 data pin
#define GAS_SENSOR_ANALOG_PIN   32  // MQ-135 analog out

#define LED1_PIN   2   // Hijau  - kondisi normal
#define LED2_PIN   4   // Kuning - 1 kondisi abnormal (waspada)
#define LED3_PIN  15   // Merah  - 2 kondisi abnormal (bahaya)
#define BUZZER_PIN 23

// ---------------------- OLED display configuration ----------------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET   -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------------------- DHT sensor configuration ----------------------
#define DHT_TYPE DHT11
DHT dht(TEMP_SENSOR_PIN, DHT_TYPE);

// ---------------------- Threshold values (kalibrasi sesuai kondisi lapangan) ----------------------
const int   FIRE_THRESHOLD = 2000;  // Nilai analog flame sensor: LEBIH KECIL berarti api terdeteksi
const int   GAS_THRESHOLD  = 1800;  // Nilai analog MQ-135: LEBIH BESAR berarti gas berbahaya tinggi
const float TEMP_THRESHOLD = 30.0;  // Suhu (°C): LEBIH BESAR/SAMA DENGAN berarti suhu tinggi

const unsigned long UPDATE_INTERVAL = 500; // ms, interval pembacaan sensor & update tampilan

void setup() {
  Serial.begin(9600);

  pinMode(FIRE_SENSOR_PIN, INPUT);
  pinMode(GAS_SENSOR_ANALOG_PIN, INPUT);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Inisialisasi OLED (alamat I2C umum: 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;); // Berhenti di sini jika OLED gagal diinisialisasi
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();

  // Inisialisasi sensor DHT11
  dht.begin();
}

void loop() {
  // ---------------- Baca sensor ----------------
  int   fireSensorValue     = analogRead(FIRE_SENSOR_PIN);
  int   gasSensorAnalogValue = analogRead(GAS_SENSOR_ANALOG_PIN);
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return; // Lewati siklus ini, coba lagi di loop berikutnya
  }

  // ---------------- Logika deteksi ----------------
  bool fireDetected = fireSensorValue < FIRE_THRESHOLD; // nilai rendah = api terdeteksi
  bool gasHigh       = gasSensorAnalogValue > GAS_THRESHOLD;
  bool tempHigh      = temperature >= TEMP_THRESHOLD;

  // ---------------- Debug via Serial Monitor ----------------
  Serial.print("Fire Sensor Value: "); Serial.println(fireSensorValue);
  Serial.print("Fire Detected: ");     Serial.println(fireDetected ? "YES" : "NO");
  Serial.print("Gas Value: ");         Serial.println(gasSensorAnalogValue);
  Serial.print("Gas High: ");          Serial.println(gasHigh ? "YES" : "NO");
  Serial.print("Temp: ");              Serial.println(temperature);
  Serial.print("Humidity: ");          Serial.println(humidity);

  // ---------------- Tampilkan ke OLED ----------------
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Temp: ");  display.print(temperature); display.println(" C");
  display.print("Hum : ");  display.print(humidity);    display.println(" %");
  display.print("Gas : ");  display.print(gasSensorAnalogValue);
  display.print(" ");       display.println(gasHigh ? "HIGH" : "LOW");
  display.print("Fire: ");  display.print(fireSensorValue);
  display.print(" ");       display.println(fireDetected ? "YES" : "NO");
  display.display();

  // ---------------- Logika LED & Buzzer ----------------
  if (!tempHigh && !gasHigh && !fireDetected) {
    // Kondisi normal
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, LOW);
    digitalWrite(LED3_PIN, LOW);
    noTone(BUZZER_PIN);
  } else {
    int abnormalCount = tempHigh + gasHigh + fireDetected;

    if (abnormalCount == 1) {
      // Satu kondisi abnormal -> waspada
      digitalWrite(LED1_PIN, LOW);
      digitalWrite(LED2_PIN, HIGH);
      digitalWrite(LED3_PIN, LOW);
      tone(BUZZER_PIN, 1000, 200); // Bunyi pendek
    } else if (abnormalCount == 2) {
      // Dua kondisi abnormal -> bahaya
      digitalWrite(LED1_PIN, LOW);
      digitalWrite(LED2_PIN, LOW);
      digitalWrite(LED3_PIN, HIGH);
      tone(BUZZER_PIN, 1000, 500); // Bunyi lebih panjang
    } else {
      // Tiga kondisi abnormal -> kebakaran terkonfirmasi, alarm penuh
      for (int i = 0; i < 5; i++) {
        digitalWrite(LED1_PIN, HIGH);
        digitalWrite(LED2_PIN, HIGH);
        digitalWrite(LED3_PIN, HIGH);
        tone(BUZZER_PIN, 1000);
        delay(200);
        digitalWrite(LED1_PIN, LOW);
        digitalWrite(LED2_PIN, LOW);
        digitalWrite(LED3_PIN, LOW);
        noTone(BUZZER_PIN);
        delay(200);
      }
    }
  }

  // TODO: Kirim data ke platform IoT (misal Blynk) di sini,
  // contoh: Blynk.virtualWrite(V0, temperature); dst.

  delay(UPDATE_INTERVAL);
}
