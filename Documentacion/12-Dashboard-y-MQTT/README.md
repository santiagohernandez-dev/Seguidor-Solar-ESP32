Interfaz web del seguidor solar para visualizar las mediciones del ESP32 DevKit V1 a través de MQTT y el broker EMQX.
Acceso
[Descargar archivo HTML del dashboard](./index.html). Abrir el archivo en un navegador con conexión a internet.
Funcionalidades
- Tensión, corriente, potencia y energía de las ramas del panel (INA226 0x44) y del sistema (INA226 0x45).
- Posición angular del AS5600 y estado del motor JGY-370.
- Balance energético, historial de hasta 45 minutos y exportación CSV.
- Recepción MQTT mediante WebSocket seguro (WSS), con perfiles de telemetría de 1 o 60 segundos.
La interfaz funciona en modo de monitorización remota y requiere que el ESP32 o el puente del PC publique telemetría compatible. Si no hay datos recientes, el dashboard informa su estado. La referencia angular visual puede ajustarse localmente en el navegador.
Comunicación
ESP32 / puente del PC → broker EMQX → dashboard web.

El broker de pruebas es público; no debe utilizarse para transmitir datos sensibles ni como canal de control remoto de producción.

