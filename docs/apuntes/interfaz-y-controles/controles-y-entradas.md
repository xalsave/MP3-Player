# Controles: botones, rueda, bloqueo y encendido

## La idea

**Paso 1 · Tipos de botón.**

| Tipo | Cómo funciona | A favor | En contra |
|---|---|---|---|
| [Tact switch](../../glosario.md#Tact%20switch) (mecánico) | Un contacto que se cierra al pulsar | Clic, se encuentra a ciegas, barato | Rebota: necesita [antirrebote](../../glosario.md#Antirrebote) |
| [Capacitivo](../../glosario.md#Sensor%20capacitivo) | Una zona de cobre nota el dedo | Sin partes móviles, frontal liso | En el ESP32: solo 10 pines táctiles e inmunidad limitada (ESP-DS §4.9.3 ✅). En el bolsillo, toques falsos |

**Paso 2 · La rueda (encoder) en [cuadratura](../../glosario.md#Cuadratura).** Dos señales, A y B, desfasadas: según cuál cambia antes, se sabe el sentido de giro. Un rebote en una sola señal suma +1 y −1, **y se anula**. El [PCNT](../../glosario.md#PCNT) las cuenta por hardware, sin la CPU.

**Paso 3 · Cómo se entera el programa.**

```mermaid
flowchart LR
  subgraph S["Sondeo"]
    S1["Cada pocos ms:<br/>¿ha cambiado algo?"]
  end
  subgraph I["Interrupción"]
    I1["El pin avisa a la CPU<br/>en el mismo instante"] --> I2["Evento a una cola"]
  end
```

- **[Sondeo](../../glosario.md#Sondeo):** simple; es lo que hace LVGL con sus entradas.
- **[Interrupción](../../glosario.md#Interrupción):** reacciona al instante, pero los rebotes también interrumpen.

**Paso 4 · Un botón, dos funciones = *modos*.** Si un botón cambia de función según la pantalla, en algún sitio pierdes una de ellas. Por ejemplo: si el central es «atrás» en los menús, desde un menú no puedes pausar. El iPod lo resuelve con **un botón por función** colocados en cruz (MENU arriba = atrás), y por eso no parecen «demasiados botones».

**Paso 5 · Bloqueo y encendido.**
- **[HOLD](../../glosario.md#HOLD):** un switch que el ESP32 lee. En HOLD ignora botones y rueda.
- **[Encendido suave](../../glosario.md#Encendido%20suave):** el pulsador enciende, y **el ESP32 decide cuándo apagar**, después de guardar la pista y la posición. Con un interruptor que corta la batería no hay ocasión de guardar.
- Como el encendido va por pulsador, al switch le bastan **2 posiciones** (ON · HOLD).

## En este proyecto
- Rueda lateral, 3 tact switch de pista, HOLD de 2 posiciones y encendido suave → [Arquitectura v1](../../arquitectura-v1.md), bloque 5.
- En el piloto: cruz de 4 frente a pulsación larga para «atrás», y PCNT con sondeo frente a interrupción.
- Volumen con la rueda: el ESP32 solo **manda** el volumen; lo aplican los auriculares ([absolute volume](../../glosario.md#Absolute%20volume)).

## Compruébate
1. ¿Por qué el encoder lleva bien los rebotes y un botón no?
2. Si LVGL leyera los botones cada 30 ms, ¿qué pulsación podría perderse?
3. ¿Qué tendría que pasar para que el switch de bloqueo necesitara 3 posiciones?
4. ¿Por qué con un interruptor que corta la batería hay que guardar la posición cada pocos segundos?

## En mis palabras
-
