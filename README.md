# Seguidor Solar Inteligente de Bajo Consumo Energético

**Universidad Nacional de Colombia — Sede Manizales**  
**Asignatura:** Instrumentación Electrónica  
**Estado:** En desarrollo y validación experimental  
**Año:** 2026

---

## 1. Descripción del proyecto

Este proyecto consiste en el diseño, implementación y validación experimental de un seguidor solar de un eje, basado en el cálculo astronómico de la posición del Sol y en la medición de la posición angular real de un panel fotovoltaico.

El sistema utiliza un microcontrolador ESP32-C6 para calcular la orientación deseada del panel a partir de la fecha, la hora y la ubicación geográfica, sin depender directamente de sensores de intensidad luminosa para realizar el seguimiento.

La finalidad del proyecto es optimizar la captación de energía solar, minimizando simultáneamente el consumo energético asociado al sistema de seguimiento.

## 2. Planteamiento del problema

Los seguidores solares convencionales requieren energía para modificar la orientación del panel. Si las correcciones se realizan de manera excesiva, el consumo de los actuadores y de la electrónica puede reducir o incluso eliminar el beneficio energético obtenido.

Por esta razón, se propone un sistema que realice correcciones discretas de posición, manteniendo el motor desenergizado durante la mayor parte del tiempo y evaluando experimentalmente la conveniencia energética del seguimiento.

## 3. Objetivo general

Diseñar e implementar un sistema de seguimiento solar de un eje que optimice la captación de energía fotovoltaica mediante posicionamiento astronómico, realimentación angular y estrategias de bajo consumo energético.

## 4. Objetivos específicos

- Calcular la posición solar mediante la fecha, hora y ubicación geográfica.
- Medir la posición angular del panel mediante un sensor magnético absoluto.
- Implementar un sistema de control de posición en lazo cerrado.
- Diseñar una estructura mecánica para el seguimiento solar de un eje.
- Caracterizar y calibrar los sensores utilizados.
- Medir la tensión, corriente, potencia y energía del sistema.
- Evaluar estrategias de reducción de consumo mediante Deep Sleep.
- Implementar un sistema de monitoreo mediante Wi-Fi y MQTT.
- Determinar experimentalmente el balance energético del seguidor solar.

## 5. Componentes principales

| Componente | Referencia | Función |
|---|---|---|
| Microcontrolador | ESP32-C6 | Procesamiento, adquisición y control |
| Sensor angular | AS5600 | Medición de posición angular absoluta |
| Monitor energético 1 | INA226 | Medición de energía del panel solar |
| Monitor energético 2 | INA226 | Medición del consumo del sistema |
| Reloj de tiempo real | DS3231 | Referencia temporal |
| Driver de potencia | BTS7960 | Control bidireccional del motor |
| Motorreductor | GW4632 / JGY-370 | Accionamiento mecánico |
| Convertidor DC-DC | LM2596 | Reducción de 12 V a 5 V |
| Panel fotovoltaico | Por definir | Generación de energía eléctrica |

## 6. Arquitectura del sistema

```mermaid
flowchart TD
    RTC[RTC DS3231] --> ESP[ESP32-C6]
    GPS[Ubicacion geografica fija] --> ESP
    AS[Sensor angular AS5600] --> ESP
    INA1[INA226 - Panel solar] --> ESP
    INA2[INA226 - Consumo del sistema] --> ESP
    ESP --> BTS[Driver BTS7960]
    BTS --> MOTOR[Motorreductor DC]
    MOTOR --> PANEL[Panel solar]
    PANEL --> AS
    ESP --> MQTT[Wi-Fi / MQTT]
    MQTT --> WEB[Dashboard web]
```

## 7. Características técnicas

| Parámetro | Valor |
|---|---|
| Número de ejes | 1 |
| Alimentación principal | 12 V DC |
| Resolución del sensor angular | 12 bits |
| Posiciones por revolución | 4096 |
| Resolución angular teórica | 0,08789° |
| Rango mecánico objetivo | -50° a +50° |
| Recorrido angular objetivo | 100° |
| Comunicación con sensores | I2C |
| Comunicación inalámbrica | Wi-Fi |
| Protocolo de telemetría | MQTT |
| Estrategia de control | Correcciones angulares discretas |
| Estrategia de ahorro energético | Deep Sleep |

## 8. Balance energético

El criterio fundamental del proyecto es determinar si la energía adicional captada mediante el seguimiento solar supera la energía consumida por el sistema de control y accionamiento.

$$
E_{neta}=E_{seguidor}-E_{fijo}-E_{sistema}
$$

La implementación será energéticamente favorable cuando:

$$
E_{neta}>0
$$

Para verificar esta condición se realizarán mediciones experimentales de potencia y energía, incluyendo pruebas de funcionamiento con y sin Deep Sleep.

## 9. Documentación del repositorio

El repositorio se organizará en las siguientes áreas:

- Documentación técnica.
- Fundamentos teóricos y matemáticos.
- Hojas de especificaciones de componentes.
- Diseño electrónico.
- Diseño mecánico e impresión 3D.
- Firmware del ESP32-C6.
- Calibración y caracterización de sensores.
- Pruebas experimentales.
- Análisis del balance energético.
- Dashboard y comunicación MQTT.
- Evidencias fotográficas.
- Presentaciones académicas.

## 10. Estado del desarrollo

- [x] Definición de la propuesta.
- [x] Selección inicial de componentes.
- [x] Definición de la arquitectura.
- [x] Detección de dispositivos I2C.
- [x] Pruebas iniciales del sensor angular.
- [x] Pruebas iniciales del RTC.
- [x] Pruebas iniciales de los INA226.
- [x] Pruebas iniciales del motor.
- [x] Validación del accionamiento bidireccional.
- [x] Ensamblaje mecánico definitivo.
- [x] Calibración completa de sensores.
- [x] Validación del sistema de control.
- [x] Validación de la comunicación MQTT.
- [x] Comparación experimental con y sin Deep Sleep.
- [x] Dimensionamiento definitivo del panel solar.
- [x] Validación del balance energético.
- [x] Informe final.

## 11. Integrantes del proyecto

| Integrante |
|---|
| Jaime Santiago Hernández Barrera |
| Francisco Figueroa Cilvera |
| Wladimir Julian Revelo Cadena |

**Universidad Nacional de Colombia**  
**Sede:** Manizales  
**Asignatura:** Instrumentación Electrónica  
**Año:** 2026

---

*Proyecto académico de ingeniería en desarrollo. La documentación y los resultados experimentales se actualizarán conforme avance la implementación.*
