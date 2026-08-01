// Autonomous Health Monitoring System
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MLX90614.h>
#include "MAX30100_PulseOximeter.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define ECG_PIN 34
#define GSR_PIN 35
#define ECG_SDN 27

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_MLX90614 mlx;
PulseOximeter pox;

float heartRate=0, spo2=0;
float hrSum=0, spo2Sum=0;
int validSamples=0;
unsigned long sampleTimer=0, displayTimer=0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);
  pinMode(ECG_PIN,INPUT);
  pinMode(GSR_PIN,INPUT);
  pinMode(ECG_SDN,OUTPUT);
  digitalWrite(ECG_SDN,HIGH);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  if(!display.begin(SSD1306_SWITCHCAPVCC,OLED_ADDR)){while(1);}
  if(!mlx.begin()){while(1);}
  if(!pox.begin()){while(1);}
  pox.setIRLedCurrent(MAX30100_LED_CURR_24MA);
}

void loop() {
  pox.update();

  if(millis()-sampleTimer>=200){
    sampleTimer=millis();
    float hr=pox.getHeartRate();
    float sp=pox.getSpO2();
    if(hr>=50 && hr<=120 && sp>=80 && sp<=100){
      hrSum+=hr;
      spo2Sum+=sp;
      validSamples++;
    }
  }

  if(millis()-displayTimer>=1000){
    displayTimer=millis();

    if(validSamples){
      heartRate=hrSum/validSamples;
      spo2=spo2Sum/validSamples;
    }

    hrSum=0;
    spo2Sum=0;
    validSamples=0;

    float temp=mlx.readObjectTempC();
    int ecg=analogRead(ECG_PIN);
    int gsr=analogRead(GSR_PIN);

    Serial.print("HR:");
    Serial.print(heartRate,1);
    Serial.print(" SpO2:");
    Serial.print(spo2,1);
    Serial.print(" Temp:");
    Serial.print(temp,1);
    Serial.print(" ECG:");
    Serial.print(ecg);
    Serial.print(" GSR:");
    Serial.println(gsr);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("Health Monitor");
    display.setCursor(0,12);
    display.print("HR:");
    display.print(heartRate,0);
    display.print(" bpm");
    display.setCursor(0,24);
    display.print("SpO2:");
    display.print(spo2,0);
    display.print("%");
    display.setCursor(0,36);
    display.print("Temp:");
    display.print(temp,1);
    display.print(" C");
    display.setCursor(0,48);
    display.print("E:");
    display.print(ecg);
    display.print(" G:");
    display.print(gsr);
    display.display();
  }
}
