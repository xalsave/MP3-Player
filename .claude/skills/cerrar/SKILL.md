---
name: cerrar
description: Cierra una sesión de trabajo del MP3-Player. Escribe la entrada del diario, actualiza el hito, los datos y los apuntes. Úsalo cuando el usuario escriba /cerrar o diga que termina la sesión.
---

# Cerrar sesión

1. **Diario:** crea `docs/diario/AAAA-MM-DD.md` con la fecha de hoy (`-b` si ya existe) siguiendo la plantilla de `docs/diario/README.md`.
   - Rellena *Hecho*, *Medidas* (valor + método + instrumento) y *Decisiones* (con su porqué), solo con lo que ha pasado en este chat.
   - **No rellenes "Lo que aprendí".** Deja 2 o 3 pistas en un comentario HTML.
   - En *Dudas y siguiente paso*, lo que quedó abierto.
2. **Hito:** en `docs/hitos/`, marca ✅ las pruebas superadas (o ❌ con el motivo) y rellena el juicio si procede.
3. **Datos:** cifras nuevas de las piezas → `docs/componentes.md`, con su fuente. Decisiones de arquitectura → `CLAUDE.md`.
4. **Apuntes:** cada concepto técnico nuevo → nota en la subcarpeta de su tema dentro de `docs/apuntes/` (procesador y firmware, audio y Bluetooth, alimentación y ruido, hardware y PCB, interfaz y controles; si no encaja en ninguna, pregunta antes de crear otra), con el formato de las demás (idea, en este proyecto, compruébate, en mis palabras), y una línea en la tabla de su tema en `docs/apuntes/README.md`. Enlázalos desde la entrada del diario.
4b. **Tablero `docs/estado.md`:** pon la fecha de hoy y actualiza:
   - *Siguiente sesión*: lo que toca ahora, con el material.
   - *Cola de tareas*: quita lo hecho y añade lo que ha quedado abierto.
   - *Decisiones abiertas*: quita las tomadas (pasan a `CLAUDE.md`) y añade las nuevas, con cuándo y con qué datos se deciden.
   - *Deberes de aprendizaje* y *Últimas sesiones*: añade esta sesión con enlace a su diario.
5. **Pide "Lo que aprendí":** resume en 3 líneas lo que se ha apuntado y el siguiente paso, y termina con:
   > **Escribe aquí "Lo que aprendí" de esta sesión** (como te salga; yo solo le doy formato).

   Espera a que responda. No hagas nada más.
6. **Dale formato sin cambiar el contenido.** Pon su texto en la sección "Lo que aprendí" de la entrada del diario (borra el comentario de pistas):
   - **Sí:** separarlo en viñetas o párrafos, saltos de línea, `código` para nombres de pines, comandos o archivos, y enlaces a los apuntes cuando nombre un concepto que tenga nota.
   - **No:** cambiar, quitar ni añadir palabras, reordenar ideas, corregir ortografía o datos. Si ves un error técnico, **avísale en el chat**, pero no lo toques en el texto.
   - Si menciona un concepto, copia la frase también en "En mis palabras" del apunte correspondiente.
7. **Commit directo** (el usuario lo ha autorizado para `/cerrar`):
   - `git add -A` (los PDFs no entran porque `docs/datasheets/` está en `.gitignore`). Revisa `git status` antes, por si hay algo que no debería subirse.
   - Mensaje: `Diario AAAA-MM-DD: <tarea>`, más una línea por cada cambio relevante.
   - **Autor: solo el usuario.** Sin `Co-Authored-By`, sin mencionar a Claude, sin firma: `git -c commit.gpgsign=false commit`.
   - **Sin push**, salvo que lo pida.
8. Confirma en una línea: el hash del commit y "listo para la siguiente sesión con `/empezar`".
