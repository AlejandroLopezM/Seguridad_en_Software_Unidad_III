// Funciones compartidas por los robots.
#pragma once
#include <string>

std::string http_get(const std::string& url, const std::string& token, long* codigo);
std::string http_post(const std::string& url, const std::string& token, const std::string& cuerpo, long* codigo);

// Un ciclo de cada robot (lo llama main() cada WORKER_INTERVAL_SECONDS).
void ciclo_validacion(const std::string& backend, const std::string& token);  // Esteban: cada 60 s
void ciclo_alertas(const std::string& backend, const std::string& token);     // Samuel: cada 1 s
