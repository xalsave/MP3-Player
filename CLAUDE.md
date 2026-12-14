# MP3-Player

Reproductor MP3 portátil con salida Bluetooth. Proyecto del portfolio de GitHub para el MSc Electrical Engineering (TU/e, entrada en septiembre de 2027). El repo tiene que poder enseñarse: un README claro, esquemáticos y medidas reales.

**Proyecto 1 de 3** · dic 2026 → mar 2027 · después vienen `Pedal-Tremolo-Armonico` y `Ampli-ClaseD`.

## Objetivo (hecho = todo esto)

- [ ] Reproduce MP3 desde la microSD y lo envía a unos auriculares Bluetooth
- [ ] UI en la TFT, que se maneja con el encoder y el botón de atrás
- [ ] Funciona con batería y se carga por USB-C
- [ ] **PCB propia fabricada** (KiCad) y **caja impresa en 3D**
- [ ] Medidas en `docs/`: consumo por modo, autonomía real y rizado del elevador
- [ ] README en inglés con fotos, esquema y vídeo corto

## Hardware

| Componente | Papel |
|---|---|
| ESP32-C3 | Micro principal: UI, control del DFPlayer, estado de la batería |
| TFT 1,69" ST7789V3 (240x280, SPI) | Pantalla |
| DFPlayer Mini | microSD, decodificación MP3 y DAC. Se controla por UART |
| KCX_BT_EMITTER | Emisor Bluetooth: entrada de audio analógico → auriculares BT |
| Placa cargador LiPo + elevador USB-C | Carga a 4,2/4,35 V y 2,4 A; salida de 5 V a 2 A, rizado de unos 100 mV |
| Encoder de 15 mm (eje *half*, en D) con pulsador | Girar = moverse, pulsar = aceptar |
| Pulsador | Atrás / reset |

**Fuente única de datos:** `docs/componentes.md`. Es lo que se usa: cada dato nuevo se añade ahí con su fuente. Los PDFs originales se guardan en `docs/datasheets/` (fuera de git) solo para comprobar.
Repo: https://github.com/xalsave/MP3-Player (remoto `origin`).

## Decisiones

- **Salida: solo Bluetooth.** El DAC del DFPlayer va directo al KCX. Sin jack ni altavoz.
- **Controles:** encoder + botón de atrás. El piloto se hace con un encoder normal. **Forma final, pendiente tras el piloto:** rueda lateral (encoder tumbado en el borde de la PCB, rueda impresa en 3D) o disco frontal enrasado.
- **v1 = alcance para septiembre:** el DFPlayer decodifica. El trabajo propio es el sistema: firmware, UI, alimentación, ruido, PCB y caja.
- **v2 (fuera de plazo):** decodificar en el ESP32-C3 hacia un DAC I2S.
- **Pines:** el ESP32-C3 tiene pocos. Antes del esquema, cerrar la tabla de pines en `docs/pinout.md`.
- **Títulos en pantalla:** el DFPlayer solo da números de carpeta y pista. Un script del PC prepara la SD (`001.mp3`…) y genera el índice de títulos, que se guarda en el ESP32.
- **Pendiente:** montaje del ESP32-C3 en la PCB (módulo, SuperMini o DevKit), tras el piloto y según la caja.
- **Pendiente:** arquitectura de alimentación (5 V + LDO, batería + LDO o buck-boost). **Candidata principal: 5 V a todo**, porque todos los bloques lo admiten y las placas ya llevan su LDO; el KCX descarta la opción "batería → LDO 3,3 V". Se decide en febrero con datos: rango de VCC del DFPlayer, KCX y TFT (datasheet), corriente de cada bloque y ruido del elevador frente a la fuente de laboratorio (piloto).

## Riesgos

- **KCX con auriculares de otras marcas:** según el vendedor, como emisor solo garantiza la conexión con otro KCX. Es lo primero que se prueba en el piloto, con los JBL Live 770NC del usuario.
  - **Plan B (decidido el 2026-12-14):** usar el ESP32 DevKit (CP2102, USB-C, 30 pines) que ya tiene el usuario, si su módulo es un ESP32-WROOM-32 clásico; si no, comprar uno. Tiene Bluetooth clásico y puede ser emisor A2DP, todo en digital y sin DFPlayer ni KCX. En enero se decide con datos: emparejamiento, ruido y latencia del KCX frente a una demo A2DP con el ESP32.

## Reparto del trabajo

- **Hardware y medidas:** los hace el usuario al 100 %. Claude explica, pregunta el porqué y revisa.
- **Firmware:** a medias. Claude el esqueleto (estructura, drivers); el usuario la lógica de UI y control.
- **Commits:** autor solo el usuario. Sin `Co-Authored-By`, sin mención a Claude y sin firmar.
- **Preguntas:** siempre con 4 opciones para responder directamente.

## Hitos

| Cuándo | Qué |
|---|---|
| dic – ene | **Hito 1 · Piloto:** probar C3 + TFT + DFPlayer + KCX y juzgar → `docs/hitos/01-piloto.md` |
| feb (IELTS el 26) | Ritmo bajo: tabla de pines y esquema en KiCad |
| mar | PCB fabricada, montaje, caja 3D, medidas y README |

## Estructura

```
firmware/   código del ESP32-C3 (PlatformIO)
hardware/   proyecto KiCad
enclosure/  caja 3D (STL + fuente)
docs/
  componentes.md   fuente única de datos de las piezas
  hitos/           un plan por hito, con pruebas y criterios
  diario/          una entrada por sesión (AAAA-MM-DD.md)
  apuntes/         una nota por concepto aprendido
  datasheets/      PDFs originales (fuera de git)
```

## Cómo trabajar aquí

**El proyecto es para aprender.** Cada concepto técnico nuevo se explica brevemente y va a `docs/apuntes/`.

**Un chat por tarea** (p. ej. "Piloto P1: KCX + 770NC"). Se abre con **`/empezar`** y se cierra con **`/cerrar`** (`.claude/skills/`):
1. **Al empezar:** Claude lee este archivo, el hito en curso y la última entrada del diario, y resume dónde estamos.
2. **Durante:** las decisiones se preguntan con 4 opciones; los datos nuevos van a `componentes.md`.
3. **Al acabar (`/cerrar`):** Claude prepara la entrada del diario (*Hecho*, *Medidas*, *Decisiones*), actualiza el hito y los apuntes, y pide al usuario **"Lo que aprendí"**. Cuando el usuario lo escribe, Claude solo le da formato (sin cambiar ni corregir el contenido) y **hace el commit directamente**.

- Antes de usar una cifra de un componente, hay que comprobarla en su datasheet. Si no está verificada, se deja como pendiente y no se rellena con estimaciones.
- Medidas con multímetro y fuente de laboratorio. **No hay osciloscopio**: el rizado se mide cuando haya uno (llega para el ampli).
- Textos cortos y visuales, sin parrafadas.
- Commit o push solo cuando yo lo pida. **Excepción:** `/cerrar` hace commit (nunca push) cuando el usuario ha escrito "Lo que aprendí".
