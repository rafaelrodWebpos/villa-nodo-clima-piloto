/* L2 conectividad — tabla de transiciones del gestor (FSD §6.3). Núcleo puro:
 * decide estado siguiente y acción; los adaptadores ejecutan la acción y
 * escriben la línea E0 «con: <ORIGEN> -> <DESTINO> (<evento>)» (§18). */
#pragma once
#include <stdbool.h>

typedef enum {
    CON_ARRANQUE, CON_PORTAL, CON_VALIDANDO, CON_CONECTANDO_WIFI,
    CON_CONECTANDO_BROKER, CON_OPERATIVO, CON_OTA_DESCARGA, CON_ESPERA, CON_N_ESTADOS
} con_estado_t;

typedef enum {
    CON_EV_FIN_ARRANQUE, CON_EV_ENVIO, CON_EV_WIFI_UP, CON_EV_WIFI_DOWN, CON_EV_BACKOFF,
    CON_EV_MQTT_UP, CON_EV_MQTT_DOWN,
    CON_EV_PORTAL_VENCE,                 /* FR-POR-08: 10 min desde T02 (D24) */
    CON_EV_CMD_OTA,                      /* T17, T18, T21: comando OTA (no retained, FR-OTA-04) */
    CON_EV_OTA_OK,                       /* T19: descarga y validación completas */
    CON_EV_OTA_ERR,                      /* T20: fallo de la descarga o de la imagen */
    CON_EV_VALIDACION_VENCE,             /* T23: 300 s sin T11 desde el arranque (región de validación) */
    CON_EV_BROKER_AUSENTE,               /* T27: 600 s en CONECTANDO_BROKER (FR-CON-09, vigía) */
    CON_N_EVENTOS                        /* el resto de §6.4 llega con sus filas */
} con_evento_t;

typedef enum {
    CON_ACC_NINGUNA,
    CON_ACC_ARRANCAR_STA,      /* T01: arrancar el STA y el ciclo de medición */
    CON_ACC_ARRANCAR_PORTAL,   /* T02: arrancar el AP, el DNS, el HTTP y el ciclo de medición */
    CON_ACC_RESPONDER_ERRORES, /* T03: responder con un error por campo */
    CON_ACC_PROBAR_UNION,      /* T04: probar la unión STA (AP+STA) con los datos del formulario */
    CON_ACC_PERSISTIR,         /* T05: persistir la configuración, responder con éxito y reiniciar */
    CON_ACC_RESPONDER_NO_CONECTA, /* T06: responder «no se pudo conectar» y descartar los datos */
    CON_ACC_RESPONDER_OCUPADO, /* T07, T26: responder «ocupado» */
    CON_ACC_RED_LISTA,         /* T08: reiniciar el backoff de Wi-Fi; arrancar SNTP y el cliente MQTT */
    CON_ACC_PROGRAMAR_REINTENTO, /* T09: programar un reintento Wi-Fi con el backoff (FR-CON-02) */
    CON_ACC_INTENTAR_UNION,    /* T10: lanzar un intento de unión */
    CON_ACC_MQTT_LISTO,        /* T11: status online, Discovery, medidas; reiniciar el backoff MQTT */
    CON_ACC_PROGRAMAR_REINTENTO_MQTT, /* T12/T15: programar un reintento MQTT con el backoff */
    CON_ACC_INTENTAR_MQTT,     /* T13: lanzar un intento de conexión MQTT */
    CON_ACC_RED_CAIDA,         /* T14/T16: detener los intentos MQTT; programar un reintento Wi-Fi */
    CON_ACC_CERRAR_PORTAL,     /* T24: detener el HTTP y el DNS del portal y apagar el AP */
    CON_ACC_APLAZAR_CIERRE,    /* T25: la prueba de unión sigue; el cierre se aplica al volver a PORTAL */
    CON_ACC_INICIAR_DESCARGA,  /* T17: iniciar la descarga; ota = en_curso */
    CON_ACC_RECHAZAR_OTA,      /* T18: status con ota = rechazado:<payload|host|ruta> */
    CON_ACC_REINICIAR_NUEVA,   /* T19: ota = ok, offline y reiniciar en el slot nuevo */
    CON_ACC_OTA_FALLIDA,       /* T20: ota = error:<motivo> o rechazado:…; conservar la imagen */
    CON_ACC_RECHAZAR_OCUPADO,  /* T21: ota = rechazado:ocupado; la descarga sigue */
    CON_ACC_ABORTAR_WIFI,      /* T22 (wifi_down): abortar la descarga, ota = error:red, reintento Wi-Fi */
    CON_ACC_ABORTAR_MQTT,      /* T22 (mqtt_down): abortar la descarga, ota = error:red, reintento MQTT */
    CON_ACC_ROLLBACK,          /* T23: reiniciar; el bootloader arranca la imagen anterior */
    CON_ACC_REASOCIAR,         /* T27: detener MQTT, desasociar el STA y un intento de unión a 1 s (FR-CON-09) */
} con_accion_t;

typedef struct {
    bool config_valida;        /* guarda de T01/T02: configuración válida en NVS */
    bool envio_valido;         /* guarda de T03/T04: todos los campos válidos (§17) */
    bool cierre_pendiente;     /* guarda de T26: el portal ya venció (T25) y su cierre está pendiente */
    bool ota_admitido;         /* guarda de T17/T18: payload, URL bien formada, host y ruta (FR-OTA-09/14/02/11/13) */
    bool imagen_pendiente;     /* guarda de T23: la imagen en ejecución está PENDIENTE (región de validación) */
} con_guardas_t;

typedef struct {
    const char *fila;          /* «T01»…; NULL si la tabla aún no trata (estado, evento) */
    con_estado_t siguiente;
    con_accion_t accion;
} con_transicion_t;

con_transicion_t con_transicion(con_estado_t origen, con_evento_t evento, con_guardas_t g);
const char *con_nombre_estado(con_estado_t e);
const char *con_nombre_evento(con_evento_t ev);

/* FR-CON-08 (FSD 0.9.13): `IP_LOST` solo cuenta en los estados que tienen IP (CONECTANDO_BROKER,
 * OPERATIVO, OTA_DESCARGA). En los demás, el adaptador lo ignora: ni desasocia ni escribe E15. */
bool con_ip_lost_cuenta(con_estado_t e);
