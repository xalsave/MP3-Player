# Rizado y filtrado

## La idea
Un convertidor conmutado (como el elevador) es un interruptor que se abre y se cierra muy rápido. A la salida da continua **con una pequeña onda encima**: eso es el **rizado**, y se mide en voltios pico a pico (Vpp).

```
5,05 V  ╱╲  ╱╲  ╱╲
5,00 V ╱  ╲╱  ╲╱  ╲   ← 5 V "de continua" con ~100 mVpp de rizado
4,95 V
```

**Cómo se reduce:**
- **Condensador de depósito**, pegado al pin de alimentación del módulo: absorbe la onda justo donde se consume la corriente.
- **Filtro LC o ferrita:** un paso bajo que deja pasar la continua y frena la onda, que va a frecuencia alta.
- **PSRR** de los reguladores: cuánto rechazan el rizado de su entrada. Cae a frecuencias altas.

## En este proyecto
- El elevador de la placa de carga da unos 100 mVpp (ficha del vendedor).
- El fabricante del KCX avisa de que el ruido de la alimentación acaba en el audio, y pide 100 µF pegados a +5V.
- Para hacerse una idea: la señal de audio llega como mucho a 2 Vpp; el rizado es unas 20 veces más pequeño.
- **No hay osciloscopio:** el multímetro en AC no ve bien las frecuencias altas. En el piloto se hace una prueba de escucha: fuente de laboratorio frente a elevador.

## Compruébate
1. ¿Por qué el condensador tiene que estar *cerca* del pin, y no en cualquier sitio de la placa?
2. Si el elevador conmuta a una frecuencia que no se oye, ¿cómo puede acabar oyéndose ruido igualmente?
3. ¿Qué ventaja tiene, en cuanto a ruido, la arquitectura con ESP32 clásico?

## En mis palabras
- *(2026-12-14)* También aprendí que el rizado viene a ser las diversas mini fluctuaciones de voltaje que quedan encima de la continua a la salida de un convertidor conmutado (como el elevador) o de un rectificador. Una batería apenas tiene.
