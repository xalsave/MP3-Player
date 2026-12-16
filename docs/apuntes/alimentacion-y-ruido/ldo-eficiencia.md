# LDO y eficiencia

## La idea
Un **LDO** (regulador lineal de baja caída) baja la tensión **convirtiendo en calor la diferencia**. La corriente que entra es la misma que sale, así que:

```
η_máx = Vout / Vin          P_perdida = (Vin − Vout) · I
```

| Entrada → 3,3 V | η máx. |
|---|---|
| 5 V | 66 % |
| 4,2 V (LiPo llena) | 79 % |
| 3,7 V (LiPo a media carga) | 89 % |

**Caída (*dropout*):** el LDO necesita que Vin esté al menos un poco por encima de Vout. Por debajo de eso deja de regular y la salida baja junto con la entrada.

**Ventaja frente a un conmutado:** no conmuta, así que no mete rizado. Además, filtra parte del que le llega (PSRR).

## En este proyecto
- La placa de la TFT lleva un XC6206 y el SuperMini lleva el suyo: con "5 V a todo", **el LDO va dentro de las placas**.
- La cadena batería → elevador a 5 V → LDO a 3,3 V tiene **doble conversión**, y las pérdidas se multiplican.
- Si en la PCB final se usa el módulo suelto, el LDO de 3,3 V lo diseñas tú.

## Compruébate
1. Un LDO de 5 V a 3,3 V entrega 100 mA. ¿Cuántos mW se pierden en calor?
2. ¿Por qué "batería → LDO 3,3 V" no sirve para el KCX?
3. ¿Qué pasa con la salida de un LDO de 3,3 V con 300 mV de caída si la batería baja a 3,4 V?

## En mis palabras
- *(2026-12-14)* Hoy he aprendido que un LDO pierde eficiencia porque no convierte toda la energía que le entra en energía de salida válida: la diferencia, (Vin − Vout) · I, se pierde en calor.
