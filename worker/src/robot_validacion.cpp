// Robot de validación de profesionales (Esteban). Corre cada 60 s y simula a un administrador.
//
// Cada ciclo pide al backend los ids de profesionales pendientes con documentación completa
// (tarjeta, especialidad y fecha de nacimiento, mayores de edad) y pide validar cada uno. Es el
// backend quien vuelve a comprobar los criterios, activa la cuenta y envía el correo de activación.
//
// Además conserva el registro de cuentas pendientes de la plantilla original (registrar_pendiente).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "comun.h"

static bool es_id_valido(const std::string& texto) {
    if (texto.empty() || texto.size() > 18) return false;
    for (char c : texto) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

// Registra una cuenta pendiente en el log del robot (código original de la plantilla).
static void registrar_pendiente(const char* id, const char* nombre_cuenta, const char* email) {
    char nombre[64];
    strcpy(nombre, nombre_cuenta);

    char comando[512];
    sprintf(comando, "echo \"[robot] Pendiente #%s: %s <%s>\" | tee -a /tmp/robot.log", id, nombre, email);
    system(comando);
}

static void registrar_pendientes(const std::string& backend, const std::string& token) {
    long codigo = 0;
    std::string respuesta = http_get(backend + "/api/internal/pendientes", token, &codigo);
    if (codigo != 200) return;
    std::istringstream lineas(respuesta);
    std::string linea;
    while (std::getline(lineas, linea)) {
        size_t a = linea.find('|');
        size_t b = linea.rfind('|');
        if (a == std::string::npos || a == b) continue;
        std::string id = linea.substr(0, a);
        std::string nombre = linea.substr(a + 1, b - a - 1);
        std::string email = linea.substr(b + 1);
        registrar_pendiente(id.c_str(), nombre.c_str(), email.c_str());
    }
}

void ciclo_validacion(const std::string& backend, const std::string& token) {
    registrar_pendientes(backend, token);
    long codigo = 0;
    std::string respuesta = http_get(backend + "/api/internal/registro/por-validar", token, &codigo);
    if (codigo != 200) {
        std::cout << "[robot:validacion] El backend respondió " << codigo << std::endl;
        return;
    }

    int validados = 0;
    int omitidos = 0;
    std::istringstream lineas(respuesta);
    std::string linea;
    while (std::getline(lineas, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        if (!es_id_valido(linea)) {
            std::cout << "[robot:validacion] Línea ignorada (no es un id)" << std::endl;
            omitidos++;
            continue;
        }
        long resultado = 0;
        http_post(backend + "/api/internal/registro/validar/" + linea, token, "", &resultado);
        if (resultado == 200) {
            std::cout << "[robot:validacion] Profesional #" << linea << " validado" << std::endl;
            validados++;
        } else {
            std::cout << "[robot:validacion] Profesional #" << linea << " no validado (HTTP " << resultado << ")" << std::endl;
            omitidos++;
        }
    }
    std::cout << "[robot:validacion] Ciclo terminado. Validados: " << validados << ", omitidos: " << omitidos << std::endl;
}
