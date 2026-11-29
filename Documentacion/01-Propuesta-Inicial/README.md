# 01. Propuesta inicial del proyecto

## Contexto

El proyecto surge de la necesidad de mejorar la captación de energía solar mediante un sistema de seguimiento automático, considerando el consumo energético de los componentes electrónicos y mecánicos necesarios para su funcionamiento.

## Problemática identificada

Un seguidor solar puede incrementar la energía captada por un panel fotovoltaico. Sin embargo, las correcciones excesivas de posición pueden generar un consumo energético que reduzca o elimine dicho beneficio.

## Solución propuesta

Desarrollar un seguidor solar de un eje basado en:

- Cálculo astronómico de la posición del Sol.
- Medición angular mediante el sensor magnético AS5600.
- Procesamiento y control mediante ESP32.
- Accionamiento mediante un motorreductor.
- Correcciones discretas de posición.
- Desactivación del motor durante los periodos de reposo.
- Optimización del consumo energético.

## Hipótesis del proyecto

Es posible obtener un balance energético favorable mediante una estrategia de seguimiento solar que limite los movimientos innecesarios del motor.

## Criterio de éxito

$$
E_{neta}=E_{seguidor}-E_{fijo}-E_{sistema}>0
$$

Esta condición deberá comprobarse experimentalmente durante el desarrollo del proyecto.

## Documento original

- [Medidor de Radiación Solar — Solución Balance Energético](Propuesta_Original.pdf)

## Consideraciones

La propuesta inicial constituye el punto de partida del proyecto. Las modificaciones posteriores de componentes, diseño mecánico, estrategias de control y adquisición de datos se documentarán en sus respectivas secciones.

