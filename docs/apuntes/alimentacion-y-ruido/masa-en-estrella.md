# Masa en estrella

## La idea
Un cable o una pista de masa **no tiene 0 Ω**. Si por ella pasan las corrientes grandes y pulsantes de un conmutado, entre sus dos extremos aparece una pequeña tensión (V = I · R). Si el audio usa esa misma pista como referencia, **esa tensión se suma a la señal**.

**Solución:** cada bloque lleva su masa por un camino propio hasta **un único punto común**, normalmente el condensador principal de la fuente. Así las corrientes de potencia no pasan por la masa del audio.

```mermaid
flowchart LR
  F["Fuente<br/>(C1 = punto común ●)"] --- P["PGND · potencia<br/>KCX, DFPlayer"]
  F --- L["GND lógica<br/>ESP32, TFT"]
  F --- A["AGND · audio<br/>hilo propio"]
```

## En este proyecto
- El KCX tiene **PGND** y **AGND** separados. El fabricante pide llevar AGND por un hilo propio al negativo de la fuente y no dejarlo al aire.
- En la PCB se hará con pistas o planos separados que se unen en un solo punto.

## Compruébate
1. Por una pista de 50 mΩ pasan picos de 1 A. ¿Qué tensión aparece entre sus extremos? Compárala con una señal de audio de 2 Vpp.
2. ¿Por qué las masas tienen que unirse en **un** punto y no en varios?

## En mis palabras
-
