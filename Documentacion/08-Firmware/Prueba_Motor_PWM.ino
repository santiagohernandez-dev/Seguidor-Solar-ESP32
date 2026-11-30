// Reconstruccion de prueba de banco BTS7960, ESP32-C6, Arduino-ESP32 3.x.
// Solo con driver sano y eje libre SIN panel. Confirmar compatibilidad logica.
// A: RPWM, B: LPWM, S: parada. Pulsos limitados, no es control de posicion.
#include <Arduino.h>
const int RPWM=0, LPWM=1, EN=10;
const uint32_t F_PWM=2000, PULSO_MS=70;
const uint8_t DUTY=105; // 105/255, aproximacion del firmware de banco
bool listo=false, activo=false;
uint32_t inicio=0;
void parar() {
  digitalWrite(EN,LOW);
  if(listo) {ledcWrite(RPWM,0);ledcWrite(LPWM,0);}
  activo=false;
}
void setup() {
  pinMode(EN,OUTPUT);digitalWrite(EN,LOW);
  pinMode(RPWM,OUTPUT);digitalWrite(RPWM,LOW);
  pinMode(LPWM,OUTPUT);digitalWrite(LPWM,LOW);
  Serial.begin(115200);
  bool r=ledcAttach(RPWM,F_PWM,8), l=ledcAttach(LPWM,F_PWM,8);
  listo=r&&l;parar();
  Serial.println(listo?"A: RPWM | B: LPWM | S: parar":"Error PWM: driver deshabilitado");
}
void loop() {
  if(activo && millis()-inicio>=PULSO_MS) {parar();Serial.println("Pulso terminado");}
  if(Serial.available()) {
    char c=Serial.read();
    if(c=='S'||c=='s') {parar();return;}
    if(!listo || activo || (c!='A'&&c!='a'&&c!='B'&&c!='b')) return;
    parar();delay(100); // tiempo muerto antes de energizar
    while(Serial.available()) {char x=Serial.read();if(x=='S'||x=='s') return;}
    int pin=(c=='A'||c=='a')?RPWM:LPWM;
    if(!ledcWrite(pin,DUTY)) {parar();return;}
    inicio=millis();digitalWrite(EN,HIGH);activo=true;
  }
}
