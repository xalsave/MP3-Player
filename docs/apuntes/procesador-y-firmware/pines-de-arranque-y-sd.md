# Pines de arranque y la microSD

## La idea

**Paso 1 · El chip mira unos pines al arrancar.** En el instante del reset, el ESP32 lee el nivel de los [pines de arranque](../../glosario.md#Pines%20de%20arranque) (0, 2, 5, 12 y 15) y decide cómo arrancar. Después vuelven a ser pines normales.

| Pin | Qué decide al arrancar (ESP-DS §3 ✅) |
|---|---|
| GPIO0 y GPIO2 | Arranque normal o modo programación |
| GPIO12 (MTDI) | Tensión de la flash: 0 → 3,3 V · **1 → 1,8 V** |
| GPIO15 (MTDO) y GPIO5 | Mensajes de arranque y temporización del SDIO esclavo |

**Paso 2 · La SD necesita [pull-ups](../../glosario.md#Pull-up).** Sus líneas de datos llevan resistencias a nivel alto. Si una de esas líneas cae en un pin de arranque, **el pull-up cambia la decisión de arranque**.

```mermaid
flowchart LR
  PU["Pull-up de la SD<br/>en D2 = GPIO12"] --> MT["Al arrancar:<br/>MTDI = 1"] --> V["Flash a 1,8 V"] --> X["La flash del módulo es de 3,3 V:<br/>no arranca"]
  EF["eFuse quemado<br/>(irreversible)"] -. "ignora MTDI" .-> V
```

**Paso 3 · Tres formas de conectar la SD.** Con el [SDMMC](../../glosario.md#SDMMC), los pines son **fijos**; con SPI los eliges tú.

| Opción | Pines | Riesgo al arrancar |
|---|---|---|
| SPI (VSPI) | 4, a elegir | Ninguno si evitas los de arranque |
| SDMMC 1 bit | CLK 14 · CMD 15 · D0 2 | GPIO2 con pull-up: ¿sigue entrando en modo programación? |
| SDMMC 4 bits | + D1 4 · D2 12 · D3 13 | GPIO12 con pull-up → no arranca, salvo [eFuse](../../glosario.md#eFuse) |

**La velocidad no decide:** la música pide ≈ 31 KB/s y las tres opciones van sobradas.

## En este proyecto
- En el piloto se prueban **SPI y SDMMC**: ¿arranca?, ¿programa?, ¿a qué velocidad lee? → [Arquitectura v1](../../arquitectura-v1.md), bloque 2.
- La tabla de pines (`docs/pinout.md`) tiene que respetar estos pines.

## Compruébate
1. ¿Por qué un pull-up de 10 kΩ en GPIO12 puede impedir que el ESP32 arranque, si después del arranque es un pin normal?
2. ¿Por qué la velocidad de la SD no sirve para elegir entre SPI y SDMMC en este reproductor?
3. ¿Qué tiene de malo quemar un eFuse en un prototipo?

## En mis palabras
-
