# Traducción al español de VI-Patch 1.9.5

Qué se ha traducido:
- `README.md` (el original en inglés queda en `README.en.md`).
- Menú de la pestaña VI-PATCH dentro del juego (`src/patches.h`, bloque de textos).
- Notificaciones y comentarios de los .txt que genera el payload (`src/vipatch.c`).
- Notas de cada parche en `src/PPSA38500.xml`.

Qué NO se ha tocado a propósito:
- Las claves de `vipatch.txt` (`60 FPS=1`, `Mandy replaces Lucia=0`...) y los atributos `Name` del XML: el payload las lee tal cual.
- Los textos del menú no llevan acentos ni ñ: cada texto debe caber en el hueco original y no se ha podido comprobar qué caracteres admite la fuente del juego.
- Los ELF de radio incrustados (`vi_radio_elf.h`, `radiocustom_elf.h`) y los mensajes de log (`payload.log`) siguen en inglés.

Recompilar: `export PS5_PAYLOAD_SDK=/ruta/al/sdk && cd src && make`
