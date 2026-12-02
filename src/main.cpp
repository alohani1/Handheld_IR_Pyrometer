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
float Vref;
const float thermistor; 
const float target;
int sensor;
int lambda;
const int c2 = 1.4388e-2;


// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  analogReadResolution(12);


  int result = myFunction(2, 3);
}

void loop() {
  // put your main code here, to run repeatedly:
  

}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}