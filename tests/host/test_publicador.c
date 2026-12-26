/* TC-MQTT-01 · FR-MQTT-02 y TC-MQTT-06 · FR-MQTT-08, FR-MQTT-11 (host): serializadores del
 * publicador (FSD §9.2, §9.3, §9.5). «mqtt01»: payload de medida y tópicos;
 * «mqtt06»: `status` con los 12 campos (los 9 de TC-MQTT-02 sin cambio), sus tipos y su orden. */
#include <stdio.h>
#include <string.h>
#include "publicador.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)
#define IGUAL(obt, esp) ESPERA(strcmp((obt), (esp)) == 0, "\n  obtenido: %s\n  esperado: %s", (obt), (esp))

static void mqtt01(void)
{
    char b[128];
    int n;
    /* Contrato de §9.5: T = 21,4 y ts = 1791720000; con ts ausente, null */
    n = pub_medida_json(b, sizeof b, PUB_TEMPERATURA, 21.4f, true, 1791720000);
    IGUAL(b, "{\"v\":21.4,\"u\":\"°C\",\"ts\":1791720000}");
    ESPERA(n == (int)strlen(b), "longitud %d", n);
    pub_medida_json(b, sizeof b, PUB_TEMPERATURA, 21.4f, false, 0);
    IGUAL(b, "{\"v\":21.4,\"u\":\"°C\",\"ts\":null}");
    /* Las otras dos medidas con su unidad; negativos y cero sin «-0.0»; v nunca como string */
    pub_medida_json(b, sizeof b, PUB_HUMEDAD, 48.2f, false, 0);
    IGUAL(b, "{\"v\":48.2,\"u\":\"%\",\"ts\":null}");
    pub_medida_json(b, sizeof b, PUB_PUNTO_ROCIO, -3.5f, true, 1791720060);
    IGUAL(b, "{\"v\":-3.5,\"u\":\"°C\",\"ts\":1791720060}");
    pub_medida_json(b, sizeof b, PUB_PUNTO_ROCIO, -0.0f, false, 0);
    IGUAL(b, "{\"v\":0.0,\"u\":\"°C\",\"ts\":null}");
    pub_medida_json(b, sizeof b, PUB_HUMEDAD, 100.0f, false, 0);
    IGUAL(b, "{\"v\":100.0,\"u\":\"%\",\"ts\":null}");
    /* No cabe: -1 y búfer vacío */
    n = pub_medida_json(b, 10, PUB_TEMPERATURA, 21.4f, true, 1791720000);
    ESPERA(n == -1 && b[0] == '\0', "sin espacio: n=%d b=«%s»", n, b);

    /* Nombres de medida y tópicos de §9.2 (FR-MQTT-01: solo de sitio, zona y nodo) */
    IGUAL(pub_nombre_medida(PUB_TEMPERATURA), "temperatura");
    IGUAL(pub_nombre_medida(PUB_HUMEDAD), "humedad");
    IGUAL(pub_nombre_medida(PUB_PUNTO_ROCIO), "punto_rocio");
    pub_topico(b, sizeof b, "sitio1", "zona1", "clima-a1b2c3", "temperatura");
    IGUAL(b, "sitio1/zona1/clima-a1b2c3/temperatura");
    pub_topico(b, sizeof b, "sitio1", "zona1", "clima-a1b2c3", "status");
    IGUAL(b, "sitio1/zona1/clima-a1b2c3/status");
    n = pub_topico(b, 12, "sitio1", "zona1", "clima-a1b2c3", "status");
    ESPERA(n == -1 && b[0] == '\0', "tópico sin espacio: n=%d", n);
    IGUAL(PUB_LWT_OFFLINE, "{\"estado\":\"offline\"}");
}

#define SIN_CAIDAS ",\"caidas_red\":0,\"caidas_broker\":0,\"ultima_caida\":null}"

static void mqtt06(void)
{
    char b[PUB_STATUS_MAX];
    /* Ejemplo de §9.3 */
    pub_status_t s = {.online = true, .fw = "0.3.0", .rssi = -61, .reset = "poweron", .uptime_s = 3600,
                      .lecturas = 60, .err_sensor = 0, .ota = "ninguno", .hora_valida = true};
    int n = pub_status_json(b, sizeof b, &s);
    IGUAL(b, "{\"estado\":\"online\",\"fw\":\"0.3.0\",\"rssi\":-61,\"reset\":\"poweron\","
             "\"uptime_s\":3600,\"lecturas\":60,\"err_sensor\":0,\"ota\":\"ninguno\",\"hora_valida\":true" SIN_CAIDAS);
    ESPERA(n == (int)strlen(b), "longitud %d", n);
    /* Valores límite y booleano falso; una versión con comillas se escapa (JSON válido) */
    s = (pub_status_t){.online = true, .fw = "0.0.0-9f8d3f8\"x", .rssi = -100, .reset = "usb",
                       .uptime_s = 4294967295u, .lecturas = 0, .err_sensor = 7, .ota = "rechazado:host",
                       .hora_valida = false};
    pub_status_json(b, sizeof b, &s);
    IGUAL(b, "{\"estado\":\"online\",\"fw\":\"0.0.0-9f8d3f8\\\"x\",\"rssi\":-100,\"reset\":\"usb\","
             "\"uptime_s\":4294967295,\"lecturas\":0,\"err_sensor\":7,\"ota\":\"rechazado:host\",\"hora_valida\":false" SIN_CAIDAS);
    /* Salida ordenada: offline */
    s.online = false;
    pub_status_json(b, sizeof b, &s);
    ESPERA(strncmp(b, "{\"estado\":\"offline\",", 20) == 0, "offline: %s", b);
    /* Campos nulos: nunca «(null)» ni campos ausentes */
    s = (pub_status_t){.online = true};
    pub_status_json(b, sizeof b, &s);
    IGUAL(b, "{\"estado\":\"online\",\"fw\":\"\",\"rssi\":0,\"reset\":\"otro\","
             "\"uptime_s\":0,\"lecturas\":0,\"err_sensor\":0,\"ota\":\"ninguno\",\"hora_valida\":false" SIN_CAIDAS);
    /* Ejemplo de §9.3 con caída: el objeto con sus 4 claves; sin hora, "inicio":null (nunca 0) */
    s = (pub_status_t){.online = true, .fw = "0.3.0", .rssi = -61, .reset = "poweron", .uptime_s = 3600, .lecturas = 60,
                       .ota = "ninguno", .hora_valida = true, .caidas_red = 2, .caidas_broker = 1, .hay_ultima = true,
                       .ult_tipo = "red", .ult_hay_inicio = true, .ult_inicio = 1791719500, .ult_inicio_uptime_s = 3100, .ult_duracion_s = 42};
    pub_status_json(b, sizeof b, &s);
    IGUAL(b, "{\"estado\":\"online\",\"fw\":\"0.3.0\",\"rssi\":-61,\"reset\":\"poweron\","
             "\"uptime_s\":3600,\"lecturas\":60,\"err_sensor\":0,\"ota\":\"ninguno\",\"hora_valida\":true,"
             "\"caidas_red\":2,\"caidas_broker\":1,"
             "\"ultima_caida\":{\"tipo\":\"red\",\"inicio\":1791719500,\"inicio_uptime_s\":3100,\"duracion_s\":42}}");
    s.ult_hay_inicio = false; s.ult_inicio = 0; s.ult_tipo = "broker";
    pub_status_json(b, sizeof b, &s);
    ESPERA(strstr(b, "\"ultima_caida\":{\"tipo\":\"broker\",\"inicio\":null,\"inicio_uptime_s\":3100,\"duracion_s\":42}}"), "sin hora: %s", b);
    /* El peor caso (versión de 31 caracteres con escape y todos los números al máximo) cabe en PUB_STATUS_MAX */
    char fw[32];
    memset(fw, '"', 31); fw[31] = '\0';
    s = (pub_status_t){.online = false, .fw = fw, .rssi = -2147483647, .reset = "brownout", .uptime_s = UINT32_MAX,
                       .lecturas = UINT32_MAX, .err_sensor = UINT32_MAX, .ota = "rechazado:version_anterior", .hora_valida = false,
                       .caidas_red = UINT32_MAX, .caidas_broker = UINT32_MAX, .hay_ultima = true, .ult_tipo = "broker",
                       .ult_hay_inicio = true, .ult_inicio = 253402300799, .ult_inicio_uptime_s = UINT32_MAX, .ult_duracion_s = UINT32_MAX};
    n = pub_status_json(b, sizeof b, &s);
    ESPERA(n > 0, "el peor caso no cabe en PUB_STATUS_MAX");
    printf("peor caso de status: %d de %d bytes\n", n, PUB_STATUS_MAX);
    /* No cabe */
    n = pub_status_json(b, 40, &s);
    ESPERA(n == -1 && b[0] == '\0', "sin espacio: n=%d", n);
}

int main(int argc, char **argv)
{
    const char *caso = argc > 1 ? argv[1] : "";
    if (!strcmp(caso, "mqtt01") || !*caso) mqtt01();
    if (!strcmp(caso, "mqtt06") || !*caso) mqtt06();
    printf("%s: %s\n", *caso ? caso : "publicador", fallos ? "FALLO" : "ok");
    return fallos != 0;
}
