# Rango dinámico

## La idea
Es la distancia entre **la señal más fuerte** que un sistema pasa sin distorsionar y **su ruido de fondo**. Se mide en dB.

```
DR (dB) ≈ 6,02 · bits      →  16 bits ≈ 96 dB · 80 dB ≈ 13 bits efectivos
```

- **La cadena la limita su eslabón más débil.**
- **Ajuste de ganancia (*gain staging*):** el rango dinámico se mide con la entrada al máximo. Si la señal llega a la mitad de ese máximo, pierdes 6 dB.

**Vpp y RMS** (para una senoidal): `V_RMS = Vpp / (2·√2)` → 2 Vpp ≈ 0,71 V RMS. El multímetro en AC mide RMS.

## En este proyecto
| Eslabón | Rango dinámico |
|---|---|
| DAC del DFPlayer | 90 dB |
| ADC del KCX | **80 dB** ← el más débil |
| Tras el códec SBC | depende del bitpool |

- 80 dB: con picos de música a 100 dB SPL, el ruido queda a unos 20 dB SPL, por debajo de una habitación en silencio (unos 30 dB).
- 🔬 En el piloto: un tono de 1 kHz a varios volúmenes, midiendo el RMS a la salida del DFPlayer. Objetivo: acercarse a 0,71 V RMS sin pasarse.

## Compruébate
1. Si el DFPlayer da 0,5 Vpp al KCX, ¿cuántos dB de rango dinámico pierdes?
2. ¿Por qué no se ganaría nada con un DAC de 120 dB delante del KCX?

## En mis palabras
- *(2026-12-14)* El KCX no promete una buena conexión BT con el resto de dispositivos y además limita la calidad: su rango dinámico es de 80 dB y obliga a un paso analógico (DAC → ADC), mientras que otros transmisores van todo en digital.
