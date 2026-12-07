#ifndef GESTORPUNTUACIONES_H
#define GESTORPUNTUACIONES_H

#include <string>

namespace Puzzle8 {
    /**
     * @struct RegistroJugador
     * @brief Almacena los datos de puntuacion acumulada de un jugador.
     */
    struct RegistroJugador {
        std::string alias;
        int puntos;
        std::string fecha;
    };

    /**
     * @class GestorPuntuaciones
     * @brief Administra la persistencia, acumulacion y ordenamiento de puntuaciones en archivo.
     */
    class GestorPuntuaciones {
        private:
            std::string rutaArchivo;
            RegistroJugador* lista;
            int cantidad;
            int capacidad;

            void redimensionar();
            void ordenarDescendente();
            std::string obtenerFechaActual() const;

        public:
            /** @brief Constructor que carga los registros existentes desde archivo. */
            GestorPuntuaciones(const std::string& ruta = "puntuaciones.txt");

            /** @brief Destructor que libera el arreglo dinamico de registros. */
            ~GestorPuntuaciones();

            GestorPuntuaciones(const GestorPuntuaciones&) = delete;
            GestorPuntuaciones& operator=(const GestorPuntuaciones&) = delete;

            /** @brief Carga los registros desde el archivo de texto. */
            void cargar();

            /** @brief Guarda todos los registros actuales en el archivo de texto. */
            void guardar() const;

            /** @brief Suma puntos al alias indicado (o lo crea) con la fecha actual y ordena. */
            void registrarPuntos(const std::string& alias, int puntosGanados);

            /** @brief Devuelve el total de jugadores registrados. */
            int getCantidad() const { return cantidad; }

            /** @brief Obtiene el registro en la posicion indicada. */
            const RegistroJugador& getRegistro(int indice) const;
    };
} // namespace Puzzle8

#endif