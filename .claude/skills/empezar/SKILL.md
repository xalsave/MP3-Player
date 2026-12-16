---
name: empezar
description: Abre una sesión de trabajo del MP3-Player. Lee el estado del proyecto, dice qué toca y prepara la tarea. Úsalo cuando el usuario escriba /empezar o diga que empieza una sesión.
---

# Empezar sesión

1. Lee, en este orden:
   - `CLAUDE.md`
   - `docs/estado.md` (el tablero): la *Siguiente sesión* es la opción recomendada del paso 3.
   - El hito en curso en `docs/hitos/`: el primero que tenga alguna prueba sin marcar (☐).
   - La última entrada de `docs/diario/` (por nombre de archivo, la más reciente). Fíjate en "Dudas y siguiente paso".
2. Resume en **5 líneas como máximo**:
   - Dónde estamos: el hito y las pruebas hechas frente a las que faltan.
   - Qué quedó pendiente en la última sesión.
   - Si "Lo que aprendí" de la última entrada está vacío, recuérdaselo al usuario.
3. Propón la siguiente tarea con **AskUserQuestion, 4 opciones**. La recomendada va primero: suele ser la siguiente prueba ☐ por orden de riesgo.
4. Con la respuesta:
   - Pon un título corto a la sesión, por ejemplo "Piloto P1: KCX + 770NC".
   - Lista el material y los pasos de la tarea, y explica brevemente cualquier concepto técnico nuevo que aparezca.
