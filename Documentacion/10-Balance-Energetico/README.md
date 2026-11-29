# 10. Balance energético y dimensionamiento fotovoltaico

## 1. Introducción

El balance energético constituye el principal criterio de evaluación del seguidor solar.

El objetivo no consiste únicamente en incrementar la captación de energía fotovoltaica, sino en garantizar que la energía adicional obtenida mediante el seguimiento sea superior al consumo de los componentes electrónicos y electromecánicos.

## 2. Distribución de la medición energética

Se implementaron dos monitores INA226 para diferenciar la generación fotovoltaica del consumo del sistema.

| Dispositivo | Dirección I2C | Función |
|---|---|---|
| INA226 - Panel | 0x44 | Medición de generación fotovoltaica |
| INA226 - Sistema | 0x45 | Medición del consumo total |

La arquitectura de medición considera la alimentación del motor, los sensores, el microcontrolador, el driver y el convertidor DC-DC.

## 3. Presupuesto energético

| Componente | Condición de consumo |
|---|---|
| ESP32-C6 | Procesamiento, comunicación y reposo |
| AS5600 | Adquisición angular |
| INA226 - Panel | Monitoreo energético |
| INA226 - Sistema | Monitoreo energético |
| DS3231 | Referencia temporal |
| BTS7960 | Reposo y accionamiento |
| Motorreductor GW4632 | Correcciones angulares |
| LM2596 | Pérdidas de conversión |

La estrategia de funcionamiento busca mantener desenergizado el motor durante la mayor parte del día.

## 4. Potencia instantánea

La potencia eléctrica se determina mediante:

$$
P(t)=V(t)I(t)
$$

Donde:

- P: potencia eléctrica [W].
- V: tensión eléctrica [V].
- I: corriente eléctrica [A].

## 5. Energía acumulada

La energía se obtiene mediante la integración de la potencia respecto al tiempo.

$$
E=\int_{t_0}^{t_f}P(t)\,dt
$$

Para la adquisición digital se utiliza una aproximación trapezoidal:

$$
E_{Wh}=\sum_{k=1}^{N}
\frac{P_k+P_{k-1}}{2}
\frac{\Delta t_k}{3600}
$$

El resultado se expresa en Wh.

## 6. Consumo durante las correcciones angulares

La energía consumida durante cada accionamiento del motor se determina mediante:

$$
E_{correccion}=\frac{1}{3600}
\int_{t_i}^{t_f}P_{motor}(t)\,dt
$$

La energía diaria asociada al movimiento corresponde a la suma de las correcciones y del retorno a la posición inicial.

$$
E_{movimiento}=
\sum_{k=1}^{N}E_{correccion,k}
+E_{retorno}
$$

Reducir la cantidad de movimientos innecesarios permite disminuir el consumo energético.

## 7. Criterio de corrección angular

La pérdida geométrica ideal de captación directa respecto a la orientación óptima alcanzable se expresa mediante:

$$
L=1-\cos(e_{\theta})
$$

Para una pérdida máxima del 5 %:

$$
e_{\theta}=\arccos(0.95)
$$

$$
e_{\theta}\approx18.19^\circ
$$

Este criterio corresponde a una pérdida relativa de captación directa, no a un error angular del 5 % respecto al intervalo mecánico.

La selección del umbral debe considerar tanto la pérdida de captación solar como la energía consumida durante las correcciones.

## 8. Estrategias de bajo consumo

Se consideraron dos estrategias de funcionamiento:

### Funcionamiento convencional

- ESP32-C6 activo.
- Adquisición periódica de sensores.
- Comunicación mediante Wi-Fi y MQTT.
- Motor activado únicamente durante las correcciones.

### Funcionamiento con Deep Sleep

- Activación periódica del microcontrolador.
- Cálculo de la posición solar.
- Verificación de la posición angular.
- Corrección del motor cuando corresponde.
- Transmisión de información.
- Retorno al estado de bajo consumo.

El RTC DS3231 mantiene la referencia temporal durante los periodos de reposo.

## 9. Comparación energética

La metodología de evaluación establece dos ensayos de cuatro horas.

| Ensayo | Duración | Condición |
|---|---:|---|
| A | 4 horas | Sin Deep Sleep |
| B | 4 horas | Con Deep Sleep |

Las variables de comparación son:

- Corriente promedio.
- Potencia promedio.
- Energía total consumida.
- Número de correcciones.
- Tiempo de accionamiento del motor.
- Tiempo de funcionamiento activo.
- Tiempo de reposo.

La reducción porcentual del consumo se determina mediante:

$$
Ahorro=\frac{E_A-E_B}{E_A}\cdot100
$$

La comparación requiere condiciones equivalentes de operación.

Durante Deep Sleep, el consumo deberá contabilizarse mediante medición externa o una caracterización independiente del estado de reposo.

## 10. Estimación del consumo durante 24 horas

El consumo diario se determina considerando los diferentes estados de funcionamiento del sistema.

$$
E_{24h}=\sum_{i=1}^{N}P_it_i
$$

Donde los tiempos se expresan en horas y corresponden a estados de funcionamiento independientes.

$$
\sum_{i=1}^{N}t_i=24\;h
$$

Se consideran los periodos de seguimiento diurno, reposo nocturno, comunicación inalámbrica, correcciones angulares y retorno del panel.

El consumo del sistema completo no debe sumarse nuevamente al consumo individual de sus componentes.

## 11. Balance energético neto

La energía adicional obtenida mediante el seguimiento solar se expresa como:

$$
E_{adicional}=E_{seguidor}-E_{fijo}
$$

El balance energético neto corresponde a:

$$
E_{neta}=E_{seguidor}-E_{fijo}-E_{sistema}
$$

| Resultado | Interpretación |
|---|---|
| E_neta > 0 | Seguimiento energéticamente favorable |
| E_neta = 0 | Equilibrio energético |
| E_neta < 0 | Seguimiento energéticamente desfavorable |

La comparación debe realizarse utilizando paneles y condiciones eléctricas y ambientales equivalentes.

## 12. Dimensionamiento del panel fotovoltaico

La energía diaria generada puede estimarse mediante:

$$
E_{FV}=P_{nominal}\cdot HSP\cdot PR
$$

Donde:

- P_nominal: potencia nominal del panel [Wp].
- HSP: horas solares pico [h].
- PR: factor de rendimiento del sistema.

Para una ganancia relativa de seguimiento g, la energía adicional estimada es:

$$
E_{adicional}=P_{nominal}\cdot HSP\cdot PR\cdot g
$$

La potencia nominal mínima necesaria para alcanzar el equilibrio energético se estima mediante:

$$
P_{min}=
\frac{E_{sistema}}{HSP\cdot PR\cdot g}
$$

Para obtener un balance energético estrictamente positivo, la potencia seleccionada deberá superar este valor.

La selección también debe considerar las dimensiones del panel, su masa y la capacidad mecánica de la estructura.

El balance energético favorable y la autonomía energética constituyen criterios diferentes.

## 13. Indicadores de desempeño

| Indicador | Unidad |
|---|---|
| Potencia instantánea | W |
| Potencia promedio | W |
| Energía generada | Wh |
| Energía consumida | Wh |
| Energía por corrección | mWh |
| Consumo diario | Wh/día |
| Ganancia energética | % |
| Ahorro mediante Deep Sleep | % |
| Balance energético neto | Wh |
| Potencia nominal del panel | Wp |

## 14. Conclusión

La arquitectura propuesta permite evaluar el comportamiento energético del seguidor solar mediante la adquisición de tensión, corriente y potencia.

La combinación del seguimiento astronómico, la realimentación angular, las correcciones discretas y las estrategias de bajo consumo constituye la base para optimizar el aprovechamiento de la energía fotovoltaica.

La evaluación del balance energético permite establecer las condiciones necesarias para seleccionar un panel adecuado y determinar la conveniencia del seguimiento solar.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

