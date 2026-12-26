/* TC-TIME-09 · FR-TIME-07, FR-TIME-08 (host): elección del servidor de hora y planificador con dos
 * servidores, con los casos sin internet, sin la Pi, sin ninguno y con una hora mala. */
#include <stdio.h>
#include <string.h>
#include "hora.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

#define BUILD 1790000000LL
#define BUENA 1800000000LL

static void eleccion(void)
{
    ESPERA(!strcmp(hora_principal("", "broker.example"), "broker.example"), "vacío: mqtt_host");
    ESPERA(!strcmp(hora_principal(NULL, "broker.example"), "broker.example"), "ausente: mqtt_host");
    ESPERA(!strcmp(hora_principal("ntp.example", "broker.example"), "ntp.example"), "sntp_host");
    ESPERA(!strcmp(hora_principal("192.0.2.10", "broker.example"), "192.0.2.10"), "IPv4");
    ESPERA(!strcmp(HORA_RESPALDO, "pool.ntp.org"), "respaldo %s", HORA_RESPALDO);
}

/* Simula desde wifi_up: cada servidor contesta 2 s después de cada petición con su hora, o nunca (0).
 * Devuelve los segundos hasta la primera hora válida, o -1 en `limite_s`; comprueba el hueco ≤ 15 s
 * y que un servidor no recibe dos intentos seguidos tras un fallo. */
static int simular(hora_sntp_t *h, int64_t principal, int64_t respaldo, int limite_s, int *cambios)
{
    int64_t ult = -1;
    bool previo = false;
    *cambios = 0;
    hora_red_lista(h);
    for (int64_t t = 0; t <= limite_s * 1000LL; t += HORA_TICK_MS) {
        unsigned a = hora_tick(h, t);
        ESPERA(a & HORA_PEDIR, "sin hora y sin pedir a los %lld ms", (long long)t);
        bool r = hora_al_respaldo(h);
        if (ult < 0) ESPERA(!r, "el primer intento no va al principal");
        else {
            ESPERA(t - ult <= 15000, "hueco de %lld ms", (long long)(t - ult));
            ESPERA(((a & HORA_FALLO) != 0) == (r != previo), "a los %lld ms: cambia de servidor solo (y siempre) tras un fallo", (long long)t);
        }
        *cambios += ult >= 0 && r != previo;
        ult = t; previo = r;
        int64_t reloj = r ? respaldo : principal;
        if (reloj && hora_respuesta(h, t + 2000, reloj, BUILD)) return (int)(t / 1000) + 2;
    }
    return -1;
}

static void planificador(void)
{
    hora_sntp_t h;
    int cambios, s;

    hora_iniciar(&h);                                    /* sin internet: contesta la Pi */
    s = simular(&h, BUENA, 0, 300, &cambios);
    ESPERA(s >= 0 && s <= 30 && cambios == 0 && h.sincronizado, "sin internet: %d s, %d cambios", s, cambios);

    hora_iniciar(&h);                                    /* sin la Pi: contesta el respaldo */
    s = simular(&h, 0, BUENA, 300, &cambios);
    ESPERA(s > 30 && s <= 75 && cambios == 1 && h.sincronizado, "sin la Pi: %d s, %d cambios", s, cambios);

    hora_iniciar(&h);                                    /* ninguno, 5 min: alterna cada 30 s y no para */
    s = simular(&h, 0, 0, 300, &cambios);
    ESPERA(s == -1 && cambios == 10 && !h.sincronizado, "sin ninguno: %d s, %d cambios", s, cambios);

    hora_iniciar(&h);                                    /* la Pi da una hora anterior al build */
    s = simular(&h, 1000, BUENA, 300, &cambios);
    ESPERA(s > 30 && s <= 75 && cambios == 1, "la Pi con mala hora: %d s, %d cambios", s, cambios);

    hora_iniciar(&h);                                    /* la misma, sin internet: nunca hora válida, sigue pidiendo */
    s = simular(&h, BUILD - 1, 0, 300, &cambios);
    ESPERA(s == -1 && cambios == 10 && !h.sincronizado, "mala hora y sin internet: %d s, %d cambios", s, cambios);
    ESPERA(!hora_respuesta(&h, 0, BUENA, -1), "build ilegible: ninguna hora vale");
}

static void resincronizacion(void)
{
    hora_sntp_t h;
    hora_iniciar(&h);
    hora_red_lista(&h);
    hora_tick(&h, 0);
    hora_tick(&h, HORA_INTENTO_MS);
    ESPERA(hora_al_respaldo(&h), "tras el fallo, al respaldo");
    int64_t t = 35000;
    ESPERA(hora_respuesta(&h, t, BUENA, BUILD), "el respaldo contesta");
    /* A la hora, empieza por el principal aunque la última hora fuera del respaldo */
    int64_t r = t + HORA_RESYNC_MS;
    ESPERA(hora_tick(&h, r) == HORA_PEDIR && !hora_al_respaldo(&h), "resincronización al principal");
    /* Su fallo no invalida la hora; el siguiente, en 1 h y también al principal */
    int64_t f = r + HORA_INTENTO_MS;
    ESPERA(hora_tick(&h, f) == HORA_FALLO && h.sincronizado, "el fallo no invalida la hora");
    ESPERA(hora_tick(&h, f + HORA_RESYNC_MS) == HORA_PEDIR && !hora_al_respaldo(&h), "siguiente, al principal");
    /* Con hora, un wifi_up no adelanta la petición */
    ESPERA(hora_respuesta(&h, f + HORA_RESYNC_MS + 1000, BUENA, BUILD), "resincronizado");
    hora_red_lista(&h);
    ESPERA(hora_tick(&h, f + HORA_RESYNC_MS + 60000) == HORA_NADA, "con hora, wifi_up no pide");
    /* Una resincronización que deja el reloj en una hora mala: vuelve a pedir enseguida, sin esperar 1 h */
    int64_t m = f + 2 * HORA_RESYNC_MS + 1000;
    ESPERA(hora_tick(&h, m) == HORA_PEDIR, "toca resincronizar");
    ESPERA(!hora_respuesta(&h, m + 500, 1000, BUILD) && !h.sincronizado, "hora mala aceptada");
    ESPERA(hora_tick(&h, m + HORA_TICK_MS) & HORA_PEDIR, "tras una hora mala deja de pedir");
    ESPERA(hora_tick(&h, m + HORA_INTENTO_MS) == (HORA_FALLO | HORA_PEDIR) && hora_al_respaldo(&h), "tras una hora mala, al respaldo");
    /* Una caída con el intento en el respaldo: al volver, al principal */
    hora_iniciar(&h);
    hora_red_lista(&h);
    hora_tick(&h, 0);
    hora_tick(&h, HORA_INTENTO_MS);
    hora_red_lista(&h);
    ESPERA(hora_tick(&h, 41000) == HORA_PEDIR && !hora_al_respaldo(&h), "tras wifi_up, al principal");
}

int main(void)
{
    eleccion();
    planificador();
    resincronizacion();
    printf("TC-TIME-09 (FR-TIME-07, FR-TIME-08): %s\n", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
