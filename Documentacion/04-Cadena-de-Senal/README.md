# 04. Cadena de señal y acondicionamiento

## 1. Introducción

La cadena de señal del seguidor solar permite transformar las variables físicas del sistema en información digital, utilizada posteriormente para el procesamiento, control de posición y evaluación del balance energético.

El sistema utiliza sensores con conversión digital integrada, permitiendo realizar la adquisición de información mediante el protocolo I2C.

## 2. Variables de instrumentación

| Variable | Unidad | Instrumento |
|---|---|---|
| Posición angular | ° | AS5600 |
| Tensión eléctrica | V | INA226 |
| Corriente eléctrica | A | INA226 |
| Potencia eléctrica | W | INA226 |
| Energía eléctrica | Wh | INA226 y procesamiento digital |
| Fecha y hora | Fecha, h, min, s | DS3231 |
| Elevación solar | ° | Cálculo astronómico |
| Azimut solar | ° | Cálculo astronómico |
| Error angular | ° | Procesamiento digital |

La elevación, el azimut y el error angular son variables calculadas, no medidas directamente por los sensores.

## 3. Cadena general de señal

```mermaid
flowchart LR
    A[Variable fisica] --> B[Sensor]
    B --> C[Acondicionamiento]
    C --> D[Adquisicion digital]
    D --> E[ESP32-C6]
    E --> F[Procesamiento]
    F --> G[Control y actuacion]
    F --> H[Visualizacion]
```

## 4. Cadena de medición angular

```mermaid
flowchart TD
    A[Posicion del panel] --> B[Eje e iman diametral]
    B --> C[Campo magnetico]
    C --> D[Sensor Hall AS5600]
    D --> E[Acondicionamiento interno]
    E --> F[Conversion digital de 12 bits]
    F --> G[Comunicacion I2C]
    G --> H[ESP32-C6]
    H --> I[Calibracion angular]
    I --> J[Posicion angular real]
```

### 4.1. Variable física

La variable principal corresponde a la posición angular del eje de rotación del panel fotovoltaico.

### 4.2. Características de la señal

| Parámetro | Valor |
|---|---|
| Sensor | AS5600 |
| Principio físico | Efecto Hall |
| Rango nominal del sensor | 0° a 360° |
| Rango mecánico del proyecto | -50° a +50° |
| Intervalo mecánico | 100° |
| Resolución digital | 12 bits |
| Códigos digitales | 0 a 4095 |
| Dirección I2C | 0x36 |

### 4.3. Resolución angular

$$
R_{\theta}=\frac{360^\circ}{2^{12}}
$$

$$
R_{\theta}=0.08789^\circ/LSB
$$

### 4.4. Sensibilidad digital

$$
S_{\theta}=\frac{4096}{360^\circ}
$$

$$
S_{\theta}=11.3778\;LSB/^\circ
$$

### 4.5. Función de transferencia ideal

$$
\theta_{RAW}=\frac{RAW\cdot360^\circ}{4096}
$$

Para obtener la posición real del panel se debe aplicar una referencia de cero, una corrección del sentido de giro y una normalización angular.

### 4.6. Acondicionamiento

El AS5600 incorpora internamente los circuitos necesarios para detectar, procesar y convertir la señal magnética.

Debido a que se utiliza su interfaz digital I2C, no se requiere un amplificador operacional ni un ADC externo.

Sin embargo, se requiere:

- Alimentación estable.
- Desacoplamiento de alimentación.
- Alineación entre el imán y el sensor.
- Separación mecánica adecuada.
- Resistencias pull-up compatibles con 3,3 V.
- Calibración digital del cero angular.

## 5. Cadena de medición energética

```mermaid
flowchart TD
    A[Corriente electrica] --> B[Resistencia shunt]
    B --> C[Tension diferencial]
    C --> D[INA226]
    E[Tension de bus] --> D
    D --> F[ADC interno de 16 bits]
    F --> G[Comunicacion I2C]
    G --> H[ESP32-C6]
    H --> I[Calculo de potencia]
    I --> J[Integracion de energia]
```

### 5.1. Principio de medición

La corriente eléctrica se determina mediante la caída de tensión producida sobre una resistencia shunt.

$$
V_{shunt}=IR_{shunt}
$$

$$
I=\frac{V_{shunt}}{R_{shunt}}
$$

### 5.2. Características de adquisición

| Parámetro | Valor nominal |
|---|---|
| Sensor | INA226 |
| Resolución ADC | 16 bits |
| Rango de tensión de bus | 0 a 36 V |
| Rango nominal de tensión shunt | Aproximadamente ±81,92 mV |
| Resolución de tensión de bus | 1,25 mV/LSB |
| Resolución de tensión shunt | 2,5 µV/LSB |
| Comunicación | I2C |

### 5.3. Resolución teórica de corriente

$$
R_I=\frac{2.5\;\mu V}{R_{shunt}}
$$

Por ejemplo, si la resistencia shunt fuera de 0,1 Ω:

$$
R_I=\frac{2.5\times10^{-6}}{0.1}
$$

$$
R_I=25\;\mu A/LSB
$$

Este resultado es ilustrativo. El valor de la resistencia shunt instalada deberá verificarse antes de establecer la resolución definitiva del sistema.

### 5.4. Potencia eléctrica

$$
P=VI
$$

### 5.5. Energía acumulada

$$
E_{Wh}\approx\sum_{k=1}^{N}
\frac{P_k+P_{k-1}}{2}
\frac{\Delta t_k}{3600}
$$

### 5.6. Distribución de las mediciones

| Dispositivo | Dirección I2C | Variable |
|---|---|---|
| INA226 - Panel | 0x44 | Generación fotovoltaica |
| INA226 - Sistema | 0x45 | Consumo energético |

El INA226 del sistema deberá medir el consumo de la electrónica, el driver, el motor y las pérdidas del convertidor DC-DC.

### 5.7. Acondicionamiento

La resistencia shunt realiza una conversión de corriente a tensión.

El INA226 incorpora la adquisición diferencial y la conversión analógica a digital.

Por tanto, no se requiere un amplificador externo para la configuración propuesta.

Se deberá verificar:

- Valor real de la resistencia shunt.
- Conexión diferencial adecuada.
- Rango máximo de corriente.
- Error de offset.
- Ruido producido por el motor.
- Saturación de la medición.
- Disipación térmica de la resistencia.

La potencia disipada en el shunt está dada por:

$$
P_{shunt}=I^2R_{shunt}
$$

## 6. Cadena de referencia temporal

```mermaid
flowchart LR
    A[Oscilador compensado] --> B[RTC DS3231]
    B --> C[I2C]
    C --> D[ESP32-C6]
    D --> E[Calculo astronomico]
    E --> F[Angulo deseado]
```

El DS3231 proporciona la fecha y hora necesarias para calcular la posición astronómica del Sol.

| Parámetro | Valor |
|---|---|
| Dirección I2C | 0x68 |
| Resolución temporal de los registros | 1 segundo |
| Exactitud nominal | ±2 ppm entre 0 y 40 °C |
| Adquisición | Digital |

La desviación temporal nominal equivalente a 2 ppm durante un día es:

$$
\Delta t=2\times10^{-6}\times86400
$$

$$
\Delta t=0.1728\;s/dia
$$

La desviación real deberá determinarse experimentalmente.

## 7. Sistema de adquisición digital

Todos los sensores principales utilizan el protocolo I2C.

| Dispositivo | Dirección hexadecimal |
|---|---|
| AS5600 | 0x36 |
| INA226 - Panel | 0x44 |
| INA226 - Sistema | 0x45 |
| DS3231 | 0x68 |

### Conexiones al ESP32-C6

| Señal | GPIO |
|---|---|
| SDA | GPIO 6 |
| SCL | GPIO 7 |

La frecuencia inicial propuesta para el bus es de 100 kHz.

Las líneas SDA y SCL deberán utilizar resistencias pull-up hacia 3,3 V. Se deberá considerar el efecto de las resistencias presentes en los diferentes módulos conectados en paralelo.

La frecuencia del bus I2C no corresponde directamente a la frecuencia de muestreo de las variables físicas.

## 8. Frecuencia de muestreo

La frecuencia de adquisición depende de la dinámica de cada variable.

| Variable | Frecuencia inicial propuesta |
|---|---|
| Ángulo durante el movimiento | 100 Hz |
| Ángulo durante el reposo | 1 Hz |
| Tensión y corriente durante el movimiento | 100 Hz |
| Tensión y corriente durante el reposo | 1 Hz |
| RTC | 1 Hz durante funcionamiento activo |
| Publicación MQTT | 0,2 Hz |

Estos valores constituyen una propuesta inicial y no representan frecuencias experimentalmente validadas.

### 8.1. Muestreo angular durante el movimiento

La velocidad preliminar del motor sin carga es de aproximadamente 90 rpm.

$$
\omega=\frac{90\cdot360^\circ}{60}
$$

$$
\omega=540^\circ/s
$$

Si se adquiere la posición a 100 Hz:

$$
T_s=\frac{1}{100}=0.01\;s
$$

El desplazamiento angular entre muestras podría alcanzar:

$$
\Delta\theta=540\cdot0.01
$$

$$
\Delta\theta=5.4^\circ
$$

Este desplazamiento puede resultar excesivo para realizar correcciones precisas.

Por tanto, será necesario reducir la velocidad efectiva del motor mediante PWM, incrementar la frecuencia de adquisición o combinar ambas estrategias.

### 8.2. Muestreo energético

Durante el accionamiento del motor se requiere una frecuencia de adquisición superior a la utilizada durante el reposo.

El objetivo es registrar los cambios de potencia y estimar adecuadamente la energía consumida durante cada corrección.

La frecuencia efectiva depende del tiempo de conversión y del promediado configurado en los INA226.

### 8.3. Periodos de Deep Sleep

Durante Deep Sleep el ESP32-C6 no realiza la adquisición convencional de datos ni mantiene activa la comunicación Wi-Fi.

Por esta razón, el consumo durante dichos intervalos deberá medirse externamente o estimarse mediante una caracterización independiente.

No se deberá considerar como cero la energía consumida durante intervalos sin adquisición.

## 9. Filtrado y procesamiento digital

Se contempla la aplicación de filtros digitales para reducir el efecto del ruido en las mediciones.

Un promedio móvil puede expresarse como:

$$
y[k]=\frac{1}{N}\sum_{i=0}^{N-1}x[k-i]
$$

El tamaño de la ventana deberá seleccionarse considerando la reducción de ruido y el retardo introducido.

Para el sensor angular se deberá tener en cuenta la discontinuidad entre 359° y 0°, utilizando una representación angular apropiada antes de realizar el filtrado.

## 10. Cadena de control y actuación

```mermaid
flowchart TD
    A[RTC y ubicacion geografica] --> B[Calculo de posicion solar]
    B --> C[Angulo deseado]
    D[AS5600] --> E[Angulo real]
    C --> F[Calculo del error angular]
    E --> F
    F --> G{Error supera umbral?}
    G -->|Si| H[Activar BTS7960]
    H --> I[Motorreductor]
    I --> J[Movimiento del panel]
    J --> D
    G -->|No| K[Motor desactivado]
```

El error de posición se calcula mediante:

$$
e_{\theta}=\theta_d-\theta_{real}
$$

El sistema activa el motor cuando el error supera el umbral definido.

El umbral definitivo deberá establecerse mediante el análisis energético y la validación experimental.

## 11. Compatibilidad eléctrica

| Elemento | Alimentación prevista |
|---|---|
| Fuente principal | 12 V DC |
| Motorreductor | 12 V DC |
| BTS7960 - potencia | 12 V DC |
| BTS7960 - lógica | 5 V DC |
| Convertidor LM2596 | 12 V a 5 V |
| ESP32-C6 Dev Module | 5 V por entrada compatible |
| Bus I2C | Lógica de 3,3 V |

La alimentación específica de los módulos de sensores deberá verificarse mediante sus esquemáticos y hojas de datos.

Todas las etapas no aisladas deberán compartir una referencia de tierra adecuada.

No se deberán aplicar señales de 5 V directamente a los GPIO del ESP32-C6.

La compatibilidad de las entradas del módulo BTS7960 con señales de 3,3 V deberá verificarse.

## 12. Riesgos técnicos

| Riesgo | Medida propuesta |
|---|---|
| Ruido generado por el motor | Desacoplamiento y separación del cableado |
| Caída de tensión durante el arranque | Fuente adecuada y verificación de alimentación |
| Reinicios del ESP32 | Diagnóstico de Brownout |
| Desalineación del imán | Ajuste mecánico y calibración |
| Saturación del INA226 | Verificación del rango del shunt |
| Offset de corriente | Calibración sin carga |
| Error temporal del RTC | Comparación con referencia independiente |
| Sobrecalentamiento del driver | Diagnóstico y sustitución si corresponde |
| Pérdida de datos durante Deep Sleep | Medición externa o estimación validada |
| Niveles lógicos incompatibles | Adaptación de niveles cuando sea necesaria |

## 13. Plan inicial de verificación

| Dispositivo | Prueba | Referencia |
|---|---|---|
| AS5600 | Medición angular | Transportador o inclinómetro |
| INA226 | Medición de tensión | Multímetro |
| INA226 | Medición de corriente | Multímetro y carga resistiva |
| DS3231 | Verificación temporal | Reloj de referencia |
| BTS7960 | Accionamiento | Giro y señales PWM |
| LM2596 | Regulación y eficiencia | Multímetro y medición de potencia |

## 14. Conclusión

La arquitectura propuesta utiliza sensores con acondicionamiento y conversión digital integrados, reduciendo la necesidad de circuitos analógicos externos.

La adquisición mediante I2C permite centralizar la información en el ESP32-C6 y utilizarla para el control de posición, la evaluación energética y el monitoreo del sistema.

La calidad de las mediciones deberá comprobarse mediante procedimientos de calibración, caracterización y validación experimental.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

