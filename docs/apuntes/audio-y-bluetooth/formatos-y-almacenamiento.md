# Formatos de audio y almacenamiento

## La idea

Términos: [bitrate](../../glosario.md#Bitrate), [CBR y VBR](../../glosario.md#CBR%20y%20VBR), [códec](../../glosario.md#Códec), [SBC](../../glosario.md#SBC), [recompresión](../../glosario.md#Recompresión), [remuestreo](../../glosario.md#Remuestreo), [tasa de muestreo](../../glosario.md#Tasa%20de%20muestreo).

**Tamaño = bitrate × duración.**
```
MB/min = kbps · 60 / 8 / 1000        horas por GB = 1000 / (MB/min) / 60
```

| Formato (44,1 kHz) | kbps | MB/min | h/GB | Calidad | ¿Decodifica el ESP32? |
|---|---|---|---|---|---|
| WAV (PCM 16 bit) | 1411 | 10,6 | 1,6 | Sin pérdidas | Sí, no hay nada que decodificar |
| FLAC | ≈ 50–70 % del WAV | ≈ 5–7 | ≈ 2,5–3 | Sin pérdidas | Hay librería (arduino-audio-tools), ⏳ sin probar |
| MP3 320 CBR | 320 | 2,4 | 6,9 | Prácticamente transparente | ✅ Helix (cualquier bitrate) |
| **MP3 V0 VBR** | ≈ 245 | ≈ 1,8 | ≈ 9 | Transparente para casi todo el mundo | ✅ Helix |
| MP3 192 CBR | 192 | 1,44 | 11,6 | Muy buena | ✅ **probado** (Pictures Of You) |
| MP3 128 CBR | 128 | 0,96 | 17,4 | Se nota en platillos y en ruido o distorsión densos (shoegaze) | ✅ **probado** (Mayonaise) |
| AAC-LC 256 | 256 | 1,92 | 8,7 | Transparente | Helix AAC está en la misma librería, ⏳ sin probar |

**Lo que de verdad limita la calidad:**
1. **El enlace Bluetooth.** Todo acaba en SBC a 328 kbps, que es menos eficiente que MP3 o AAC a la misma tasa. Por encima de unos V0 o 256 kbps en origen, **SBC tapa la diferencia**.
2. **Cada recompresión con pérdidas suma artefactos** (codificación en cascada, *tandem coding*). Hoy ya hay dos: MP3 → SBC.
3. **44,1 kHz obligatorio.** El ESP32 como emisor solo ofrece 44,1 kHz (`bta_av_co_sbc_caps`: `SAMP_FREQ_44`). Un archivo a 48 kHz hay que **remuestrearlo**.

## En este proyecto

- **Tu biblioteca:** las dos canciones probadas son **MP3 320 kbps a 48 kHz** con la carátula incrustada. Así no valen tal cual.
- **El almacenamiento casi no importa en la SD:** una de 32 GB con MP3 V0 son unas **290 h**. Solo aprieta en la flash interna (≈ 1,8 MB libres en la demo).
- **Punto óptimo (*sweet spot*) propuesto:** el script del PC que prepara la SD hace esto:

```mermaid
flowchart LR
  I["MP3 320 kbps<br/>48 kHz"] --> D["Decodificar"] --> R["Remuestrear<br/>a 44,1 kHz (soxr)"] --> E["MP3 V0<br/>(o AAC 256)"] --> SD["microSD"]
```

- Remuestrear exige **una recompresión más**. A V0 o más no suele notarse, y menos aún detrás de SBC. La alternativa (remuestrear en el ESP32) gasta CPU y suele sonar peor.
- **Qué ganaría calidad de verdad:** quitar SBC, es decir, emitir en **AAC por Bluetooth** (ESP-IDF v6 trae un ejemplo de emisor AAC). Es para más adelante: JBL no publica si los Tune 770NC aceptan AAC.
- 🔬 **Prueba de escucha (ciega):** el mismo fragmento a 128 / 192 / V0 / 320 por el ESP32. Donde ya no distingas, ahí está tu punto óptimo.

## Compruébate
1. ¿Cuántas horas de MP3 a 192 kbps caben en una SD de 16 GB?
2. ¿Por qué pasar un MP3 de 320 a 44,1 kHz no se puede hacer "sin pérdidas"?
3. ¿Por qué guardar en FLAC no mejoraría lo que oyes, si el original ya es un MP3?
4. ¿Qué limita más la calidad final: el MP3 V0 de la SD o el SBC a 328 kbps?

## En mis palabras
-
