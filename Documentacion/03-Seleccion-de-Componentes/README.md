# 03. Selección de componentes

## 1. Introducción

La selección de los componentes electrónicos y electromecánicos del seguidor solar se realizó considerando los requerimientos de instrumentación, adquisición de señales, control de posición y optimización del balance energético.

Se busca implementar un sistema de bajo consumo, económicamente viable y con capacidad de validación experimental.

## 2. Criterios de selección

- Consumo energético.
- Rango de operación.
- Resolución y exactitud.
- Compatibilidad eléctrica.
- Facilidad de implementación.
- Disponibilidad comercial.
- Costo de adquisición.
- Dimensiones físicas.
- Capacidad de comunicación.
- Posibilidad de calibración.
- Integración mecánica.

## 3. Lista general de componentes

| Componente | Referencia | Cantidad |
|---|---|---:|
| Microcontrolador | ESP32-C6 | 1 |
| Sensor angular | AS5600 | 1 |
| Monitor de corriente y potencia | INA226 | 2 |
| Reloj de tiempo real | DS3231 | 1 |
| Driver de potencia | BTS7960 | 1 |
| Motorreductor | GW4632 / JGY-370 | 1 |
| Convertidor DC-DC | LM2596 | 1 |
| Fuente de alimentación | 12 V DC | 1 |
| Imán diametral | Compatible con AS5600 | 1 |
| Panel fotovoltaico | Pendiente de selección | 1 |

---

## 4. Microcontrolador ESP32-C6

### Especificaciones técnicas

| Parámetro | Valor |
|---|---|
| Fabricante | Espressif Systems |
| Arquitectura | RISC-V de 32 bits |
| Frecuencia máxima | 160 MHz |
| Memoria SRAM principal | 512 KB |
| Nivel lógico | 3,3 V |
| Wi-Fi | Wi-Fi 6, 2,4 GHz |
| Bluetooth | Bluetooth LE 5 |
| ADC | 12 bits |
| Interfaces | I2C, SPI, UART |
| Control de actuadores | PWM |
| Modos de ahorro | Modem Sleep, Light Sleep y Deep Sleep |

### Función dentro del proyecto

- Cálculo astronómico de la posición solar.
- Procesamiento de información.
- Adquisición de sensores mediante I2C.
- Control de posición del motor.
- Integración de potencia y energía.
- Comunicación mediante Wi-Fi y MQTT.
- Implementación de estrategias de bajo consumo.

### Justificación de selección

El ESP32-C6 permite integrar las funciones de adquisición, procesamiento, control y comunicación inalámbrica en una única plataforma.

La disponibilidad del modo Deep Sleep permite reducir el consumo energético durante los intervalos en los que no se requieren correcciones de posición.

El consumo real de la tarjeta de desarrollo deberá determinarse experimentalmente.

**Referencia técnica:**

https://www.espressif.com/en/products/socs/esp32-c6

---

## 5. Sensor angular AS5600

### Especificaciones técnicas

| Parámetro | Valor |
|---|---|
| Fabricante | ams OSRAM |
| Principio de funcionamiento | Efecto Hall |
| Tipo de medición | Angular absoluta |
| Rango nominal | 0° a 360° |
| Resolución | 12 bits |
| Posiciones por revolución | 4096 |
| Resolución angular teórica | 0,08789° |
| Alimentación del integrado | 3,3 V o 5 V |
| Salidas | I2C, PWM y analógica |
| Dirección I2C | 0x36 |
| Separación de montaje propuesta | 2 mm |

### Principio de funcionamiento

El AS5600 detecta la orientación del campo magnético generado por un imán diametralmente magnetizado, instalado sobre el eje de rotación del panel.

La posición angular se obtiene mediante una representación digital de 12 bits.

$$
\theta=\frac{RAW\cdot360^\circ}{4096}
$$

La resolución angular teórica es:

$$
R=\frac{360^\circ}{2^{12}}=0.08789^\circ
$$

### Comparación con otras alternativas

| Característica | Potenciómetro | Encoder incremental | AS5600 |
|---|---|---|---|
| Medición absoluta | Sí | No, sin referencia | Sí |
| Desgaste por contacto | Sí | Depende de la tecnología | No |
| Adquisición | ADC | Pulsos | I2C |
| Referencia de posición | Mecánica | Requiere referencia | Calibración angular |
| Selección | No seleccionado | No seleccionado | Seleccionado |

### Justificación de selección

Se seleccionó el AS5600 porque permite realizar mediciones angulares absolutas sin contacto mecánico directo.

Su resolución teórica es adecuada para el seguimiento solar y permite verificar la posición del panel después de los reinicios del microcontrolador.

La separación de 2 mm corresponde a una decisión de diseño mecánico que deberá validarse mediante la detección del campo magnético y la calibración del sensor.

La resolución digital no equivale a la exactitud real del sistema.

---

## 6. Monitores energéticos INA226

### Especificaciones técnicas

| Parámetro | Valor |
|---|---|
| Fabricante | Texas Instruments |
| Resolución del ADC | 16 bits |
| Rango de tensión de bus | 0 a 36 V |
| Alimentación del integrado | 2,7 a 5,5 V |
| Resolución de tensión de bus | 1,25 mV/LSB |
| Resolución de tensión shunt | 2,5 µV/LSB |
| Interfaz | I2C |
| Cantidad | 2 |

### Distribución dentro del proyecto

| Sensor | Dirección I2C | Función |
|---|---|---|
| INA226 número 1 | 0x44 | Medición de generación fotovoltaica |
| INA226 número 2 | 0x45 | Medición del consumo total del sistema |

### Principio de funcionamiento

El INA226 mide la caída de tensión sobre una resistencia shunt para determinar la corriente eléctrica.

$$
I=\frac{V_{shunt}}{R_{shunt}}
$$

La potencia eléctrica se determina mediante:

$$
P=VI
$$

La energía acumulada se obtiene mediante:

$$
E=\int_{t_0}^{t_f}P(t)\,dt
$$

### Justificación de selección

El INA226 permite medir digitalmente la tensión, corriente y potencia necesarias para evaluar el comportamiento energético del seguidor solar.

Se utilizan dos dispositivos para diferenciar la energía generada por el panel de la energía consumida por el sistema de seguimiento.

El rango de corriente y la resolución efectiva dependen de la resistencia shunt instalada y de la calibración realizada.

### Validación requerida

- Verificación del valor de la resistencia shunt.
- Caracterización del error de offset.
- Comparación con un multímetro de referencia.
- Pruebas con cargas resistivas conocidas.
- Medición del consumo durante el reposo.
- Medición del consumo durante el accionamiento.
- Integración de energía durante periodos prolongados.

**Referencia técnica:**

https://www.ti.com/product/INA226

---

## 7. Reloj de tiempo real DS3231

### Especificaciones técnicas

| Parámetro | Valor |
|---|---|
| Fabricante | Analog Devices / Maxim Integrated |
| Tipo | RTC compensado térmicamente |
| Dirección I2C | 0x68 |
| Alimentación del integrado | 2,3 a 5,5 V |
| Exactitud nominal | ±2 ppm entre 0 y 40 °C |
| Respaldo energético | Batería |
| Variables | Fecha y hora |

### Función dentro del proyecto

Proporcionar una referencia temporal para calcular la posición astronómica del Sol.

### Justificación de selección

El DS3231 permite conservar la información de fecha y hora independientemente de la conexión a Internet y de los reinicios del ESP32-C6.

Su implementación facilita el funcionamiento del sistema durante los periodos de Deep Sleep.

La desviación temporal deberá comprobarse mediante una referencia horaria independiente.

**Referencia técnica:**

https://www.analog.com/en/products/ds3231.html

---

## 8. Driver de potencia BTS7960

### Características técnicas

| Parámetro | Valor |
|---|---|
| Fabricante del integrado | Infineon Technologies |
| Configuración del integrado | Medio puente |
| Configuración del módulo | Puente H |
| Alimentación lógica del módulo | 5 V |
| Alimentación del motor | 12 V DC |
| Control | PWM |
| Sentidos de giro | 2 |
| Protecciones internas del integrado | Sobrecorriente y sobretemperatura |

### Terminales del módulo

| Terminal | Función |
|---|---|
| RPWM | Control PWM de un sentido de giro |
| LPWM | Control PWM del sentido contrario |
| R_EN | Habilitación del medio puente derecho |
| L_EN | Habilitación del medio puente izquierdo |
| R_IS | Diagnóstico y señal de corriente |
| L_IS | Diagnóstico y señal de corriente |
| VCC | Alimentación lógica |
| GND | Referencia de tierra |
| B+ | Positivo de alimentación del motor |
| B- | Negativo de alimentación |
| M+ | Terminal del motor |
| M- | Terminal del motor |

### Justificación de selección

El BTS7960 permite controlar el sentido de giro y la velocidad del motor mediante señales PWM.

Su implementación permite realizar correcciones angulares discretas y retornar el panel a su posición inicial.

La corriente máxima anunciada para el integrado no representa necesariamente la corriente continua admisible del módulo comercial.

### Observaciones experimentales

Durante las pruebas iniciales se identificaron dificultades en el accionamiento bidireccional y problemas de calentamiento anormal.

Se requiere verificar:

- Control en ambos sentidos.
- Compatibilidad lógica con el ESP32-C6.
- Consumo en reposo.
- Temperatura de funcionamiento.
- Corriente de arranque del motor.
- Comportamiento bajo carga.

No se utilizarán módulos que presenten calentamiento anormal u olor a quemado hasta determinar la causa de la falla.

---

## 9. Motorreductor GW4632 / JGY-370

### Características

| Parámetro | Valor |
|---|---|
| Tipo | Motor DC con reductor de tornillo sinfín |
| Alimentación nominal | 12 V DC |
| Velocidad preliminar sin carga | Aproximadamente 90 rpm |
| Control | PWM |
| Accionamiento | Bidireccional |
| Torque bajo carga | Pendiente de validación |
| Corriente de arranque | Pendiente de medición |

### Caracterización preliminar

Durante las pruebas iniciales se observaron aproximadamente tres revoluciones en dos segundos.

$$
n=\frac{3}{2}\cdot60
$$

$$
n=90\;rpm
$$

La velocidad angular equivalente es:

$$
\omega=\frac{90\cdot360^\circ}{60}
$$

$$
\omega=540^\circ/s
$$

Esta medición corresponde al motor funcionando sin la carga mecánica definitiva.

### Justificación de selección

El motorreductor de tornillo sinfín permite transmitir movimiento al eje del panel solar y puede contribuir a mantener la posición cuando el motor se encuentra desenergizado.

La capacidad de retención, el torque disponible y el consumo energético deberán comprobarse experimentalmente.

La velocidad medida es superior a la considerada inicialmente en la propuesta, por lo que se requiere ajustar el PWM y la duración de los accionamientos para obtener correcciones angulares precisas.

La referencia comercial exacta y sus dimensiones se documentarán mediante la ficha correspondiente al motor adquirido.

---

## 10. Convertidor DC-DC LM2596

### Especificaciones técnicas

| Parámetro | Valor |
|---|---|
| Topología | Buck |
| Entrada del proyecto | 12 V DC |
| Salida requerida | 5 V DC |
| Frecuencia nominal | 150 kHz |
| Corriente nominal del integrado | 3 A |
| Eficiencia del módulo | Pendiente de medición |

### Función dentro del proyecto

Reducir la tensión de alimentación principal de 12 V a 5 V para alimentar la tarjeta de desarrollo ESP32-C6 y los circuitos compatibles.

### Justificación de selección

Permite centralizar la alimentación y medir el consumo energético completo del sistema mediante el INA226 asignado a la rama de consumo.

La eficiencia energética del convertidor se determina mediante:

$$
\eta=\frac{P_{out}}{P_{in}}\cdot100
$$

$$
\eta=\frac{V_{out}I_{out}}{V_{in}I_{in}}\cdot100
$$

La capacidad de corriente y la eficiencia real dependen de los componentes del módulo, la refrigeración y las condiciones de operación.

**Referencia técnica:**

https://www.ti.com/product/LM2596

---

## 11. Fuente de alimentación

Se utiliza una fuente externa de 12 V DC durante las pruebas del prototipo.

La capacidad de corriente definitiva deberá establecerse considerando:

- Corriente de arranque del motor.
- Consumo de la electrónica.
- Consumo del driver.
- Pérdidas del convertidor.
- Margen de seguridad.

---

## 12. Panel fotovoltaico

La selección definitiva del panel se realizará después de caracterizar experimentalmente el consumo energético del seguidor solar.

Los criterios de selección serán:

- Potencia nominal.
- Tensión de circuito abierto.
- Corriente de cortocircuito.
- Punto de máxima potencia.
- Eficiencia.
- Dimensiones.
- Masa.
- Compatibilidad mecánica.
- Energía diaria esperada.

La condición energética que deberá cumplir el sistema es:

$$
E_{neta}=E_{seguidor}-E_{fijo}-E_{sistema}>0
$$

---

## 13. Distribución de interfaces

### Comunicación I2C

| Dispositivo | Dirección |
|---|---|
| AS5600 | 0x36 |
| INA226 - Panel | 0x44 |
| INA226 - Sistema | 0x45 |
| DS3231 | 0x68 |

| Señal | ESP32-C6 |
|---|---|
| SDA | GPIO 6 |
| SCL | GPIO 7 |

Las resistencias pull-up deberán mantener niveles compatibles con la lógica de 3,3 V del microcontrolador.

### Control del motor

| Señal | GPIO utilizado en pruebas |
|---|---|
| RPWM | GPIO 0 |
| LPWM | GPIO 1 |
| R_EN y L_EN | GPIO 10 |

Estas conexiones corresponden al montaje experimental y deberán verificarse en la implementación definitiva.

---

## 14. Estado de validación

| Componente | Estado |
|---|---|
| ESP32-C6 | Pruebas iniciales realizadas |
| AS5600 | Comunicación y detección magnética verificadas |
| INA226 | Mediciones preliminares realizadas |
| DS3231 | Lectura de fecha y hora verificada |
| BTS7960 | Validación bidireccional pendiente |
| Motorreductor | Pruebas preliminares sin carga |
| LM2596 | Caracterización térmica y energética pendiente |
| Panel fotovoltaico | Pendiente de selección |

---

## 15. Conclusión

Los componentes seleccionados permiten implementar la arquitectura propuesta de seguimiento solar astronómico, adquisición digital, control de posición y monitoreo energético.

La selección definitiva deberá respaldarse mediante pruebas experimentales que permitan caracterizar la exactitud de los sensores, el comportamiento del actuador y el consumo total del sistema.

El objetivo final es comprobar que la energía adicional obtenida mediante el seguimiento solar supera la energía requerida para su funcionamiento.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

