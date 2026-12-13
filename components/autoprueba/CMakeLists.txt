# L2 autoprueba (salud del hardware, decisión del 12-dic). Núcleo puro; también lo
# compila tests/host. Solo usa la cabecera pura sht41_trama.h.
idf_component_register(SRCS "autoprueba.c"
                       INCLUDE_DIRS "include"
                       REQUIRES sht41)
