#include <Adafruit_Sensor.h>
#include "DHT.h"
#include "max6675.h"

#define DHTPIN 10
#define DHTTYPE    DHT11

float Vout = 0;
float R1 = 10000.00;
float R25 = 10000.00;
float T_TERMO = 0;
const float Vi = 1023.00;
float Rt; float T_NTC;
int thermoCLK=  4;
int thermoCS= 5;
int thermoDO= 6;
float T_DHT11= 0;

const float T0 = 273.15;
const float T2 = 298.15;
const float B = 3965;
unsigned long now;
unsigned long old_millis=0;
unsigned long delta= 2000;

DHT dht(DHTPIN, DHTTYPE);
MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);

void setup() {
  // put your setup code here, to run once:
pinMode(A0,INPUT);
Serial.begin(115200);
dht.begin();
}

void loop() {
  // put your main code here, to run repeatedly:

now=millis();
if(now>=old_millis+delta){
  Vout = analogRead(A0);
  Rt = (Vi/Vout - 1)*R1;
  T_NTC = (B/(log(Rt/R25) + (B/T2))) - T0;
  old_millis=now;

T_DHT11 = dht.readTemperature();
T_TERMO = (thermocouple.readCelsius());

Serial.print(millis());
Serial.print(T_NTC);
Serial.print(",");
Serial.print(T_DHT11);
Serial.print(",");
Serial.println(T_TERMO); 


}

}