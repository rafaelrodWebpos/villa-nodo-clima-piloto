/* L2 conectividad — vigía de FR-CON-08 y FR-CON-09 (FSD 0.9.13). Núcleo puro. */
#include "conectividad_vigia.h"

void con_vigia_iniciar(con_vigia_t *v, con_estado_t estado, uint32_t ahora_ms)
{
    v->estado = estado;
    v->sin_ip = false;
    v->t_sin_ip = 0;
    v->broker_armado = (estado == CON_CONECTANDO_BROKER);
    v->t_broker = ahora_ms;
}

void con_vigia_entrar(con_vigia_t *v, con_estado_t nuevo, uint32_t ahora_ms)
{
    if (nuevo != v->estado) {
        v->broker_armado = (nuevo == CON_CONECTANDO_BROKER);
        if (v->broker_armado) v->t_broker = ahora_ms;
    }
    v->estado = nuevo;
}

void con_vigia_asociado_sin_ip(con_vigia_t *v, bool sin_ip, uint32_t ahora_ms)
{
    if (sin_ip && !v->sin_ip) v->t_sin_ip = ahora_ms;
    v->sin_ip = sin_ip;
}

con_vigia_ev_t con_vigia_ip_lost(const con_vigia_t *v)
{
    return con_ip_lost_cuenta(v->estado) ? VIG_IP_PERDIDA : VIG_NADA;
}

con_vigia_ev_t con_vigia_tic(con_vigia_t *v, uint32_t ahora_ms)
{
    if (v->sin_ip && v->estado != CON_VALIDANDO &&
        (uint32_t)(ahora_ms - v->t_sin_ip) >= CON_VIGIA_SIN_IP_MS) {
        v->sin_ip = false;                 /* el adaptador desasocia: la cuenta termina */
        return VIG_SIN_IP_60S;
    }
    if (v->broker_armado && v->estado == CON_CONECTANDO_BROKER &&
        (uint32_t)(ahora_ms - v->t_broker) >= CON_VIGIA_BROKER_MS) {
        v->broker_armado = false;          /* un solo broker_ausente por entrada */
        return VIG_BROKER_AUSENTE;
    }
    return VIG_NADA;
}
