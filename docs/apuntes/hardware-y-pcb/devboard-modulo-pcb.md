# Devboard, módulo y PCB

## La idea
| Nivel | Qué es | Cuándo se usa |
|---|---|---|
| **Chip** | El silicio (ESP32-C3, ESP32…) | Solo con diseño de radiofrecuencia propio |
| **Módulo** | Chip + flash + cristal + antena, certificado (WROOM, C3-MINI…) | **PCB final** |
| **Devboard** | Módulo + regulador + USB + botones + pines | **Prototipo** en protoboard |

**Integrar el módulo** = diseñar tú lo que trae la devboard:
1. Regulador a 3,3 V y desacoplo.
2. Reset (R y C en el pin EN) y botón o punto de arranque (BOOT).
3. Programación: el **C3 tiene USB nativo** (D+/D− directo al USB-C); el **ESP32 clásico no**, y necesita un chip USB-serie o un conector para un adaptador.
4. Zona libre de cobre bajo la antena.

## Cómo se hace una PCB
1. **Esquema** en KiCad → 2. **Huellas** → 3. **Layout** y comprobación de reglas (DRC) → 4. **Gerbers** → 5. **Fabricación** online (5 placas mínimo, una o dos semanas) → 6. **Montaje** (a mano o por el fabricante, PCBA) → 7. **Puesta en marcha por partes**: alimentación → microcontrolador → resto.

La primera placa casi siempre tiene algún fallo: hay que pedirla con margen para una v1.1.

## En este proyecto
- Piloto con devboards. PCB final con módulo, si la caja lo pide. Se decide tras el piloto.

## Compruébate
1. ¿Por qué no se puede pinchar un WROOM en una protoboard?
2. ¿Qué tendría que llevar de más tu PCB con un ESP32 clásico que no haga falta con un C3?

## En mis palabras
- *(2026-12-14)* Una vez que tengamos el ganador, se pasará a una PCB insertando el módulo (el chip, la flash y el cristal bajo el blindaje metálico, más la antena, que queda fuera del metal) y se prescindirá de la devboard, que está más orientada al prototipado.
