#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

// ===== PIN FLEX SENSOR =====
int flexPin[5] = {34, 35, 32, 33, 25}; // ESP32 ADC
int flexValue[5];

// ===== THRESHOLD (SESUIKAN HASIL KALIBRASI) =====
int LURUS = 1800;
int BENGKOK = 2600;

// ===== SETUP =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 GAGAL TERDETEKSI!");
  } else {
    Serial.println("MPU6050 TERHUBUNG");
  }

  Serial.println("SMART GLOVE AKTIF");
  Serial.println("------------------");
}

// ===== LOOP =====
void loop() {

  bacaFlex();

  if (gestureHalo()) {
    tampilkan("Halo, saya penyandang tuna rungu");
  }
  else if (gestureTolong()) {
    tampilkan("Tolong bantu saya");
  }
  else if (gestureSaya()) {
    tampilkan("Saya");
  }
  else if (gestureButuhBantuan()) {
    tampilkan("Saya butuh bantuan");
  }
  else if (gestureTerimaKasih()) {
    tampilkan("Terima kasih");
  }
  else if (gestureLapar()) {
    tampilkan("Saya lapar");
  }
  else if (gestureHaus()) {
    tampilkan("Saya haus");
  }
  else if (gestureDarurat()) {
    tampilkan("Saya butuh bantuan segera");
  }

  delay(600);
}

// ================== FUNGSI ==================

void bacaFlex() {
  for (int i = 0; i < 5; i++) {
    flexValue[i] = analogRead(flexPin[i]);
  }
}

void tampilkan(String pesan) {
  Serial.println("Pesan: " + pesan);
}

// ===== DETEKSI GESTURE =====

// Semua jari lurus
bool gestureHalo() {
  for (int i = 0; i < 5; i++) {
    if (flexValue[i] > LURUS) return false;
  }
  return true;
}

// Semua jari bengkok
bool gestureTolong() {
  for (int i = 0; i < 5; i++) {
    if (flexValue[i] < BENGKOK) return false;
  }
  return true;
}

// Telunjuk lurus
bool gestureSaya() {
  return flexValue[1] < LURUS &&
         flexValue[0] > BENGKOK &&
         flexValue[2] > BENGKOK &&
         flexValue[3] > BENGKOK &&
         flexValue[4] > BENGKOK;
}

// Telunjuk + tengah lurus
bool gestureButuhBantuan() {
  return flexValue[1] < LURUS &&
         flexValue[2] < LURUS &&
         flexValue[0] > BENGKOK;
}

// Jempol lurus
bool gestureTerimaKasih() {
  return flexValue[0] < LURUS &&
         flexValue[1] > BENGKOK &&
         flexValue[2] > BENGKOK;
}

// Jari tengah lurus
bool gestureLapar() {
  return flexValue[2] < LURUS &&
         flexValue[0] > BENGKOK;
}

// Kelingking lurus
bool gestureHaus() {
  return flexValue[4] < LURUS &&
         flexValue[0] > BENGKOK;
}

// Kepalan + gerakan (sementara kepalan)
bool gestureDarurat() {
  return gestureTolong();
}
