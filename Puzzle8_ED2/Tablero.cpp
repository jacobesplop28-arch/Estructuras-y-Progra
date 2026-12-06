#include "Tablero.h"
#include <stdexcept>
#include <cstdlib>
#include <cmath>

namespace Puzzle8 {

    Tablero::Tablero() {
        int k = 1;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                m[i][j] = (k < 9) ? k++ : 0;
            }
        }
        f0 = 2;
        c0 = 2;
    }

    Tablero::Tablero(const int datos[3][3]) {
        setDatos(datos);
    }

    void Tablero::buscarCero() {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (m[i][j] == 0) {
                    f0 = i;
                    c0 = j;
                    return;
                }
            }
        }
    }

    void Tablero::setDatos(const int datos[3][3]) {
        bool visto[9] = {false};
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                int v = datos[i][j];
                if (v < 0 || v > 8 || visto[v]) {
                    throw std::invalid_argument("Tablero invalido: valores deben ser 0..8 sin repetir.");
                }
                visto[v] = true;
                m[i][j] = v;
            }
        }
        buscarCero();
    }

    int Tablero::getValor(int f, int c) const {
        if (f < 0 || f >= 3 || c < 0 || c >= 3) {
            throw std::out_of_range("Indice fuera de rango en tablero.");
        }
        return m[f][c];
    }

    bool Tablero::mover(int f, int c) {
        if (f < 0 || f >= 3 || c < 0 || c >= 3) return false;
        int df = std::abs(f - f0);
        int dc = std::abs(c - c0);
        if (df + dc == 1) {
            m[f0][c0] = m[f][c];
            m[f][c] = 0;
            f0 = f;
            c0 = c;
            return true;
        }
        return false;
    }

    void Tablero::mezclar(int pasos) {
        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int antF = -1, antC = -1;
        for (int i = 0; i < pasos; ++i) {
            int d = std::rand() % 4;
            int nf = f0 + dirs[d][0];
            int nc = c0 + dirs[d][1];
            if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3 && !(nf == antF && nc == antC)) {
                antF = f0;
                antC = c0;
                mover(nf, nc);
            } else {
                --i;
            }
        }
    }

    bool Tablero::esIgual(const Tablero& otro) const {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (m[i][j] != otro.m[i][j]) return false;
        return true;
    }

    int Tablero::distanciaManhattan(const Tablero& meta) const {
        int posMetaF[9], posMetaC[9];
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                int val = meta.m[i][j];
                posMetaF[val] = i;
                posMetaC[val] = j;
            }
        }
        int dist = 0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                int val = m[i][j];
                if (val != 0) {
                    dist += std::abs(i - posMetaF[val]) + std::abs(j - posMetaC[val]);
                }
            }
        }
        return dist;
    }

    bool Tablero::esResolubleHacia(const Tablero& meta) const {
        // Mapea cada ficha segun su orden en el tablero meta para contar inversiones relativas
        int ordenMeta[9];
        int idx = 0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (meta.m[i][j] != 0) {
                    ordenMeta[meta.m[i][j]] = idx++;
                }
            }
        }
        int arr[8], k = 0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (m[i][j] != 0) {
                    arr[k++] = ordenMeta[m[i][j]];
                }
            }
        }
        int inv = 0;
        for (int i = 0; i < 8; ++i)
            for (int j = i + 1; j < 8; ++j)
                if (arr[i] > arr[j]) ++inv;

        return (inv % 2) == 0;
    }

} // namespace Puzzle8