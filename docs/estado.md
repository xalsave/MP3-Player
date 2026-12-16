# Estado del proyecto

Tablero único: **qué toca después, qué queda y qué está por decidir**. Lo lee `/empezar` y lo actualiza `/cerrar`.
**Actualizado:** 2026-12-16 · **Hito en curso:** [1 · Piloto](hitos/01-piloto.md) (dic – ene)

---

## ▶ Siguiente sesión

**Reescribir el plan de pruebas del hito 1** para la v1 con el ESP32 clásico. Lo escribes tú, y Claude revisa y te pregunta el porqué de cada criterio.
Material: «Lo que queda abierto» en [arquitectura-v1.md](arquitectura-v1.md) y la tabla actual del [hito 1](hitos/01-piloto.md), que aún es la del Plan A.

Después: **tabla de pines** en `docs/pinout.md`.

## Cola de tareas · hito 1

| # | Tarea | Notas |
|---|---|---|
| 1 | Reescribir el plan de pruebas del hito 1 | ▶ siguiente |
| 2 | Tabla de pines (`docs/pinout.md`) | Respetar los pines de arranque y los de la flash ([apunte](apuntes/procesador-y-firmware/pines-de-arranque-y-sd.md)) |
| 3 | Pruebas del piloto | Las define el plan nuevo: SD (SPI y SDMMC), «atrás», PCNT, CPU de Helix, RAM con LVGL, consumo |
| 4 | ¿La librería A2DP puede mandar el volumen a los auriculares? | Para la rueda en «escuchando ahora» |
| 5 | Estudiar el circuito de encendido suave | Decide qué botón enciende |
| 6 | Leer qué módulo pone en la tapa del DevKit | Pendiente en [componentes.md](componentes.md) |

## Decisiones abiertas

| Decisión | Cuándo | Se decide con |
|---|---|---|
| SD por SPI o por SDMMC | Piloto | Arranque, programación y velocidad de las dos |
| Reparto de tareas (núcleos y prioridades) | Piloto | % de CPU de Helix y tiempo de redibujo de LVGL |
| Rueda por sondeo o por interrupción | Piloto | Girar rápido y pulsar corto: ¿se pierde algo? |
| «Atrás»: cruz de 4 o pulsación larga | Piloto | Navegar un rato con cada una |
| Qué botón enciende | Al estudiar el circuito | Circuito de encendido suave |
| Variante del módulo (N4/N8/N16, con PSRAM o sin ella) | Febrero | RAM y flash libres con BT + LVGL |
| Alimentación: LDO, elevador + LDO o buck-boost | Febrero | Consumo de la demo y autonomía |
| ¿El ST7789V3 admite RGB565? | Antes de la UI | Datasheet del controlador |

Las ya tomadas están en [CLAUDE.md](../CLAUDE.md) («Decisiones») y en [arquitectura-v1.md](arquitectura-v1.md).

## Deberes de aprendizaje

- [ ] «En mis palabras» y «Compruébate» de los [apuntes](apuntes/README.md) del 14, 15 y 16 de diciembre.
- [ ] Entrada del diario del 2026-12-15 (demo A2DP): no tiene entrada.

## Calendario

| Cuándo | Qué |
|---|---|
| dic – ene | Hito 1 · Piloto |
| feb (IELTS el 26) | Tabla de pines, módulo, alimentación y esquema en KiCad |
| mar | PCB fabricada, montaje, caja 3D, medidas y README |

## Más adelante (después de la v1)

- App de PC tipo iTunes para cargar música (evolución del script de la SD).
- Rueda capacitiva tipo iPod (disco frontal).
- AAC por Bluetooth.

## Últimas sesiones

| Fecha | Sesión |
|---|---|
| 2026-12-16 | [Arquitectura v1 con el ESP32 clásico](diario/2026-12-16.md) |
| 2026-12-15 | Demo A2DP: ESP32 clásico → Tune 770NC (sin entrada en el diario) |
| 2026-12-14 | [Arranque de la fase de diseño](diario/2026-12-14.md) |
