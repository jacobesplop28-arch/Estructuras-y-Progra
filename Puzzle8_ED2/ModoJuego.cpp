#include "ModoJuego.h"
#include "Estructuras.h"

namespace Puzzle8 {
    ModoJuego::ModoJuego() : movimientos(0) {}

    bool ModoJuego::ejecutarAStar(int maxProfundidad, Tablero& primerPaso,
                                  Tablero** trazaSalida, int* tamTraza) const {
        ColaPrioridad abiertos(128);
        ListaNodos todosLosNodos(true);
        ListaNodos cerrados(false);

        NodoBusqueda* raiz = new NodoBusqueda(actual, 0, actual.distanciaManhattan(meta), nullptr);
        todosLosNodos.insertarInicio(raiz);
        abiertos.insertar(raiz);

        NodoBusqueda* mejorNodo = raiz;
        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        bool encontrado = false;

        while (!abiertos.vacia()) {
            NodoBusqueda* act = abiertos.extraerMin();

            if (act->h < mejorNodo->h) {
                mejorNodo = act;
            }

            if (act->estado == meta) {
                mejorNodo = act;
                encontrado = true;
                break;
            }

            if (maxProfundidad != -1 && act->g >= maxProfundidad) {
                continue;
            }

            cerrados.insertarInicio(act);

            int f0 = 0, c0 = 0;
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (act->estado.getValor(i, j) == 0) {
                        f0 = i;
                        c0 = j;
                    }
                }
            }

            for (int d = 0; d < 4; ++d) {
                int nf = f0 + dirs[d][0];
                int nc = c0 + dirs[d][1];
                if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3) {
                    Tablero sigEst = act->estado;
                    sigEst.mover(nf, nc);
                    if (!cerrados.contieneEstado(sigEst)) {
                        int hNuevo = sigEst.distanciaManhattan(meta);
                        NodoBusqueda* hijo = new NodoBusqueda(sigEst, act->g + 1, hNuevo, act);
                        todosLosNodos.insertarInicio(hijo);
                        abiertos.insertar(hijo);
                    }
                }
            }
        }

        int longitud = mejorNodo->g + 1;
        NodoBusqueda* rastreo = mejorNodo;
        while (rastreo->padre != nullptr && rastreo->padre->padre != nullptr) {
            rastreo = rastreo->padre;
        }
        primerPaso = rastreo->estado;

        if (trazaSalida != nullptr && tamTraza != nullptr) {
            *tamTraza = longitud;
            *trazaSalida = new Tablero[longitud];
            NodoBusqueda* aux = mejorNodo;
            for (int i = longitud - 1; i >= 0; --i) {
                (*trazaSalida)[i] = aux->estado;
                aux = aux->padre;
            }
        }

        return encontrado;
    }

    void ModoManual::iniciar() {
        meta = Tablero();
        actual = Tablero();
        actual.mezclar(35);
        movimientos = 0;
    }

    bool ModoManual::intentarMover(int f, int c) {
        if (actual.mover(f, c)) {
            ++movimientos;
            return true;
        }
        return false;
    }

    bool ModoManual::obtenerSugerencia(Tablero& siguientePaso) const {
        if (estaResuelto()) return false;
        ejecutarAStar(12, siguientePaso);
        return true;
    }

    ModoInteligente::ModoInteligente() : traza(nullptr), totalPasos(0), pasoActual(0) {}

    ModoInteligente::~ModoInteligente() {
        delete[] traza;
    }

    void ModoInteligente::configurar(const Tablero& inicio, const Tablero& objetivo) {
        actual = inicio;
        meta = objetivo;
        movimientos = 0;
        delete[] traza;
        traza = nullptr;
        totalPasos = 0;
        pasoActual = 0;
    }

    void ModoInteligente::iniciar() {
        pasoActual = 0;
        if (traza != nullptr && totalPasos > 0) {
            actual = traza[0];
        }
    }

    bool ModoInteligente::resolver() {
        if (!actual.esResolubleHacia(meta)) {
            return false;
        }
        delete[] traza;
        traza = nullptr;
        Tablero dummy;
        bool ok = ejecutarAStar(-1, dummy, &traza, &totalPasos);
        pasoActual = 0;
        return ok;
    }

    bool ModoInteligente::avanzarPaso() {
        if (traza == nullptr || pasoActual + 1 >= totalPasos) return false;
        ++pasoActual;
        actual = traza[pasoActual];
        movimientos = pasoActual;
        return true;
    }
} // namespace Puzzle8