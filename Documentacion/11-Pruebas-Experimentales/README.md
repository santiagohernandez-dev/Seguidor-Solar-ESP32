# 11. Pruebas experimentales y validación del prototipo

## 1. Introducción

Durante el desarrollo del seguidor solar se realizaron diferentes pruebas experimentales para comprobar el funcionamiento de los componentes electrónicos, la estructura mecánica, la adquisición de datos y el accionamiento del motor.

Las pruebas permitieron identificar problemas de implementación y establecer ajustes para mejorar el funcionamiento del prototipo.

## 2. Objetivos de las pruebas

- Verificar el funcionamiento individual de los componentes.
- Comprobar la comunicación entre los dispositivos.
- Evaluar el comportamiento del motorreductor.
- Verificar el montaje mecánico.
- Comprobar la adquisición de variables físicas.
- Evaluar el posicionamiento angular.
- Caracterizar el consumo energético.
- Identificar y corregir problemas de implementación.

## 3. Pruebas de comunicación I2C

Se realizó una prueba de detección de los dispositivos conectados al ESP32-C6.

| Dispositivo | Dirección I2C | Resultado |
|---|---|---|
| AS5600 | 0x36 | Detectado |
| INA226 - Panel | 0x44 | Detectado |
| INA226 - Sistema | 0x45 | Detectado |
| DS3231 | 0x68 | Detectado |

Los cuatro dispositivos fueron reconocidos mediante el bus I2C.

## 4. Pruebas del motorreductor

Se realizaron pruebas de accionamiento del motor utilizando una alimentación de 12 V DC y el driver BTS7960.

Durante las pruebas iniciales sin carga se observaron aproximadamente tres revoluciones en dos segundos.

$$
n=\frac{3}{2}\cdot60=90\;rpm
$$

La velocidad angular equivalente fue:

$$
\omega=\frac{90\cdot360^\circ}{60}
=540^\circ/s
$$

Este comportamiento permitió identificar la necesidad de controlar la duración de los pulsos y la velocidad efectiva del motor para realizar correcciones angulares precisas.

## 5. Pruebas de posicionamiento angular

Se utilizó el sensor AS5600 para verificar el desplazamiento angular del eje.

Una vez instalado el sensor en la maqueta, se estableció la posición de referencia mediante un instrumento de nivelación.

Se determinaron las siguientes posiciones:

| Posición | Referencia |
|---|---:|
| Inclinación hacia el este | +50° |
| Posición plana y nivelada | 0° |
| Inclinación hacia el oeste | -50° |

El recorrido angular de operación establecido fue de 100°.

La medición angular permite implementar la realimentación necesaria para el control de posición.

## 6. Validación mecánica

Las piezas de la estructura fueron fabricadas mediante impresión 3D a partir de los archivos STL desarrollados.

Se comprobó inicialmente:

- Compatibilidad dimensional de las piezas.
- Ajuste de los componentes.
- Montaje del motorreductor.
- Integración del soporte del sensor angular.
- Ausencia de interferencias reportadas durante el montaje inicial.

Los archivos correspondientes a la versión fabricada se encuentran en la sección de diseño mecánico.

## 7. Pruebas de adquisición energética

Se realizaron mediciones preliminares de tensión y corriente utilizando los dos monitores INA226.

Las pruebas incluyeron:

- Lecturas sin carga.
- Verificación del offset de corriente.
- Comparación con un multímetro.
- Pruebas con cargas resistivas.
- Aplicación de factores de corrección.
- Cálculo de potencia instantánea.
- Integración de energía acumulada.

Los resultados de calibración se encuentran documentados en la sección correspondiente.

## 8. Pruebas del reloj de tiempo real

Se verificó la comunicación con el RTC DS3231 y se realizó el ajuste manual de la fecha y la hora.

Para la aplicación de seguimiento solar, las diferencias temporales del orden de pocos segundos se consideraron despreciables frente a los intervalos de corrección angular.

## 9. Pruebas de funcionamiento integrado

La integración del sistema contempla:

- Lectura de fecha y hora.
- Cálculo astronómico de la posición solar.
- Determinación de la orientación requerida.
- Lectura de la posición angular real.
- Accionamiento del motor.
- Monitoreo energético.
- Comunicación inalámbrica.
- Gestión del consumo energético.

## 10. Problemas identificados durante el desarrollo

| Problema | Acción implementada o considerada |
|---|---|
| Reinicios del ESP32 durante el accionamiento | Revisión de las conexiones y alimentación |
| Accionamiento en un único sentido | Diagnóstico del driver BTS7960 |
| Velocidad elevada del motor | Ajuste de PWM y duración de los pulsos |
| Error de medición del INA226 | Aplicación de factores de calibración |
| Desplazamiento del cero angular | Calibración sobre la maqueta |
| Desajuste temporal del RTC | Configuración manual de fecha y hora |
| Calentamiento del driver | Revisión eléctrica y térmica del módulo |
| Consumo elevado durante el reposo | Evaluación de estrategias de Deep Sleep |

Los problemas de calentamiento y accionamiento bidireccional requieren una comprobación específica antes de considerar validado el driver.

## 11. Evaluación energética

Se estableció una metodología de comparación entre dos condiciones de funcionamiento:

| Condición | Duración prevista |
|---|---:|
| Sin Deep Sleep | 4 horas |
| Con Deep Sleep | 4 horas |

La evaluación considera la potencia promedio, energía acumulada, número de correcciones y tiempo de funcionamiento del motor.

Los resultados calculados del modelo energético se presentan en la sección de balance energético, diferenciándolos de las mediciones experimentales.

## 12. Conclusiones

Las pruebas realizadas permitieron comprobar el funcionamiento inicial de los sensores, la comunicación digital, el accionamiento del motor y la integración mecánica del prototipo.

La experimentación permitió identificar aspectos relevantes relacionados con la alimentación, la velocidad del actuador, la calibración de los sensores y el consumo energético.

Estos resultados constituyen la base para la integración y validación del sistema de seguimiento solar.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

