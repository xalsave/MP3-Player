# MP3-Player

Reproductor MP3 portátil con salida Bluetooth. Proyecto del portfolio de GitHub para el MSc Electrical Engineering (TU/e, entrada en septiembre de 2027). El repo tiene que poder enseñarse: un README claro, esquemáticos y medidas reales.

**Proyecto 1 de 3** · dic 2026 → mar 2027 · después vienen `Pedal-Tremolo-Armonico` y `Ampli-ClaseD`.

## Objetivo (hecho = todo esto)

- [ ] Reproduce MP3 desde la microSD y lo envía a unos auriculares Bluetooth
- [ ] UI en la TFT, que se maneja con la rueda (encoder) y los botones
- [ ] Funciona con batería y se carga por USB-C
- [ ] **PCB propia fabricada** (KiCad) y **caja impresa en 3D**
- [ ] Medidas en `docs/`: consumo por modo, autonomía real y rizado del regulador
- [ ] README en inglés con fotos, esquema y vídeo corto

## Hardware

| Componente | Papel |
|---|---|
| ESP32 clásico (módulo WROOM-32E; variante en febrero) | Decodifica MP3 (Helix), emite A2DP a los auriculares, UI y batería. Piloto con el DevKit (D0WD-V3, 4 MB, CP2102) |
| microSD (SPI o SDMMC, se prueba en el piloto) | Música, carátulas e índice de títulos |
| TFT 1,69" ST7789V3 (240x280, SPI) | Pantalla (LVGL + LovyanGFX) |
| Encoder de 15 mm (eje *half*, en D) con pulsador | Rueda lateral: girar = moverse (y volumen en «escuchando ahora»), pulsar = aceptar |
| 3 pulsadores mecánicos (*tact switch*) | Anterior · play/pausa · siguiente |
| Switch deslizante de 2 posiciones | HOLD (bloqueo para el bolsillo) |
| Pulsador + circuito de encendido suave | Encender y apagar (el ESP32 guarda antes de apagar) |
| Cargador LiPo + regulador 3,3 V + USB-serie, en la PCB | Un único USB-C carga y programa. La placa cargadora con elevador comprada solo sirve para el piloto |

**Descartados el 2026-12-16 (Plan A):** ESP32-C3, DFPlayer Mini y KCX_BT_EMITTER. Sus datos se quedan en `docs/componentes.md`.

**Fuente única de datos:** `docs/componentes.md`. Es lo que se usa: cada dato nuevo se añade ahí con su fuente. Los PDFs originales se guardan en `docs/datasheets/` (fuera de git) solo para comprobar.
Repo: https://github.com/xalsave/MP3-Player (remoto `origin`).

## Decisiones

- **Arquitectura v1 = ESP32 clásico (decidido el 2026-12-16):** decodifica el MP3 y lo emite por A2DP (SBC); todo el audio es digital hasta los auriculares. Propuesta completa, con el estado de cada bloque: [`docs/arquitectura-v1.md`](docs/arquitectura-v1.md).
- **Salida: solo Bluetooth.** Sin jack ni altavoz.
- **Controles:** rueda lateral (encoder) + 3 botones mecánicos de pista + switch HOLD + encendido suave. **Atrás, pendiente del piloto:** cruz de 4 botones (arriba = atrás, como el iPod) o pulsación larga de la rueda. **Qué botón enciende:** se decide con el circuito. El piloto se hace con un encoder normal.
- **v1 = alcance para septiembre:** ESP32 clásico con decodificación y emisión A2DP. El trabajo propio es el sistema: firmware, UI, alimentación, PCB y caja.
- **Después de la v1:** rueda capacitiva tipo iPod (disco frontal), app de PC tipo iTunes para cargar música (evolución del script de la SD) y AAC por Bluetooth.
- **Pines:** el ESP32 clásico tiene trampas (6–11 de la flash, 34–39 solo entrada, pines de arranque). Antes del esquema, cerrar la tabla de pines en `docs/pinout.md` (siguiente paso).
- **Script del PC:** prepara la SD: remuestrea a 44,1 kHz, reduce las carátulas y genera el índice de títulos. El ESP32 no analiza ID3 ni JPEG grandes.
- **Pendiente (febrero):** variante del módulo WROOM-32E (N4/N8/N16, con PSRAM o sin ella), con la RAM y la flash medidas con BT + LVGL.
- **Pendiente (febrero):** alimentación a 3,3 V: LiPo → LDO, elevador → LDO o buck-boost. «5 V a todo» se descarta (era por el KCX). Sin tramo analógico, el rizado ya no se oye: deciden la autonomía y la sencillez. Datos: consumo de la demo (reposo, reproduciendo, luz de la TFT sí/no).

## Riesgos

- **Resuelto el 2026-12-16 · KCX con otras marcas:** el vendedor solo garantizaba el KCX con otro KCX. La demo A2DP con el ESP32 clásico (`firmware/pruebas/a2dp_mp3`) conecta sola con los **JBL Tune 770NC** y se oye bien → la v1 pasa al ESP32 clásico.
- **Decisiones elegidas sin base suficiente** (módulo, LVGL): son provisionales y se revisan con las medidas del piloto.

## Reparto del trabajo

- **Hardware y medidas:** los hace el usuario al 100 %. Claude explica, pregunta el porqué y revisa.
- **Firmware:** a medias. Claude el esqueleto (estructura, drivers); el usuario la lógica de UI y control.
- **Commits:** autor solo el usuario. Sin `Co-Authored-By`, sin mención a Claude y sin firmar.
- **Preguntas:** siempre con 4 opciones para responder directamente.

## Hitos

| Cuándo | Qué |
|---|---|
| dic – ene | **Hito 1 · Piloto:** ESP32 clásico + SD + TFT + controles, y medir → `docs/hitos/01-piloto.md` (el usuario rehace el plan de pruebas) |
| feb (IELTS el 26) | Ritmo bajo: tabla de pines y esquema en KiCad |
| mar | PCB fabricada, montaje, caja 3D, medidas y README |

## Estructura

```
firmware/   código del ESP32 (PlatformIO)
hardware/   proyecto KiCad
enclosure/  caja 3D (STL + fuente)
docs/              bóveda de Obsidian (su config, .obsidian/, fuera de git)
  estado.md        tablero: siguiente sesión, tareas y decisiones abiertas
  componentes.md   fuente única de datos de las piezas
  arquitectura-v1.md  propuesta de la v1 y estado de cada bloque
  glosario.md      términos en orden alfabético, con mini explicación
  hitos/           un plan por hito, con pruebas y criterios
  diario/          una entrada por sesión (AAAA-MM-DD.md)
  apuntes/         una nota por concepto, en subcarpetas por tema (índice: apuntes/README.md)
  img/             imágenes de las notas (SVG)
  datasheets/      PDFs originales (fuera de git)
```

## Cómo trabajar aquí

**El proyecto es para aprender.** Cada concepto técnico nuevo se explica brevemente y va a `docs/apuntes/`.

**Cómo explicar (vale para todas las sesiones):**
- **No dar nada por sabido** de arquitectura de procesadores ni de firmware (núcleos, memorias, tareas, periféricos…). La base está en `docs/apuntes/procesador-y-firmware/esp32-por-dentro.md`: se enlaza y se amplía.
- **Guiado y por pasos:** Paso 1, Paso 2… y cada uno se apoya en el anterior. Esquemas y tablas, sin bloques largos de texto.
- **Glosario:** cada término nuevo (sigla, librería, protocolo) se añade a `docs/glosario.md` con 1–2 líneas y "→ dónde aparece". En cada nota se enlaza la primera vez que sale: `[PCM](../glosario.md#PCM)`. Los títulos del glosario van sin paréntesis ni barras, para que los enlaces funcionen.
- **Diagramas como imagen, nunca en ASCII:** en los `.md`, bloques **Mermaid** (Obsidian y GitHub los dibujan); lo que Mermaid no sabe dibujar (formas de onda, gráficas), como SVG en `docs/img/`. En el chat, diagramas renderizados (widget), no ASCII.
- **Enlaces Markdown relativos**, no `[[wikilinks]]`: tienen que funcionar en Obsidian y en GitHub.

**Un chat por tarea** (p. ej. "Piloto P1: KCX + 770NC"). Se abre con **`/empezar`** y se cierra con **`/cerrar`** (`.claude/skills/`):
1. **Al empezar:** Claude lee este archivo, el hito en curso y la última entrada del diario, y resume dónde estamos.
2. **Durante:** las decisiones se preguntan con 4 opciones; los datos nuevos van a `componentes.md`.
3. **Al acabar (`/cerrar`):** Claude prepara la entrada del diario (*Hecho*, *Medidas*, *Decisiones*), actualiza el hito y los apuntes, y pide al usuario **"Lo que aprendí"**. Cuando el usuario lo escribe, Claude solo le da formato (sin cambiar ni corregir el contenido) y **hace el commit directamente**.

- Antes de usar una cifra de un componente, hay que comprobarla en su datasheet. Si no está verificada, se deja como pendiente y no se rellena con estimaciones.
- Medidas con multímetro y fuente de laboratorio. **No hay osciloscopio**: el rizado se mide cuando haya uno (llega para el ampli).
- Textos cortos y visuales, sin parrafadas.
- Commit o push solo cuando yo lo pida. **Excepción:** `/cerrar` hace commit (nunca push) cuando el usuario ha escrito "Lo que aprendí".
