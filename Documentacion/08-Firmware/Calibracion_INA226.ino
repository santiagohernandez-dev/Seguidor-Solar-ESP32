// Reconstruccion a partir del firmware de banco. Ambos INA226, shunt R100.
// Factores de ajuste del proyecto. Comparar con multimetro y carga resistiva.
#include <Arduino.h>
#include <Wire.h>
const uint8_t direcciones[]={0x44,0x45};
const float R_SHUNT=0.100f, F_V=0.9495f, F_I=1.0838f;
bool escribir16(uint8_t a,uint8_t reg,uint16_t v) {
  Wire.beginTransmission(a);Wire.write(reg);Wire.write(uint8_t(v>>8));Wire.write(uint8_t(v));
  return Wire.endTransmission()==0;
}
bool leer16(uint8_t a,uint8_t reg,uint16_t &v) {
  Wire.beginTransmission(a);Wire.write(reg);
  if(Wire.endTransmission(false)!=0 || Wire.requestFrom(a,size_t(2),true)!=2) return false;
  v=uint16_t(Wire.read())<<8;v|=uint8_t(Wire.read());return true;
}
void setup() {
  pinMode(10,OUTPUT);digitalWrite(10,LOW);
  Serial.begin(115200);Wire.begin(6,7,100000);
  for(uint8_t a:direcciones) Serial.printf("0x%02X config: %s\n",a,escribir16(a,0x00,0x4327)?"OK":"ERROR");
  delay(20);
  Serial.println("Comparar V e I sin ajuste y corregidas con el multimetro.");
}
void loop() {
  for(uint8_t a:direcciones) {
    uint16_t v,s;
    if(!leer16(a,0x02,v)||!leer16(a,0x01,s)) {Serial.printf("0x%02X error I2C\n",a);continue;}
    if(s==0x7FFF || s==0x8000) {Serial.printf("0x%02X SATURADO: corriente fuera de rango\n",a);continue;}
    float V=v*0.00125f, I=int16_t(s)*0.0000025f/R_SHUNT;
    float Vc=V*F_V,Ic=I*F_I;
    Serial.printf("0x%02X | V=%.4f V I=%.3f mA | Vcorr=%.4f V Icorr=%.3f mA P=%.5f W\n",a,V,I*1000,Vc,Ic*1000,Vc*Ic);
  }
  delay(1000);
}
