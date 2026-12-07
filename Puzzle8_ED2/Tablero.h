#ifndef TABLERO_H
#define TABLERO_H

namespace Puzzle8 {
    /**
     * @class Tablero
     * @brief Representa el estado de una cuadricula 3x3 del juego 8-puzzle.
     */
    class Tablero {
        private:
            int m[3][3];
            int f0, c0; // Coordenadas del espacio vacio (0)
            void buscarCero();

        public:
            /** @brief Constructor por defecto: inicializa tablero ordenado (1..8, 0). */
            Tablero();

            /** @brief Constructor parametrizado con arreglo 3x3. */
            Tablero(const int datos[3][3]);

            /** @brief Copia el estado desde una matriz 3x3 validando valores 0..8 sin repetir. */
            void setDatos(const int datos[3][3]);

            /** @brief Obtiene el valor en la posicion (f, c). */
            int getValor(int f, int c) const;

            /** @brief Genera una configuracion aleatoria garantizando que sea resoluble. */
            void mezclar(int pasos = 40);

            /** @brief Intenta deslizar la ficha en (f, c) hacia el espacio vacio. */
            bool mover(int f, int c);

            /** @brief Compara si dos tableros tienen exactamente la misma configuracion. */
            bool esIgual(const Tablero& otro) const;

            /** @brief Sobrecarga del operador == para comparar igualdad entre dos tableros. */
            bool operator==(const Tablero& otro) const;

            /** @brief Sobrecarga del operador != para comparar desigualdad entre dos tableros. */
            bool operator!=(const Tablero& otro) const;

            /** @brief Calcula la heuristica de Distancia Manhattan respecto a un tablero meta. */
            int distanciaManhattan(const Tablero& meta) const;

            /** @brief Verifica si este tablero puede alcanzar al tablero meta (paridad de inversiones). */
            bool esResolubleHacia(const Tablero& meta) const;
    };
} // namespace Puzzle8
#endif