#ifndef MODOJUEGO_H
#define MODOJUEGO_H

#include "Tablero.h"

namespace Puzzle8 {
    /**
     * @class ModoJuego
     * @brief Clase base abstracta para los modos de juego del 8-puzzle.
     */
    class ModoJuego {
        protected:
            Tablero actual;
            Tablero meta;
            int movimientos;

            /**
             * @brief Ejecuta A* con limite de profundidad.
             * @param maxProfundidad Limite de altura del arbol (-1 sin limite).
             * @param primerPaso Salida del primer movimiento hacia el mejor nodo encontrado.
             * @param trazaSalida Arreglo dinamico opcional para guardar toda la ruta.
             * @param tamTraza Cantidad de pasos en trazaSalida.
             * @return true si alcanzo exactamente la meta.
             */
            bool ejecutarAStar(int maxProfundidad, Tablero& primerPaso,
                               Tablero** trazaSalida = nullptr, int* tamTraza = nullptr) const;

        public:
            /** @brief Constructor base. */
            ModoJuego();

            /** @brief Destructor virtual para polimorfismo seguro. */
            virtual ~ModoJuego() {}

            /** @brief Obtiene el estado actual del tablero. */
            const Tablero& getActual() const { return actual; }

            /** @brief Obtiene el estado objetivo del tablero. */
            const Tablero& getMeta() const { return meta; }

            /** @brief Devuelve la cantidad de movimientos realizados. */
            int getMovimientos() const { return movimientos; }

            /** @brief Verifica si el tablero actual coincide con la meta. */
            bool estaResuelto() const { return actual == meta; }

            /** @brief Inicializa o reinicia la partida segun el modo. */
            virtual void iniciar() = 0;
    };

    /**
     * @class ModoManual
     * @brief Permite al jugador mover piezas y pedir sugerencias basadas en A* acotado.
     */
    class ModoManual : public ModoJuego {
        public:
            /** @brief Genera una nueva partida aleatoria resoluble. */
            void iniciar() override;

            /** @brief Intenta mover la pieza en (f, c) e incrementa el contador si es valido. */
            bool intentarMover(int f, int c);

            /** @brief Calcula el siguiente mejor movimiento mediante A* con altura controlada. */
            bool obtenerSugerencia(Tablero& siguientePaso) const;
    };

    /**
     * @class ModoInteligente
     * @brief Resuelve automaticamente desde un estado inicial hasta una meta definida.
     */
    class ModoInteligente : public ModoJuego {
        private:
            Tablero* traza;
            int totalPasos;
            int pasoActual;

        public:
            /** @brief Constructor por defecto. */
            ModoInteligente();

            /** @brief Destructor que libera la traza dinamica. */
            ~ModoInteligente() override;

            ModoInteligente(const ModoInteligente&) = delete;
            ModoInteligente& operator=(const ModoInteligente&) = delete;

            /** @brief Establece el tablero de inicio y el tablero objetivo. */
            void configurar(const Tablero& inicio, const Tablero& objetivo);

            /** @brief Reinicia la reproduccion al paso 0. */
            void iniciar() override;

            /** @brief Calcula la secuencia optima de movimientos con A*. */
            bool resolver();

            /** @brief Avanza un paso en la traza de solucion calculada. */
            bool avanzarPaso();

            /** @brief Devuelve el total de estados en la solucion. */
            int getTotalPasos() const { return totalPasos; }

            /** @brief Devuelve el indice del paso actual. */
            int getPasoActual() const { return pasoActual; }
    };
} // namespace Puzzle8

#endif