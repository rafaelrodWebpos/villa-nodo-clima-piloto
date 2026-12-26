# Nivel host: núcleos puros compilados con el compilador nativo, sin ESP-IDF
# (docs/Method/standards/testing.md). /build añade un test por requisito.
cmake_minimum_required(VERSION 3.22)
project(nodo_clima_host_tests C)
enable_testing()
set(COMP ${CMAKE_CURRENT_SOURCE_DIR}/../../components)
add_compile_options(-Wall -Wextra -Werror)

# Comprueba que el nivel host funciona; no verifica ningún requisito del FSD.
add_executable(tier_smoke tier_smoke.c)
add_test(NAME tier_smoke COMMAND tier_smoke)

# TC-ID-01 · FR-ID-01
add_executable(test_identidad test_identidad.c ${COMP}/identidad/identidad.c)
target_include_directories(test_identidad PRIVATE ${COMP}/identidad/include)
add_test(NAME TC-ID-01 COMMAND test_identidad)

# TC-CON-01 · T01, T02 (filas de la tabla §6.3 implementadas)
add_executable(test_conectividad test_conectividad.c ${COMP}/conectividad/conectividad.c)
target_include_directories(test_conectividad PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-CON-01 COMMAND test_conectividad)

# TC-CON-16 · FR-CON-08, TC-CON-18 · FR-CON-09 y T27 (vigía de conectividad)
add_executable(test_vigia test_vigia.c ${COMP}/conectividad/conectividad.c ${COMP}/conectividad/conectividad_vigia.c)
target_include_directories(test_vigia PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-CON-16 COMMAND test_vigia)
add_test(NAME TC-CON-18 COMMAND test_vigia)

# TC-CON-20 · FR-CON-08 (IP_LOST solo en los estados con IP)
add_executable(test_ip_lost test_ip_lost.c ${COMP}/conectividad/conectividad.c)
target_include_directories(test_ip_lost PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-CON-20 COMMAND test_ip_lost)

# TC-CON-13 · FR-CON-07 (seguridad mínima del STA, SEC-07)
add_executable(test_conectividad_sta test_conectividad_sta.c ${COMP}/conectividad/conectividad_sta.c)
target_include_directories(test_conectividad_sta PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-CON-13 COMMAND test_conectividad_sta)

# TC-OTA-01 · FR-OTA-09, TC-OTA-02 · FR-OTA-14/02/11/13, TC-OTA-03 · FR-OTA-05, TC-OTA-04 · FR-OTA-12
add_executable(test_ota_politica test_ota_politica.c ${COMP}/ota/ota_politica.c)
target_include_directories(test_ota_politica PRIVATE ${COMP}/ota/include)
add_test(NAME TC-OTA-01 COMMAND test_ota_politica TC-OTA-01)
add_test(NAME TC-OTA-02 COMMAND test_ota_politica TC-OTA-02)
add_test(NAME TC-OTA-03 COMMAND test_ota_politica TC-OTA-03)
add_executable(test_ota_turno test_ota_turno.c ${COMP}/ota/ota_turno.c)
target_include_directories(test_ota_turno PRIVATE ${COMP}/ota/include)
add_test(NAME TC-OTA-16 COMMAND test_ota_turno)
add_test(NAME TC-OTA-04 COMMAND test_ota_politica TC-OTA-04)

# TC-OTA-05 · FR-MQTT-09 (campo ota de status)
add_executable(test_ota_diag test_ota_diag.c ${COMP}/ota/ota_diag.c ${COMP}/ota/ota_politica.c)
target_include_directories(test_ota_diag PRIVATE ${COMP}/ota/include)
add_test(NAME TC-OTA-05 COMMAND test_ota_diag)

# TC-POR-01 · FR-POR-03 (generador del formulario)
add_executable(test_portal_form test_portal_form.c ${COMP}/portal/portal_form.c)
target_include_directories(test_portal_form PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-01 COMMAND test_portal_form)

# TC-POR-13 · FR-POR-09 (POST incompleto → 408, SEC-05)
add_executable(test_portal_lectura test_portal_lectura.c ${COMP}/portal/portal_lectura.c)
target_include_directories(test_portal_lectura PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-13 COMMAND test_portal_lectura)

# TC-POR-14 · FR-POR-10 (portal solo por la IP del AP, SEC-06)
add_executable(test_portal_origen test_portal_origen.c ${COMP}/portal/portal_origen.c)
target_include_directories(test_portal_origen PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-14 COMMAND test_portal_origen)

# TC-POR-03 · FR-POR-04 (validador de §17)
add_executable(test_portal_validar test_portal_validar.c ${COMP}/portal/portal_validar.c ${COMP}/portal/portal_form.c)
target_include_directories(test_portal_validar PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-03 COMMAND test_portal_validar)
add_test(NAME TC-POR-15 COMMAND test_portal_validar)   # con TC-POR-01 y TC-POR-04: 9 campos y sntp_host

# TC-POR-04 · FR-POR-04 (respuesta a un envío inválido)
add_executable(test_portal_envio test_portal_envio.c ${COMP}/portal/portal_urlenc.c ${COMP}/portal/portal_validar.c ${COMP}/portal/portal_form.c)
target_include_directories(test_portal_envio PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-04 COMMAND test_portal_envio)

# TC-POR-06 · FR-POR-02 (redirección y DNS del portal cautivo)
add_executable(test_portal_cautivo test_portal_cautivo.c ${COMP}/portal/portal_cautivo.c)
target_include_directories(test_portal_cautivo PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-06 COMMAND test_portal_cautivo)

# TC-POR-10 · FR-POR-06 (los datos del formulario se guardan tal cual)
add_executable(test_portal_config test_portal_config.c ${COMP}/portal/portal_config.c ${COMP}/portal/portal_validar.c ${COMP}/portal/portal_form.c)
target_include_directories(test_portal_config PRIVATE ${COMP}/portal/include)
add_test(NAME TC-POR-10 COMMAND test_portal_config)

# TC-SEC-02 · FR-SEC-03 (el log de páginas no escribe la consulta de la URL)
add_executable(test_log_ruta test_log_ruta.c ${COMP}/portal/portal_cautivo.c)
target_include_directories(test_log_ruta PRIVATE ${COMP}/portal/include)
add_test(NAME TC-SEC-02 COMMAND test_log_ruta)

# TC-LOG-02 · FR-LOG-02 (ensamblado de líneas del log UDP)
add_executable(test_udplog_lineas test_udplog_lineas.c ${COMP}/udplog/udplog_lineas.c)
target_include_directories(test_udplog_lineas PRIVATE ${COMP}/udplog/include)
add_test(NAME TC-LOG-02 COMMAND test_udplog_lineas)

# TC-SEN-01 · FR-SEN-01 y TC-SEN-02 · FR-SEN-02 (trama del SHT41: conversión y CRC)
add_executable(test_sht41 test_sht41.c ${COMP}/sht41/sht41_trama.c)
target_include_directories(test_sht41 PRIVATE ${COMP}/sht41/include)
target_link_libraries(test_sht41 m)
add_test(NAME TC-SEN-01 COMMAND test_sht41 sen01)
add_test(NAME TC-SEN-02 COMMAND test_sht41 sen02)

# TC-MED-03/04/05 · FR-MED-03, FR-MED-04, FR-MED-05 (punto de rocío, redondeo, línea E3)
add_executable(test_medicion test_medicion.c ${COMP}/medicion/medicion.c)
target_include_directories(test_medicion PRIVATE ${COMP}/medicion/include)
target_link_libraries(test_medicion m)
add_test(NAME TC-MED-03 COMMAND test_medicion med03)
add_test(NAME TC-MED-04 COMMAND test_medicion med04)
add_test(NAME TC-MED-05 COMMAND test_medicion med05)

# TC-CON-02 · FR-CON-02 (función de backoff)
add_executable(test_backoff test_backoff.c ${COMP}/conectividad/conectividad_backoff.c)
target_include_directories(test_backoff PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-CON-02 COMMAND test_backoff)

# TC-DIAG-01 · FR-MQTT-08 (valores de `reset` de §9.3, también en E1)
add_executable(test_diag_reset test_diag_reset.c ${COMP}/diagnostico/diag_reset.c)
target_include_directories(test_diag_reset PRIVATE ${COMP}/diagnostico/include)
add_test(NAME TC-DIAG-01 COMMAND test_diag_reset)

# TC-MQTT-01 · FR-MQTT-02 y TC-MQTT-06 · FR-MQTT-08, FR-MQTT-11 (serializadores del publicador)
add_executable(test_publicador test_publicador.c ${COMP}/publicador/publicador.c)
target_include_directories(test_publicador PRIVATE ${COMP}/publicador/include)
add_test(NAME TC-MQTT-01 COMMAND test_publicador mqtt01)
add_test(NAME TC-MQTT-06 COMMAND test_publicador mqtt06)

# TC-DIAG-02 · FR-MQTT-10, FR-MQTT-11 (caídas sin reinicio)
add_executable(test_caidas test_caidas.c ${COMP}/conectividad/conectividad.c ${COMP}/conectividad/conectividad_caidas.c)
target_include_directories(test_caidas PRIVATE ${COMP}/conectividad/include)
add_test(NAME TC-DIAG-02 COMMAND test_caidas)

# TC-HA-01 · FR-HA-02, FR-HA-03 (generador de Discovery)
add_executable(test_ha_discovery test_ha_discovery.c ${COMP}/ha_discovery/ha_discovery.c)
target_include_directories(test_ha_discovery PRIVATE ${COMP}/ha_discovery/include)
add_test(NAME TC-HA-01 COMMAND test_ha_discovery)

# TC-LOG-05 · FR-LOG-02, FR-LOG-03 (dos escritores a la vez; acumulador por escritor, H-55)
find_package(Threads REQUIRED)
add_executable(test_udplog_escritores test_udplog_escritores.c ${COMP}/udplog/udplog_escritores.c ${COMP}/udplog/udplog_lineas.c)
target_include_directories(test_udplog_escritores PRIVATE ${COMP}/udplog/include)
target_link_libraries(test_udplog_escritores Threads::Threads)
add_test(NAME TC-LOG-05 COMMAND test_udplog_escritores)

# TC-LOG-06 · FR-LOG-02, FR-LOG-03 (reintento del envío UDP, H-57)
add_executable(test_udplog_envio test_udplog_envio.c ${COMP}/udplog/udplog_envio.c)
target_include_directories(test_udplog_envio PRIVATE ${COMP}/udplog/include)
add_test(NAME TC-LOG-06 COMMAND test_udplog_envio)

# TC-TIME-02 · FR-TIME-02 (validez de la hora) y TC-TIME-07 · FR-TIME-04, FR-TIME-06 (planificador SNTP)
add_executable(test_hora test_hora.c ${COMP}/hora/hora.c)
target_include_directories(test_hora PRIVATE ${COMP}/hora/include)
add_test(NAME TC-TIME-02 COMMAND test_hora time02)
add_test(NAME TC-TIME-07 COMMAND test_hora time07)

# TC-TIME-09 · FR-TIME-07, FR-TIME-08 (elección del servidor y alternancia con el respaldo)
add_executable(test_hora_servidor test_hora_servidor.c ${COMP}/hora/hora.c)
target_include_directories(test_hora_servidor PRIVATE ${COMP}/hora/include)
add_test(NAME TC-TIME-09 COMMAND test_hora_servidor)

# Autoprueba (salud del hardware, decisión del propietario del 12-dic; formato común con nodo-agua)
add_executable(test_autoprueba test_autoprueba.c ${COMP}/autoprueba/autoprueba.c)
target_include_directories(test_autoprueba PRIVATE ${COMP}/autoprueba/include ${COMP}/sht41/include)
target_link_libraries(test_autoprueba m)
add_test(NAME AUTOPRUEBA-reloj COMMAND test_autoprueba reloj)
add_test(NAME AUTOPRUEBA-estado COMMAND test_autoprueba estado)
add_test(NAME AUTOPRUEBA-formato COMMAND test_autoprueba formato)
