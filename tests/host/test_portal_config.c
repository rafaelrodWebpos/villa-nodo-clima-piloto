/* TC-POR-10 · FR-POR-06 (host): los datos del formulario se guardan tal cual.
 * Valores válidos -> registro -> valores: idénticos y siguen siendo válidos;
 * un valor que no cabe se rechaza (nunca se trunca). El registro de la versión 1 (nodos ya
 * instalados) se lee con sntp_host vacío, y uno corrupto no se acepta (FR-CFG-01). */
#include <stdio.h>
#include <string.h>
#include "portal_config.h"
#include "portal_validar.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

static char *rep(char ch, int n) { static char b[8][128]; static int k; char *p = b[k++ % 8]; memset(p, ch, (size_t)n); p[n] = 0; return p; }

/* Un registro v1 con los máximos de §17 → v2: todo igual, sntp_host vacío y sigue siendo válido */
static void migracion(void)
{
    portal_config_v1_t v1;
    memset(&v1, 0, sizeof v1);
    v1.version = 1;
    memset(v1.wifi_ssid, 's', 32); memset(v1.wifi_pass, 'p', 63); memset(v1.mqtt_host, 'h', 63);
    v1.mqtt_port = 65535;
    memset(v1.mqtt_user, 'u', 64); memset(v1.mqtt_pass, 'k', 64); memset(v1.sitio, 'a', 32); memset(v1.zona, 'z', 32);
    portal_config_t c, d;
    memset(&c, 0xA5, sizeof c);
    ESPERA(portal_config_leer(&v1, sizeof v1, &c) == 0 && c.version == PORTAL_CONFIG_VERSION, "la versión 1 no se migra");
    ESPERA(!strcmp(c.wifi_ssid, v1.wifi_ssid) && !strcmp(c.wifi_pass, v1.wifi_pass) && !strcmp(c.mqtt_host, v1.mqtt_host) &&
           c.mqtt_port == 65535 && !strcmp(c.mqtt_user, v1.mqtt_user) && !strcmp(c.mqtt_pass, v1.mqtt_pass) &&
           !strcmp(c.sitio, v1.sitio) && !strcmp(c.zona, v1.zona), "la migración cambia un campo");
    ESPERA(c.sntp_host[0] == '\0', "sntp_host no queda vacío");
    char puerto[6];
    const char *w[PORTAL_N_CAMPOS];
    portal_validacion_t r;
    portal_config_valores(&c, puerto, w);
    portal_validar(w, &r);
    ESPERA(r.n_errores == 0, "lo migrado no es válido (%d)", r.n_errores);

    strcpy(c.sntp_host, "ntp.example");                  /* versión 2: tal cual */
    ESPERA(portal_config_leer(&c, sizeof c, &d) == 0 && !memcmp(&c, &d, sizeof c), "la versión 2 cambia al leerla");

    /* Corruptos: ni se aceptan ni dejan restos (el nodo abre el portal, T02) */
    static const portal_config_t cero;
    portal_config_t m = c;
    memset(m.sntp_host, 'n', sizeof m.sntp_host);
    ESPERA(portal_config_leer(&m, sizeof m, &d) == -1 && !memcmp(&d, &cero, sizeof d), "sntp_host sin terminar");
    m = c; m.version = 1;
    ESPERA(portal_config_leer(&m, sizeof m, &d) == -1, "tamaño de la 2 con versión 1");
    m = c; m.version = 3;
    ESPERA(portal_config_leer(&m, sizeof m, &d) == -1, "versión desconocida");
    portal_config_v1_t n = v1;
    memset(n.mqtt_pass, 'k', sizeof n.mqtt_pass);
    ESPERA(portal_config_leer(&n, sizeof n, &d) == -1 && !memcmp(&d, &cero, sizeof d), "versión 1 con una cadena sin terminar");
    n = v1; n.version = 2;
    ESPERA(portal_config_leer(&n, sizeof n, &d) == -1, "tamaño de la 1 con versión 2");
    ESPERA(portal_config_leer(&v1, sizeof v1 - 1, &d) == -1 && portal_config_leer(&v1, 0, &d) == -1, "tamaño raro");
}

int main(void)
{
    /* Los máximos de §17 en cada campo */
    const char *v[PORTAL_N_CAMPOS] = {
        [PORTAL_WIFI_SSID] = rep('s', 32), [PORTAL_WIFI_PASS] = rep('p', 63),
        [PORTAL_MQTT_HOST] = "broker-1.local", [PORTAL_MQTT_PORT] = "65535",
        [PORTAL_MQTT_USER] = rep('u', 64), [PORTAL_MQTT_PASS] = "",
        [PORTAL_SITIO] = "sitio_1-a", [PORTAL_ZONA] = "zona1",
        [PORTAL_SNTP_HOST] = rep('n', 63),
    };
    portal_validacion_t r;
    portal_validar(v, &r);
    ESPERA(r.n_errores == 0, "los valores de partida no son válidos (%d)", r.n_errores);

    portal_config_t c;
    memset(&c, 0xA5, sizeof c);
    ESPERA(portal_config_desde(v, &c) == 0, "no se guardan valores válidos");
    ESPERA(c.version == PORTAL_CONFIG_VERSION, "versión %d", c.version);
    ESPERA(c.mqtt_port == 65535, "puerto %u", c.mqtt_port);

    char puerto[6];
    const char *w[PORTAL_N_CAMPOS];
    portal_config_valores(&c, puerto, w);
    for (int i = 0; i < PORTAL_N_CAMPOS; i++)
        ESPERA(w[i] && strcmp(w[i], v[i]) == 0, "%s cambia: '%.20s' -> '%.20s'", PORTAL_NAME[i], v[i], w[i] ? w[i] : "(null)");
    portal_validar(w, &r);
    ESPERA(r.n_errores == 0, "lo guardado ya no es válido (%d)", r.n_errores);

    /* Un valor que no cabe en el registro: -1 (nunca truncado) */
    const char *x[PORTAL_N_CAMPOS];
    memcpy(x, v, sizeof x);
    x[PORTAL_ZONA] = rep('z', 40);
    ESPERA(portal_config_desde(x, &c) == -1, "un valor demasiado largo se acepta");
    memcpy(x, v, sizeof x);
    x[PORTAL_MQTT_PORT] = "12a";
    ESPERA(portal_config_desde(x, &c) == -1, "un puerto no numérico se acepta");

    memcpy(x, v, sizeof x);
    x[PORTAL_SNTP_HOST] = rep('n', 64);
    ESPERA(portal_config_desde(x, &c) == -1, "un sntp_host demasiado largo se acepta");
    x[PORTAL_SNTP_HOST] = NULL;                          /* ausente en el envío: vacío */
    ESPERA(portal_config_desde(x, &c) == 0 && c.sntp_host[0] == '\0', "sntp_host ausente");

    migracion();
    printf("TC-POR-10 (FR-POR-06): %s\n", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
