#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QTimer>
#include "ModoJuego.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QStackedWidget* paginas;
    Puzzle8::ModoManual modoManual;
    Puzzle8::ModoInteligente modoInteligente;
    bool esModoManual;

    // Pagina 0: Menu
    QLineEdit* txtAlias;

    // Pagina 1: Tablero (compartido entre Manual e Inteligente)
    QPushButton* botones[3][3];
    QLabel* lblJugador;
    QLabel* lblMovimientos;
    QPushButton* btnNuevo;
    QPushButton* btnPista;
    QPushButton* btnPaso;
    QTimer* timerAuto;

    // Pagina 2: Configuracion Modo Inteligente
    QSpinBox* spinInicio[3][3];
    QSpinBox* spinMeta[3][3];

    void armarPaginaMenu();
    void armarPaginaJuego();
    void armarPaginaConfigInteligente();
    void refrescarTablero(const Puzzle8::Tablero& t, const Puzzle8::Tablero* sugerencia = nullptr);

private slots:
    void iniciarPartidaManual();
    void abrirConfigInteligente();
    void iniciarPartidaInteligente();
    void clicFicha(int f, int c);
    void pedirSugerencia();
    void avanzarPasoAuto();

public:
    MainWindow(QWidget* parent = nullptr);
};

#endif