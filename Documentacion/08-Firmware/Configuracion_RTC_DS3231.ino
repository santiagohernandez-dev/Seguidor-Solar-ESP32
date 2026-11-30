// Reconstruccion de la prueba de ajuste manual. ESP32-C6, RTC en hora local UTC-5.
// Instalar RTClib de Adafruit. Monitor 115200, terminacion Nueva linea.
#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
RTC_DS3231 rtc;
void setup() {
  pinMode(10, OUTPUT); digitalWrite(10, LOW);
  Serial.begin(115200);
  Wire.begin(6, 7, 100000);
  if (!rtc.begin(&Wire)) { Serial.println("RTC no detectado"); while(true) delay(1000); }
  Serial.println("Para ajustar: HORA AAAA-MM-DD HH:MM:SS (hora local)");
  Serial.println("El RTC no se ajusta automaticamente al arrancar.");
}
void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n'); cmd.trim();
    int y,m,d,h,mi,s; char extra;
    if (sscanf(cmd.c_str(), "HORA %d-%d-%d %d:%d:%d %c", &y,&m,&d,&h,&mi,&s,&extra)==6 &&
        y>=2000 && y<=2099 && m>=1 && m<=12 && d>=1 && d<=31 && h>=0 && h<24 && mi>=0 && mi<60 && s>=0 && s<60) {
      DateTime nueva(y,m,d,h,mi,s);
      if (nueva.isValid()) { rtc.adjust(nueva); Serial.println("Hora ajustada"); }
      else Serial.println("Fecha invalida");
    } else Serial.println("Formato o valores invalidos");
  }
  DateTime t=rtc.now();
  Serial.printf("%04u-%02u-%02u %02u:%02u:%02u | OSF=%d\n", (unsigned)t.year(), (unsigned)t.month(), (unsigned)t.day(), (unsigned)t.hour(), (unsigned)t.minute(), (unsigned)t.second(), (int)rtc.lostPower());
  delay(1000);
}
