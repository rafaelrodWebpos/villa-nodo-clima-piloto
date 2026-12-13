/* Autoprueba (salud del hardware, decisión del propietario del 12-dic; formato común con
 * nodo-agua del 13-dic): cuándo sale la línea, el estado del SHT41 y el formato exacto. */
#include <math.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>

#include "autoprueba.h"

static int fallos;
#define ESPERA(cond, ...) do { if (!(cond)) { fallos++; printf("FALLO %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)

/* El regex del lector común (hw-salud.sh), con la etiqueta que pone el registro */
#define REGEX_LECTOR "^.*autoprueba: v=1 motivo=(arranque|hora) res=(ok|falla)( [a-z0-9_]+=(ok|falla|na)(:[A-Za-z0-9_.+-]+)?)*$"

static void cumple_regex(const char *linea)
{
    regex_t re;
    char con_etiqueta[160];
    snprintf(con_etiqueta, sizeof con_etiqueta, "I (1234) autoprueba: %s", linea);
    ESPERA(regcomp(&re, REGEX_LECTOR, REG_EXTENDED | REG_NOSUB) == 0, "regex no compila");
    ESPERA(regexec(&re, con_etiqueta, 0, NULL, 0) == 0, "no cumple el regex del lector: «%s»", linea);
    regfree(&re);
}

static void linea_es(ap_motivo_t m, sht41_resultado_t r, float t, float hr, const char *esperada)
{
    char b[AP_LINEA_MAX];
    int n = ap_linea(b, sizeof b, m, r, t, hr);
    ESPERA(strcmp(b, esperada) == 0, "«%s» en vez de «%s»", b, esperada);
    ESPERA(n == (int)strlen(esperada), "longitud %d en vez de %zu", n, strlen(esperada));
    cumple_regex(b);
}

static void reloj(void)
{
    ap_reloj_t r;
    ap_motivo_t m = AP_HORA;
    ap_iniciar(&r);
    ESPERA(ap_toca(&r, 5000, &m) && m == AP_ARRANQUE, "la primera llamada no es la de arranque");
    ESPERA(!ap_toca(&r, 5000, &m), "dos líneas de arranque");
    ESPERA(!ap_toca(&r, 5000 + AP_PERIODO_MS - 1, &m), "línea antes de la hora");
    ESPERA(ap_toca(&r, 5000 + AP_PERIODO_MS, &m) && m == AP_HORA, "sin línea a la hora");
    ESPERA(!ap_toca(&r, 5000 + AP_PERIODO_MS + 60000, &m), "dos líneas en la misma hora");
    /* ciclos de 60 s durante 5 h: exactamente 5 líneas «hora» */
    ap_iniciar(&r);
    int horas = 0;
    for (uint64_t t = 0; t <= 5 * (uint64_t)AP_PERIODO_MS; t += 60000)
        if (ap_toca(&r, t, &m) && m == AP_HORA) horas++;
    ESPERA(horas == 5, "%d líneas «hora» en 5 h", horas);
    /* el ciclo se atrasó 3 h (lento o intermitente, §7.5): una sola línea, sin ráfaga */
    ap_iniciar(&r);
    ap_toca(&r, 0, &m);
    ESPERA(ap_toca(&r, 3 * (uint64_t)AP_PERIODO_MS + 10, &m) && m == AP_HORA, "sin línea tras el salto");
    ESPERA(!ap_toca(&r, 3 * (uint64_t)AP_PERIODO_MS + 70000, &m), "ráfaga tras el salto");
    ESPERA(ap_toca(&r, 4 * (uint64_t)AP_PERIODO_MS + 10, &m), "la siguiente no cuenta desde el salto");
}

static void estado(void)
{
    ESPERA(ap_falla_sht41(SHT41_OK, 24.6f, 61.2f) == NULL, "lectura buena dada por mala");
    ESPERA(ap_falla_sht41(SHT41_OK, -40.0f, 0.0f) == NULL, "extremo bajo del rango");
    ESPERA(ap_falla_sht41(SHT41_OK, 125.0f, 100.0f) == NULL, "extremo alto del rango");
    ESPERA(!strcmp(ap_falla_sht41(SHT41_ERR_NACK, 0, 0), "nack"), "nack");
    ESPERA(!strcmp(ap_falla_sht41(SHT41_ERR_TIMEOUT, 0, 0), "timeout"), "timeout");
    ESPERA(!strcmp(ap_falla_sht41(SHT41_ERR_CRC, 0, 0), "crc"), "crc");
    const float malas[][2] = {{-40.1f, 50}, {125.1f, 50}, {25, -0.1f}, {25, 100.1f},
                              {NAN, 50}, {25, NAN}, {INFINITY, 50}};
    for (size_t i = 0; i < sizeof malas / sizeof malas[0]; i++)
        ESPERA(ap_falla_sht41(SHT41_OK, malas[i][0], malas[i][1]) && !strcmp(ap_falla_sht41(SHT41_OK, malas[i][0], malas[i][1]), "rango"),
               "T=%f HR=%f no da rango", malas[i][0], malas[i][1]);
}

static void formato(void)
{
    linea_es(AP_ARRANQUE, SHT41_OK, 24.64f, 61.25f, "v=1 motivo=arranque res=ok sht41=ok:t24.6_hr61.3");
    linea_es(AP_HORA, SHT41_OK, -3.04f, 40.0f, "v=1 motivo=hora res=ok sht41=ok:t-3.0_hr40.0");
    linea_es(AP_HORA, SHT41_OK, -0.04f, 0.0f, "v=1 motivo=hora res=ok sht41=ok:t0.0_hr0.0");   /* nunca -0.0 */
    linea_es(AP_HORA, SHT41_OK, 125.0f, 100.0f, "v=1 motivo=hora res=ok sht41=ok:t125.0_hr100.0");
    linea_es(AP_ARRANQUE, SHT41_ERR_NACK, 0, 0, "v=1 motivo=arranque res=falla sht41=falla:nack");
    linea_es(AP_HORA, SHT41_ERR_TIMEOUT, 0, 0, "v=1 motivo=hora res=falla sht41=falla:timeout");
    linea_es(AP_HORA, SHT41_ERR_CRC, 0, 0, "v=1 motivo=hora res=falla sht41=falla:crc");
    linea_es(AP_HORA, SHT41_OK, 130.0f, 50.0f, "v=1 motivo=hora res=falla sht41=falla:rango");
    linea_es(AP_HORA, SHT41_OK, NAN, 50.0f, "v=1 motivo=hora res=falla sht41=falla:rango");
    /* buffer corto: nunca se pasa y queda terminada */
    char b[8];
    memset(b, 'X', sizeof b);
    int n = ap_linea(b, sizeof b, AP_HORA, SHT41_OK, 25, 50);
    ESPERA(b[7] == '\0' && strlen(b) == 7 && n > 7, "truncado mal");
    ESPERA(ap_linea(NULL, 0, AP_HORA, SHT41_OK, 25, 50) > 0, "cap 0");
    /* nada que identifique la instalación: solo los campos del formato */
    char l[AP_LINEA_MAX];
    ap_linea(l, sizeof l, AP_HORA, SHT41_OK, 25, 50);
    ESPERA(!strstr(l, "clima") && !strchr(l, '/') && !strstr(l, "mac"), "la línea lleva más que el formato: %s", l);
}

int main(int argc, char **argv)
{
    const char *t = argc > 1 ? argv[1] : "";
    if (!strcmp(t, "reloj")) reloj();
    else if (!strcmp(t, "estado")) estado();
    else if (!strcmp(t, "formato")) formato();
    else { reloj(); estado(); formato(); }
    if (fallos) printf("%d fallo(s)\n", fallos); else puts("OK");
    return fallos != 0;
}
