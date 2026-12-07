#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include "Tablero.h"

namespace Puzzle8 {
    /**
     * @struct NodoBusqueda
     * @brief Nodo del arbol de estados para el algoritmo A*.
     */
    struct NodoBusqueda {
        Tablero estado;
        int g;
        int h;
        int f;
        NodoBusqueda* padre;

        NodoBusqueda(const Tablero& est, int gVal, int hVal, NodoBusqueda* p = nullptr)
            : estado(est), g(gVal), h(hVal), f(gVal + hVal), padre(p) {}
    };

    /**
     * @class ListaNodos
     * @brief Lista enlazada simple para almacenar nodos visitados o gestionar memoria.
     */
    class ListaNodos {
        private:
            struct Item {
                NodoBusqueda* nodo;
                Item* sig;
                Item(NodoBusqueda* n, Item* s = nullptr) : nodo(n), sig(s) {}
            };
            Item* cabeza;
            int tam;
            bool duenoMemoria;

        public:
            /** @brief Constructor de la lista enlazada. */
            ListaNodos(bool liberarNodos = false);

            /** @brief Destructor que libera los items y opcionalmente los nodos. */
            ~ListaNodos();

            ListaNodos(const ListaNodos&) = delete;
            ListaNodos& operator=(const ListaNodos&) = delete;

            /** @brief Inserta un nodo al inicio de la lista. */
            void insertarInicio(NodoBusqueda* n);

            /** @brief Verifica si un estado ya existe en la lista. */
            bool contieneEstado(const Tablero& t) const;

            /** @brief Obtiene el nodo almacenado en el indice dado. */
            NodoBusqueda* obtenerEn(int indice) const;

            /** @brief Devuelve el numero de elementos en la lista. */
            int getTam() const { return tam; }

            /** @brief Vacia la lista liberando su memoria dinamica. */
            void limpiar();
    };

    /**
     * @class ColaPrioridad
     * @brief Cola de prioridad (Min-Heap) propia ordenada por menor valor f(n).
     */
    class ColaPrioridad {
        private:
            NodoBusqueda** heap;
            int capacidad;
            int tam;

            void redimensionar();
            void flotar(int idx);
            void hundir(int idx);

        public:
            /** @brief Constructor que reserva la capacidad inicial del monticulo. */
            ColaPrioridad(int capInicial = 64);

            /** @brief Destructor que libera el arreglo dinamico del monticulo. */
            ~ColaPrioridad();

            ColaPrioridad(const ColaPrioridad&) = delete;
            ColaPrioridad& operator=(const ColaPrioridad&) = delete;

            /** @brief Indica si la cola no tiene elementos. */
            bool vacia() const { return tam == 0; }

            /** @brief Devuelve la cantidad actual de nodos en la cola. */
            int getTam() const { return tam; }

            /** @brief Inserta un nodo manteniendo la propiedad de Min-Heap. */
            void insertar(NodoBusqueda* nodo);

            /** @brief Extrae y devuelve el nodo con menor f(n). */
            NodoBusqueda* extraerMin();
    };
} // namespace Puzzle8
#endif