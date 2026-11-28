/* TC-CON-16 · FR-CON-08 y TC-CON-18 · FR-CON-09, T27 (host, FSD 0.9.13): vigía de conectividad.
 * - FR-CON-08: fuera de VALIDANDO, 60 s asociado sin IP → wifi_down (59 s → nada); `IP_LOST`
 *   cuenta solo en CONECTANDO_BROKER, OPERATIVO y OTA_DESCARGA (T14, T16, T22).
 * - FR-CON-09: 600 s seguidos en CONECTANDO_BROKER → broker_ausente (599 s → nada); cada
 *   entrada vuelve a armar el plazo; salir del estado lo cancela; las autotransiciones
 *   (T12, T13) no lo rearman. T27: CONECTANDO_BROKER + broker_ausente → CONECTANDO_WIFI. */
#include <stdio.h>
#include <string.h>
#include "conectividad.h"
#include "conectividad_vigia.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

int main(void)
{
    con_vigia_t v;
    const uint32_t T0 = 1000000;

    /* FR-CON-08: CONECTANDO_WIFI, asociado sin IP: 59 s nada, 60 s wifi_down (una vez) */
    con_vigia_iniciar(&v, CON_CONECTANDO_WIFI, T0);
    con_vigia_asociado_sin_ip(&v, true, T0);
    ESPERA(con_vigia_tic(&v, T0 + 59000) == VIG_NADA, "59 s sin IP da evento");
    ESPERA(con_vigia_tic(&v, T0 + 60000) == VIG_SIN_IP_60S, "60 s sin IP no da wifi_down");
    ESPERA(con_vigia_tic(&v, T0 + 61000) == VIG_NADA, "wifi_down repetido");
    /* obtener IP antes de 60 s cancela la cuenta */
    con_vigia_asociado_sin_ip(&v, true, T0 + 100000);
    con_vigia_asociado_sin_ip(&v, false, T0 + 130000);
    ESPERA(con_vigia_tic(&v, T0 + 200000) == VIG_NADA, "cuenta sin cancelar al obtener IP");
    /* en VALIDANDO solo manda el plazo de T06: el de 60 s no aplica */
    con_vigia_iniciar(&v, CON_VALIDANDO, T0);
    con_vigia_asociado_sin_ip(&v, true, T0);
    ESPERA(con_vigia_tic(&v, T0 + 120000) == VIG_NADA, "60 s sin IP aplicado en VALIDANDO");

    /* FR-CON-08: IP_LOST solo con IP */
    const con_estado_t con_ip[] = { CON_CONECTANDO_BROKER, CON_OPERATIVO, CON_OTA_DESCARGA };
    const con_estado_t sin_ip[] = { CON_ARRANQUE, CON_PORTAL, CON_VALIDANDO, CON_CONECTANDO_WIFI, CON_ESPERA };
    for (unsigned i = 0; i < 3; i++) {
        con_vigia_iniciar(&v, con_ip[i], T0);
        ESPERA(con_vigia_ip_lost(&v) == VIG_IP_PERDIDA, "IP_LOST ignorado en %s", con_nombre_estado(con_ip[i]));
    }
    for (unsigned i = 0; i < 5; i++) {
        con_vigia_iniciar(&v, sin_ip[i], T0);
        ESPERA(con_vigia_ip_lost(&v) == VIG_NADA, "IP_LOST cuenta en %s", con_nombre_estado(sin_ip[i]));
    }
    /* y lleva a wifi_down con la fila de cada estado: T14, T16, T22 */
    const char *fila[] = { "T14", "T16", "T22" };
    for (unsigned i = 0; i < 3; i++) {
        con_transicion_t t = con_transicion(con_ip[i], CON_EV_WIFI_DOWN, (con_guardas_t){0});
        ESPERA(t.fila && strcmp(t.fila, fila[i]) == 0 && t.siguiente == CON_CONECTANDO_WIFI,
               "wifi_down en %s: fila %s", con_nombre_estado(con_ip[i]), t.fila ? t.fila : "NULL");
    }

    /* FR-CON-09: 599 s nada, 600 s broker_ausente */
    con_vigia_iniciar(&v, CON_CONECTANDO_WIFI, T0);
    con_vigia_entrar(&v, CON_CONECTANDO_BROKER, T0);
    ESPERA(con_vigia_tic(&v, T0 + 599000) == VIG_NADA, "broker_ausente a 599 s");
    con_vigia_entrar(&v, CON_CONECTANDO_BROKER, T0 + 599500);     /* T12/T13: no rearma */
    ESPERA(con_vigia_tic(&v, T0 + 600000) == VIG_BROKER_AUSENTE, "sin broker_ausente a 600 s");
    ESPERA(con_vigia_tic(&v, T0 + 700000) == VIG_NADA, "broker_ausente repetido sin nueva entrada");
    /* T27 y, tras T08, el siguiente a 600 s de la nueva entrada */
    con_transicion_t t = con_transicion(CON_CONECTANDO_BROKER, CON_EV_BROKER_AUSENTE, (con_guardas_t){0});
    ESPERA(t.fila && strcmp(t.fila, "T27") == 0, "fila %s", t.fila ? t.fila : "NULL");
    ESPERA(t.siguiente == CON_CONECTANDO_WIFI && t.accion == CON_ACC_REASOCIAR, "T27: %d/%d", t.siguiente, t.accion);
    con_vigia_entrar(&v, CON_CONECTANDO_WIFI, T0 + 600000);
    con_vigia_entrar(&v, CON_CONECTANDO_BROKER, T0 + 605000);
    ESPERA(con_vigia_tic(&v, T0 + 1204000) == VIG_NADA, "segundo broker_ausente antes de 600 s");
    ESPERA(con_vigia_tic(&v, T0 + 1205000) == VIG_BROKER_AUSENTE, "segundo broker_ausente ausente a 600 s");
    /* salir a OPERATIVO a los 300 s cancela el plazo */
    con_vigia_entrar(&v, CON_CONECTANDO_BROKER, T0 + 2000000);
    con_vigia_entrar(&v, CON_OPERATIVO, T0 + 2300000);
    ESPERA(con_vigia_tic(&v, T0 + 2700000) == VIG_NADA, "broker_ausente fuera de CONECTANDO_BROKER");
    /* broker_ausente fuera de CONECTANDO_BROKER: la tabla no lo trata */
    t = con_transicion(CON_OPERATIVO, CON_EV_BROKER_AUSENTE, (con_guardas_t){0});
    ESPERA(t.fila == NULL && t.siguiente == CON_OPERATIVO, "broker_ausente en OPERATIVO: %s", t.fila ? t.fila : "NULL");
    /* reloj que da la vuelta (uint32_t en ms, ~49 días) */
    con_vigia_entrar(&v, CON_CONECTANDO_WIFI, 0xFFFF0000u);
    con_vigia_entrar(&v, CON_CONECTANDO_BROKER, 0xFFFF0000u);
    ESPERA(con_vigia_tic(&v, 0xFFFF0000u + 600000u) == VIG_BROKER_AUSENTE, "falla con el reloj dando la vuelta");

    printf("TC-CON-16/18: %s\n", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
