11 — Pruebas experimentales
Proyecto de Instrumentación Electrónica — Seguidor solar mediante modelo astronómico.
Objetivo
Comprobar la adquisición de datos, el funcionamiento de los sensores, el accionamiento del motor, el montaje mecánico y la recepción de telemetría en la interfaz web.
Registro de pruebas
Prueba	Resultado documentado	Alcance
Comunicación I2C	AS5600 (0x36), DS3231 (0x68), INA226 (0x44 y 0x45) detectados	Pruebas de banco con ESP32-C6
AS5600	RAW = 3891; MD = 1, ML = 0, MH = 0	Detección del imán y lectura angular
DS3231	OSF = 0; lectura del 27/11/2026 a las 18:22:02	Lectura temporal válida, no ensayo de deriva
INA226	31,62 mA frente a 31,56 mA de referencia; 49,069 mA frente a 48,50 mA	Comparaciones eléctricas consignadas en el informe
Motorreductor	Aproximadamente 3 vueltas en 2 s (90 rpm)	Ensayo sin carga; no equivale a velocidad con el panel instalado
Montaje físico	Panel, estructura impresa y motor instalados; electrónica montada en protoboard	Evidencias fotográficas del apartado 13
Dashboard y MQTT	Captura con tensión, corriente, potencia, energía, ángulo y estado del motor	Evidencia de visualización; no ensayo continuo de disponibilidad


Comprobación de la conversión angular
En la captura de la interfaz del 30/11/2026 se observa una lectura RAW de 791 y una referencia de cero de 206 cuentas. La conversión nominal en ese punto es:

\(\theta=(791-206)\frac{360^\circ}{4096}=51,42^\circ\)

El resultado concuerda con los 51,4° mostrados en el dashboard. Esta comparación verifica la coherencia de la conversión digital, no la exactitud angular frente a un patrón independiente.
Documentación y evidencias
- [Informe de pruebas experimentales](Informe_Pruebas_Experimentales.pdf): procedimiento, resultados de banco, adquisición eléctrica e incidencias.
- Apartado 09: calibración de sensores.
- Apartado 12: implementación del dashboard y MQTT.
- Apartado 13: fotografías del panel, montaje electrónico y captura de la interfaz.
Alcance de los resultados
Las pruebas descritas corresponden a ensayos funcionales de banco e integración del prototipo. Las cifras de dimensionamiento energético no constituyen mediciones de un ensayo completo de 24 horas ni una comparación experimental entre panel fijo y panel con seguimiento. La captura del dashboard indica «Sin datos recientes», por lo que se conserva como evidencia de la interfaz y de una lectura recibida, no de continuidad de la comunicación.
