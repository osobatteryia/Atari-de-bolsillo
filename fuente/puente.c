/* Puente entre la página web y libatari800. Licencia: GPL v2 o posterior, como Atari800. */
#include <emscripten.h>
#include <string.h>
#include "libatari800/libatari800.h"

extern int Colours_table[256];
static input_template_t entrada;
static unsigned int imagen[336 * 240];
extern int SIO_EstadoExtra(UBYTE *p, int carga); /* sio-extra.c */
static struct { emulator_state_t e; UBYTE sio[512]; } estado;

EMSCRIPTEN_KEEPALIVE int emu_inicia(void) {
	char *args[] = { "-xl", "-ntsc", "-nobasic", "-xl-rev", "altirra", "-nopatchall",
		"-sound", "-dsprate", "44100", "-audio16", NULL };
	int ok = libatari800_init(-1, args);
	libatari800_clear_input_array(&entrada);
	return ok;
}
/* cambia el disco de la unidad 1 sin reiniciar */
EMSCRIPTEN_KEEPALIVE int emu_disco(const char *ruta) { return libatari800_mount_disk_image(1, ruta, 0); }
EMSCRIPTEN_KEEPALIVE UBYTE *emu_memoria(void) { return libatari800_get_main_memory_ptr(); }
EMSCRIPTEN_KEEPALIVE int emu_carga(const char *ruta) { return libatari800_reboot_with_file(ruta); }

/* botones: 1 arriba, 2 abajo, 4 izq, 8 der, 16 disparo; consola: 1 START, 2 SELECT, 4 OPTION;
   tecla: 0 ninguna, 0x100 + código de tecla del Atari, 0x200 BREAK */
EMSCRIPTEN_KEEPALIVE int emu_cuadro(int j0, int j1, int consola, int tecla) {
	int i, x, y, ok;
	const UBYTE *p;
	libatari800_clear_input_array(&entrada);
	entrada.joy0 = j0 & 15; entrada.trig0 = (j0 >> 4) & 1;
	entrada.joy1 = j1 & 15; entrada.trig1 = (j1 >> 4) & 1;
	entrada.start = consola & 1; entrada.select = (consola >> 1) & 1; entrada.option = (consola >> 2) & 1;
	if (tecla & 0x200) entrada.special = 5; /* -AKEY_BREAK */
	else if (tecla & 0x100) {
		/* el código de la L es 0, que libatari800 entiende como «ninguna»: se envía como carácter */
		if (tecla & 0xff) entrada.keycode = tecla & 0xff; else entrada.keychar = 'l';
		entrada.shift = (tecla >> 6) & 1; entrada.control = (tecla >> 7) & 1;
	}
	ok = libatari800_next_frame(&entrada);
	p = libatari800_get_screen_ptr();
	for (i = 0, y = 0; y < 240; y++)
		for (x = 24; x < 360; x++) {
			int c = Colours_table[p[y * 384 + x]];
			imagen[i++] = 0xff000000u | ((c & 0xff) << 16) | (c & 0xff00) | ((c >> 16) & 0xff);
		}
	return ok;
}
EMSCRIPTEN_KEEPALIVE unsigned int *emu_imagen(void) { return imagen; }
EMSCRIPTEN_KEEPALIVE UBYTE *emu_sonido(void) { return libatari800_get_sound_buffer(); }
EMSCRIPTEN_KEEPALIVE int emu_sonido_bytes(void) { return libatari800_get_sound_buffer_len(); }
EMSCRIPTEN_KEEPALIVE int emu_canales(void) { return libatari800_get_num_sound_channels(); }
EMSCRIPTEN_KEEPALIVE int emu_hz(void) { return libatari800_get_sound_frequency(); }
EMSCRIPTEN_KEEPALIVE void *emu_guarda(void) { libatari800_get_current_state(&estado.e); SIO_EstadoExtra(estado.sio, 0); return &estado; }
EMSCRIPTEN_KEEPALIVE void *emu_estado(void) { return &estado; }
EMSCRIPTEN_KEEPALIVE int emu_estado_bytes(void) { return sizeof estado; }
/* las partidas de la primera versión no llevaban la parte del disco */
EMSCRIPTEN_KEEPALIVE int emu_estado_viejo(void) { return sizeof estado.e; }
/* restaura y pone el disco: Atari800 pierde el suyo si se guardó desde el directorio raíz */
EMSCRIPTEN_KEEPALIVE int emu_restaura(const char *ruta, int completo) {
	int ok;
	libatari800_restore_state(&estado.e);
	ok = libatari800_mount_disk_image(1, ruta, 0);
	if (completo) SIO_EstadoExtra(estado.sio, 1);
	return ok;
}
