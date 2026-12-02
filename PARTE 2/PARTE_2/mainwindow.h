#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <vector>

#include "proyectil.h"
#include "bloque.h"
#include "rival.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    // Escena y vista gráfica
    QGraphicsScene* escena;
    QGraphicsView* vista;
    double anchoEscena;
    double altoEscena;

    // Controles de interfaz
    QLabel* lblTurno;
    QLabel* lblEstado;
    QDoubleSpinBox* spinAngulo;
    QDoubleSpinBox* spinVelocidad;
    QPushButton* btnDisparar;
    QPushButton* btnReiniciar;

    // Lógica física y del juego
    QTimer* timer;
    double dt;
    double gravedad;
    int turnoActual;
    bool disparoEnCurso;
    bool juegoTerminado;
    int rebotesProyectil;

    Proyectil* proyectilActivo;
    std::vector<Bloque*> bloques;
    Rival* rival1;
    Rival* rival2;

    void configurarInterfaz();
    void construirEscenario();
    void limpiarEscenario();
    void cambiarTurno();
    void finalizarDisparo();

    // Detección de colisiones físicas
    void verificarColisionesParedes();
    void verificarColisionesBloques();
    void verificarColisionRivales();

private slots:
    void onDispararClicked();
    void onReiniciarClicked();
    void actualizarFisica();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H