# El ESP32 por dentro

Nota de fundamentos: lo que hay que saber del chip para entender el firmware. Se lee en 5 pasos, y cada paso usa el anterior.
Los datos son del [datasheet](../../componentes.md) (ESP-DS). Los términos en azul llevan al [glosario](../../glosario.md).

---

## Paso 1 · Qué hay dentro del chip

```mermaid
flowchart LR
  subgraph CHIP["Chip ESP32-D0WD-V3"]
    direction TB
    C0["Núcleo 0<br/>CPU LX6 240 MHz"]
    C1["Núcleo 1<br/>CPU LX6 240 MHz"]
    RAM["SRAM 520 KB<br/>(rápida, se borra)"]
    ROM["ROM 448 KB<br/>(arranque, fija)"]
    PER["Periféricos<br/>UART · SPI · ADC · PCNT · SDMMC · I2S"]
    RADIO["Radio 2,4 GHz<br/>Bluetooth + Wi-Fi"]
  end
  FLASH["Flash 4 MB<br/>(fuera del chip, no se borra)"]
  C0 & C1 --- RAM
  C0 & C1 --- PER
  CHIP -- "SPI0/1" --- FLASH
  PER --- PINES["Pines GPIO"]
```

- **2 [núcleos](../../glosario.md#Núcleo):** dos CPU completas. Pueden hacer dos cosas **a la vez de verdad**.
- **[Periféricos](../../glosario.md#Periférico):** bloques de hardware con una función fija. La CPU los configura y ellos **trabajan solos**.
- **La flash está fuera del chip** (dentro de la tapa metálica del módulo) y se lee por SPI.

## Paso 2 · Las memorias: cada una para una cosa

| Memoria | Tamaño | ¿Se borra al apagar? | Velocidad | Qué guarda aquí |
|---|---|---|---|---|
| [SRAM](../../glosario.md#RAM) | 520 KB | Sí | Muy rápida | Variables, [búferes](../../glosario.md#Búfer), la pila Bluetooth |
| [Flash](../../glosario.md#Flash) | 4 MB | No | Media (con caché) | El programa, [NVS](../../glosario.md#NVS) y lo que se incruste |
| [PSRAM](../../glosario.md#PSRAM) | 0 (2 MB en variantes R2) | Sí | Más lenta que la SRAM | Gráficos grandes |
| microSD | GB | No | Lenta | Música, imágenes, temas |

**Idea clave:** la SRAM es pequeña y la comparte todo el mundo; la pila Bluetooth se lleva una buena parte. ⏳ Medir cuánta queda libre (`ESP.getFreeHeap()`).

## Paso 3 · Periféricos, DMA e interrupciones

La CPU **no mueve cada bit**: le encarga el trabajo a un periférico y sigue con otra cosa.

| Mecanismo | Qué hace | Ejemplo aquí |
|---|---|---|
| **Periférico** | Hace una tarea fija en hardware | El [PCNT](../../glosario.md#PCNT) cuenta los pasos del encoder solo |
| [DMA](../../glosario.md#DMA) | Copia memoria ↔ periférico sin la CPU | Enviar una imagen a la TFT por SPI |
| [Interrupción](../../glosario.md#Interrupción) | El hardware avisa a la CPU, que para un momento | Se ha pulsado el botón de atrás |

## Paso 4 · FreeRTOS: muchas tareas, 2 núcleos

[FreeRTOS](../../glosario.md#FreeRTOS) reparte la CPU entre **[tareas](../../glosario.md#Tarea)**. Puede haber muchas más tareas que núcleos.

**Analogía:** un cocinero (núcleo) con varios platos (tareas). Cuando un plato está "en el horno" (la tarea espera), atiende otro. Si se quema algo urgente, lo deja todo.

Tres reglas:
1. **Una tarea que espera no gasta CPU.** Está *bloqueada* (esperando datos o hueco en un búfer) y el planificador pone otra.
2. **Manda la [prioridad](../../glosario.md#Prioridad).** Si se despierta una tarea más prioritaria, interrumpe a la que está corriendo.
3. **Las tareas se hablan con colas.** Una mete un mensaje ("siguiente pista") y otra lo saca. Así no se pisan los datos.

## Paso 5 · Quién hace qué en el reproductor

Hoy (la demo) hay dos trabajos. En el reproductor serán cuatro. **Propuesta para discutir** en la arquitectura v1:

```mermaid
flowchart LR
  subgraph N0["Núcleo 0"]
    BT["Pila Bluetooth<br/>(Bluedroid)<br/>pide audio cada 30 ms"]
  end
  subgraph N1["Núcleo 1"]
    AU["Tarea AUDIO · prioridad alta<br/>SD → Helix → PCM"]
    UI["Tarea PANTALLA · prioridad baja<br/>menús y dibujo en la TFT"]
  end
  subgraph HW["Hardware (sin CPU)"]
    ENC["PCNT: encoder"]
    BOT["Interrupción: botón atrás"]
    DMA["DMA: píxeles → TFT"]
  end
  AU -- "búfer PCM" --> BT
  ENC -- "cola de eventos" --> UI
  BOT -- "cola de eventos" --> UI
  UI -- "cola: play, siguiente…" --> AU
  UI --> DMA
  BT -- "AVRCP: botones de los auriculares" --> AU
```

**Por qué funciona:**
- La tarea de **audio** pasa la mayor parte del tiempo **bloqueada** (el búfer está lleno). En esos ratos, la de **pantalla** usa el núcleo 1.
- Si la pantalla está dibujando y el búfer se vacía, el audio **la interrumpe** porque tiene más prioridad. **Se puede ver un menú lento, pero no oír un corte.**
- El encoder y los botones **no necesitan tarea propia**: los detecta el hardware y meten eventos en una cola.

⏳ **A medir para cerrar la propuesta:** % de CPU de Helix, tiempo de dibujar una pantalla y RAM libre.

## Compruébate
1. ¿Por qué no hace falta una tarea dedicada a leer el encoder?
2. Si la tarea de pantalla tuviera **más** prioridad que la de audio, ¿qué pasaría al dibujar una carátula grande?
3. ¿Qué memoria usarías para: la lista de canciones, la carátula que se está mostrando y el volumen guardado al apagar?
4. ¿Por qué la pila Bluetooth va en otro núcleo y no comparte el 1?

## En mis palabras
-
