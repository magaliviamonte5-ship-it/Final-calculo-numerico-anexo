#include <LiquidCrystal.h>
#include <math.h>

LiquidCrystal lcd(7,8,9,10,11,12);

// Pines
#define NTC_PIN A0
#define FUEL_PIN A1
#define TPS_PIN A2
#define BAT_PIN A3
#define HALL_PIN 2

// ----- NTC -----
#define R_FIXED 10000.0
#define BETA 3950.0
#define T0 298.15
#define R0 10000.0

// ----- Divisor batería -----
#define FACTOR 11.0

// ----- Sensor Hall -----
volatile unsigned long tiempoAnterior = 0;
volatile unsigned long periodo = 0;

void detectarPulso() {
  unsigned long tiempoActual = micros();
  periodo = tiempoActual - tiempoAnterior;
  tiempoAnterior = tiempoActual;
}

void setup() {
  lcd.begin(16,2);

  pinMode(HALL_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(HALL_PIN), detectarPulso, FALLING);
}

void loop() {

  // ===== TEMPERATURA =====
  int rawNTC = analogRead(NTC_PIN);
  float voltageNTC = rawNTC * (5.0 / 1023.0);

  float resistance = 0;
  float tempC = 0;

  if(voltageNTC > 0.1) {
    resistance = R_FIXED * (5.0 / voltageNTC - 1.0);
    float tempK = 1.0 / ((1.0/T0) + (1.0/BETA) * log(resistance/R0));
    tempC = tempK - 273.15;
  }

  // ===== COMBUSTIBLE =====
  int rawFuel = analogRead(FUEL_PIN);
  int fuel = map(rawFuel, 0, 1023, 0, 100);

  // ===== TPS =====
  int rawTPS = analogRead(TPS_PIN);
  int tps = map(rawTPS, 0, 1023, 0, 100);

  // ===== BATERÍA =====
  int rawBat = analogRead(BAT_PIN);
  float vA3 = rawBat * (5.0 / 1023.0);
  float vBat = vA3 * FACTOR;

  // ===== RPM =====
  float rpm = 0;

  noInterrupts();
  unsigned long copiaPeriodo = periodo;
  interrupts();

  if (copiaPeriodo > 0) {
    float frecuencia = 1000000.0 / copiaPeriodo; // Hz
    rpm = frecuencia * 60.0;                     // 1 pulso = 1 vuelta
  }

  // ===== PANTALLA 1 =====
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.print(tempC,1);
  lcd.print("C");

  lcd.setCursor(0,1);
  lcd.print("RPM:");
  lcd.print((int)rpm);

  delay(3000);

  // ===== PANTALLA 2 =====
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Bat:");
  lcd.print(vBat,1);
  lcd.print("V");

  lcd.setCursor(0,1);
  lcd.print("Comb:");
  lcd.print(fuel);
  lcd.print("%");

  delay(3000);

  // ===== PANTALLA 3 =====
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("TPS:");
  lcd.print(tps);
  lcd.print("%");

  delay(3000);
}