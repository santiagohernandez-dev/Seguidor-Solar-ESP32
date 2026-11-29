# 08. Firmware y programación

## 1. Descripción general

El firmware del seguidor solar se desarrolla para el microcontrolador ESP32-C6, encargado de la adquisición de sensores, el procesamiento de información, el cálculo astronómico, el control de posición y el monitoreo energético.

## 2. Entorno de desarrollo

| Parámetro | Característica |
|---|---|
| Plataforma | ESP32-C6 Dev Module |
| Lenguaje | C/C++ |
| Entorno | Arduino IDE |
| Comunicación con sensores | I2C |
| Control del motor | PWM |
| Comunicación inalámbrica | Wi-Fi |
| Telemetría | MQTT |
| Ahorro energético | Deep Sleep |

## 3. Funciones del firmware

- Inicialización y detección de dispositivos I2C.
- Configuración y lectura del RTC DS3231.
- Adquisición angular mediante AS5600.
- Calibración de la posición angular.
- Medición de tensión, corriente y potencia mediante INA226.
- Integración de energía acumulada.
- Cálculo astronómico de la posición solar.
- Proyección angular sobre el eje de rotación.
- Control manual y automático del motor.
- Comunicación mediante MQTT.
- Gestión de modos de bajo consumo.

## 4. Asignación de GPIO

| Señal | GPIO |
|---|---|
| SDA | 6 |
| SCL | 7 |
| RPWM | 0 |
| LPWM | 1 |
| R_EN y L_EN | 10 |

## 5. Direcciones I2C

| Dispositivo | Dirección |
|---|---|
| AS5600 | 0x36 |
| INA226 - Panel | 0x44 |
| INA226 - Sistema | 0x45 |
| DS3231 | 0x68 |

## 6. Lógica general del programa

```mermaid
flowchart TD
    A[Inicio] --> B[Inicializar sensores]
    B --> C[Verificar comunicacion]
    C --> D[Leer fecha y hora]
    D --> E[Calcular posicion solar]
    E --> F[Leer posicion angular real]
    F --> G[Calcular error angular]
    G --> H{Requiere correccion?}
    H -->|Si| I[Accionar motor y verificar posicion]
    H -->|No| J[Mantener motor apagado]
    I --> K[Procesar mediciones energeticas]
    J --> K
    K --> L[Publicar datos MQTT]
    L --> M[Esperar o entrar en Deep Sleep]
    M --> D
```

El diagrama representa la lógica funcional objetivo. La medición energética también deberá realizarse durante el accionamiento del motor.

## 7. Estrategia de control

El error angular se determina mediante:

$$
e_{\theta}=\theta_d-\theta_{real}
$$

El motor se activa cuando el error supera el umbral establecido y se desactiva cuando alcanza la posición requerida.

El rango mecánico objetivo es de -50° a +50°.

Se deberán implementar límites angulares, tiempos máximos de accionamiento y mecanismos de parada ante fallas de los sensores.

## 8. Monitoreo energético

El firmware procesa las mediciones de los dos INA226 para obtener:

- Tensión de bus.
- Corriente instantánea.
- Potencia instantánea.
- Energía acumulada.
- Consumo durante el reposo.
- Consumo durante el accionamiento.

## 9. Estrategias de funcionamiento

Se contemplan dos condiciones experimentales:

| Modo | Duración de prueba |
|---|---|
| Funcionamiento sin Deep Sleep | 4 horas |
| Funcionamiento con Deep Sleep | 4 horas |

El objetivo es comparar el consumo energético y estimar el comportamiento del sistema durante 24 horas.

La energía consumida durante Deep Sleep deberá obtenerse mediante medición externa o una estimación previamente validada.

## 10. Seguridad y configuración

Las credenciales Wi-Fi, contraseñas y datos privados de conexión no se incluyen en el repositorio público.

Los parámetros de conexión deberán configurarse localmente.

## 11. Estado del firmware

- [x] Detección de dispositivos I2C.
- [x] Lectura del AS5600.
- [x] Lectura y configuración del RTC.
- [x] Lectura preliminar de los INA226.
- [x] Accionamiento manual del motor.
- [ ] Validación definitiva del control automático.
- [ ] Validación del accionamiento bidireccional.
- [ ] Validación completa de Deep Sleep.
- [ ] Validación de la integración energética.
- [ ] Validación del firmware definitivo.

---

Universidad Nacional de Colombia — Sede Manizales.

Instrumentación Electrónica, 2026.

