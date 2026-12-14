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

| Dato | Valor |
|---|---|
| Alimentación | **3,5 – 5 V**. Por encima, el módulo se quema |
| Desacoplo | Electrolítico de 100 µF / 10 V **lo más cerca posible** del pin de alimentación |
| Masa de audio | AGND por un **hilo propio** hasta el condensador de filtro principal (o hasta la AGND del amplificador) |
| Radio | 2,4 GHz. El metal bloquea la señal: en caja metálica, antena externa (IPX1) |
| PCB | **No poner cobre debajo de la antena** del módulo |
| Temperatura | −40 a +80 °C (sale del resumen de IA de la página, fiabilidad baja) |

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

## ESP32 clásico DevKit (plan B, emisor A2DP)

Placa del usuario: **CP2102, USB-C, 30 pines.** 🔬 Comprobar que la tapa metálica dice **ESP32-WROOM-32** (o -32D/-32E/-32U).

| Dato | Valor |
|---|---|
| Bluetooth | Clásico (BR/EDR) + LE → **puede ser emisor A2DP** ⚠️ confirmar en el DS de Espressif |
| Códec A2DP | **SBC** obligatorio. ESP-IDF v6 admite códecs externos y trae un ejemplo de emisor **AAC** (`a2dp_source_aac`); hay que ver si le llega la CPU. Fuente: [ESP-IDF A2DP API](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/bluetooth/esp_a2dp.html) ✅ |
| Calidad SBC | Depende del *bitpool* que negocien los dos aparatos: más bitpool, más kbps y mejor sonido. Se puede leer en el callback de configuración ⚠️ fuente de terceros |
| Chip USB-serie (CP2102 / CH340 / CH9102) | Solo sirve para programar y para la consola. **No influye en el audio** |
| DAC interno | De 8 bits: es la fama de "suena mal", pero aquí no se usa, porque el audio sale por Bluetooth |

**Descartadas:** las placas ESP32-S3 (N16R8, N8R2…) y las C3/C6, porque no tienen Bluetooth clásico y por tanto no pueden hacer A2DP.

---

## Auriculares de prueba: JBL Live 770NC

Fuente: [JBL](https://global.jbl.com/LIVE770NC.html), hoja de especificaciones ✅

| Dato | Valor |
|---|---|
| Bluetooth | 5.3 · A2DP 1.4, AVRCP 1.6.2, HFP 1.8 |
| LE Audio | "Con una actualización OTA más adelante" |
| Códecs | **JBL no los publica.** A2DP implica SBC como mínimo |

**Códecs de la cadena:** el iPhone solo usa SBC o AAC. El ESP32-C3 es Bluetooth 5.0, sin canales isócronos, así que no puede hacer LE Audio. Con los 770NC, nuestro emisor (el KCX o un ESP32 clásico) acabará usando **SBC**.

---

## Recuento de pines (borrador, lo cierra el usuario)

| Bloque | Pines | Nota |
|---|---|---|
| TFT | 3 – 5 | SCL, SDA, DC; BLK (PWM) y RES opcionales; CS a GND por la placa |
| DFPlayer | 2 – 3 | TX, RX; BUSY opcional |
| Encoder | 3 | A, B, pulsador |
| Botón de atrás | 1 | |
| Batería | 1 | ADC |
| KCX | 0 – 4 | LINK, CONNECT, RX/TX (todos opcionales) |
| **Total** | **10 – 17** | Con todo lo opcional no cabe → hay que elegir |

## Lo que estos datos cambian en el diseño

- **KCX: mínimo 3,5 V.** No puede ir a 3,3 V. Desde la batería sin regular dejaría de funcionar en la parte baja de la descarga.
- **Todo admite 5 V:** DFPlayer (≤ 5,0 V), KCX (3,5 – 5 V), placa de la TFT (LDO XC6206) y SuperMini (pin de 5 V; ¿qué LDO lleva? → mirar la placa). **Sí hay LDO, pero va dentro de las placas.** Si en la PCB final se usa el panel o el módulo sueltos, el LDO de 3,3 V vuelve a ser nuestro.
- **Lógica a 3,3 V aunque VCC = 5 V:** el UART del DFPlayer es 3,3 V TTL (DF-MAN) y LINK del KCX da 3,3 V. 🔬 Con VCC = 5 V, medir el nivel alto de TX del DFPlayer y del KCX antes de conectarlos al C3.
- **DFPlayer: típico 4,2 V.** Está pensado para ir directo de una batería de litio.
- **Ruido:** las dos fuentes piden lo mismo: alimentación filtrada y masa de audio separada.
- **El cuello de botella de la calidad es el KCX:** su rango dinámico es de 80 dB, frente a los 90 dB del DAC del DFPlayer. Un DAC mejor en la v2 no mejoraría el sonido mientras el audio pase por el KCX.
- **Nivel de audio:** el KCX admite como máximo 2 Vpp. 🔬 Con el DFPlayer a volumen 30, ¿se pasa? Con un tono de prueba sinusoidal, 2 Vpp equivalen a ≈ 0,71 V RMS, y eso se puede leer con el multímetro en AC.
- **Huella del KCX en la PCB:** 11 medios agujeros a 1,25 mm y zona sin cobre bajo la antena.
- **Firmware:** al arrancar hay que esperar al aviso `0x3F` (1,5 – 3 s). El volumen arranca a 30 (el máximo): bajarlo nada más arrancar.
