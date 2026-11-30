// Diagnostico de solo lectura para ESP32-C6. Monitor serial 115200.
#include <Arduino.h>
#include <Wire.h>

constexpr int SDA_PIN = 6;
constexpr int SCL_PIN = 7;
constexpr int ENABLE_DRIVER = 10;

struct Dispositivo {
  uint8_t direccion;
  const char *nombre;
};

constexpr Dispositivo dispositivos[] = {
  {0x36, "AS5600"},
  {0x44, "INA226 panel"},
  {0x45, "INA226 sistema"},
  {0x68, "RTC DS3231"}
};

bool leerRegistros(uint8_t direccion, uint8_t registro, uint8_t *datos, size_t cantidad) {
  Wire.beginTransmission(direccion);
  Wire.write(registro);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(direccion, cantidad, true) != cantidad) return false;
  for (size_t i = 0; i < cantidad; ++i) {
    datos[i] = static_cast<uint8_t>(Wire.read());
  }
  return true;
}

unsigned decimalBCD(uint8_t valor) {
  const unsigned unidades = valor & 0x0F;
  const unsigned decenas = valor >> 4;
  if (unidades > 9 || decenas > 9) return 255;
  return 10 * decenas + unidades;
}

void revisarRTC() {
  uint8_t estado = 0;
  uint8_t fecha[7];
  if (!leerRegistros(0x68, 0x0F, &estado, 1) ||
      !leerRegistros(0x68, 0x00, fecha, sizeof(fecha))) {
    Serial.println("RTC responde por direccion, pero falla al leer registros.");
    return;
  }

  const unsigned segundos = decimalBCD(fecha[0] & 0x7F);
  const unsigned minutos = decimalBCD(fecha[1] & 0x7F);
  unsigned horas = decimalBCD(fecha[2] & 0x3F);
  if ((fecha[2] & 0x40) != 0) {
    const unsigned hora12 = decimalBCD(fecha[2] & 0x1F);
    horas = hora12 >= 1 && hora12 <= 12 ? hora12 % 12 + ((fecha[2] & 0x20) ? 12 : 0) : 255;
  }
  const unsigned dia = decimalBCD(fecha[4] & 0x3F);
  const unsigned mes = decimalBCD(fecha[5] & 0x1F);
  const unsigned anio = decimalBCD(fecha[6]);
  Serial.printf("RTC OSF=%u\n", unsigned((estado >> 7) & 1));
  if (anio > 99 || mes < 1 || mes > 12 || dia < 1 || dia > 31 ||
      horas > 23 || minutos > 59 || segundos > 59) {
    Serial.println("RTC con valores de fecha/hora fuera de rango.");
    return;
  }

  const unsigned siglo = (fecha[5] & 0x80) != 0 ? 2100 : 2000;
  Serial.printf("RTC fecha leida %04u-%02u-%02u %02u:%02u:%02u\n",
                siglo + anio, mes, dia, horas, minutos, segundos);
}

void revisarAS5600() {
  uint8_t estado = 0;
  if (!leerRegistros(0x36, 0x0B, &estado, 1)) {
    Serial.println("AS5600 responde por direccion, pero falla al leer el estado.");
    return;
  }
  Serial.printf("AS5600 iman MD=%u ML=%u MH=%u\n",
                unsigned((estado >> 5) & 1),
                unsigned((estado >> 4) & 1),
                unsigned((estado >> 3) & 1));
}

void setup() {
  pinMode(ENABLE_DRIVER, OUTPUT);
  digitalWrite(ENABLE_DRIVER, LOW);
  Serial.begin(115200);
  Wire.setTimeOut(12);
  if (!Wire.begin(SDA_PIN, SCL_PIN, 100000)) {
    while (true) {
      Serial.println("Fallo al inicializar I2C en GPIO 6/7.");
      delay(2000);
    }
  }
  delay(400);
}

void loop() {
  bool detectado[128] = {};
  unsigned cantidad = 0;
  unsigned errores = 0;
  Serial.println("\nI2C GPIO 6 SDA / GPIO 7 SCL");
  Serial.print("Detectados:");
  for (uint8_t direccion = 8; direccion <= 0x77; ++direccion) {
    Wire.beginTransmission(direccion);
    const uint8_t resultado = Wire.endTransmission();
    if (resultado == 0) {
      detectado[direccion] = true;
      ++cantidad;
      Serial.printf(" 0x%02X", unsigned(direccion));
    } else if (resultado != 2) {
      ++errores;
    }
  }
  if (cantidad == 0) Serial.print(" ninguno");
  Serial.println();
  if (errores > 0) Serial.printf("Errores de bus o espera: %u\n", errores);

  for (const Dispositivo &dispositivo : dispositivos) {
    Serial.printf("0x%02X %s: %s\n", unsigned(dispositivo.direccion),
                  dispositivo.nombre, detectado[dispositivo.direccion] ? "OK" : "SIN RESPUESTA");
  }

  if (detectado[0x68]) revisarRTC();
  if (detectado[0x36]) revisarAS5600();
  delay(2000);
}
