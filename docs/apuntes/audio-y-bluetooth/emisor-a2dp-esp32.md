# Emisor A2DP con el ESP32 clásico

Cómo funciona la demo `firmware/pruebas/a2dp_mp3` (2026-12-15) y qué hace falta para que sea el diseño final.

## La idea

Antes de leer: [El ESP32 por dentro](../procesador-y-firmware/esp32-por-dentro.md) (núcleos, memorias y tareas).

```mermaid
flowchart LR
  FL["Flash (XIP)<br/>clip.mp3 · 1,68 MB"] -- "512 B" --> HX
  subgraph N1["Núcleo 1 · loop()"]
    HX["Helix<br/>MP3 → PCM 16 bit"]
  end
  HX -- "se para si está lleno" --> BUF["Búfer PCM<br/>24 kB ≈ 140 ms"]
  subgraph N0["Núcleo 0 · pila Bluetooth"]
    CB["alPedirAudio<br/>nunca espera"] --> SBC["Codificador SBC<br/>328 kbps"]
  end
  BUF -- "cada 30 ms" --> CB
  SBC -- "A2DP" --> AUR["Tune 770NC"]
  AUR -- "AVRCP: play/pausa, ±pista, volumen" --> CB
```

Términos: [Helix](../../glosario.md#Helix), [PCM](../../glosario.md#PCM), [SBC](../../glosario.md#SBC), [XIP](../../glosario.md#XIP), [búfer](../../glosario.md#Búfer), [A2DP](../../glosario.md#A2DP), [AVRCP](../../glosario.md#AVRCP).

**[Productor y consumidor](../../glosario.md#Productor-consumidor).** Hay dos tareas que van a ritmos distintos, una en cada núcleo, y las une un búfer:

| Tarea | Núcleo | Regla |
|---|---|---|
| `loop()` decodifica MP3 → PCM | 1 (`CONFIG_ARDUINO_RUNNING_CORE=1`) | **Puede esperar.** Si el búfer está lleno, se queda parada: así el Bluetooth marca el ritmo |
| La pila BT pide audio | 0 (`CONFIG_BT_BLUEDROID_PINNED_TO_CORE=0`) | **Nunca espera.** Si falta audio, manda silencio (en el oído es un corte) |

- La pila BT pide audio cada **30 ms** (`BTC_MEDIA_TIME_TICK_MS`, ESP-IDF 4.4.7), es decir, unas 1323 tramas L+R cada vez.
- **El búfer es un compromiso:** más grande aguanta mejor los tirones, pero añade retardo. Con 24 kB son 24576 / 176400 B/s ≈ **140 ms** de audio.

## Cómo usa la placa

| Recurso | Uso |
|---|---|
| **Flash 4 MB** | Tabla `huge_app`: programa de 3 MB (código ≈ 1,15 MB + clip). El MP3 va **dentro del binario** (`embed_files`) y se lee directamente desde la flash, sin copiarlo a RAM (*XIP*, mapeado en memoria) |
| **NVS** (20 kB de la flash) | Guarda la última dirección BT (`connected_bda`) y las claves de emparejamiento |
| **RAM** | 41 kB estáticos + búfer de 24 kB + lo que reserva la pila BT |
| **UART0 → CP2102** | Monitor serie y programación. Las líneas DTR/RTS mueven EN y GPIO0: por eso **abrir el puerto reinicia la placa** |
| **Radio** | Bluetooth clásico BR/EDR (A2DP + AVRCP), con la antena de la placa |
| **GPIO** | Ninguno más: los controles son virtuales (serie) o vienen de los auriculares |

**Conexión:** la primera vez **busca** dispositivos (*inquiry*) y se conecta a uno cuyo nombre contenga "770" o "JBL". Después **llama directamente** a la dirección guardada (*page*), sin necesidad de modo emparejamiento.

**AVRCP (control):** los auriculares hacen de mando (CT) y el ESP32 de aparato (TG). Llegan `PLAY`, `PAUSE`, `FORWARD` y `BACKWARD`. El volumen va aparte: es *absolute volume*, lo aplican los auriculares y el ESP32 solo recibe un aviso.

## Datos técnicos que hemos sacado

| Magnitud | Valor | Por qué |
|---|---|---|
| PCM | 44,1 kHz · 16 bit · 2 canales = **1411 kbps** | 44100 × 16 × 2 |
| Rango dinámico de 16 bit | ≈ 96 dB (≈ 98 dB con senoidal a fondo de escala) | 6,02·N (+1,76) |
| SBC | Joint stereo, 16 bloques, 8 subbandas, bitpool 53 → **328 kbps** (compresión ≈ 4,3:1) | Ver la cuenta abajo |
| Retardo del búfer propio | ≈ 140 ms | Sin contar los búferes de la pila y de los auriculares → ⏳ medir |
| Volumen digital | Bajar *x* dB en 16 bit = perder *x*/6,02 bits | 60 % ≈ −4,4 dB ≈ 0,7 bits; 10 % ≈ −20 dB ≈ 3,3 bits |

**Trama SBC** (joint stereo, 8 subbandas, 2 canales):
```
bytes = 4 + (4·8·2)/8 + ⌈(8 + 16·bitpool)/8⌉ = 4 + 8 + 107 = 119 B   (bitpool 53)
tramas/s = 44100 / (16·8) = 344,5    →    119 · 8 · 344,5 ≈ 328 kbps
```

**Por qué el volumen se deja a los auriculares:** el ESP32 manda los 16 bits enteros y los auriculares atenúan después, en su DSP o su DAC. Si se atenuara antes de codificar, se perderían bits por el camino.

**Plan A frente a Plan B:**
```mermaid
flowchart LR
  subgraph A["Plan A · hay un tramo analógico"]
    direction LR
    A1["SD"] --> A2["DFPlayer<br/>MP3 → DAC"] -- "analógico:<br/>aquí entran rizado y masa" --> A3["KCX<br/>ADC 80 dB → SBC"] --> A4["Auriculares"]
  end
  subgraph B["Plan B · todo digital"]
    direction LR
    B1["SD"] --> B2["ESP32<br/>MP3 → PCM → SBC"] -- "digital" --> B4["Auriculares<br/>(único DAC)"]
  end
```

## Qué hace falta para que sea el diseño final

1. ✅ **Decidido el 2026-12-16: la v1 es el ESP32 clásico.** Arquitectura: [arquitectura-v1.md](../../arquitectura-v1.md).
2. **Hardware:**
   - Módulo **WROOM-32E**, que no tiene USB nativo: hace falta un chip USB-serie (CP2102 o CH340) o un conector de programación.
   - Ranura microSD por SPI o SDMMC (se prueban las dos en el piloto).
   - TFT en su propio bus SPI.
   - Rueda (encoder), 3 botones de pista, switch HOLD y encendido suave.
   - Batería leída por un pin de **ADC1** (el ADC2 no funciona con el Wi-Fi activo; mejor no depender de él).
   - Regulador de 3,3 V que aguante los picos de la radio → ⏳ comprobar la corriente en el datasheet.
3. **Pines:** el ESP32 tiene más que el C3, pero con trampas: GPIO6–11 son de la flash, GPIO34–39 solo sirven de entrada, y algunos son de arranque (0, 2, 5, 12, 15). Todo va en `docs/pinout.md`.
4. **Firmware:**
   - Leer de la SD (FAT) en vez de la flash, y volver a la tabla de particiones por defecto.
   - Lista de pistas, con siguiente/anterior = cambio de pista.
   - ~~Títulos leídos directamente de las etiquetas ID3~~ → **decidido el 2026-12-16:** el script del PC genera el índice de títulos y las carátulas reducidas ([arquitectura v1](../../arquitectura-v1.md)).
   - Informar a los auriculares de si está sonando o en pausa (notificación AVRCP).
   - Quitar los registros de depuración (`CORE_DEBUG_LEVEL`).
5. **Medidas pendientes:**
   - Consumo con BT activo
   - Carga de CPU de Helix
   - RAM libre
   - Retardo total
   - Bitpool real
   - Alcance
6. **Fallos conocidos de la librería** (ESP32-A2DP 1.8.12):
   - Imprime un falso error en `set_psth_cmd_filter`.
   - Viene sin reconexión automática y no guarda la dirección hasta que se activa.
7. **Licencias:**
   - ESP32-A2DP: Apache 2.0.
   - arduino-libhelix: GPLv3, y el núcleo Helix es RPSL (RealNetworks).
   - Con GPLv3, el código del repo debe ser compatible si se distribuye. Para un portfolio abierto no es un problema, pero hay que saberlo.

## Compruébate
1. ¿Por qué la función que pide el Bluetooth **no puede** esperar a que haya datos, y la del decodificador sí?
2. Si se duplica el búfer a 48 kB, ¿qué se gana y qué se pierde?
3. ¿Por qué abrir el monitor serie reinicia el ESP32?
4. ¿Cuántos bits pierdes si pones el volumen al 25 % en el ESP32 en vez de en los auriculares?
5. ¿Por qué en el Plan B el rizado del elevador ya no puede oírse por los auriculares?

## En mis palabras
-
