/* TC-CON-20 · FR-CON-08 (host): `IP_LOST` solo cuenta en los estados que tienen IP
 * (CONECTANDO_BROKER, OPERATIVO y OTA_DESCARGA). ESP-IDF 6.0.3 emite IP_EVENT_STA_LOST_IP
 * ~120 s después de cada desconexión aunque el nodo nunca haya tenido IP; en los demás
 * estados se ignora: no desasocia ni escribe E15 (FSD 0.9.13; propietario, 2026-11-23). */
#include <stdio.h>
#include "conectividad.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

int main(void)
{
    const con_estado_t con_ip[] = { CON_CONECTANDO_BROKER, CON_OPERATIVO, CON_OTA_DESCARGA };
    const con_estado_t sin_ip[] = { CON_ARRANQUE, CON_PORTAL, CON_VALIDANDO, CON_CONECTANDO_WIFI, CON_ESPERA };
    for (unsigned i = 0; i < sizeof con_ip / sizeof con_ip[0]; i++)
        ESPERA(con_ip_lost_cuenta(con_ip[i]), "IP_LOST ignorado en %s", con_nombre_estado(con_ip[i]));
    for (unsigned i = 0; i < sizeof sin_ip / sizeof sin_ip[0]; i++)
        ESPERA(!con_ip_lost_cuenta(sin_ip[i]), "IP_LOST cuenta en %s (sin IP)", con_nombre_estado(sin_ip[i]));
    ESPERA(!con_ip_lost_cuenta(CON_N_ESTADOS), "estado fuera de rango cuenta");
    printf("TC-CON-20: %s\n", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
