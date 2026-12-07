#include "Estructuras.h"
#include <stdexcept>

namespace Puzzle8 {
    ListaNodos::ListaNodos(bool liberarNodos) : cabeza(nullptr), tam(0), duenoMemoria(liberarNodos) {}

    ListaNodos::~ListaNodos() {
        limpiar();
    }

    void ListaNodos::limpiar() {
        while (cabeza != nullptr) {
            Item* aux = cabeza;
            cabeza = cabeza->sig;
            if (duenoMemoria) {
                delete aux->nodo;
            }
            delete aux;
        }
        tam = 0;
    }

    void ListaNodos::insertarInicio(NodoBusqueda* n) {
        cabeza = new Item(n, cabeza);
        ++tam;
    }

    bool ListaNodos::contieneEstado(const Tablero& t) const {
        Item* act = cabeza;
        while (act != nullptr) {
            if (act->nodo->estado == t) return true;
            act = act->sig;
        }
        return false;
    }

    NodoBusqueda* ListaNodos::obtenerEn(int indice) const {
        if (indice < 0 || indice >= tam) return nullptr;
        Item* act = cabeza;
        for (int i = 0; i < indice; ++i) act = act->sig;
        return act->nodo;
    }

    ColaPrioridad::ColaPrioridad(int capInicial) : capacidad(capInicial), tam(0) {
        heap = new NodoBusqueda*[capacidad];
    }

    ColaPrioridad::~ColaPrioridad() {
        delete[] heap;
    }

    void ColaPrioridad::redimensionar() {
        capacidad *= 2;
        NodoBusqueda** nuevo = new NodoBusqueda*[capacidad];
        for (int i = 0; i < tam; ++i) nuevo[i] = heap[i];
        delete[] heap;
        heap = nuevo;
    }

    void ColaPrioridad::flotar(int idx) {
        while (idx > 0) {
            int padre = (idx - 1) / 2;
            if (heap[idx]->f < heap[padre]->f) {
                NodoBusqueda* tmp = heap[idx];
                heap[idx] = heap[padre];
                heap[padre] = tmp;
                idx = padre;
            } else {
                break;
            }
        }
    }

    void ColaPrioridad::hundir(int idx) {
        while (true) {
            int izq = 2 * idx + 1;
            int der = 2 * idx + 2;
            int menor = idx;

            if (izq < tam && heap[izq]->f < heap[menor]->f) menor = izq;
            if (der < tam && heap[der]->f < heap[menor]->f) menor = der;

            if (menor != idx) {
                NodoBusqueda* tmp = heap[idx];
                heap[idx] = heap[menor];
                heap[menor] = tmp;
                idx = menor;
            } else {
                break;
            }
        }
    }

    void ColaPrioridad::insertar(NodoBusqueda* nodo) {
        if (tam == capacidad) redimensionar();
        heap[tam] = nodo;
        flotar(tam);
        ++tam;
    }

    NodoBusqueda* ColaPrioridad::extraerMin() {
        if (tam == 0) throw std::underflow_error("Cola de prioridad vacia.");
        NodoBusqueda* minNodo = heap[0];
        --tam;
        if (tam > 0) {
            heap[0] = heap[tam];
            hundir(0);
        }
        return minNodo;
    }
} // namespace Puzzle8