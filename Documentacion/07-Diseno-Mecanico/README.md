# 07. Diseño mecánico e impresión 3D

## 1. Descripción general

El diseño mecánico corresponde a un seguidor solar de un eje horizontal, desarrollado para orientar un panel fotovoltaico mediante un motorreductor y medir su posición angular utilizando un sensor magnético AS5600.

La estructura fue diseñada considerando la facilidad de fabricación mediante impresión 3D, la estabilidad, la alineación de los componentes y la reducción del esfuerzo mecánico requerido por el motor.

## 2. Características del diseño

| Parámetro | Característica |
|---|---|
| Modelo seleccionado | Modelo A |
| Número de ejes | 1 |
| Eje de rotación | Horizontal |
| Rango angular objetivo | -50° a +50° |
| Recorrido angular objetivo | 100° |
| Método de fabricación | Impresión 3D |
| Actuador | Motorreductor GW4632 / JGY-370 |
| Sensor angular | AS5600 |
| Separación nominal imán-sensor | 2 mm |
| Montaje del panel | Plataforma de soporte |

## 3. Componentes mecánicos

| Elemento | Función |
|---|---|
| Base principal | Proporcionar estabilidad al conjunto |
| Soporte del motor | Fijar y posicionar el motorreductor |
| Base del motor | Integrar el accionamiento con la estructura |
| Soporte del panel | Sostener el panel fotovoltaico |
| Soporte del AS5600 | Mantener el sensor alineado con el imán |
| Eje de rotación | Transmitir el movimiento |
| Rodamiento | Facilitar la rotación y soportar las cargas |
| Imán diametral | Proporcionar la referencia magnética |
| Tornillería | Fijar los elementos mecánicos |

## 4. Criterios de diseño

- Estabilidad estructural.
- Alineación del eje de rotación.
- Reducción de esfuerzos sobre el motor.
- Facilidad de montaje y desmontaje.
- Reducción del material de impresión.
- Compatibilidad con los componentes electrónicos.
- Posibilidad de instalar paneles de diferentes dimensiones.
- Reducción del torque asociado al desequilibrio mecánico.

## 5. Integración del sensor angular

El sensor AS5600 se instala sobre un soporte fijo ubicado en el extremo opuesto al motorreductor.

El imán diametral se encuentra asociado al eje móvil, permitiendo medir la posición angular mediante la variación de la orientación del campo magnético.

La separación nominal de diseño entre el imán y el sensor es de 2 mm.

La alineación y la intensidad del campo magnético deberán verificarse durante la calibración.

## 6. Consideraciones energéticas

La distribución de masa del conjunto móvil influye directamente en el torque requerido durante las correcciones angulares.

El torque gravitatorio máximo asociado al desequilibrio puede expresarse como:

$$
\tau_{max}=mgd
$$

Donde:

- m: masa del conjunto móvil.
- g: aceleración gravitatoria.
- d: distancia entre el eje de rotación y el centro de masa.

Se busca reducir esta distancia para disminuir el esfuerzo del motor y favorecer un balance energético positivo.

## 7. Fabricación mediante impresión 3D

Las piezas estructurales fueron modeladas y exportadas en formato STL para su fabricación mediante impresión 3D.

Durante el desarrollo se realizaron modificaciones geométricas, ajustes de montaje y cambios estéticos respecto al diseño conceptual inicial.

Los archivos STL correspondientes a la versión fabricada constituyen la referencia geométrica del prototipo.

## 8. Validación mecánica

Las piezas impresas presentaron un ajuste satisfactorio durante la comprobación inicial, sin interferencias reportadas.

La validación mecánica completa deberá incluir:

- Alineación del eje.
- Estabilidad del conjunto.
- Verificación del recorrido angular.
- Comportamiento bajo el peso del panel.
- Precisión de posicionamiento.
- Consumo del motor bajo carga.
- Capacidad de mantener la posición con el motor desenergizado.

## 9. Archivos de diseño

Esta sección contiene:

- Planos mecánicos y dimensiones del modelo seleccionado.
- Archivos STL utilizados para la impresión 3D.

Se conserva la versión fabricada del diseño, evitando incorporar modelos preliminares descartados.

---

**Universidad Nacional de Colombia — Sede Manizales**

**Asignatura:** Instrumentación Electrónica

**Integrantes:**

- Jaime Santiago Hernández Barrera.
- Francisco Figueroa Cilvera.
- Wladimir Julian Revelo Cadena.

**Año:** 2026.

