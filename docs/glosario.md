# Glosario

Términos en orden alfabético. Cada uno lleva **qué es** en una o dos líneas y **dónde aparece** en el proyecto (→).
Las notas enlazan aquí la primera vez que usan un término. Para más detalle, sigue el enlace a la nota.

---

## A

### A2DP
Perfil Bluetooth para **enviar audio estéreo** de un aparato (emisor) a otro (receptor).
→ El ESP32 es el emisor y los auriculares el receptor. [Nota](apuntes/audio-y-bluetooth/codecs-bluetooth.md)

### Absolute volume
Función de [AVRCP](#AVRCP): el volumen lo aplica el **receptor** y avisa al emisor del valor (0–127).
→ Los Tune 770NC la tienen. Así el ESP32 manda los 16 bits enteros.

### ADC
*Analog-to-Digital Converter*: convierte una tensión en un número.
→ Leer la tensión de la batería. El ESP32 tiene dos (ADC1 y ADC2).

### Antirrebote
Al pulsar un botón mecánico, el contacto **rebota** y da varios cambios en pocos ms. El antirrebote (*debounce*) los ignora: solo cuenta un cambio si se mantiene un tiempo.
→ Botones de pista y pulsador de la rueda. [Arquitectura v1](arquitectura-v1.md)

### AVRCP
Perfil Bluetooth de **control remoto**: play, pausa, pista siguiente, volumen.
→ Los botones de los auriculares llegan al ESP32 por AVRCP.

## B

### Bitpool
Parámetro de [SBC](#SBC): cuántos bits se reparten en cada trama. Cuanto más alto, más kbps y mejor calidad (máximo típico: 53).

### Bitrate
Bits por segundo de un audio (kbps). Fija la **calidad** y el **tamaño** del archivo.
→ MP3 a 192 kbps = 1,44 MB/min. [Nota](apuntes/audio-y-bluetooth/formatos-y-almacenamiento.md)

### Bluedroid
La **pila Bluetooth** que usa el ESP32: el software que habla los protocolos (A2DP, AVRCP…).
→ Corre en el núcleo 0.

### Bluetooth clásico
La versión de Bluetooth para **audio continuo**. EDR (*Enhanced Data Rate*) es su modo rápido.
→ El ESP32 clásico lo tiene; el C3, el S3 y el C6 no (solo LE).

### BLE
*Bluetooth Low Energy*: Bluetooth de bajo consumo, para datos pequeños. No sirve para A2DP.

### Buck-boost
Convertidor conmutado que **sube o baja** la tensión según haga falta. Da 3,3 V fijos tanto con la batería llena (4,2 V) como casi vacía.
→ Candidato para la alimentación (febrero). [Arquitectura v1](arquitectura-v1.md)

### Búfer
Memoria intermedia entre dos partes que van a **ritmos distintos**.
→ 24 kB de PCM entre el decodificador y el Bluetooth (unos 140 ms). [Nota](apuntes/audio-y-bluetooth/emisor-a2dp-esp32.md)

## C

### Callback
Función tuya que **otro código llama** cuando pasa algo ("cuando necesites audio, llama a esta").
→ `alPedirAudio`, `alBotonAuriculares`.

### CBR y VBR
*Constant / Variable Bit Rate*. VBR gasta más bits en los pasajes difíciles y menos en los fáciles.
→ MP3 V0 es VBR (unos 245 kbps de media).

### Códec
Programa que **comprime y descomprime** audio: MP3, AAC, SBC, FLAC…
→ [Nota](apuntes/audio-y-bluetooth/codecs-bluetooth.md)

### Cola
*Queue* de FreeRTOS: **buzón** por el que una tarea manda mensajes a otra sin pisarse los datos.
→ La pantalla manda "siguiente pista" a la tarea de audio.

### CP2102
Chip **USB-serie**: convierte el USB del PC en la UART del ESP32. También puede reiniciar la placa.
→ Por eso abrir el monitor serie reinicia el ESP32.

### CT y TG
Papeles de AVRCP: el **CT** (*controller*) da las órdenes y el **TG** (*target*) las obedece.
→ Los auriculares son CT y el ESP32 es TG.

### Cuadratura
Las dos señales de un encoder (A y B), desfasadas un cuarto de paso. Según cuál cambia primero, se sabe **hacia dónde gira**. Un rebote en una sola señal suma +1 y −1, y se anula.
→ La rueda lateral, leída por el [PCNT](#PCNT).

## D

### DAC
*Digital-to-Analog Converter*: convierte números en tensión.
→ El DFPlayer lleva uno (Plan A). En el Plan B, el único DAC está dentro de los auriculares.

### dB y dBFS
Escala logarítmica para comparar niveles. **dBFS**: decibelios respecto al máximo digital (0 dBFS = el valor más alto posible).
→ El clip tiene picos de 0 dBFS y una media de −15 dB.

### DMA
*Direct Memory Access*: un periférico copia datos **sin usar la CPU**.
→ Enviar píxeles a la TFT mientras la CPU hace otra cosa.

## E

### eFuse
Bits del chip que se **queman una sola vez** (irreversible). Uno de ellos fija la tensión de la flash e ignora el pin MTDI.
→ Sería necesario para la SD por SDMMC de 4 bits. [Arquitectura v1](arquitectura-v1.md)

### Encendido suave
*Soft power*: un pulsador y un transistor mantienen la alimentación, y **el propio ESP32 decide cuándo apagar**, después de guardar la pista y la posición.
→ Encendido del reproductor. [Arquitectura v1](arquitectura-v1.md)

### ESP-IDF
El **SDK oficial** de Espressif: compilador, FreeRTOS, drivers y la pila Bluetooth. Arduino-ESP32 va encima.
→ Usamos la 4.4.7, la que trae PlatformIO.

## F

### Flash
Memoria **no volátil** (no se borra al apagar) donde se guarda el programa. Es externa al chip y se lee por SPI.
→ 4 MB en tu placa. [Nota](apuntes/procesador-y-firmware/esp32-por-dentro.md)

### Framebuffer
Copia en RAM de **toda la pantalla**, píxel a píxel. Cómodo, pero ocupa mucho: 131 KB para 240×280 en RGB565.

### FreeRTOS
**Sistema operativo** mínimo que reparte la CPU entre varias [tareas](#Tarea).
→ Viene dentro de ESP-IDF. [Nota](apuntes/procesador-y-firmware/esp32-por-dentro.md)

## G

### GPIO
Pin de **entrada/salida** de propósito general: leer un botón, encender un LED…
→ Encoder, botón de atrás, pines de la TFT.

## H

### Helix
**Decodificador de MP3 (y AAC)** de RealNetworks, escrito para chips pequeños: usa enteros, no coma flotante.
→ Convierte el MP3 en PCM dentro del ESP32 (librería `arduino-libhelix`).

### HOLD
Interruptor de **bloqueo**: en HOLD, el aparato ignora los botones para que no se pulsen solos en el bolsillo.
→ Switch de 2 posiciones, leído por un GPIO.

## I

### ID3
Etiquetas dentro de un MP3: **título, artista, carátula**…
→ En el Plan B el ESP32 puede leer los títulos de ahí directamente.

### Inquiry y page
Las dos formas de conectar por Bluetooth: **inquiry** = buscar quién hay (solo responde quien está en modo emparejamiento); **page** = llamar directamente a una dirección conocida.
→ La primera vez se busca; después, se llama.

### Interrupción
Señal de hardware que **para lo que hace la CPU** para atender algo urgente (una ISR) y luego vuelve.
→ Un flanco del botón puede generar una interrupción.

## J

### Joint stereo
Modo de compresión que aprovecha lo que **tienen en común** los canales izquierdo y derecho.
→ Lo usa el SBC del ESP32.

## L

### LDO
*Low Dropout*: regulador lineal. Baja la tensión quemando la diferencia en calor: rinde Vout / Vin.
→ Candidato para sacar 3,3 V de la LiPo. [Nota](apuntes/alimentacion-y-ruido/ldo-eficiencia.md)

### LovyanGFX
Librería de **dibujo para pantallas**: texto, líneas e imágenes, enviados por SPI + DMA. Se configura desde tu código.
→ El driver que hay debajo de LVGL. [Arquitectura v1](arquitectura-v1.md)

### LVGL
Librería de **interfaces gráficas** para microcontroladores: menús, listas, animaciones. Dibuja por trozos para gastar poca RAM.
→ Elegida para la UI (provisional), encima de [LovyanGFX](#LovyanGFX). **No es [thread-safe](#Thread-safe).** [Nota](apuntes/interfaz-y-controles/graficos-y-memoria.md)

## N

### Núcleo
Cada **CPU independiente** dentro del chip. El ESP32 tiene 2: pueden ejecutar dos cosas a la vez de verdad.
→ Núcleo 0: Bluetooth. Núcleo 1: tu programa. [Nota](apuntes/procesador-y-firmware/esp32-por-dentro.md)

### NVS
*Non-Volatile Storage*: zona pequeña de la flash para guardar **datos clave-valor** que sobreviven al apagado.
→ Dirección de los auriculares y claves de emparejamiento.

## P

### Partición
**Trozo de la flash** con un uso: programa, NVS, archivos… La tabla de particiones dice dónde empieza cada uno.
→ `huge_app`: 3 MB para el programa.

### PCM
*Pulse-Code Modulation*: audio **sin comprimir**, una lista de muestras (números) tomadas a ritmo fijo.
→ 44 100 muestras/s × 16 bit × 2 canales = 1411 kbps.

### PCNT
*Pulse Counter*: periférico del ESP32 que **cuenta pulsos** por hardware.
→ Puede leer el encoder sin gastar CPU.

### Periférico
Bloque de hardware del chip con **una función fija**: UART, SPI, ADC, PCNT… Trabaja en paralelo a la CPU.

### Planificador
*Scheduler* de FreeRTOS: decide **qué tarea corre** en cada núcleo en cada momento, según prioridades y quién está esperando.

### PlatformIO
Herramienta para **compilar, subir y gestionar librerías** del firmware.
→ `firmware/` usa PlatformIO.

### Prioridad
Número que dice a [FreeRTOS](#FreeRTOS) **qué tarea va primero** cuando varias quieren la CPU.
→ El audio debe tener más prioridad que la pantalla.

### Productor-consumidor
Patrón: una parte **genera** datos, otra los **gasta**, y un [búfer](#Búfer) las une.
→ Decodificador (productor) → búfer → Bluetooth (consumidor).

### PSRAM
RAM **externa** extra (2 MB en los WROOM-32E "R2"). Más lenta que la interna, pero da mucho espacio.
→ Útil para gráficos grandes.

### Pull-up
Resistencia que lleva una línea a **nivel alto** cuando nadie la mueve.
→ La SD los necesita en sus líneas; en un pin de arranque, cambian cómo arranca el chip.

## R

### RAM
Memoria de trabajo **rápida y volátil** (se borra al apagar). El ESP32 tiene 520 KB internos.
→ Variables, búferes y la pila Bluetooth.

### Rango dinámico
Distancia entre la señal más fuerte y el ruido de fondo. 16 bit ≈ 96 dB.
→ [Nota](apuntes/audio-y-bluetooth/rango-dinamico.md)

### Recompresión
Comprimir con pérdidas algo que **ya se comprimió** con pérdidas: los defectos se suman.
→ MP3 → PCM → SBC.

### Remuestreo
Cambiar la **frecuencia de muestreo** de un audio (por ejemplo, de 48 kHz a 44,1 kHz).
→ El ESP32 solo emite a 44,1 kHz y tu biblioteca está a 48 kHz.

### Reset automático
Dos transistores usan las líneas DTR y RTS del chip USB-serie para mover **EN y GPIO0**: así el PC puede reiniciar el ESP32 y ponerlo en modo programación sin tocar botones.
→ Irá en la PCB, junto al USB-C.

### RGB565
Formato de color de **16 bit por píxel**: 5 bits de rojo, 6 de verde y 5 de azul (65 536 colores). El más habitual por SPI.

## S

### SBC
*Subband Codec*: el códec **obligatorio** de A2DP. Divide el audio en bandas de frecuencia y reparte los bits según el [bitpool](#Bitpool).
→ 328 kbps con bitpool 53.

### SD
Tarjeta de memoria. Se puede leer por **SPI** o con el controlador **SDMMC** del ESP32 (más rápido, otros pines).

### SDMMC
Controlador del ESP32 dedicado a **tarjetas SD**, aparte del SPI. Usa pines fijos (CLK 14, CMD 15, D0 2…), varios de ellos de arranque.
→ Se prueba en el piloto frente a SPI. [Arquitectura v1](arquitectura-v1.md)

### Sensor capacitivo
Zona de cobre que **nota el dedo** por el cambio de capacidad, sin partes móviles. El ESP32 tiene 10 pines táctiles.
→ Descartado para los botones de la v1; idea para la rueda de la v2.

### Sondeo
*Polling*: preguntar cada cierto tiempo «¿ha cambiado algo?», en lugar de esperar un aviso ([interrupción](#Interrupción)).
→ LVGL lee la rueda y los botones así.

### SPI
Bus serie **rápido** de 4 hilos (reloj, datos de ida, datos de vuelta y selección de chip, CS). Varios aparatos pueden compartirlo con un CS distinto cada uno.
→ TFT, microSD y la propia flash.

### Pines de arranque
Pines que el chip **lee al arrancar** para decidir cómo arranca. Si les conectas algo, puede dejar de arrancar.
→ GPIO 0, 2, 5, 12 y 15.

### Subbanda
Cada **franja de frecuencias** en las que SBC divide el audio (8 en nuestro caso).

## T

### Tact switch
Pulsador **mecánico** pequeño que hace clic. Barato y fácil de encontrar a ciegas.
→ Botones de pista.

### Tarea
Un **"programa dentro del programa"** con su propia pila, que FreeRTOS pone a correr. Puede haber muchas, aunque solo haya 2 núcleos.
→ Tarea de audio, tarea de pantalla, tareas Bluetooth. [Nota](apuntes/procesador-y-firmware/esp32-por-dentro.md)

### Tasa de muestreo
**Muestras por segundo** de un audio: 44,1 kHz (CD) o 48 kHz (vídeo).

### Thread-safe
Código que se puede llamar **desde varias tareas a la vez** sin romperse. Si no lo es, todas las llamadas deben salir de una sola tarea.
→ LVGL no lo es: solo la usa la tarea de pantalla.

### Trama
Unidad de datos de un códec o de un protocolo. En PCM estéreo, una trama = una muestra izquierda + una derecha.

## U

### UART
Puerto **serie** sencillo (TX/RX).
→ Monitor serie. En el Plan A también sirve para controlar el DFPlayer.

## X

### XIP
*Execute In Place*: el chip lee la flash **como si fuera memoria**, a través de una caché, sin copiarla a RAM.
→ El MP3 incrustado se lee así.
