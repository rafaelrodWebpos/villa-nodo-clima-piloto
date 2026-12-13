/* L2 autoprueba — salud del hardware en la consola (decisión del propietario del 12-dic,
 * punto 11; formato común con nodo-agua, acordado el 13-dic). Núcleo puro: sin ESP-IDF;
 * lo compila también tests/host.
 *
 * Una línea al arrancar y cada hora, con la etiqueta «autoprueba»:
 *   autoprueba: v=1 motivo=arranque|hora res=ok|falla sht41=<estado>[:<detalle>]
 *   - sht41=ok:t<°C>_hr<%>   responde y la lectura tiene sentido (valores a 0,1)
 *   - sht41=falla:nack|timeout|crc|rango
 * Sin ID de nodo, MAC, IP ni SSID (la versión ya sale en «boot:»). El lector usa
 *   ^.*autoprueba: v=1 motivo=(arranque|hora) res=(ok|falla)( [a-z0-9_]+=(ok|falla|na)(:[A-Za-z0-9_.+-]+)?)*$
 *
 * Un fallo suelto no es una falla (regla §7.2): quien llama reintenta hasta AP_INTENTOS
 * lecturas, AP_REINTENTO_MS entre una y otra, y la línea dice el resultado final. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "sht41_trama.h"

#define AP_LINEA_MAX     96
#define AP_PERIODO_MS    3600000u   /* cada hora */
#define AP_INTENTOS      3          /* lecturas antes de declarar falla (§7.2) */
#define AP_REINTENTO_MS  100u       /* entre lecturas: > 3 × los 8,3 ms de la medida (§7.1) */

/* Rango físico del SHT41 (hoja de datos): fuera de él, la lectura no tiene sentido */
#define AP_T_MIN   (-40.0f)
#define AP_T_MAX   125.0f
#define AP_HR_MIN  0.0f
#define AP_HR_MAX  100.0f

typedef enum { AP_ARRANQUE = 0, AP_HORA } ap_motivo_t;

typedef struct {
    bool hecha;            /* ya salió la línea de arranque */
    uint64_t proxima_ms;   /* reloj monotónico de la próxima línea «hora» */
} ap_reloj_t;

/* Estado inicial (antes del arranque). */
void ap_iniciar(ap_reloj_t *r);

/* true si toca escribir la línea ahora; *motivo dice cuál. La primera llamada es la de
 * arranque; luego una cada AP_PERIODO_MS. Si el reloj saltó más de un periodo (p. ej. el
 * ciclo se atrasó), sale una sola línea y la siguiente cuenta desde ahora: nunca una ráfaga. */
bool ap_toca(ap_reloj_t *r, uint64_t ahora_ms, ap_motivo_t *motivo);

/* NULL si la lectura es buena; si no, el detalle de la falla: "nack", "timeout", "crc" o
 * "rango" (T o HR fuera del rango físico, o no finitas). */
const char *ap_falla_sht41(sht41_resultado_t r, float t, float hr);

/* Escribe la línea sin la etiqueta (la pone el registro: «autoprueba: ...»). Nunca se pasa
 * de cap; con cap 0 no escribe nada. Devuelve la longitud que tendría la línea entera. */
int ap_linea(char *buf, size_t cap, ap_motivo_t motivo, sht41_resultado_t r, float t, float hr);
