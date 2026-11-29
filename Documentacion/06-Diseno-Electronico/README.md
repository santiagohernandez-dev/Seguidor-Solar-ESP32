# 06. Diseño electrónico

## 1. Descripción general

El diseño electrónico del seguidor solar integra las etapas de alimentación, instrumentación, adquisición de datos, procesamiento, comunicación inalámbrica y accionamiento del motor.

El ESP32-C6 constituye la unidad central de control.

## 2. Arquitectura electrónica

```mermaid
flowchart TD
    F[Fuente 12 V DC] --> INA[INA226 - Sistema]
    INA --> BTS[BTS7960]
    INA --> BUCK[LM2596]
    BUCK --> ESP[ESP32-C6]
    BUCK --> LOG[Alimentacion logica del driver]
    LOG --> BTS
    ESP <-->|I2C| AS[AS5600]
    ESP <-->|I2C| RTC[DS3231]
    ESP <-->|I2C| INA
    ESP <-->|I2C| INAP[INA226 - Panel]
    ESP -->|PWM y EN| BTS
    BTS --> MOTOR[Motorreductor 12 V]
    PANEL[Panel fotovoltaico] --> INAP
    INAP --> CARGA[Carga fotovoltaica]
    ESP --> MQTT[Wi-Fi y MQTT]
```

## 3. Distribución de alimentación

| Etapa | Tensión prevista |
|---|---|
| Fuente principal | 12 V DC |
| Motorreductor | 12 V DC |
| BTS7960 - potencia | 12 V DC |
| BTS7960 - lógica | 5 V DC |
| LM2596 - entrada | 12 V DC |
| LM2596 - salida | 5 V DC |
| ESP32-C6 - entrada compatible | 5 V DC |
| Bus I2C | 3,3 V |

Los módulos de sensores deberán alimentarse según sus especificaciones y mantener niveles lógicos compatibles con el ESP32-C6.

Las etapas no aisladas comparten una referencia de tierra común.

## 4. Conexiones I2C

| Señal | ESP32-C6 |
|---|---|
| SDA | GPIO 6 |
| SCL | GPIO 7 |

| Dispositivo | Dirección I2C |
|---|---|
| AS5600 | 0x36 |
| INA226 - Panel | 0x44 |
| INA226 - Sistema | 0x45 |
| DS3231 | 0x68 |

## 5. Conexiones del driver BTS7960

| Terminal | Conexión |
|---|---|
| RPWM | GPIO 0 |
| LPWM | GPIO 1 |
| R_EN | GPIO 10 |
| L_EN | GPIO 10 |
| VCC | 5 V |
| GND | Tierra común |
| B+ | Rama de alimentación de 12 V |
| B- | Negativo de la fuente |
| M+ | Terminal del motor |
| M- | Terminal del motor |
| R_IS | Sin conexión en la configuración propuesta |
| L_IS | Sin conexión en la configuración propuesta |

Se deberá verificar la compatibilidad lógica entre el driver y el ESP32-C6.

## 6. Medición energética

Se utilizan dos dispositivos INA226:

- INA226 0x44: medición de la generación fotovoltaica.
- INA226 0x45: medición del consumo total del sistema.

El segundo monitor se instalará antes de la distribución de alimentación hacia el motor, el driver y el convertidor DC-DC.

La corriente máxima admisible deberá verificarse según la resistencia shunt y las características del módulo.

## 7. Protección y consideraciones eléctricas

- Desacoplamiento de alimentación.
- Tierra común.
- Protección contra sobrecorriente.
- Separación del cableado de potencia y señales.
- Verificación de niveles lógicos.
- Prevención de caídas de tensión durante el arranque.
- Verificación térmica del convertidor y del driver.
- Deshabilitación del motor durante el arranque y reposo.

## 8. Estado de implementación

Se han realizado pruebas preliminares de comunicación I2C, medición angular, adquisición energética, lectura del RTC y accionamiento del motor.

Durante las pruebas se identificaron problemas de calentamiento del driver y dificultades de accionamiento bidireccional.

La validación eléctrica definitiva se encuentra en desarrollo.

## 9. Documento técnico

[Diseño electrónico y conexiones](Diseno_Electronico_y_Conexiones.pdf)

Este documento contiene el diagrama de alimentación, las conexiones de los componentes y las consideraciones de implementación.

---

Universidad Nacional de Colombia — Sede Manizales.

Instrumentación Electrónica, 2026.

