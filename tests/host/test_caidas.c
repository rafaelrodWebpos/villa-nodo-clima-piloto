/* TC-DIAG-02 · FR-MQTT-10, FR-MQTT-11 (host): núcleo de caídas con reloj monótono simulado,
 * recorrido por la tabla real de §6.3 (con_transicion), como hace main.c. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "conectividad.h"
#include "conectividad_caidas.h"

static int fallos;
#define ESPERA(c, ...) do { if (!(c)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

static con_estado_t est;
static caidas_t cai;

/* Aplica (est, e) con la tabla y comprueba que sale por la fila esperada */
static void ev(const char *fila, con_evento_t e, int64_t t_s)
{
    con_transicion_t t = con_transicion(est, e, (con_guardas_t){.config_valida = true, .ota_admitido = true});
    ESPERA(t.fila && !strcmp(t.fila, fila), "%s en %s: fila %s, esperada %s", con_nombre_evento(e),
           con_nombre_estado(est), t.fila ? t.fila : "ninguna", fila);
    if (!t.fila) return;
    caidas_transicion(&cai, est, t.siguiente, e, t_s * 1000);
    est = t.siguiente;
}
#define CUENTA(r, b) ESPERA(cai.red == (r) && cai.broker == (b), "red %u broker %u, esperados %u %u", \
                            (unsigned)cai.red, (unsigned)cai.broker, (unsigned)(r), (unsigned)(b))
#define ULTIMA(t, i, d) ESPERA(cai.hay_ultima && cai.ult_tipo == (t) && cai.ult_inicio_uptime_s == (i) && cai.ult_duracion_s == (d), \
                               "última: %s %u %u", caidas_nombre_tipo(cai.ult_tipo), (unsigned)cai.ult_inicio_uptime_s, (unsigned)cai.ult_duracion_s)

/* Secuencia del contrato host de FR-MQTT-10 */
static void contrato_10(void)
{
    est = CON_ARRANQUE;
    caidas_iniciar(&cai);
    ev("T01", CON_EV_FIN_ARRANQUE, 0);
    ev("T09", CON_EV_WIFI_DOWN, 1); ev("T09", CON_EV_WIFI_DOWN, 2);
    ev("T08", CON_EV_WIFI_UP, 3);
    ev("T14", CON_EV_WIFI_DOWN, 4);
    ev("T08", CON_EV_WIFI_UP, 5);
    ev("T11", CON_EV_MQTT_UP, 6);                         /* primera OPERATIVO */
    CUENTA(0u, 0u);
    ESPERA(!cai.hay_ultima, "última caída antes de la primera");
    ev("T16", CON_EV_WIFI_DOWN, 10);
    CUENTA(1u, 0u);                                       /* suma al empezar, no al terminar */
    ESPERA(!cai.hay_ultima, "última caída sin haber terminado");
    ev("T09", CON_EV_WIFI_DOWN, 11); ev("T09", CON_EV_WIFI_DOWN, 13); ev("T09", CON_EV_WIFI_DOWN, 17);
    ev("T08", CON_EV_WIFI_UP, 20);
    ev("T14", CON_EV_WIFI_DOWN, 21);
    ev("T08", CON_EV_WIFI_UP, 25);
    ev("T11", CON_EV_MQTT_UP, 30);
    CUENTA(1u, 0u); ULTIMA(CAI_RED, 10u, 20u);
    ev("T15", CON_EV_MQTT_DOWN, 40);
    CUENTA(1u, 1u);
    ev("T12", CON_EV_MQTT_DOWN, 42); ev("T12", CON_EV_MQTT_DOWN, 46);
    ev("T11", CON_EV_MQTT_UP, 50);
    CUENTA(1u, 1u); ULTIMA(CAI_BROKER, 40u, 10u);
    ev("T17", CON_EV_CMD_OTA, 60);
    CUENTA(1u, 1u);
    ev("T22", CON_EV_MQTT_DOWN, 70);
    CUENTA(1u, 2u);
    ev("T27", CON_EV_BROKER_AUSENTE, 670);
    ev("T08", CON_EV_WIFI_UP, 675);
    ev("T11", CON_EV_MQTT_UP, 680);
    CUENTA(1u, 2u); ULTIMA(CAI_BROKER, 70u, 610u);
    /* T22 por wifi_down es de red */
    ev("T17", CON_EV_CMD_OTA, 700);
    ev("T22", CON_EV_WIFI_DOWN, 710);
    ev("T08", CON_EV_WIFI_UP, 715);
    ev("T11", CON_EV_MQTT_UP, 720);
    CUENTA(2u, 2u); ULTIMA(CAI_RED, 710u, 10u);
    /* Ni las filas de OTA sin caída ni el reinicio de T19 suman */
    ev("T17", CON_EV_CMD_OTA, 800); ev("T21", CON_EV_CMD_OTA, 801); ev("T20", CON_EV_OTA_ERR, 810);
    ESPERA(!cai.abierta, "T20 dejó una caída abierta");
    ev("T17", CON_EV_CMD_OTA, 820); ev("T19", CON_EV_OTA_OK, 830);
    CUENTA(2u, 2u); ULTIMA(CAI_RED, 710u, 10u);
    caidas_iniciar(&cai);                                 /* reinicio */
    CUENTA(0u, 0u);
    ESPERA(!cai.hay_ultima && !cai.abierta, "restos tras el reinicio");
    /* Tope: se queda en 2³² − 1 */
    est = CON_OPERATIVO;
    cai.red = UINT32_MAX;
    ev("T16", CON_EV_WIFI_DOWN, 20);
    CUENTA(UINT32_MAX, 0u);
}

/* Portal: la prueba de unión fallida (T06) no es una caída */
static void portal(void)
{
    est = CON_VALIDANDO;
    caidas_iniciar(&cai);
    ev("T06", CON_EV_WIFI_DOWN, 20);
    CUENTA(0u, 0u);
    ESPERA(!cai.abierta, "T06 abrió una caída");
}

/* Contrato host de FR-MQTT-11 */
static void contrato_11(void)
{
    const int64_t build = 1790000000, base = 1800000000;  /* hora Unix = base + uptime */
    int64_t ini = -1;
    est = CON_OPERATIVO;
    caidas_iniciar(&cai);
    ESPERA(!caidas_inicio(&cai, true, base, 0, build, &ini), "inicio sin ninguna caída");
    ev("T16", CON_EV_WIFI_DOWN, 100);
    ev("T08", CON_EV_WIFI_UP, 120);
    ev("T14", CON_EV_WIFI_DOWN, 130);
    ev("T08", CON_EV_WIFI_UP, 190);
    ev("T11", CON_EV_MQTT_UP, 190);
    CUENTA(1u, 0u); ULTIMA(CAI_RED, 100u, 90u);
    ESPERA(!caidas_inicio(&cai, false, base + 190, 190, build, &ini) && ini == -1, "inicio sin hora válida");
    /* La hora llega después (200 s): el inicio de la caída vieja sale bien */
    ESPERA(caidas_inicio(&cai, true, base + 250, 250, build, &ini) && ini == base + 100, "inicio %lld", (long long)ini);
    ev("T15", CON_EV_MQTT_DOWN, 300);
    ev("T11", CON_EV_MQTT_UP, 310);
    CUENTA(1u, 1u); ULTIMA(CAI_BROKER, 300u, 10u);
    ESPERA(caidas_inicio(&cai, true, base + 310, 310, build, &ini) && ini == base + 300, "inicio %lld", (long long)ini);
    ESPERA(caidas_inicio(&cai, true, build + 10, 310, build, &ini), "inicio igual al build es válido");
    ESPERA(!caidas_inicio(&cai, true, build + 9, 310, build, &ini), "inicio anterior al build");
    /* Truncado, no redondeado */
    caidas_transicion(&cai, CON_OPERATIVO, CON_CONECTANDO_BROKER, CON_EV_MQTT_DOWN, 400999);
    caidas_transicion(&cai, CON_CONECTANDO_BROKER, CON_OPERATIVO, CON_EV_MQTT_UP, 403998);
    ULTIMA(CAI_BROKER, 400u, 2u);
    ESPERA(!strcmp(caidas_nombre_tipo(CAI_RED), "red") && !strcmp(caidas_nombre_tipo(CAI_BROKER), "broker"), "nombres");
}

int main(void)
{
    contrato_10();
    portal();
    contrato_11();
    printf("TC-DIAG-02 (FR-MQTT-10, FR-MQTT-11): %s\n", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
