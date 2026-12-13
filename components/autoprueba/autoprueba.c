/* L2 autoprueba — núcleo puro (ver autoprueba.h). */
#include "autoprueba.h"

#include <math.h>
#include <stdio.h>

void ap_iniciar(ap_reloj_t *r)
{
    r->hecha = false;
    r->proxima_ms = 0;
}

bool ap_toca(ap_reloj_t *r, uint64_t ahora_ms, ap_motivo_t *motivo)
{
    if (!r->hecha) {
        r->hecha = true;
        r->proxima_ms = ahora_ms + AP_PERIODO_MS;
        *motivo = AP_ARRANQUE;
        return true;
    }
    if (ahora_ms < r->proxima_ms) return false;
    r->proxima_ms += AP_PERIODO_MS;
    if (r->proxima_ms <= ahora_ms) r->proxima_ms = ahora_ms + AP_PERIODO_MS;   /* sin ráfaga */
    *motivo = AP_HORA;
    return true;
}

const char *ap_falla_sht41(sht41_resultado_t r, float t, float hr)
{
    switch (r) {
    case SHT41_OK:          break;
    case SHT41_ERR_NACK:    return "nack";
    case SHT41_ERR_TIMEOUT: return "timeout";
    case SHT41_ERR_CRC:     return "crc";
    default:                return "nack";
    }
    if (!isfinite(t) || !isfinite(hr) || t < AP_T_MIN || t > AP_T_MAX || hr < AP_HR_MIN || hr > AP_HR_MAX)
        return "rango";
    return NULL;
}

/* A 1 decimal, sin «-0.0» (un token del detalle no lleva espacios ni signo raro) */
static double a1(float x)
{
    double v = round((double)x * 10.0) / 10.0;
    return (v == 0.0) ? 0.0 : v;
}

int ap_linea(char *buf, size_t cap, ap_motivo_t motivo, sht41_resultado_t r, float t, float hr)
{
    const char *m = motivo == AP_HORA ? "hora" : "arranque";
    const char *falla = ap_falla_sht41(r, t, hr);
    char tmp[AP_LINEA_MAX];
    int n;
    if (falla)
        n = snprintf(tmp, sizeof tmp, "v=1 motivo=%s res=falla sht41=falla:%s", m, falla);
    else
        n = snprintf(tmp, sizeof tmp, "v=1 motivo=%s res=ok sht41=ok:t%.1f_hr%.1f", m, a1(t), a1(hr));
    if (cap > 0) snprintf(buf, cap, "%s", tmp);
    return n;
}
