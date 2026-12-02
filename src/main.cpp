#include <Arduino.h>
#include <math.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h> 
#include <Adafruit_ADS1X15.h> 

const int INPUT1;
const int INPUT2;

float Vadc;
float Voffset;
const int N_samples = 64; //averaging count for ADC readings
const float Gain;

float Vref;

const float Rfixed;
const float Vnode;

const float thermistor; 
const float target;
int sensor;
int lambda;
const int c2 = 1.4388e-2;


// put function declarations here:

// adc readings
float readAveraged(int pin, int n) {
  uint32_t sum_mV = 0;
  for (int i = 0; i < n; i++) {
    sum_mV += analogReadMilliVolts(pin); //ESP32 factory calibration
  return (sum_mV / (float)n) / 1000.0f;
}

//eq. 3: thermopile voltage
float thermopileVoltage(float Vadc, float Voffset) {
  return (Vadc - Voffset) / Gain;
}

//eq. 4: thermistor resistance
float thermistorResistance(float Vnode) {
  return Rfixed * (Vnode / (Vref - Vnode));
}

// Eq. 5 / 6: sensor temperature [K]
float sensorTemperature(float Rth) {
  float invT;
  if (useSteinhartHart) {
    float lnR = logf(Rth);
    invT = SH_A + SH_B * lnR + SH_C * lnR * lnR * lnR;      // eq. 5
  } 
  return 1.0f / invT;
}

//eq. 7: ambient flux
float bandFlux(float T) {
  return 1.0f / (expf(c2 / (lambdaEff * T)) - 1.0f);
}

// Eq. 9: target flux
float targetFlux(float V, float Fsensor, float Famb) {
  return (V / S + Fsensor - (1.0f - eps) * Famb) / eps;
}

// Eq. 10: target temperature [K]
float targetTemperature(float Fobj) {
  return c2 / (lambdaEff * logf(1.0f + 1.0f / Fobj));
}



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  analogReadResolution(12);

}

void loop() {
  // put your main code here, to run repeatedly:
  Vadc = readAveraged(INPUT1, N_samples);
  Voffset = readAveraged(INPUT2, N_samples);
  float Vthermo = thermopileVoltage(Vadc, Voffset);

  //sensor temp from thermistor
  float Rth = thermistorResistance(Vnode);
  float Tsensor = sensorTemperature(Rth);

  //ambient flux
  float Fsensor = bandFlux(Tsensor);
  float Famb = bandFlux(Tsensor);

  //target flux
  float Ftarget = targetFlux(Vthermo, Fsensor, Famb);

  //target temperature
  if (Fobj <= 0.0f) {
      Serial.println("Target flux <= 0: signal below sensor/ambient level, can't compute Tobj");
    } else {
      float Tobj = targetTemperature(Fobj);
      Serial.printf("V=%.6f V  Tsensor=%.2f C  Tobj=%.2f C\n",
                    V, Tsensor - 273.15f, Tobj - 273.15f);
    }

  Serial.print("Target Temperature: ");
  Serial.println(Ttarget);

  delay(1000); // 1 second delay between measurements
}