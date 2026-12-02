// Robot de monitoreo de alertas (Samuel). Corre cada 1 s.
// Plan: pedir al backend las alertas activas con su métrica más reciente, y notificar las que
// superen el umbral (el backend envía los correos y registra en alertas_disparos para no repetir).
#include <iostream>
#include <string>

#include "comun.h"

void ciclo_alertas(const std::string& backend, const std::string& token) {
    (void)backend;
    (void)token;
    // TODO (Samuel): llamar a /api/internal/alertas/... (definido en backend/app/rutas_alertas.py).
}
