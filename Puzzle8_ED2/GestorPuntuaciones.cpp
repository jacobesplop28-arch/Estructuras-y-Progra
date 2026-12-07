#include "GestorPuntuaciones.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <stdexcept>

namespace Puzzle8 {
    GestorPuntuaciones::GestorPuntuaciones(const std::string& ruta)
        : rutaArchivo(ruta), lista(nullptr), cantidad(0), capacidad(16) {
        lista = new RegistroJugador[capacidad];
        cargar();
    }

    GestorPuntuaciones::~GestorPuntuaciones() {
        delete[] lista;
    }

    void GestorPuntuaciones::redimensionar() {
        capacidad *= 2;
        RegistroJugador* nueva = new RegistroJugador[capacidad];
        for (int i = 0; i < cantidad; ++i) nueva[i] = lista[i];
        delete[] lista;
        lista = nueva;
    }

    std::string GestorPuntuaciones::obtenerFechaActual() const {
        std::time_t t = std::time(nullptr);
        std::tm* tmPtr = std::localtime(&t);
        char buf[20];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d", tmPtr);
        return std::string(buf);
    }

    void GestorPuntuaciones::ordenarDescendente() {
        for (int i = 1; i < cantidad; ++i) {
            RegistroJugador clave = lista[i];
            int j = i - 1;
            while (j >= 0 && lista[j].puntos < clave.puntos) {
                lista[j + 1] = lista[j];
                --j;
            }
            lista[j + 1] = clave;
        }
    }

    void GestorPuntuaciones::cargar() {
        cantidad = 0;
        std::ifstream arch(rutaArchivo);
        if (!arch.is_open()) return;

        std::string linea;
        while (std::getline(arch, linea)) {
            if (linea.empty()) continue;
            std::stringstream ss(linea);
            std::string alias, ptsStr, fecha;
            if (std::getline(ss, alias, '|') &&
                std::getline(ss, ptsStr, '|') &&
                std::getline(ss, fecha)) {
                if (cantidad == capacidad) redimensionar();
                lista[cantidad].alias = alias;
                lista[cantidad].puntos = std::stoi(ptsStr);
                lista[cantidad].fecha = fecha;
                ++cantidad;
            }
        }
        ordenarDescendente();
    }

    void GestorPuntuaciones::guardar() const {
        std::ofstream arch(rutaArchivo);
        if (!arch.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo de puntuaciones para escribir.");
        }
        for (int i = 0; i < cantidad; ++i) {
            arch << lista[i].alias << "|" << lista[i].puntos << "|" << lista[i].fecha << "\n";
        }
    }

    void GestorPuntuaciones::registrarPuntos(const std::string& alias, int puntosGanados) {
        if (alias.empty() || puntosGanados <= 0) return;

        std::string fechaHoy = obtenerFechaActual();
        for (int i = 0; i < cantidad; ++i) {
            if (lista[i].alias == alias) {
                lista[i].puntos += puntosGanados;
                lista[i].fecha = fechaHoy;
                ordenarDescendente();
                guardar();
                return;
            }
        }

        if (cantidad == capacidad) redimensionar();
        lista[cantidad].alias = alias;
        lista[cantidad].puntos = puntosGanados;
        lista[cantidad].fecha = fechaHoy;
        ++cantidad;
        ordenarDescendente();
        guardar();
    }

    const RegistroJugador& GestorPuntuaciones::getRegistro(int indice) const {
        if (indice < 0 || indice >= cantidad) {
            throw std::out_of_range("Indice de registro fuera de rango.");
        }
        return lista[indice];
    }
} // namespace Puzzle8