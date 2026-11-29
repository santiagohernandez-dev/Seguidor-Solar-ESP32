# 09. Calibración y caracterización de sensores

## 1. Introducción

La calibración y caracterización de los sensores permite determinar la relación entre las variables físicas y las mediciones entregadas por el sistema de instrumentación.

El objetivo es identificar los errores asociados a la adquisición y establecer procedimientos que permitan mejorar la confiabilidad de las mediciones utilizadas para el control de posición y el análisis energético.

## 2. Características metrológicas

| Característica | Descripción |
|---|---|
| Rango | Valores mínimos y máximos de medición |
| Intervalo | Diferencia entre los extremos del rango |
| Sensibilidad | Variación de la salida respecto a la entrada |
| Resolución | Menor cambio distinguible |
| Exactitud | Cercanía respecto al valor de referencia |
| Precisión | Concordancia entre mediciones repetidas |
| Linealidad | Desviación respecto al comportamiento lineal |
| Repetibilidad | Concordancia bajo las mismas condiciones |
| Histéresis | Diferencia de respuesta según el sentido de recorrido |
| Deriva | Variación de la respuesta respecto al tiempo |
| Incertidumbre | Dispersión atribuible al resultado de medición |

## 3. Instrumentos que serán caracterizados

| Dispositivo | Variable | Referencia propuesta |
|---|---|---|
| AS5600 | Posición angular | Transportador o inclinómetro |
| INA226 - Panel | Tensión y corriente | Multímetro |
| INA226 - Sistema | Tensión y corriente | Multímetro |
| DS3231 | Fecha y hora | Reloj de referencia |

## 4. Calibración del AS5600

### Características nominales

| Parámetro | Valor |
|---|---|
| Rango nominal | 0° a 360° |
| Rango mecánico objetivo | -50° a +50° |
| Resolución | 12 bits |
| Posiciones por revolución | 4096 |
| Resolución angular teórica | 0,08789° |
| Sensibilidad digital teórica | 11,3778 LSB/° |
| Separación nominal imán-sensor | 2 mm |

### Conversión angular

$$
\theta_{RAW}=\frac{RAW\cdot360^\circ}{4096}
$$

### Ajuste de cero

Se establece como referencia de cero la posición horizontal del panel solar.

La posición angular corregida se obtiene mediante:

$$
\theta_{real}=\operatorname{wrap}_{180}
\left[s(\theta_{RAW}-\theta_0)\right]
$$

Donde:

- θ₀: posición angular correspondiente al cero mecánico.
- s: factor de corrección del sentido de giro, igual a +1 o -1.
- wrap: normalización angular entre -180° y +180°.

### Puntos de calibración propuestos

| Referencia angular | Lecturas propuestas |
|---:|---:|
| -50° | 5 |
| -40° | 5 |
| -30° | 5 |
| -20° | 5 |
| -10° | 5 |
| 0° | 5 |
| +10° | 5 |
| +20° | 5 |
| +30° | 5 |
| +40° | 5 |
| +50° | 5 |

El procedimiento deberá realizarse en ambos sentidos de rotación para evaluar la repetibilidad y la histéresis.

### Verificación magnética

Se deberán comprobar los indicadores de estado del AS5600:

| Indicador | Significado |
|---|---|
| MD | Imán detectado |
| ML | Campo magnético demasiado débil |
| MH | Campo magnético demasiado fuerte |

La condición esperada corresponde a MD = 1, ML = 0 y MH = 0.

## 5. Calibración de los INA226

Los monitores INA226 permiten medir las variables eléctricas utilizadas para determinar el balance energético del seguidor.

### Identificación

| Dispositivo | Dirección I2C |
|---|---|
| INA226 - Panel | 0x44 |
| INA226 - Sistema | 0x45 |

### Medición de corriente

$$
I=\frac{V_{shunt}}{R_{shunt}}
$$

La resistencia shunt deberá verificarse físicamente antes de establecer los parámetros definitivos de calibración.

### Calibración de offset

Se realizarán mediciones sin carga para determinar el desplazamiento de cero de cada sensor.

$$
I_{corregida}=I_{medida}-I_{offset}
$$

### Calibración mediante cargas resistivas

Se consideran inicialmente resistencias de 100 Ω y 330 Ω.

Para una tensión nominal de 12 V:

| Resistencia | Corriente teórica | Potencia disipada |
|---:|---:|---:|
| 330 Ω | 36,36 mA | 0,436 W |
| 100 Ω | 120 mA | 1,44 W |

Los valores anteriores son teóricos. Se deberán utilizar resistencias con potencia nominal suficiente y medir la tensión y resistencia reales.

Las mediciones deberán contrastarse con un multímetro de referencia.

### Ajuste de ganancia y offset

Se podrá utilizar un modelo de calibración lineal:

$$
I_{ref}=aI_{medida}+b
$$

Donde:

- a: factor de corrección de ganancia.
- b: corrección de offset.

Los coeficientes se determinarán experimentalmente para cada INA226.

## 6. Verificación del RTC DS3231

El RTC proporciona la referencia temporal necesaria para calcular la posición astronómica del Sol.

La exactitud nominal especificada es de ±2 ppm entre 0 y 40 °C.

La desviación temporal se determina mediante:

$$
e_t=t_{RTC}-t_{ref}
$$

La deriva expresada en partes por millón se calcula mediante:

$$
D_{ppm}=
\frac{e_{t,f}-e_{t,i}}{\Delta t}
\cdot10^6
$$

Se propone verificar la diferencia temporal después de 1, 4, 12 y 24 horas.

## 7. Análisis de errores

### Error de medición

$$
e_i=x_i-x_{ref}
$$

### Error absoluto

$$
E_a=|x_i-x_{ref}|
$$

### Error relativo porcentual

$$
E_r=\frac{|x_i-x_{ref}|}{|x_{ref}|}
\cdot100
$$

El error relativo no se aplica cuando el valor de referencia es cero.

### Media aritmética

$$
\bar{x}=\frac{1}{N}\sum_{i=1}^{N}x_i
$$

### Desviación estándar experimental

$$
s=\sqrt{
\frac{\sum_{i=1}^{N}(x_i-\bar{x})^2}{N-1}
}
$$

### Error cuadrático medio

$$
RMSE=\sqrt{
\frac{1}{N}\sum_{i=1}^{N}(x_i-x_{ref,i})^2
}
$$

### Histéresis

$$
H_{max}=\max|\bar{x}_{asc}-\bar{x}_{desc}|
$$

Estas expresiones permitirán evaluar cuantitativamente el comportamiento de los sensores.

## 8. Pruebas preliminares realizadas

- Detección del AS5600 mediante I2C.
- Verificación inicial del campo magnético.
- Lectura de posición angular.
- Detección de los dos INA226.
- Mediciones preliminares de tensión y corriente.
- Verificación del comportamiento sin carga.
- Lectura y configuración del RTC DS3231.

Estas pruebas constituyen verificaciones funcionales iniciales y no equivalen a una calibración metrológica completa.

## 9. Estado de validación

- [x] Comunicación inicial con los sensores.
- [x] Detección del imán.
- [x] Lecturas preliminares de tensión y corriente.
- [ ] Calibración angular completa.
- [ ] Curva de calibración del AS5600.
- [ ] Caracterización de repetibilidad.
- [ ] Caracterización de histéresis.
- [ ] Calibración definitiva de los INA226.
- [ ] Caracterización de la deriva temporal.
- [ ] Estimación de incertidumbre.
- [ ] Validación de las correcciones implementadas.

## 10. Conclusión

La calibración de los sensores permitirá establecer la confiabilidad de las variables utilizadas para el posicionamiento angular y la evaluación energética.

Los resultados experimentales deberán conservarse junto con las condiciones de medición, instrumentos de referencia y procedimientos utilizados.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

