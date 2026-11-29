# 02. Fundamentos teóricos y matemáticos

## 1. Introducción

El funcionamiento del seguidor solar se fundamenta en la geometría solar, la conversión fotovoltaica de energía, la instrumentación electrónica, los sistemas de control y la optimización del consumo energético.

A diferencia de un sistema de seguimiento basado en sensores de intensidad luminosa, nuestro proyecto determina la posición del Sol mediante cálculos astronómicos y verifica la orientación del panel mediante un sensor angular absoluto.

## 2. Irradiancia y radiación solar

La irradiancia solar representa la potencia radiante incidente por unidad de superficie.

$$
G=\frac{P_{radiante}}{A}
$$

Donde:

- G: irradiancia solar [W/m²].
- P: potencia radiante incidente [W].
- A: superficie de captación [m²].

La irradiación corresponde a la energía radiante acumulada por unidad de superficie durante un intervalo de tiempo.

$$
H=\int_{t_0}^{t_f}G(t)\,dt
$$

Generalmente se expresa en Wh/m² o kWh/m².

## 3. Conversión de energía fotovoltaica

La potencia eléctrica generada por un panel solar puede aproximarse mediante:

$$
P_{FV}=\eta A G_{POA}
$$

Donde:

- η: eficiencia de conversión fotovoltaica.
- A: área efectiva del panel.
- G_POA: irradiancia incidente sobre el plano del panel.

La potencia real también depende de la temperatura, las condiciones ambientales y el punto de operación eléctrico del panel.

## 4. Posición astronómica del Sol

La posición solar puede determinarse a partir de:

- Latitud geográfica.
- Longitud geográfica.
- Fecha.
- Hora.
- Zona horaria.

Las principales variables astronómicas son:

| Variable | Símbolo | Unidad |
|---|---|---|
| Latitud | φ | Grados |
| Longitud | λ | Grados |
| Declinación solar | δ | Grados |
| Ángulo horario | ω | Grados |
| Elevación solar | α | Grados |
| Azimut solar | A | Grados |
| Ángulo cenital | z | Grados |

### 4.1. Declinación solar

Una aproximación de la declinación solar es:

$$
\delta \approx 23.45^\circ
\sin\left(\frac{360^\circ(284+n)}{365}\right)
$$

Donde n representa el número del día del año.

### 4.2. Ángulo horario

$$
\omega=15^\circ(t_{solar}-12)
$$

La hora solar debe determinarse considerando la longitud geográfica y la ecuación del tiempo.

### 4.3. Elevación solar

$$
\alpha=\arcsin(\sin\phi\sin\delta+
\cos\phi\cos\delta\cos\omega)
$$

### 4.4. Ángulo cenital

$$
z=90^\circ-\alpha
$$

### 4.5. Azimut solar

El azimut representa la dirección horizontal del Sol, medida desde el norte geográfico.

| Dirección | Azimut |
|---|---:|
| Norte | 0° |
| Este | 90° |
| Sur | 180° |
| Oeste | 270° |

Los cálculos astronómicos deberán contrastarse con una referencia independiente, como NOAA o pvlib.

## 5. Seguimiento solar de un eje

El sistema dispone de un único eje horizontal de rotación. Por tanto, no puede orientar el panel independientemente en azimut y elevación.

Para un eje horizontal orientado norte-sur, el ángulo óptimo se obtiene proyectando la posición solar sobre el plano perpendicular al eje de rotación.

$$
S_E=\cos(\alpha)\sin(A)
$$

$$
S_U=\sin(\alpha)
$$

$$
\theta_d=\operatorname{atan2}(S_E,S_U)
$$

Se adopta la siguiente convención angular:

| Posición | Ángulo |
|---|---:|
| Inclinación máxima hacia el este | +50° |
| Panel horizontal | 0° |
| Inclinación máxima hacia el oeste | -50° |

El rango mecánico objetivo es:

$$
-50^\circ\leq\theta_d\leq50^\circ
$$

El recorrido angular total es de 100°.

La orientación física del eje y el sentido de giro deberán verificarse durante el montaje definitivo.

## 6. Ángulo de incidencia solar

La componente directa de la irradiancia incidente sobre el panel depende del ángulo entre los rayos solares y el vector normal a su superficie.

$$
G_{directa,POA}=DNI\max(0,\cos\beta)
$$

Donde:

- DNI: irradiancia directa normal.
- β: ángulo de incidencia solar.

La expresión anterior no incluye las componentes difusa y reflejada de la irradiancia.

## 7. Error angular y criterio de corrección

El error de seguimiento se define como:

$$
e_\theta=\theta_d-\theta_{real}
$$

El motor solamente debe activarse cuando se supere un umbral de error previamente establecido.

$$
|e_\theta|>\theta_{umbral}
$$

Cuando el error se encuentra dentro del margen permitido, el motor permanece desenergizado.

### 7.1. Pérdida por desalineación

Respecto a la posición óptima alcanzable por el eje, sin saturación mecánica, la pérdida relativa ideal de la componente directa puede expresarse como:

$$
L=(1-\cos e_\theta)\times100
$$

| Error angular | Pérdida ideal |
|---:|---:|
| 1° | 0.015 % |
| 5° | 0.381 % |
| 10° | 1.519 % |
| 15° | 3.407 % |
| 18.195° | 5.000 % |
| 20° | 6.031 % |
| 30° | 13.397 % |

Si se admite una pérdida geométrica ideal máxima del 5 %:

$$
1-\cos(e_\theta)=0.05
$$

$$
e_\theta=\arccos(0.95)
$$

$$
e_\theta\approx18.195^\circ
$$

Este criterio debe distinguirse de un error del 5 % respecto al intervalo angular del sistema.

### 7.2. Intervalo entre correcciones

El intervalo de corrección puede estimarse mediante:

$$
T_c\approx\frac{\theta_{umbral}}
{|\dot{\theta}_d|}
$$

La velocidad angular de referencia no es necesariamente constante.

El intervalo definitivo deberá calcularse a partir de la trayectoria solar proyectada y comprobarse experimentalmente.

## 8. Medición angular mediante AS5600

El AS5600 es un sensor magnético absoluto que permite medir la orientación angular de un imán asociado al eje de rotación.

### Resolución

$$
N=2^{12}=4096
$$

$$
R_\theta=\frac{360^\circ}{4096}
$$

$$
R_\theta=0.08789^\circ/LSB
$$

### Sensibilidad digital teórica

$$
S=\frac{4096}{360^\circ}
$$

$$
S=11.3778\;LSB/^\circ
$$

### Conversión de la lectura digital

$$
\theta_{RAW}=\frac{RAW\times360^\circ}{4096}
$$

La posición real requiere aplicar el desplazamiento de calibración, el sentido de giro y la normalización angular correspondiente.

La resolución teórica no representa necesariamente la exactitud real del sistema.

## 9. Adquisición de tensión y corriente

El proyecto utiliza dos monitores INA226:

| Dispositivo | Dirección I2C | Función |
|---|---|---|
| INA226 - Panel | 0x44 | Medición de generación fotovoltaica |
| INA226 - Sistema | 0x45 | Medición del consumo del seguidor |

La corriente se determina a partir de la caída de tensión sobre una resistencia shunt.

$$
I=\frac{V_{shunt}}{R_{shunt}}
$$

La potencia eléctrica instantánea se calcula mediante:

$$
P=VI
$$

La resistencia shunt deberá verificarse físicamente antes de establecer la calibración definitiva.

## 10. Medición de energía eléctrica

La energía consumida o generada durante un intervalo se obtiene integrando la potencia respecto al tiempo.

$$
E=\int_{t_0}^{t_f}P(t)\,dt
$$

Para muestras discretas se puede utilizar la integración trapezoidal:

$$
E_{Wh}\approx\sum_{k=1}^{N}
\frac{P_k+P_{k-1}}{2}
\frac{\Delta t_k}{3600}
$$

Donde:

- P: potencia en vatios.
- Δt: intervalo entre muestras en segundos.
- E: energía acumulada en Wh.

Los intervalos sin mediciones deberán registrarse y no considerarse automáticamente como periodos de consumo nulo.

## 11. Balance energético

El criterio fundamental del proyecto consiste en comprobar que la energía adicional obtenida mediante el seguimiento solar sea superior a la energía consumida por el sistema.

$$
E_{adicional}=E_{seguidor}-E_{fijo}
$$

$$
E_{neta}=E_{adicional}-E_{sistema}
$$

Por tanto:

$$
E_{neta}=E_{seguidor}-E_{fijo}-E_{sistema}
$$

| Condición | Interpretación |
|---|---|
| E_neta > 0 | Seguimiento energéticamente favorable |
| E_neta = 0 | Equilibrio energético |
| E_neta < 0 | Seguimiento energéticamente desfavorable |

La energía del panel fijo deberá obtenerse mediante una referencia experimental comparable o un modelo debidamente validado.

## 12. Presupuesto energético

El consumo total del sistema incluye:

- Microcontrolador ESP32-C6.
- Sensor AS5600.
- RTC DS3231.
- Dos monitores INA226.
- Driver BTS7960.
- Motorreductor.
- Pérdidas del convertidor DC-DC.
- Comunicación inalámbrica.

$$
E_{sistema}=\sum_{i=1}^{N}E_i
$$

La medición global mediante el INA226 del sistema deberá incluir todas estas cargas, evitando contabilizarlas dos veces.

## 13. Estrategias de bajo consumo

Se consideran las siguientes estrategias:

- Correcciones angulares discretas.
- Desactivación del motor durante el reposo.
- Reducción de movimientos innecesarios.
- Balanceo mecánico del panel.
- Uso del modo Deep Sleep del ESP32-C6.
- Comunicación inalámbrica por intervalos.
- Retorno controlado a la posición inicial.

Se plantea comparar dos pruebas experimentales:

| Prueba | Duración | Estrategia |
|---|---:|---|
| A | 4 horas | Sin Deep Sleep |
| B | 4 horas | Con Deep Sleep |

El ahorro energético se determinará mediante:

$$
Ahorro=\frac{E_A-E_B}{E_A}\times100
$$

Las pruebas deberán realizarse bajo condiciones comparables de operación y accionamiento.

## 14. Fundamentos mecánicos

El torque gravitatorio asociado al desequilibrio del panel está dado por:

$$
\vec{\tau}=\vec{r}\times m\vec{g}
$$

Su magnitud máxima puede aproximarse mediante:

$$
\tau_{max}=mgd
$$

Donde:

- m: masa del conjunto móvil.
- g: aceleración gravitatoria.
- d: distancia entre el eje de rotación y el centro de masa.

Ubicar el centro de masa cerca del eje permite disminuir el torque requerido y favorecer la reducción del consumo energético.

## 15. Características metrológicas

El sistema de instrumentación deberá evaluarse considerando:

- Rango de medición.
- Intervalo de medición.
- Sensibilidad.
- Resolución.
- Exactitud.
- Precisión.
- Linealidad.
- Repetibilidad.
- Histéresis.
- Deriva.
- Incertidumbre de medición.

El error experimental de una medición se calculará respecto a una referencia conocida:

$$
e_i=x_i-x_{ref}
$$

Estas características se desarrollarán posteriormente en la sección de calibración y validación experimental.

## 16. Referencias técnicas

- [NOAA - Solar Position Calculator](https://gml.noaa.gov/grad/solcalc/)
- [NOAA - General Solar Position Calculations](https://www.gml.noaa.gov/grad/solcalc/solareqns.PDF)
- [Sandia National Laboratories - Basic Solar Position Models](https://pvpmc.sandia.gov/modeling-guide/1-weather-design-inputs/sun-position/basic-solar-position-models/)
- [pvlib - Single Axis Tracking](https://pvlib-python.readthedocs.io/en/stable/reference/generated/pvlib.tracking.singleaxis.html)

---

Universidad Nacional de Colombia — Sede Manizales.

Instrumentación Electrónica, 2026.
