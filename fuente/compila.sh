#!/bin/bash
# Compila Atari800 5.0.0 a WebAssembly (y a JavaScript puro como reserva).
# Requisitos en Ubuntu: emscripten, autoconf, automake.
# Uso: compila.sh CARPETA_CON_EL_CODIGO_DE_ATARI800
set -e
AQUI=$(cd "$(dirname "$0")" && pwd); SRC=$(cd "$1" && pwd); SAL=$(dirname "$AQUI")
cd "$SRC"
grep -q SIO_EstadoExtra src/sio.c || cat "$AQUI/sio-extra.c" >> src/sio.c
[ -f src/config.h ] || emconfigure ./configure --target=libatari800 --host=wasm32-unknown-none --disable-riodevice
emmake make -j4 CFLAGS="-O2 -Wno-implicit-function-declaration"
OPC="-O2 -Isrc -Isrc/libatari800 $AQUI/puente.c src/libatari800.a -lm
 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1 -sMODULARIZE=1 -sEXPORT_NAME=Atari800 -sENVIRONMENT=web
 -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,FS"
emcc $OPC -o "$SAL/atari800.js" &
emcc $OPC -sWASM=0 --memory-init-file 0 -o "$SAL/atari800-js.js" &
wait
ls -la "$SAL"
