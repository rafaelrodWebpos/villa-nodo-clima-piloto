/* L2 conectividad — vigía de FR-CON-08 y FR-CON-09 (FSD 0.9.13, §6.5). Núcleo puro: con
 * el estado del gestor y un reloj monótono en ms decide cuándo emitir `wifi_down` por falta
 * de IP y `broker_ausente` (T27). El adaptador Wi-Fi/MQTT lo alimenta y ejecuta lo que dice. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "conectividad.h"

#define CON_VIGIA_SIN_IP_MS    60000u    /* FR-CON-08: 60 s asociado sin IP */
#define CON_VIGIA_BROKER_MS    600000u   /* FR-CON-09: 600 s en CONECTANDO_BROKER */

typedef enum {
    VIG_NADA,
    VIG_SIN_IP_60S,      /* FR-CON-08: desasociar, E15 «wifi: sin ip (60s)», wifi_down */
    VIG_IP_PERDIDA,      /* FR-CON-08: desasociar, E15 «wifi: sin ip (perdida)», wifi_down */
    VIG_BROKER_AUSENTE,  /* FR-CON-09: evento broker_ausente (T27) */
} con_vigia_ev_t;

typedef struct {
    con_estado_t estado;
    bool sin_ip;          /* STA asociado sin IP, contando */
    uint32_t t_sin_ip;
    bool broker_armado;   /* plazo de 600 s en curso */
    uint32_t t_broker;
} con_vigia_t;

void con_vigia_iniciar(con_vigia_t *v, con_estado_t estado, uint32_t ahora_ms);
/* Cada transición aplicada: arma el plazo de 600 s al ENTRAR en CONECTANDO_BROKER desde otro
 * estado (las autotransiciones T12/T13 no lo rearman) y lo cancela al salir. */
void con_vigia_entrar(con_vigia_t *v, con_estado_t nuevo, uint32_t ahora_ms);
/* El STA se asoció sin IP (true) u obtuvo IP o se desasoció (false). */
void con_vigia_asociado_sin_ip(con_vigia_t *v, bool sin_ip, uint32_t ahora_ms);
/* IP_EVENT_STA_LOST_IP: VIG_IP_PERDIDA solo en los estados con IP (con_ip_lost_cuenta). */
con_vigia_ev_t con_vigia_ip_lost(const con_vigia_t *v);
/* Llamar al menos cada segundo; devuelve como mucho un evento por llamada. */
con_vigia_ev_t con_vigia_tic(con_vigia_t *v, uint32_t ahora_ms);
