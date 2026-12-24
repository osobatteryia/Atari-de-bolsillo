
/* --- Añadido de Atari de bolsillo (2026-12-23), no forma parte de Atari800 5.0.0 ---
   El estado de Atari800 no incluye la transferencia de disco en curso. Sin esto, una partida
   guardada mientras el disco carga se queda atascada al recuperarla. */
int SIO_EstadoExtra(UBYTE *p, int carga)
{
	int n = 0;
#define CAMPO(v) do { if (p != NULL) { if (carga) memcpy(&v, p + n, sizeof v); else memcpy(p + n, &v, sizeof v); } n += sizeof v; } while (0)
	CAMPO(CommandFrame); CAMPO(CommandIndex); CAMPO(DataBuffer); CAMPO(DataIndex);
	CAMPO(TransferStatus); CAMPO(ExpectedBytes); CAMPO(io_success); CAMPO(delay_counter); CAMPO(last_ypos);
#undef CAMPO
	return n;
}
