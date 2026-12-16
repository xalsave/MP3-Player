# Gráficos: dónde caben y cómo llegan a la pantalla

## La idea

**Paso 1 · Cuánto ocupa una pantalla.** La TFT tiene 240 × 280 píxeles. En [RGB565](../../glosario.md#RGB565) cada píxel son 2 bytes:
```
240 · 280 · 2 = 134 400 B ≈ 131 KB por pantalla completa sin comprimir
icono 32×32 = 2 KB · icono 64×64 = 8 KB
```
⏳ Confirmar en el datasheet de la TFT que el ST7789V3 admite 16 bit (la ficha solo dice "262K colores", que es 18 bit).

**Paso 2 · Dónde guardarlos.** El cuello de botella **no es el almacenamiento, es la RAM**:

| Sitio | Espacio para gráficos | Para qué |
|---|---|---|
| [Flash](../../glosario.md#Flash) 4 MB | ≈ 2,3 MB (el código ocupa ≈ 1,15 MB) → **≈ 17 pantallas sin comprimir**, muchas más en PNG o JPEG | Iconos, fuentes y la interfaz base: siempre disponibles |
| Flash 8 o 16 MB | Módulos WROOM-32E N8 / N16 | Lo mismo, con holgura |
| **microSD** | GB | **Carátulas, fondos, temas.** Se cargan cuando hacen falta |
| [SRAM](../../glosario.md#RAM) | 520 KB, **compartida con Bluetooth** | Aquí se dibuja: **no cabe una pantalla entera con holgura** |
| [PSRAM](../../glosario.md#PSRAM) | 2 MB (variantes R2) | Pantallas enteras, animaciones |

**Paso 3 · Cómo se dibuja sin una pantalla entera en RAM.**

```mermaid
flowchart LR
  SD["microSD<br/>carátula.jpg"] -- "trozos" --> DEC["Decodificar JPEG<br/>por bloques de 16×16"]
  FL["Flash<br/>iconos y fuentes"] --> LV["LVGL<br/>dibuja por franjas"]
  DEC --> BUF["Búfer pequeño en SRAM<br/>p. ej. 1/10 de pantalla ≈ 13 KB"]
  LV --> BUF
  BUF -- "DMA por SPI" --> TFT["TFT 240×280"]
```

- **Por franjas:** se dibuja un trozo, se envía por [DMA](../../glosario.md#DMA) y se reutiliza el búfer. [LVGL](../../glosario.md#LVGL) funciona así.
- **Las carátulas ya vienen en tus MP3** (JPEG de 640×640). Lo más eficiente es que el **script del PC** las reduzca (por ejemplo a 200×200) y las guarde en la SD.
- **Buses separados:** la TFT en un SPI (HSPI) y la SD en el controlador **SDMMC** o en el otro SPI (VSPI). Así dibujar no estorba a la lectura de la música.
- **La música pide poco:** MP3 V0 ≈ 31 KB/s. ⏳ Medir la velocidad real de lectura de la SD.

**Paso 4 · Las librerías van por capas.** Siempre hace falta un *driver* que mande los píxeles; LVGL es opcional y va encima.

```mermaid
flowchart TB
  APP["Tu interfaz"] --> LV["LVGL (opcional)<br/>listas, botones, animaciones"] --> DRV["Driver: LovyanGFX o TFT_eSPI<br/>píxeles por SPI + DMA"] --> TFT["TFT"]
  APP -. "sin LVGL" .-> DRV
```

[LovyanGFX](../../glosario.md#LovyanGFX) se configura desde tu código; TFT_eSPI, editando un archivo de la librería. LVGL **no es [thread-safe](../../glosario.md#Thread-safe)**: solo la usa la tarea de pantalla.

## En este proyecto
Decidido el 2026-12-16 ([arquitectura v1](../../arquitectura-v1.md)):
1. Módulo: se prototipa sin PSRAM (DevKit) y se elige en febrero con medidas.
2. SD: se prueban SDMMC y SPI en el piloto ([pines de arranque y SD](../procesador-y-firmware/pines-de-arranque-y-sd.md)).
3. **LVGL + LovyanGFX** (provisional). Las carátulas las reduce el script del PC.

## Compruébate
1. ¿Cuántas carátulas de 200×200 en RGB565 caben en 2 MB de PSRAM?
2. ¿Por qué un búfer de 1/10 de pantalla basta para mostrar una imagen completa?
3. ¿Qué pasa con el audio si la TFT y la SD comparten el mismo bus SPI y dibujas una carátula grande?

## En mis palabras
-
