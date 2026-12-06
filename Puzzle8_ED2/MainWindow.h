#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include "ModoJuego.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QStackedWidget* paginas;
    Puzzle8::ModoManual modoManual;

    // Pantalla 0: Menu
    QLineEdit* txtAlias;

    // Pantalla 1: Tablero Manual
    QPushButton* botones[3][3];
    QLabel* lblJugador;
    QLabel* lblMovimientos;

    void armarPaginaMenu();
    void armarPaginaJuego();
    void refrescarTablero(const Puzzle8::Tablero* sugerencia = nullptr);

private slots:
    void iniciarPartidaManual();
    void clicFicha(int f, int c);
    void pedirSugerencia();

public:
    MainWindow(QWidget* parent = nullptr);
};

#endif