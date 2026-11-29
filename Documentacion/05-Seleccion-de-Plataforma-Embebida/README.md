# 05. Selección de plataforma embebida

## 1. Introducción

La plataforma embebida constituye la unidad central de procesamiento, adquisición y control del seguidor solar.

Su selección debe garantizar la compatibilidad con los sensores, el procesamiento de las variables astronómicas, el control del motor, la comunicación inalámbrica y la implementación de estrategias de ahorro energético.

## 2. Requerimientos del proyecto

La plataforma seleccionada debe permitir:

- Adquisición de cuatro dispositivos mediante I2C.
- Procesamiento de información angular.
- Cálculo astronómico de la posición solar.
- Control del motor mediante PWM.
- Medición e integración de energía.
- Comunicación inalámbrica mediante Wi-Fi.
- Transmisión de información mediante MQTT.
- Implementación de modos de bajo consumo.
- Funcionamiento autónomo.
- Programación y depuración accesibles.

## 3. Plataformas consideradas

Se analizaron tres alternativas:

1. ESP32-C6.
2. Arduino Mega 2560.
3. Raspberry Pi Zero 2 W.

Estas alternativas permiten comparar dos arquitecturas de microcontroladores y una plataforma basada en un sistema operativo Linux.

---

## 4. ESP32-C6

### Características técnicas

| Parámetro | Especificación |
|---|---|
| Fabricante | Espressif Systems |
| Arquitectura | RISC-V de 32 bits |
| Frecuencia máxima | 160 MHz |
| SRAM principal | 512 KB |
| ADC | 12 bits, hasta 7 canales |
| Nivel lógico | 3,3 V |
| Wi-Fi | Wi-Fi 6 de 2,4 GHz |
| Bluetooth | Bluetooth LE |
| Interfaces | I2C, SPI, UART |
| PWM | LEDC y MCPWM |
| Sistema operativo | FreeRTOS mediante ESP-IDF |
| Programación | C/C++, Arduino IDE y ESP-IDF |
| Modos de ahorro | Modem Sleep, Light Sleep y Deep Sleep |

### Ventajas

- Conectividad inalámbrica integrada.
- Capacidad de procesamiento suficiente.
- Compatibilidad con sensores digitales I2C.
- Periféricos de temporización y control PWM.
- Disponibilidad de bibliotecas.
- Capacidad de operación en bajo consumo.
- Tamaño reducido.

### Limitaciones

- Los GPIO no admiten directamente señales de 5 V.
- El consumo aumenta durante las transmisiones Wi-Fi.
- Durante Deep Sleep se interrumpe la ejecución convencional del firmware.
- La tarjeta de desarrollo puede consumir más energía que el circuito integrado debido a sus componentes auxiliares.

### Aplicación dentro del proyecto

El ESP32-C6 realizará la adquisición de sensores, el cálculo de posición solar, el control del motor y el procesamiento de información energética.

---

## 5. Arduino Mega 2560

### Características técnicas

| Parámetro | Especificación |
|---|---|
| Microcontrolador | ATmega2560 |
| Arquitectura | AVR de 8 bits |
| Frecuencia | 16 MHz |
| Memoria Flash | 256 KB |
| SRAM | 8 KB |
| EEPROM | 4 KB |
| Pines digitales | 54 |
| Salidas PWM | 15 |
| Entradas analógicas | 16 |
| Resolución ADC | 10 bits |
| Nivel lógico | 5 V |
| Interfaces | I2C, SPI, UART |
| Wi-Fi integrado | No |
| Programación | Arduino IDE |

### Ventajas

- Facilidad de programación.
- Amplia disponibilidad de pines.
- Gran cantidad de bibliotecas.
- Capacidad suficiente para tareas básicas de adquisición y control.
- Modos de reposo disponibles en el microcontrolador.

### Limitaciones

- Menor capacidad de procesamiento y memoria.
- No incorpora Wi-Fi.
- Requiere hardware adicional para comunicación MQTT mediante Wi-Fi.
- La lógica de 5 V puede requerir adaptación para sensores de 3,3 V.
- Los componentes auxiliares de la tarjeta pueden limitar el ahorro energético.

### Motivo de no selección

Aunque puede implementar el seguimiento solar, la necesidad de incorporar conectividad adicional incrementa la complejidad del montaje y del presupuesto energético.

---

## 6. Raspberry Pi Zero 2 W

### Características técnicas

| Parámetro | Especificación |
|---|---|
| Procesador | ARM Cortex-A53 |
| Arquitectura | 64 bits |
| Núcleos | 4 |
| Frecuencia | 1 GHz |
| Memoria RAM | 512 MB |
| Almacenamiento | MicroSD |
| Sistema operativo | Linux |
| Alimentación | 5 V |
| Nivel lógico GPIO | 3,3 V |
| Wi-Fi | 2,4 GHz |
| Bluetooth | 4.2 / BLE |
| Interfaces | I2C, SPI, UART |
| ADC integrado accesible | No |
| Programación | Python, C/C++ |

### Ventajas

- Capacidad de procesamiento elevada.
- Compatibilidad con herramientas de análisis de datos.
- Facilidad de implementación de servidores web.
- Conectividad inalámbrica integrada.
- Posibilidad de ejecutar servicios MQTT y bases de datos.
- Entorno Linux.

### Limitaciones

- Mayor complejidad del sistema operativo.
- No dispone de ADC de propósito general integrado.
- Requiere almacenamiento microSD.
- Linux convencional no garantiza una respuesta estrictamente determinista.
- No dispone de un modo equivalente al Deep Sleep del ESP32-C6.

### Motivo de no selección

La capacidad de procesamiento de esta plataforma supera los requerimientos del control solar planteado.

La Raspberry Pi podría utilizarse como servidor externo para procesamiento, almacenamiento o visualización, pero no constituye la alternativa preferida para el control de bajo consumo del seguidor.

---

## 7. Matriz comparativa de especificaciones

| Característica | ESP32-C6 | Arduino Mega | Raspberry Pi Zero 2 W |
|---|---|---|---|
| Arquitectura | 32 bits | 8 bits | 64 bits |
| Frecuencia | 160 MHz | 16 MHz | 1 GHz |
| RAM | 512 KB | 8 KB | 512 MB |
| ADC | 12 bits | 10 bits | No integrado |
| Canales ADC | Hasta 7 | 16 | 0 |
| I2C | Sí | Sí | Sí |
| SPI | Sí | Sí | Sí |
| UART | Sí | Sí | Sí |
| PWM | Hardware | Hardware | Hardware y software |
| Temporizadores | Sí | Sí | Sí |
| Wi-Fi | Integrado | Externo | Integrado |
| Bluetooth | Integrado | Externo | Integrado |
| Nivel lógico | 3,3 V | 5 V | 3,3 V |
| Modos de ahorro | Avanzados | Disponibles | Limitados para esta aplicación |
| Control de tiempo real | Adecuado | Adecuado | Depende de la configuración |
| Sistema operativo | FreeRTOS | Ejecución directa | Linux |

La cantidad de canales ADC corresponde a las capacidades de las plataformas y no a la cantidad de canales utilizados en el proyecto.

## 8. Compatibilidad con los sensores

| Dispositivo | Interfaz | ESP32-C6 | Arduino Mega | Raspberry Pi |
|---|---|---|---|---|
| AS5600 | I2C | Compatible | Verificar niveles | Compatible |
| INA226 - Panel | I2C | Compatible | Verificar niveles | Compatible |
| INA226 - Sistema | I2C | Compatible | Verificar niveles | Compatible |
| DS3231 | I2C | Compatible | Verificar niveles | Compatible |
| BTS7960 | PWM/GPIO | Verificar niveles | Verificar niveles | Verificar niveles |

La compatibilidad debe comprobarse considerando los módulos comerciales, las resistencias pull-up y sus respectivas tensiones de alimentación.

---

## 9. Matriz de decisión ponderada

Se propone una evaluación de las plataformas mediante criterios ponderados.

### Escala de calificación

| Calificación | Interpretación |
|---|---|
| 1 | Muy desfavorable |
| 2 | Desfavorable |
| 3 | Aceptable |
| 4 | Favorable |
| 5 | Muy favorable |

### Ponderación

| Criterio | Peso |
|---|---:|
| Eficiencia energética esperada | 30 % |
| Adquisición y compatibilidad | 20 % |
| Conectividad inalámbrica | 15 % |
| Capacidad de procesamiento | 10 % |
| Control y temporización | 10 % |
| Facilidad de implementación | 10 % |
| Costo y disponibilidad | 5 % |
| Total | 100 % |

### Evaluación de alternativas

| Criterio | Peso | ESP32-C6 | Arduino Mega | Raspberry Pi |
|---|---:|---:|---:|---:|
| Eficiencia energética esperada | 30 % | 5 | 4 | 2 |
| Adquisición y compatibilidad | 20 % | 5 | 4 | 4 |
| Conectividad inalámbrica | 15 % | 5 | 2 | 5 |
| Procesamiento | 10 % | 4 | 3 | 5 |
| Control y temporización | 10 % | 5 | 5 | 3 |
| Facilidad de implementación | 10 % | 5 | 5 | 3 |
| Costo y disponibilidad | 5 % | 5 | 3 | 3 |
| Resultado ponderado | 100 % | 4,90 | 3,75 | 3,40 |

La calificación ponderada se calcula mediante:

$$
C_{total}=\sum_{i=1}^{N}w_iC_i
$$

Donde:

- w_i: peso asignado a cada criterio.
- C_i: calificación de la plataforma.
- N: número de criterios.

Los pesos y calificaciones representan una evaluación preliminar de ingeniería, no resultados experimentales de consumo ni cotizaciones comerciales.

## 10. Comparación energética

El consumo energético constituye el criterio de mayor importancia debido al objetivo de obtener un balance energético positivo.

La energía consumida por la plataforma puede expresarse como:

$$
E_{plataforma}=\sum_{i=1}^{N}P_i t_i
$$

Considerando los diferentes estados de funcionamiento:

$$
E_{plataforma}=P_{activo}t_{activo}
+P_{reposo}t_{reposo}
+P_{comunicacion}t_{comunicacion}
$$

Los estados considerados deben corresponder a intervalos independientes para evitar contabilizar dos veces el consumo.

El ESP32-C6 permite implementar ciclos de funcionamiento activo y Deep Sleep.

El consumo nominal del integrado durante Deep Sleep es del orden de microamperios bajo las condiciones especificadas por el fabricante.

Este valor no representa el consumo total de la tarjeta de desarrollo ni del sistema completo.

## 11. Justificación de la selección definitiva

Se seleccionó el ESP32-C6 debido a:

- Disponibilidad de Wi-Fi integrado.
- Compatibilidad con los sensores I2C.
- Capacidad de procesamiento suficiente.
- Disponibilidad de PWM y temporizadores.
- Modos de funcionamiento de bajo consumo.
- Facilidad de programación.
- Integración con la arquitectura MQTT.
- Tamaño reducido.

El requerimiento decisivo corresponde a la combinación de conectividad inalámbrica, adquisición digital y estrategias de ahorro energético.

La limitación aceptada es que durante Deep Sleep no se mantiene activa la adquisición convencional ni la comunicación Wi-Fi.

## 12. Validación experimental de la plataforma

Se propone realizar dos ensayos:

| Ensayo | Duración | Condición |
|---|---:|---|
| A | 4 horas | Sin Deep Sleep |
| B | 4 horas | Con Deep Sleep |

Durante las pruebas se evaluará:

- Tensión de alimentación.
- Corriente consumida.
- Potencia instantánea.
- Energía acumulada.
- Tiempo de funcionamiento activo.
- Tiempo de reposo.
- Cantidad de correcciones angulares.
- Comportamiento de la comunicación MQTT.

La energía deberá medirse durante los intervalos activos y de reposo mediante un procedimiento que no dependa exclusivamente de la adquisición del ESP32 mientras permanece despierto.

El ahorro energético se calculará mediante:

$$
Ahorro=\frac{E_A-E_B}{E_A}\cdot100
$$

La comparación deberá realizarse bajo condiciones equivalentes de operación.

## 13. Conclusión

El ESP32-C6 constituye la plataforma seleccionada para implementar el seguidor solar.

La decisión se fundamenta en la compatibilidad con los sensores, el procesamiento requerido, la conectividad inalámbrica y la posibilidad de implementar estrategias de bajo consumo.

La ventaja energética esperada deberá confirmarse mediante mediciones experimentales del prototipo completo.

## 14. Referencias técnicas

- [Espressif Systems - ESP32-C6](https://www.espressif.com/products/socs/esp32-c6)
- [ESP32-C6 Datasheet](https://documentation.espressif.com/esp32-c6_datasheet_en.html)
- [Arduino Mega 2560 Rev3](https://docs.arduino.cc/hardware/mega-2560)
- [Raspberry Pi Zero 2 W](https://www.raspberrypi.com/products/raspberry-pi-zero-2-w/)
- [Raspberry Pi - Documentación técnica](https://www.raspberrypi.com/documentation/computers/zero.html)

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

