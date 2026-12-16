# Alimentación a 3,3 V y programación por USB

## La idea

**Paso 1 · Sin KCX, todo va a 3,3 V.** «5 V a todo» existía porque el KCX pedía ≥ 3,5 V. Ahora:
- ESP32: 2,3–3,6 V, con fuente ≥ 500 mA ✅.
- Panel TFT: 2,5–3,3 V ✅.
- microSD.

**Paso 2 · Tres caminos desde la LiPo** (4,2 V llena, y baja al descargarse):

```mermaid
flowchart LR
  B1["LiPo"] --> L1["LDO 3,3 V"] --> O1["79–89 %<br/>corta al final"]
  B2["LiPo"] --> E2["Elevador 5 V"] --> L2["LDO 3,3 V"] --> O2["≤ 66 %<br/>convierte dos veces"]
  B3["LiPo"] --> BB["Buck-boost 3,3 V"] --> O3["Alto en todo el rango<br/>más diseño"]
```

Un [LDO](../../glosario.md#LDO) rinde Vout / Vin ([nota del LDO](ldo-eficiencia.md)): 3,3 / 4,2 = 79 % y 3,3 / 3,7 = 89 %. El [buck-boost](../../glosario.md#Buck-boost) sube o baja según haga falta.

**Paso 3 · El rizado ya no se oye.** El audio es digital hasta los auriculares: el ruido de la fuente no llega al DAC (que está en los auriculares). Los criterios pasan a ser **la autonomía y la sencillez**.

**Paso 4 · Programar sin USB propio.** El WROOM-32E necesita un chip USB-serie ([CP2102](../../glosario.md#CP2102) o similar). El [reset automático](../../glosario.md#Reset%20automático) usa DTR y RTS para mover EN y GPIO0.

```mermaid
flowchart LR
  PC["PC"] -- "USB-C" --> U["Chip USB-serie"]
  U -- "TX / RX" --> E["ESP32 (UART0)"]
  U -- "DTR / RTS" --> T["2 transistores"] -- "EN / GPIO0" --> E
```

## En este proyecto
- **Un único USB-C carga y programa** → el cargador y el USB-serie van en la PCB. [Arquitectura v1](../../arquitectura-v1.md), bloques 6 y 7.
- La alimentación se decide **en febrero**, con el consumo medido de la demo (reposo, reproduciendo, luz de la TFT sí/no).

## Compruébate
1. ¿Por qué un LDO de 3,3 V deja carga sin usar en la batería?
2. Si el elevador rinde un 90 %, ¿cuánto rinde la cadena elevador + LDO?
3. ¿Por qué en la v1 el rizado de la fuente no puede oírse, y en el Plan A sí?
4. ¿Qué dos pines del ESP32 mueve el reset automático y para qué sirve cada uno?

## En mis palabras
-
