# Códecs Bluetooth

## La idea
El ancho de banda de Bluetooth no alcanza para audio sin comprimir. Un **códec** comprime en el emisor y descomprime en el receptor, y todos pierden algo de información.

**Se usa el mejor códec que tengan los dos aparatos.** Quien pone el techo es el receptor.

| Códec    | Notas                                                                                                        |
| -------- | ------------------------------------------------------------------------------------------------------------ |
| **SBC**  | Obligatorio en A2DP. La calidad depende del *bitpool* que se negocie (en modo "alta calidad", unos 328 kbps) |
| **AAC**  | Más eficiente que SBC. Lo usa el iPhone (16 bits / 44,1 kHz)                                                 |
| **aptX** | De Qualcomm, con licencia. El iPhone no lo tiene                                                             |
| **LC3**  | El de LE Audio. Necesita Bluetooth 5.2 o posterior (canales isócronos)                                       |

**Perfiles:** A2DP es el perfil de audio (lo hace el Bluetooth *clásico*); AVRCP es el de control (play, volumen).

## En este proyecto
- **ESP32-C3:** Bluetooth 5.0 solo LE → ni A2DP ni LE Audio. Por eso hace falta el KCX.
- **ESP32 clásico:** Bluetooth clásico → puede ser emisor A2DP con SBC. ESP-IDF v6 trae además un ejemplo de emisor AAC.
- **JBL 770NC:** A2DP 1.4. JBL no publica sus códecs; SBC seguro.
- MP3 → PCM → SBC: es **recomprimir** (dos compresiones con pérdida seguidas). Con el iPhone pasa lo mismo si la canción no está ya en AAC.

## Compruébate
1. ¿Por qué no ganaríamos nada con un emisor aptX?
2. ¿Qué diferencia hay entre *Bluetooth 5.3* y *A2DP*?

## En mis palabras
- *(2026-12-14)* Una de las opciones a probar será el ESP32 clásico, que hace A2DP estándar (mejor compatibilidad con auriculares), va todo en digital y permite integrar mejores códecs (como AAC).
