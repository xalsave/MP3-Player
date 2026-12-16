# Arquitectura v1 · ESP32 clásico

**Decidido el 2026-12-16:** la v1 la hace un **ESP32 clásico** que decodifica el MP3 y lo emite por Bluetooth. Salen el DFPlayer, el KCX y el ESP32-C3.
**Por qué:** la demo `firmware/pruebas/a2dp_mp3` suena bien con los Tune 770NC, todo el camino es digital (no hay tramo analógico en el que se cuele ruido) y el ESP32 hace A2DP estándar. Detalles: [Emisor A2DP con el ESP32](apuntes/audio-y-bluetooth/emisor-a2dp-esp32.md).

Antes de leer: [El ESP32 por dentro](apuntes/procesador-y-firmware/esp32-por-dentro.md) · Datos de las piezas: [componentes.md](componentes.md)

**Estado de cada decisión:**
- ✅ decidido
- 🟡 provisional: se eligió sin poder comprobarlo y se revisa con el piloto
- 🔬 se decide con una prueba o una medida del piloto
- 📅 se decide en febrero, con datos

---

## De un vistazo

```mermaid
flowchart LR
  subgraph PC["PC"]
    SCR["Script de la SD<br/>44,1 kHz · carátulas · índice"]
  end
  SD["microSD<br/>SPI o SDMMC 🔬"]
  subgraph ESP["ESP32 clásico (módulo 📅)"]
    AU["Tarea audio<br/>SD → Helix → PCM"]
    UI["Tarea pantalla<br/>LVGL + LovyanGFX 🟡"]
    BT["Pila Bluetooth<br/>PCM → SBC"]
  end
  TFT["TFT 240×280<br/>SPI"]
  CTRL["Controles<br/>rueda · 3 botones · HOLD"]
  AUR["Auriculares"]
  SCR --> SD --> AU --> BT -- "A2DP" --> AUR
  AUR -- "AVRCP" --> BT
  UI --> TFT
  CTRL --> UI
  UI -- "cola" --> AU
```

Términos: [SDMMC](glosario.md#SDMMC), [Helix](glosario.md#Helix), [PCM](glosario.md#PCM), [SBC](glosario.md#SBC), [LVGL](glosario.md#LVGL), [LovyanGFX](glosario.md#LovyanGFX), [A2DP](glosario.md#A2DP), [AVRCP](glosario.md#AVRCP), [cola](glosario.md#Cola).

```mermaid
flowchart LR
  USB["USB-C único"] --> CAR["Cargador LiPo<br/>(en la PCB)"] --> BAT["LiPo"] --> REG["Regulador 3,3 V 📅"] --> TODO["ESP32 · TFT · SD"]
  USB --> USBS["Chip USB-serie<br/>+ reset automático"] -- "UART0" --> TODO
  ENC["Encendido suave"] -.-> REG
```

---

## 1 · Módulo · 🟡 📅

| Decisión | Por qué |
|---|---|
| **Se prototipa con el DevKit** que ya tengo (ESP32-D0WD-V3, 4 MB, sin PSRAM) | Lo que funciona en el módulo pequeño funciona en cualquiera mayor; al revés, no |
| **El módulo de la PCB se elige en febrero**, con la RAM y la flash libres medidas con BT + LVGL | El DevKit nunca es el aparato: el aparato es la PCB con el módulo soldado |
| No se reservan GPIO16/17 para PSRAM | Si al final hace falta PSRAM, la tabla de pines se rehace |

Datos para decidir (WROOM-DS ✅ y guía de la DevKitC ✅):

| Opción | Flash | [PSRAM](glosario.md#PSRAM) | Coste en pines |
|---|---|---|---|
| WROOM-32E N4 / N8 / N16 | 4 / 8 / 16 MB | — | Ninguno |
| WROOM-32E N4R2 / N8R2 / N16R2 | 4 / 8 / 16 MB | 2 MB | **IO16** (va a la PSRAM) |
| WROVER-E (placa DevKitC-VE) | 8 MB | 8 MB | **GPIO16 y GPIO17** |

## 2 · microSD · 🔬

**Se prueban las dos en el piloto: SPI y SDMMC.** La música pide ≈ 31 KB/s, así que la velocidad no decide nada: deciden **los pines**.

```mermaid
flowchart LR
  A["SPI (VSPI)<br/>4 pines a elegir"] --> A1["Arranca siempre"]
  B["SDMMC 1 bit<br/>CLK 14 · CMD 15 · D0 2"] --> B1["GPIO2 es de arranque:<br/>¿sigue programando?"]
  C["SDMMC 4 bits<br/>+ D1 4 · D2 12 · D3 13"] --> C1["GPIO12 (MTDI) con pull-up<br/>→ flash a 1,8 V → no arranca<br/>(salvo quemar un eFuse)"]
```

[Pines de arranque](glosario.md#Pines%20de%20arranque), [pull-up](glosario.md#Pull-up), [eFuse](glosario.md#eFuse). Fuente: ESP-DS §4.8.10 y §3 ✅.

## 3 · Pantalla, gráficos y carátulas

| Decisión | Estado | Por qué |
|---|---|---|
| **LVGL + LovyanGFX**: LVGL monta la interfaz y LovyanGFX envía los píxeles por SPI + [DMA](glosario.md#DMA) | 🟡 | Piezas estándar (listas, barra de progreso) y encoder integrado. ⏳ Medir la RAM con BT activo |
| **El script del PC prepara las carátulas** (reducidas, p. ej. a 200×200) **y el índice de títulos**, y los guarda en la SD | ✅ | El script ya hace falta para remuestrear a 44,1 kHz. El ESP32 solo lee archivos pequeños y listos, sin analizar ID3 ni decodificar JPEG de 640×640 mientras suena la música |
| Iconos y fuentes en la flash; carátulas en la SD | ✅ | [Gráficos y memoria](apuntes/interfaz-y-controles/graficos-y-memoria.md) |

⏳ Sigue pendiente confirmar que el ST7789V3 admite [RGB565](glosario.md#RGB565): el datasheet del panel no trae el del controlador.

## 4 · Tareas y entradas · 🔬

Regla fija: **[LVGL no es *thread-safe*](glosario.md#Thread-safe)**. Todo lo que toca la pantalla sale de **una sola tarea**; las demás le mandan mensajes por colas.

**Punto de partida** (el de [El ESP32 por dentro](apuntes/procesador-y-firmware/esp32-por-dentro.md), paso 5), por confirmar con medidas:

```mermaid
flowchart LR
  subgraph N0["Núcleo 0"]
    BT["Pila Bluetooth"]
  end
  subgraph N1["Núcleo 1"]
    AU["Audio · prioridad alta"]
    UI["Pantalla (LVGL) · prioridad baja"]
  end
  PCNT["PCNT: rueda"] --> UI
  BOT["Botones + HOLD"] --> UI
  UI -- "cola: play, pista, volumen" --> AU
  AU -- "cola: título, tiempo" --> UI
  AU -- "búfer PCM" --> BT
```

| Pregunta | Cómo se decide |
|---|---|
| ¿Audio y pantalla comparten el núcleo 1? | 🔬 Medir el % de CPU de Helix y lo que tarda LVGL en redibujar una pantalla |
| ¿La rueda por [PCNT](glosario.md#PCNT) y los botones por [sondeo](glosario.md#Sondeo) desde LVGL, o por [interrupción](glosario.md#Interrupción)? | 🔬 Girar rápido y pulsar corto con cada versión: ¿se pierde algo? |

## 5 · Controles · ✅ (salvo lo marcado)

```mermaid
flowchart TB
  R["Rueda lateral (encoder)"] --> R1["Menús: moverse · clic = aceptar"]
  R --> R2["«Escuchando ahora»: volumen"]
  B["3 botones mecánicos"] --> B1["Anterior · play/pausa · siguiente"]
  AT["Atrás 🔬"] --> AT1["Cruz de 4 botones (arriba = atrás)"]
  AT --> AT2["Pulsación larga de la rueda"]
  H["Switch HOLD (2 posiciones)"] --> H1["El ESP32 ignora botones y rueda"]
  E["Encendido suave"] --> E1["Pulsador: cuál, según el circuito 🔬"]
```

| Control | Notas |
|---|---|
| Botones **mecánicos** ([tact switch](glosario.md#Tact%20switch)) | Descartados los [capacitivos](glosario.md#Sensor%20capacitivo): solo hay 10 pines táctiles (0, 2, 4, 12–15, 27, 32 y 33), varios de arranque o de SDMMC, y Espressif avisa de su inmunidad limitada (ESP-DS §4.9.3 ✅). Además, en el bolsillo dan toques falsos |
| Volumen con la rueda | El volumen lo aplican los auriculares ([absolute volume](glosario.md#Absolute%20volume)): el ESP32 solo manda la orden. ⏳ Comprobar que la librería puede enviarla |
| Rueda y [antirrebote](glosario.md#Antirrebote) | En [cuadratura](glosario.md#Cuadratura), un rebote suma +1 y −1 y se anula. Los botones sí necesitan antirrebote |
| [HOLD](glosario.md#HOLD) de 2 posiciones | Como el encendido va por pulsador, el switch no apaga nada: basta con ON · HOLD |
| [Encendido suave](glosario.md#Encendido%20suave) | El ESP32 decide cuándo apagar y antes guarda la pista y la posición. Qué botón lo hace se decide al estudiar el circuito |

## 6 · Alimentación · 📅

**La candidata «5 V a todo» se descarta:** existía porque el KCX necesitaba ≥ 3,5 V. Ahora todo va a 3,3 V (ESP32 2,3–3,6 V con fuente ≥ 500 mA ✅; panel TFT 2,5–3,3 V ✅). Además, con el audio digital **el rizado ya no se puede oír**: los criterios pasan a ser la autonomía y la sencillez.

| Opción | Rendimiento | Problema |
|---|---|---|
| LiPo → [LDO](glosario.md#LDO) 3,3 V | 3,3 / 4,2 = 79 % (llena) · 3,3 / 3,7 = 89 % | Deja de regular al final de la descarga. ⏳ ¿Cuánta carga se pierde? |
| LiPo → elevador 5 V → LDO | 3,3 / 5 = 66 % × el del elevador (⏳) | Convierte dos veces |
| LiPo → [buck-boost](glosario.md#Buck-boost) 3,3 V | Alto en todo el rango (⏳ datasheet) | Un chip y una bobina más que diseñar y medir |

- **El cargador va en la PCB** (consecuencia del USB-C único, ver 7). La placa cargadora comprada solo sirve para el piloto.
- Corrientes: radio BT TX ≈ 130 mA típ. ✅ · luz de la TFT hasta 60 mA ✅ · microSD ⏳.

## 7 · Programación · ✅

**Un único USB-C carga y programa**, como el DevKit. En la PCB van el chip [USB-serie](glosario.md#CP2102) y el [reset automático](glosario.md#Reset%20automático) (DTR/RTS → EN/GPIO0).

---

## Lo que queda abierto (material para el plan del piloto)

| Qué | Para decidir |
|---|---|
| RAM y flash libres con BT + LVGL | El módulo de la PCB (1) |
| SD por SPI y por SDMMC: ¿arranca?, ¿programa?, velocidad | La conexión de la SD (2) |
| % de CPU de Helix · tiempo de redibujo de LVGL | El reparto de tareas (4) |
| Rueda: PCNT con sondeo frente a interrupción | Las entradas (4) |
| Atrás: cruz de 4 frente a pulsación larga | Los controles (5) |
| Consumo de la demo: reposo, reproduciendo, luz de la TFT sí/no | La alimentación (6) |
| ¿La librería puede mandar el volumen a los auriculares? | El volumen con la rueda (5) |

**Siguiente paso:** la tabla de pines en `docs/pinout.md`.

## Más adelante (después de la v1)

- **Rueda capacitiva tipo iPod** (disco frontal con los botones debajo). Con el ESP32 clásico choca con los pines táctiles: puede necesitar otro chip.
- **App de PC tipo iTunes** para cargar música: recodificar a 44,1 kHz, reducir carátulas, generar el índice y formatear la SD. Es la evolución del script.
- **AAC por Bluetooth** en lugar de SBC ([formatos](apuntes/audio-y-bluetooth/formatos-y-almacenamiento.md)).
