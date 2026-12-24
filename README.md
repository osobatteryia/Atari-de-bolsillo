# Atari de bolsillo

Emulador de Atari 800XL para el navegador: iPhone, Android y ordenador. **No incluye ningún juego.**

## Usarlo en el teléfono
1. Abre la página en Safari (iPhone) o Chrome (Android).
2. Toca «Añadir a pantalla de inicio». Queda como una app, con su icono.
3. Ábrelo desde el icono y toca «Conectar mi biblioteca», o elige un archivo del dispositivo.

## La biblioteca
Los juegos van en **otro repositorio, privado**. El emulador los pide a GitHub al jugar y no los guarda en el teléfono: allí solo quedan las partidas guardadas.

- **Archivos:** `.atr`, `.atx`, `.xfd`, `.xex`, `.car` o `.zip`, sueltos o en carpetas.
- **Varios discos:** mismo nombre, acabado en `Disk 1`, `Disk 2`… o en `lado1`, `lado2`. Salen como un solo juego.
- **Cambiar de disco jugando:** toca «Disco». En «De mi biblioteca» están todos los archivos del repositorio: «Poner» cambia el disco sin perder la partida y «Arrancar» empieza ese juego de cero.
- **Llave:** en GitHub, *Settings → Developer settings → Fine-grained tokens*. Da acceso solo a ese repositorio y solo permiso *Contents: Read-only*. Se guarda en el dispositivo y solo se envía a GitHub.

> No subas juegos comerciales a este repositorio: es público, y siguen teniendo dueño.

## Controles
En el teléfono, cruceta y botón, y un teclado de Atari en pantalla. En el ordenador, flechas y Z; 1, 2 y 3 son START, SELECT y OPTION. También sirve un mando.

## Licencia
GPL v2 o posterior (`COPYING.txt`). Usa [Atari800](https://github.com/atari800/atari800) 5.0.0 con un añadido para guardar la partida, y el sistema libre Altirra OS, de Avery Lee. El código completo está en `fuente/`.
