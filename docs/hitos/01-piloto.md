# Hito 1 · Piloto: C3 + TFT + DFPlayer + KCX

**Objetivo:** montar la v1 en protoboard y **juzgarla con datos**: ¿seguimos con KCX o pasamos a ESP32 clásico?, y ¿qué alimentación usamos?
**Plazo:** diciembre – enero · **Datos de las piezas:** [`../componentes.md`](../componentes.md)

Las pruebas van **por orden de riesgo**: primero lo que puede tumbar la arquitectura.
Cada prueba se hace en un chat propio y deja su entrada en el [diario](../diario/).

| # | Prueba | Criterio para darla por buena | Estado |
|---|---|---|---|
| **P1** | **KCX + 770NC.** Fuente de laboratorio a 5 V, 100 µF en +5V, audio del móvil o el PC por jack | Se empareja y se vuelve a conectar solo; sin ruido audible; latencia aceptable para escuchar música | ☐ |
| P1b | *(Si P1 falla, o en paralelo)* **ESP32 clásico → 770NC**: demo A2DP con un tono de prueba | Se empareja y suena limpio | ☐ |
| P2 | **DFPlayer + C3 por UART.** SD en FAT32 con `01/001.mp3`… | Responde a los comandos; arranque (aviso `0x3F`) medido; polaridad de BUSY medida; nivel de TX con VCC a 5 V ≤ 3,3 V | ☐ |
| P3 | **DFPlayer → KCX** (DAC_L/R → AUDIO_L/R, AGND por hilo propio) | Suena bien con los 770NC. Tono de 1 kHz: volumen del DFPlayer con el que el RMS llega a ≈ 0,71 V sin pasarse | ☐ |
| P4 | **TFT por SPI** desde el C3 | Pinta texto y una lista; sin parpadeo visible | ☐ |
| P5 | **Encoder + botón de atrás** | Se mueve por un menú sin saltos (rebotes resueltos) | ☐ |
| P6 | **Todo junto con el elevador de 5 V** | Escucha comparada: elevador frente a fuente de laboratorio, ¿se oye ruido? | ☐ |
| P7 | **Consumo por bloque** (multímetro en serie) | Tabla en reposo y reproduciendo: C3, TFT (con y sin luz de fondo), DFPlayer y KCX | ☐ |

## Material
- Devboards: ESP32-C3 SuperMini, ESP32 con CP2102 (comprobar que es WROOM-32).
- TFT, DFPlayer, KCX, encoder y pulsador.
- microSD de 32 GB como máximo, en FAT32. Archivos MP3 y un **tono de 1 kHz** para las medidas.
- Condensadores de 100 µF (≥ 10 V) y resistencias variadas.
- Protoboard y cables. Fuente de laboratorio y multímetro.

## Juicio final (al acabar)
| Pregunta | Respuesta | Basada en |
|---|---|---|
| ¿KCX o ESP32 clásico? | | P1, P1b, P3, P6 |
| ¿Arquitectura de alimentación? | | P6, P7 |
| ¿Cabe todo en un bolsillo? | | Medidas de las piezas |

## Reparto
- **Montaje, medidas y juicio:** tú.
- **Firmware:** el esqueleto y los drivers (UART del DFPlayer, TFT, encoder) los hace Claude; la lógica de la interfaz y del control, tú.
