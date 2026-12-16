# Componentes: la referencia única

**Este es el archivo de datos que usamos.** Los PDFs originales se guardan en `docs/datasheets/`, fuera de git porque el copyright es de otros. Solo se consultan para comprobar algo.

## Fuentes

| Código | Documento | Archivo |
|---|---|---|
| **TFT-DS** | Datasheet GMT169-01 (EstarDyn) | `tft-gmt169-01_st7789v3.pdf` |
| **DF-FV** | Ficha del vendedor del DFPlayer V3.0 16P (AliExpress) | texto pegado en el chat, 2026-12-14 |
| **DF-MAN** | Manual del DFPlayer Mini (DFRobot) | `dfplayer-mini_manual-dfrobot.pdf` |
| **DF-LIB** | Librería Arduino de DFRobot · [GitHub](https://github.com/DFRobot/DFRobotDFPlayerMini) · LGPL, v1.0.6 (2016) | — |
| **C3-FV** | Ficha del vendedor del ESP32-C3 SuperMini | texto pegado en el chat, 2026-12-14 |
| **KCX-FV** | Página de AliExpress del KCX_BT_EMITTER (EGBO) | `kcx-bt-emitter_aliexpress.pdf` |
| **KCX-IMG** | Imágenes de esa misma página: patillaje, esquema y LED | pegadas en el chat, 2026-12-14 |
| **ESP-DS** | ESP32 Series Datasheet v5.3 (Espressif) · [PDF](https://documentation.espressif.com/esp32_datasheet_en.pdf) | `esp32_datasheet_en.pdf` |
| **WROOM-DS** | ESP32-WROOM-32E/32UE Datasheet v2.1 (Espressif) · [PDF](https://documentation.espressif.com/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf) | `esp32-wroom-32e_datasheet_en.pdf` |
| **EQ** | Esquema o foto de la placa | — |

**Si dos fuentes no coinciden:**
- **Límites eléctricos:** se usa el valor más restrictivo de los dos.
- **Funciones y comportamiento:** manda la ficha del vendedor, porque describe el módulo que tenemos. Lo dudoso se mide en el piloto.

Marcas: ✅ coinciden dos fuentes o es un datasheet · ⚠️ una sola ficha de vendedor o fuentes en conflicto · 🔬 medir en el piloto

---

## TFT 1,69" · GMT169-01 (ST7789V3)

**Panel** (TFT-DS ✅)

| Dato | Valor |
|---|---|
| Resolución | 240 (RGB) × 280, 262K colores |
| Área activa | 27,97 × 32,63 mm |
| Tamaño del panel | 30,07 × 37,43 × 1,56 mm |
| Interfaz | SPI de 4 hilos |
| VDD (analógica) | 2,5 – 3,3 V |
| VDDIO | 1,65 – 3,3 V |
| Retroiluminación | 3 LED blancos en paralelo, If = 60 mA, Vf = 2,8 – 3,2 V |
| Luminancia | 500 cd/m² (típ.) |
| Temperatura de trabajo | −20 a +70 °C |
| Pines del FPC (12) | GND, LEDK, LEDA+VDD, VDDIO, GND, GND, D/C, CS, SCL, SDA, RESET, TE |

**Placa adaptadora V1.1** (EQ ✅)

| Pin | Lo que hay en la placa | Consecuencia |
|---|---|---|
| VCC | LDO XC6206P332 → 3,3 V | Admite 5 V. Con 3,3 V de entrada, ¿cuánto cae el LDO? → DS del XC6206 ⚠️ |
| BLK | NPN SS8050 (base con 2,2 kΩ), LEDA con 5,1 Ω | Nivel alto = luz encendida; se puede atenuar con PWM |
| CS | Pull-down de 50 kΩ | Puede quedarse sin conectar → 1 pin libre |
| RES | RC de 10 kΩ + 100 nF | Se resetea sola al arrancar → opcional |
| TE | No llega al conector | No se puede usar |

🔬 La luz de fondo llega hasta 60 mA: hay que medirla.

---

## DFPlayer Mini (V3.0, 16 pines)

### Comparación de fuentes

| Dato | DF-FV (vendedor) | DF-MAN (DFRobot) | **Valor que usamos** |
|---|---|---|---|
| Alimentación | 3,3 – 5 V, recom. 5 V, máx. 5,2 V | 3,2 – 5,0 V, **típ. 4,2 V** | **3,3 – 5,0 V** ✅ (el más restrictivo) |
| Consumo en reposo | — | 20 mA | 20 mA ⚠️ 🔬 |
| Formatos | MP3, WAV, WMA | MP3, "WMV" (errata de WMA) | **MP3** ✅. WAV/WMA ⚠️ |
| Frecuencias de muestreo (kHz) | 8 / 11,025 / 12 / 22,05 / 24 / 32 / 44,4 / 48 | 8 / 11,025 / 12 / 16 / 22,05 / 24 / 32 / 44,1 / 48 | **44,1 y 48** ✅ (las que importan) |
| DAC | 24 bits · RD 90 dB · SNR 85 dB | igual | ✅ |
| Sistema de archivos | FAT16/32, microSD ≤ 32 GB | igual | ✅ |
| Carpetas × pistas | 100 × 255 | 99 (`01`–`99`) × 255 (`001`–`255`) con el comando 0x0F | **99 × 255** ✅ |
| Volumen | 30 niveles | 0 – 30, **arranca a 30** | ✅ |
| EQ | 6 | "10" en la portada, 6 en el comando 0x07 | **6** ✅ |
| Temperatura | — | −40 a +70 °C | ⚠️ |
| Tamaño | 20,65 × 20,45 × 1,6 mm | ~800 × 800 mil (≈ 20,3 mm), filas de pines a 700 mil, paso de 100 mil | **≈ 20,5 × 20,5 mm** ✅, grosor 🔬 |

### Pines (DF-MAN)

| Nº | Pin | Uso en el proyecto |
|---|---|---|
| 1 | VCC | Alimentación |
| 2 / 3 | RX / TX | UART con el ESP32-C3 |
| 4 / 5 | DAC_R / DAC_L | **Audio hacia el KCX** |
| 6 / 8 | SPK2 / SPK1 | Sin usar (amplificador de 3 W integrado) |
| 7 / 10 | GND | Masa |
| 9 / 11 | IO1 / IO2 | Sin usar (anterior/siguiente por botón) |
| 12 / 13 | ADKEY1/2 | Sin usar |
| 14 / 15 | USB+ / USB− | Sin usar |
| 16 | BUSY | Estado de reproducción, opcional |

⚠️ 🔬 **La polaridad de BUSY se contradice dentro del propio manual.** La tabla de pines dice "LOW = reproduciendo"; el apartado 3.3.2 dice "HIGH = reproduciendo". Hay que medirlo.

### Niveles lógicos y conexión (DF-MAN)
- UART a 3,3 V TTL. Con el ESP32-C3 (3,3 V) se conecta directo; la R de 1 kΩ solo hace falta si el MCU es de 5 V.
- Con VDD = 3,3 V: VIH ≥ 0,7·VDD, VIL ≤ 0,3·VDD, VOH ≥ 2,7 V, VOL ≤ 0,33 V.
- Con auriculares, el manual pone una R de 100 Ω en serie. Para el KCX se decide cuando tengamos su manual.
- El manual recomienda una alimentación limpia, con ferritas o bobinas de filtrado.

### Protocolo UART (DF-MAN)
- 9600 bps por defecto, sin paridad ni control de flujo.
- Trama: `7E FF 06 CMD ACK DH DL CHK_H CHK_L EF`.
- Al arrancar tarda **1,5 – 3 s** y avisa con `0x3F`. No hay que mandar nada antes de ese aviso.
- Después de elegir el dispositivo (`0x09`) hay que esperar unos 200 ms.
- Al acabar una pista llega `0x3D` (TF). Para seguir, esperar 100 ms y mandar el siguiente comando de reproducción.

| CMD | Función |
|---|---|
| 0x01 / 0x02 | Siguiente / anterior |
| 0x03 | Pista por número (0 – 2999) |
| 0x06 | Volumen (0 – 30) |
| 0x07 | EQ (0 – 5) |
| 0x0D / 0x0E | Reproducir / pausa |
| 0x0F | Carpeta (DH) + pista (DL) |
| 0x0A / 0x0B / 0x0C | Reposo / normal / reset |
| 0x42 – 0x4D | Consultas: estado, volumen, nº de archivos, pista actual… |
| 0x40 | Error: ocupado / trama incompleta / checksum |

**Títulos:** DF-LIB no tiene ninguna función que lea nombres de archivo, solo números. Esto confirma la decisión del índice generado en el PC.

---

## ESP32-C3 SuperMini

Fuente: C3-FV ⚠️. Los datos del chip se comprueban en el DS de Espressif.

| Dato | Valor |
|---|---|
| Chip | ESP32C3FN4 (4 MB de flash dentro del encapsulado) |
| CPU | RISC-V de un núcleo, 32 bits, 160 MHz |
| Memoria | 400 KB de SRAM, 384 KB de ROM |
| Radio | Wi-Fi b/g/n 2,4 GHz · **Bluetooth 5 solo LE** (sin A2DP → el KCX es imprescindible) |
| Periféricos | 1 × I2C, 1 × SPI, 2 × UART |
| GPIO | 11 digitales (PWM) + 4 ADC (¿solapados? → mapa de pines) |
| Sueño profundo | ~43 µA (la placa entera) |
| Tamaño | 22,52 × 18 mm |
| LED integrado | GPIO8 (⚠️ es pin de arranque en el C3) |

---

## KCX_BT_EMITTER (EGBO, "Bluetooth 5.3")

Fuente: KCX-FV ⚠️. Variante comprada: **1 PCS with antenna**.

| Dato          | Valor                                                                                                   |
| ------------- | ------------------------------------------------------------------------------------------------------- |
| Alimentación  | **3,5 – 5 V**. Por encima, el módulo se quema                                                           |
| Desacoplo     | Electrolítico de 100 µF / 10 V **lo más cerca posible** del pin de alimentación                         |
| Masa de audio | AGND por un **hilo propio** hasta el condensador de filtro principal (o hasta la AGND del amplificador) |
| Radio         | 2,4 GHz. El metal bloquea la señal: en caja metálica, antena externa (IPX1)                             |
| PCB           | **No poner cobre debajo de la antena** del módulo                                                       |
| Temperatura   | −40 a +80 °C (sale del resumen de IA de la página, fiabilidad baja)                                     |

### Pines (KCX-IMG)

| Nº | Pin | Función | Uso en el proyecto |
|---|---|---|---|
| 1 | +5V | Alimentación 3,5 – 5 V | Alimentación |
| 2 | PGND | Masa de potencia | Masa |
| 3 | LINK | Conectado = 3,3 V, sin conexión = 0 V | Opcional → GPIO: estado del BT en la UI |
| 4 / 5 | RX / TX | UART de comandos AT para configurar el Bluetooth | Opcional → UART1 del C3 ⚠️ falta la lista de comandos |
| 6 / 7 | AUDIO_L / AUDIO_R | **Entrada** de audio en modo emisor (salida en modo receptor) | Desde DAC_L / DAC_R del DFPlayer |
| 8 | AGND | Masa de audio | Masa del audio, separada (ver abajo) |
| 9 / 10 | DP / DM | USB (tarjeta de sonido para PC) | Sin usar |
| 11 | CONNECT | Botón de emparejar, cierra a GND | Opcional → GPIO en drenador abierto: emparejar desde la UI |

### Especificaciones (KCX-IMG)

| Dato | Valor |
|---|---|
| Modelo / nombre BT | KCX_EMITTER / "Bluetooth Audio" |
| Bluetooth | 5.3, 2402 – 2480 MHz, +5 dBm, alcance ≤ 20 m (15 – 20 m sin obstáculos) |
| Alimentación / consumo | 3,5 – 5 V / **35 mA** 🔬 |
| Entrada de audio | estéreo, **≤ 2 Vpp** |
| Respuesta en frecuencia | 20 Hz – 20 kHz |
| SNR / rango dinámico / THD | 95 dB / **80 dB** / −70 dB |
| Latencia | 250 – 300 ms |
| Tamaño / peso | **23 × 15 mm** / 0,91 g |
| Montaje | 11 pines de medio agujero (*stamp hole*), paso **1,25 mm** → se suelda en superficie sobre la PCB |
| Antena | En la PCB (se puede partir y quitar) + conector IPX1 para antena externa |
| LED integrado | Bicolor. Emisor: rojo intermitente regular = sin conexión; 2 destellos cada 5 s = conectado |

### Modo emisor / receptor (KCX-IMG)
Se elige con el **puente de soldadura TX/RX** que hay junto al botón PAIR:
- **Abierto = emisor** (así viene de fábrica) ✅ es el que queremos.
- Cerrado = receptor.

### Botón PAIR / pin CONNECT (KCX-IMG)
- **Pulsación corta:** corta la conexión actual y empareja un dispositivo nuevo.
- **Pulsación de 2 s:** cambia entre entrada de línea y entrada USB.
- Vuelve a conectarse solo al último dispositivo que recuerda.

### UART: comandos AT (KCX-IMG)
Sirve para conectar a un dispositivo por su nombre, obtener los resultados de búsqueda, cambiar el nombre BT y conectar o desconectar. ⚠️ La página no da la lista de comandos.

### Ruido: las notas del fabricante (KCX-IMG)
1. C1 de 100 µF / 10 V **pegado** a +5V y PGND.
2. **AGND no puede quedar al aire.** Va por un hilo propio al negativo de la fuente (el de la batería o el de la salida de 5 V), para que la parte analógica tenga una referencia estable.
3. **El rizado de los 5 V tiene que ser pequeño.** Si la fuente tiene ruido, el audio también lo tendrá. Ponen de ejemplo de fuente ruidosa un cargador de móvil o una power bank.
4. Pasa en casi todos los casos de "ruido de corriente": viene de no seguir el esquema de referencia.

**Esquema de referencia:** C1 en la entrada, la masa del jack de audio a AGND, AGND unida a GND junto a la fuente (masa en estrella) y LED externo en LINK con 330 Ω.

### ⚠️ Riesgo principal: compatibilidad con los auriculares
La página se contradice:
- La descripción dice que puede conectarse a *algunos* auriculares y altavoces Bluetooth.
- La sección de preguntas frecuentes dice que como emisor **solo garantiza la compatibilidad con otro módulo del mismo modelo**, no con receptores de otros fabricantes.

🔬 **Lo primero que hay que probar en el piloto:** el KCX con *tus* auriculares. Si no se emparejan, la arquitectura cambia.

**Falta:** códec (SBC u otro), la lista de comandos AT y qué chip lleva (la serigrafía es ilegible en las fotos).

Reseñas (anecdóticas): el condensador en la alimentación reduce bastante el ruido.

---

## ESP32 clásico (v1 desde el 2026-12-16, emisor A2DP)

Placa del usuario: **CP2102, USB-C, 30 pines.** `esptool` (2026-12-15) ✅: chip **ESP32-D0WD-V3** (rev. 3.1), flash de **4 MB**, cristal de 40 MHz. 🔬 Falta leer qué módulo pone en la tapa metálica.

| Dato | Valor |
|---|---|
| Bluetooth | Clásico (BR/EDR) + LE → **emisor A2DP** ✅ probado con los Tune 770NC (2026-12-15) |
| Códec A2DP | **SBC** obligatorio. ESP-IDF v6 admite códecs externos y trae un ejemplo de emisor **AAC** (`a2dp_source_aac`); hay que ver si le llega la CPU. Fuente: [ESP-IDF A2DP API](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/bluetooth/esp_a2dp.html) ✅ |
| Calidad SBC | Depende del *bitpool* que negocien los dos aparatos: más bitpool, más kbps y mejor sonido. **En ESP-IDF 4.4.7 el emisor no lo comunica al programa** (`ESP_A2D_AUDIO_CFG_EVT` es "only used for A2DP SINK", `esp_a2dp_api.h`) ✅. Lo que propone: ver *SBC que propone el ESP32 clásico* |
| Chip USB-serie (CP2102 / CH340 / CH9102) | Solo sirve para programar y para la consola. **No influye en el audio** |
| DAC interno | De 8 bits: es la fama de "suena mal", pero aquí no se usa, porque el audio sale por Bluetooth |

**Descartadas:** las placas ESP32-S3 (N16R8, N8R2…) y las C3/C6, porque no tienen Bluetooth clásico y por tanto no pueden hacer A2DP.

### Chip y módulo (ESP-DS, WROOM-DS) ✅

| Dato | Valor | Fuente |
|---|---|---|
| CPU | Xtensa LX6 de 32 bit, **2 núcleos**, hasta **240 MHz** | ESP-DS §4.1 |
| Memoria interna | **520 KB SRAM** · 448 KB ROM | ESP-DS §4.1 |
| SPI | 4 controladores: SPI0/SPI1 para la flash, **SPI2 (HSPI) y SPI3 (VSPI) libres** | ESP-DS §4.8 |
| SD | Controlador **SD/SDIO/MMC** propio (aparte de SPI) | ESP-DS §4.8.10 |
| Otros periféricos | 3 UART · 8 contadores de pulsos (**PCNT**, sirven para el encoder) · ADC de 12 bit, 18 canales | ESP-DS §4.8 |
| GPIO con trampa | **34–39 solo entrada**, sin pull-up interno · **6–11** van a la flash · de arranque (*strapping*): **0, 2, 5, 12 (MTDI), 15 (MTDO)** | ESP-DS §3 y apéndice A.1 |
| Alimentación | 2,3–3,6 V · fuente de 3,3 V que dé **≥ 500 mA** | ESP-DS §2.5 |
| Consumo de radio (típ.) | BT TX a 0 dBm: **130 mA** · BT RX: 95–100 mA | ESP-DS tabla 5-4 |
| WROOM-32E | Flash de **4, 8 o 16 MB** (N4/N8/N16). Variantes **R2** con **2 MB de PSRAM** (N4R2, N8R2, N16R2) | WROOM-DS tabla 1 |

⏳ Por verificar: la limitación del ADC2 con la radio (no aparece en ESP-DS).

### Datos para la arquitectura v1 (2026-12-16) ✅

Uso: [`arquitectura-v1.md`](arquitectura-v1.md).

| Dato | Valor | Fuente |
|---|---|---|
| PSRAM en el WROOM-32E R2 | Va integrada en el encapsulado del chip (ESP32-D0WDR2-V3). **IO16 queda conectado a la PSRAM** y no sirve para otra cosa | WROOM-DS tabla 1, nota 5 · pines, nota 3 |
| Pines del SDMMC (puerto 2) | CLK = GPIO14 (MTMS) · CMD = GPIO15 (MTDO) · D0 = GPIO2 · D1 = GPIO4 · D2 = GPIO12 (MTDI) · D3 = GPIO13 (MTCK). Fijos, por IO_MUX. Reloj de hasta 80 MHz; modos de 1, 4 y 8 bits | ESP-DS §4.8.10 y §4.10 |
| MTDI (GPIO12) al arrancar | 0 (por defecto) → VDD_SDIO = VDD3P3_RTC (≈ 3,3 V) · **1 → VDD_SDIO = LDO de 1,8 V**. Se puede anular con eFuse (`EFUSE_SDIO_FORCE` + `EFUSE_SDIO_TIEH`) | ESP-DS §3 |
| PCNT | 8 unidades, contador de 16 bit con signo, 2 canales por unidad, filtro de pulsos cortos, en cualquier GPIO (matriz GPIO) | ESP-DS §4.8.7 |
| Sensor táctil | 10 pines: GPIO 0, 2, 4, 12, 13, 14, 15, 27, 32 y 33 (TOUCH0–9). **"Has not passed the Conducted Susceptibility (CS) test"**: aplicaciones limitadas | ESP-DS §4.9.3 y pines |

**Placas DevKitC oficiales** (guía ESP32-DevKitC V4 de Espressif, consultada el 2026-12-16 ✅):

| Placa | Módulo | Flash | PSRAM | Nota |
|---|---|---|---|---|
| ESP32-DevKitC-32E / -32UE | WROOM-32E / 32UE | 4 MB | — | |
| ESP32-DevKitC-VE / -VIE | WROVER-E / WROVER-IE | 8 MB | 8 MB | GPIO16 y GPIO17 reservados (uso interno) |

Las cuatro llevan micro-USB y un chip USB-serie (la guía no dice cuál). No hay DevKitC oficial con N8R2. Los clones con USB-C rara vez dicen qué módulo llevan.

---

## Auriculares de prueba: JBL Tune 770NC

Se anuncian por Bluetooth como **"JBL Tune 770NC"**. *(Hasta el 2026-12-15 esta sección tenía por error los datos de los Live 770NC.)*

Fuente: [JBL](https://global.jbl.com/TUNE770NC.html), apartado *Specs* ✅ (consultado el 2026-12-15)

| Dato | Valor |
|---|---|
| Bluetooth | 5.3 · A2DP v1.4, AVRCP v1.6.2, HFP v1.8 |
| Radio | 2,4–2,4835 GHz · GFSK, π/4-DQPSK, 8DPSK (EDR) · < 10 dBm PIRE |
| LE Audio | "Available via OTA update at a later stage" |
| Multipunto | Sí (dos dispositivos a la vez) |
| Códecs | **JBL no los publica.** A2DP implica SBC como mínimo |
| Driver | 40 mm · 32 Ω · 100 dB (1 kHz/1 mW) · 20 Hz – 20 kHz |
| Batería | 70 h sin ANC · 44 h con ANC · carga completa en 2 h |
| Peso | 232 g |

### Comportamiento con el ESP32 como emisor (medido)

Fuente: registro serie de la demo `firmware/pruebas/a2dp_mp3`, 2026-12-15 ✅

| Qué | Resultado |
|---|---|
| Conexión A2DP | Conecta y suena bien. Reconecta solo si el ESP32 guarda su dirección |
| Volumen | *Absolute volume* AVRCP (aviso `VOLUME_CHANGE`, `rn_cap 0x2000`). Lo aplican los auriculares; pasos de 8 sobre 127 |
| Play / pausa | Mandan `PLAY` (0x44) y `PAUSE` (0x46) por separado: recuerdan el estado |
| Siguiente / anterior | `FORWARD` (0x4B) / `BACKWARD` (0x4C) |

### SBC que propone el ESP32 clásico

Fuente: código de ESP-IDF v4.4.7 (el que lleva el Arduino-ESP32 de PlatformIO): `bta_av_co.c` y `btc_a2dp_source.c` ✅. Esta versión no informa al programa de la configuración final.

| Parámetro | Valor |
|---|---|
| Muestreo | 44,1 kHz, 16 bit, estéreo (joint stereo) |
| Bloques / subbandas / asignación | 16 / 8 / *loudness* |
| Bitpool máximo | 53 |
| Bitrate objetivo | 328 kbps (229 kbps si el enlace no es EDR) |
| Bitpool real con los Tune 770NC | ⏳ pendiente: depende del máximo que acepten los auriculares |

**Códecs de la cadena:** el iPhone solo usa SBC o AAC. El ESP32-C3 es Bluetooth 5.0, sin canales isócronos, así que no puede hacer LE Audio. Con los 770NC, nuestro emisor (el KCX o un ESP32 clásico) acabará usando **SBC**.

---

## Recuento de pines (Plan A, descartado; el de la v1 va en `pinout.md`)

| Bloque | Pines | Nota |
|---|---|---|
| TFT | 3 – 5 | SCL, SDA, DC; BLK (PWM) y RES opcionales; CS a GND por la placa |
| DFPlayer | 2 – 3 | TX, RX; BUSY opcional |
| Encoder | 3 | A, B, pulsador |
| Botón de atrás | 1 | |
| Batería | 1 | ADC |
| KCX | 0 – 4 | LINK, CONNECT, RX/TX (todos opcionales) |
| **Total** | **10 – 17** | Con todo lo opcional no cabe → hay que elegir |

## Lo que estos datos cambian en el diseño (Plan A, descartado el 2026-12-16)

- **KCX: mínimo 3,5 V.** No puede ir a 3,3 V. Desde la batería sin regular dejaría de funcionar en la parte baja de la descarga.
- **Todo admite 5 V:** DFPlayer (≤ 5,0 V), KCX (3,5 – 5 V), placa de la TFT (LDO XC6206) y SuperMini (pin de 5 V; ¿qué LDO lleva? → mirar la placa). **Sí hay LDO, pero va dentro de las placas.** Si en la PCB final se usa el panel o el módulo sueltos, el LDO de 3,3 V vuelve a ser nuestro.
- **Lógica a 3,3 V aunque VCC = 5 V:** el UART del DFPlayer es 3,3 V TTL (DF-MAN) y LINK del KCX da 3,3 V. 🔬 Con VCC = 5 V, medir el nivel alto de TX del DFPlayer y del KCX antes de conectarlos al C3.
- **DFPlayer: típico 4,2 V.** Está pensado para ir directo de una batería de litio.
- **Ruido:** las dos fuentes piden lo mismo: alimentación filtrada y masa de audio separada.
- **El cuello de botella de la calidad es el KCX:** su rango dinámico es de 80 dB, frente a los 90 dB del DAC del DFPlayer. Un DAC mejor en la v2 no mejoraría el sonido mientras el audio pase por el KCX.
- **Nivel de audio:** el KCX admite como máximo 2 Vpp. 🔬 Con el DFPlayer a volumen 30, ¿se pasa? Con un tono de prueba sinusoidal, 2 Vpp equivalen a ≈ 0,71 V RMS, y eso se puede leer con el multímetro en AC.
- **Huella del KCX en la PCB:** 11 medios agujeros a 1,25 mm y zona sin cobre bajo la antena.
- **Firmware:** al arrancar hay que esperar al aviso `0x3F` (1,5 – 3 s). El volumen arranca a 30 (el máximo): bajarlo nada más arrancar.
