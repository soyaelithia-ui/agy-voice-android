# Contribuir a agy-voice-android

## Convenciones de archivos

- C: nombres breves en minúsculas; `aplay.c` y `arecord.c` conservan los nombres de los comandos públicos.
- Scripts shell: nombres en minúsculas con guiones; conserva `build.sh` como entrada documentada.
- Documentación en `docs/`, en minúsculas y con guiones (por ejemplo, `architecture.md`). Conserva los archivos raíz convencionales como `README.md` y `CONTRIBUTING.md`.
- Los nombres deben ser breves, descriptivos y consistentes con el lenguaje; evita nombres de fases, fechas o tareas históricas si no aportan significado.
- Al renombrar, actualiza enlaces, imports, scripts y referencias de CI; verifica que las pruebas existentes sigan ejecutándose. Separa las correcciones funcionales de los cambios de nombres.

## Verificación

Antes de abrir un PR, ejecuta `bash -n build.sh` y el build NDK del flujo CI. Documenta cualquier prueba que no puedas ejecutar; no presentes una prueba omitida como aprobada.

En un host Linux, ejecuta también `python3 tests/test-runtime-status.py` (requiere un compilador C). Las pruebas compilan los dos shims con un backend AAudio simulado y verifican los códigos de salida, las recuperaciones y el PCM; no sustituyen las pruebas de hardware Android.
