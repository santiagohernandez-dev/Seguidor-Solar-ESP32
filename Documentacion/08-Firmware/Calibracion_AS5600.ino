// Reconstruccion a partir del firmware de banco. No acciona el motor.
// Nivelar el panel, enviar CERO. Inclinar al oeste, enviar OESTE.
// Verificar +50 y -50 con una referencia angular externa.
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
const uint8_t AS=0x36;
int cero=-1, signo=0;
bool leer(uint8_t reg,uint8_t *b,size_t n) {
  Wire.beginTransmission(AS); Wire.write(reg);
  if(Wire.endTransmission(false)!=0 || Wire.requestFrom(AS,n,true)!=n) return false;
  for(size_t i=0;i<n;i++) b[i]=Wire.read();
  return true;
}
float diferencia(int raw) {
  int d=raw-cero;
  if(d>2047) d-=4096;
  if(d< -2048) d+=4096;
  return d*360.0f/4096.0f;
}
void setup() {
  pinMode(10,OUTPUT); digitalWrite(10,LOW);
  Serial.begin(115200); Wire.begin(6,7,100000);
  Serial.println("CERO: panel nivelado | OESTE: inclinacion hacia el oeste de 5 a 60 grados");
}
void loop() {
  uint8_t st=0,b[2];
  if(!leer(0x0B,&st,1)||!leer(0x0C,b,2)) {Serial.println("Error I2C"); delay(500);return;}
  int raw=((b[0]<<8)|b[1])&0xFFF;
  bool valido=(st&0x38)==0x20;
  if(Serial.available()) {
    String cmd=Serial.readStringUntil('\n');cmd.trim();cmd.toUpperCase();
    if(!valido) Serial.println("Campo magnetico invalido");
    else if(cmd=="CERO") {cero=raw;signo=0;Serial.println("Cero registrado");}
    else if(cmd=="OESTE" && cero>=0) {
      float d=diferencia(raw);
      if(fabsf(d)>=5 && fabsf(d)<=60) {signo=d>0?-1:1; Serial.println("Sentido calibrado");}
      else Serial.println("Inclinacion fuera de rango");
    } else Serial.println("Primero CERO, luego OESTE");
  }
  Serial.printf("RAW=%d | MD=%d ML=%d MH=%d",raw,(st>>5)&1,(st>>4)&1,(st>>3)&1);
  if(valido && cero>=0) Serial.printf(" | Giro desde cero=%.2f deg",diferencia(raw));
  if(valido && signo!=0) Serial.printf(" | Panel=%.2f deg",signo*diferencia(raw));
  Serial.println(); delay(500);
}
