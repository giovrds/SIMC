#include <SoftwareSerial.h>
#include <Wire.h>


//EFINIÇÕES DE PINOS
#define HALL_SENSOR 2
#define WIND_DIR A0
#define PLUVIO_PIN 3


SoftwareSerial espSerial(10, 11);


//CONSTANTES
const float pi = 3.14159265;
const int period = 5000;
const int delaytime = 2000;
const int radius = 147;
const float MM_POR_PULSO = 0.10;


const unsigned long TEMPO_LIMITE_CHUVA = 900000;


const unsigned long DEBOUNCE_DELAY = 50;


//VARIÁVEIS ANEMÔMETRO
volatile unsigned int counter = 0;
unsigned int RPM = 0;
float windspeed = 0;
float speedwind = 0;


//VARIÁVEIS DIREÇÃO DO VENTO
int wd = 0, wds = 0, ar = 0;


//VARIÁVEIS PLUVIÔMETRO
volatile int REEDCOUNT = 0;
float rainAmount = 0.0;
volatile unsigned long ultimoPulsoChuvaMillis = 0;
volatile unsigned long lastDebounceTime = 0;


//SETUP
void setup() {
  Serial.begin(9900);
  Serial.println("Sistema de Clima Iniciado.");


  pinMode(HALL_SENSOR, INPUT_PULLUP);
  pinMode(PLUVIO_PIN, INPUT_PULLUP);


  attachInterrupt(digitalPinToInterrupt(HALL_SENSOR), addcountAnemometro, RISING);
  attachInterrupt(digitalPinToInterrupt(PLUVIO_PIN), addcountChuva, FALLING);


  espSerial.begin(9600);
}


//LOOP PRINCIPAL
void loop() {
  noInterrupts();
  int current_REEDCOUNT = REEDCOUNT;
  unsigned long current_ultimoPulsoChuvaMillis = ultimoPulsoChuvaMillis;
  unsigned int current_counter = counter;
  counter = 0;
  interrupts();


  if (current_REEDCOUNT > 0 && (millis() - current_ultimoPulsoChuvaMillis > TEMPO_LIMITE_CHUVA)) {
    Serial.println(">> Sem chuva detectada por um tempo. Zerando contador de chuva.");
    noInterrupts();
    REEDCOUNT = 0;
    interrupts();
  }
 
  delay(period);


  //CÁLCULOS
  RPMcalc(current_counter);
  WindSpeed();
  SpeedWind();


  rainAmount = ((float)current_REEDCOUNT * MM_POR_PULSO)/2;
  winddir();


  //IMPRESSÃO NO MONITOR SERIAL
  Serial.println("---------------------------------");
  Serial.print("RPM: "); Serial.print(RPM);
  Serial.print(" | Velocidade do Vento: "); Serial.print(speedwind, 2); Serial.println(" km/h");
 
  Serial.print("Direção do Vento: "); Serial.print(ar);
  Serial.print(" ("); Serial.print(winddir_to_degrees(ar)); Serial.println(" graus)");


  Serial.print("Pulsos Chuva: "); Serial.print(current_REEDCOUNT);
  Serial.print(" | Precipitação Acumulada: "); Serial.print(rainAmount, 2); Serial.println(" mm");
 
  Serial.print("Estado do Pino Pluvio (HIGH/LOW): "); Serial.println(digitalRead(PLUVIO_PIN));


  //ENVIAR DADOS PARA O ESP32
  String dados_a_enviar = String(speedwind, 2) + "," + String(ar) + "," + String(rainAmount, 2);
  espSerial.println(dados_a_enviar);
  Serial.print("Enviando para o ESP32: ");
  Serial.println(dados_a_enviar);
 
  delay(delaytime);
}


//ROTINAS DE INTERRUPÇÃO
void addcountAnemometro() {
  counter++;
}


void addcountChuva() {
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    REEDCOUNT++;
    ultimoPulsoChuvaMillis = millis();
    lastDebounceTime = millis();
  }
}


//FUNÇÕES DE CÁLCULO E LEITURA
void RPMcalc(unsigned int count_val) {
  RPM = (count_val * 60000) / period;
}


void WindSpeed() {
  windspeed = (2 * pi * (radius / 1000.0) * RPM) / 60.0;
}


void SpeedWind() {
  speedwind = windspeed * 3.6;
}


void winddir() {
  wds = 0;
  for (int i = 0; i < 20; i++) {
    wd = analogRead(WIND_DIR);
    wds += wd;
    delay(10);
  }
  ar = wds / 20;
}


int winddir_to_degrees(int analog_value) {
    if (analog_value >= 0 && analog_value <= 64)   return 315;
    if (analog_value >= 65 && analog_value <= 100)  return 270;
    if (analog_value >= 101 && analog_value <= 200) return 225;
    if (analog_value >= 201 && analog_value <= 300) return 180;
    if (analog_value >= 301 && analog_value <= 400) return 135;
    if (analog_value >= 401 && analog_value <= 480) return 90;
    if (analog_value >= 481 && analog_value <= 580) return 45;
    if (analog_value >= 581 && analog_value <= 699) return 0;
    return -1;
}
