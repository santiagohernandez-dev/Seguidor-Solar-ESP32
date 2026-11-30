# 11. Pruebas experimentales

## Objetivo

Evaluar el funcionamiento del prototipo de seguimiento solar mediante pruebas de adquisición de datos, medición eléctrica, posicionamiento angular, accionamiento del motor y comunicación inalámbrica.

## 1. Comunicación y adquisición de datos

Se verificó la comunicación mediante el protocolo I2C durante las pruebas iniciales con el ESP32-C6.

| Componente | Dirección I2C | Resultado |
|---|---|---|
| INA226 - Panel solar | 0x44 | Detectado correctamente |
| INA226 - Consumo del sistema | 0x45 | Detectado correctamente |
| AS5600 | 0x36 | Lectura angular obtenida |
| RTC DS3231 | 0x68 | Lectura válida de fecha y hora |

## 2. Medición de variables eléctricas

Se realizaron pruebas de medición de corriente mediante los sensores INA226, comparando los resultados obtenidos con valores de referencia.

| Corriente de referencia | Corriente medida | Error relativo |
|---:|---:|---:|
| 31,56 mA | 31,62 mA | 0,190 % |
| 48,50 mA | 49,069 mA | 1,173 % |

Estos resultados corresponden a los puntos experimentales evaluados y permiten verificar el comportamiento de la instrumentación eléctrica.

## 3. Posicionamiento angular

Se comprobó el funcionamiento del sensor magnético AS5600 y la conversión de sus lecturas digitales a grados.

- Resolución digital: 12 bits.
- Cuentas por revolución: 4096.
- Resolución angular teórica: 0,0879°.
- Rango de operación establecido: -50° a +50°.
- Referencia angular: 0° en la posición horizontal del panel.
- Umbral de corrección angular: 5°.

## 4. Accionamiento del motor

Se realizaron pruebas de accionamiento del motorreductor JGY-370 mediante señales PWM generadas por el ESP32.

Durante una prueba sin carga, el motor realizó aproximadamente tres revoluciones en dos segundos, obteniendo una velocidad estimada de 90 rpm.

## 5. Validación mecánica

Se verificó el ensamblaje de la estructura fabricada mediante impresión 3D, la instalación del motorreductor, el montaje del panel solar y la ubicación del sensor angular.

## 6. Comunicación MQTT y dashboard

Se implementó una interfaz web para visualizar las variables adquiridas por el sistema mediante el protocolo MQTT y el broker EMQX.

La interfaz permite monitorizar:

- Tensión y corriente.
- Potencia instantánea y potencia media.
- Energía generada por el panel solar.
- Energía consumida por el sistema.
- Balance energético.
- Posición angular del panel.
- Estado del motor.
- Historial de mediciones.
- Exportación de datos en formato CSV.

## 7. Resultados experimentales

Las pruebas realizadas permitieron verificar la adquisición de señales, la comunicación con los sensores, la medición de variables eléctricas, el posicionamiento angular, el accionamiento del motor y la visualización de datos mediante la interfaz web.

Los resultados constituyen una validación funcional inicial del prototipo. La evaluación definitiva del balance energético requiere mediciones durante periodos prolongados de operación.

## Documentación

[Informe de pruebas experimentales (PDF)](./Informe_Pruebas_Experimentales.pdf)

Las fotografías del montaje y las capturas del dashboard se encuentran en el apartado 13 — Evidencias y resultados del repositorio.
