#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <cmath>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    anchoEscena(1000.0), altoEscena(520.0),
    dt(0.016), gravedad(280.0),
    turnoActual(1), disparoEnCurso(false), juegoTerminado(false),
    rebotesProyectil(0), proyectilActivo(nullptr), rival1(nullptr), rival2(nullptr) {

    configurarInterfaz();
    construirEscenario();

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::actualizarFisica);
}

MainWindow::~MainWindow() {
    limpiarEscenario();
}

void MainWindow::configurarInterfaz() {
    setWindowTitle("Práctica 5 - Juego de Estrategia por Turnos (Actividad 2.2)");
    resize(1040, 640);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(central);

    // Barra superior de controles
    QHBoxLayout* barraControles = new QHBoxLayout();

    lblTurno = new QLabel("TURNO: Jugador 1 (Izquierda)");
    lblTurno->setStyleSheet("font-weight: bold; font-size: 14px; color: #1d4ed8;");

    QLabel* lblAng = new QLabel("Ángulo (0° - 90°):");
    spinAngulo = new QDoubleSpinBox();
    spinAngulo->setRange(0.0, 90.0);
    spinAngulo->setValue(45.0);
    spinAngulo->setSuffix(" °");

    QLabel* lblVel = new QLabel("Velocidad inicial:");
    spinVelocidad = new QDoubleSpinBox();
    spinVelocidad->setRange(50.0, 900.0);
    spinVelocidad->setValue(480.0);
    spinVelocidad->setSuffix(" px/s");

    btnDisparar = new QPushButton("¡DISPARAR!");
    btnDisparar->setStyleSheet("background-color: #dc2626; color: white; font-weight: bold; padding: 6px 14px;");

    btnReiniciar = new QPushButton("Reiniciar");

    barraControles->addWidget(lblTurno);
    barraControles->addStretch();
    barraControles->addWidget(lblAng);
    barraControles->addWidget(spinAngulo);
    barraControles->addWidget(lblVel);
    barraControles->addWidget(spinVelocidad);
    barraControles->addWidget(btnDisparar);
    barraControles->addWidget(btnReiniciar);

    // Escena gráfica
    escena = new QGraphicsScene(0, 0, anchoEscena, altoEscena, this);
    vista = new QGraphicsView(escena);
    vista->setRenderHint(QPainter::Antialiasing);
    vista->setFixedSize(static_cast<int>(anchoEscena) + 4, static_cast<int>(altoEscena) + 4);
    vista->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vista->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    lblEstado = new QLabel("Ajusta ángulo y velocidad, luego presiona Disparar.");
    lblEstado->setStyleSheet("font-size: 12px; color: #334155;");

    layoutPrincipal->addLayout(barraControles);
    layoutPrincipal->addWidget(vista, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(lblEstado);

    connect(btnDisparar, &QPushButton::clicked, this, &MainWindow::onDispararClicked);
    connect(btnReiniciar, &QPushButton::clicked, this, &MainWindow::onReiniciarClicked);
}

void MainWindow::limpiarEscenario() {
    if (proyectilActivo) {
        escena->removeItem(proyectilActivo);
        delete proyectilActivo;
        proyectilActivo = nullptr;
    }
    for (Bloque* b : bloques) {
        escena->removeItem(b);
        delete b;
    }
    bloques.clear();

    if (rival1) { escena->removeItem(rival1); delete rival1; rival1 = nullptr; }
    if (rival2) { escena->removeItem(rival2); delete rival2; rival2 = nullptr; }
    escena->clear();
}

void MainWindow::construirEscenario() {
    limpiarEscenario();

    // Borde del escenario
    escena->addRect(0, 0, anchoEscena, altoEscena, QPen(Qt::black, 3), QBrush(QColor(248, 250, 252)));

    // Plataformas y cañones (Izquierda y Derecha como en la Figura 2)
    escena->addRect(0, 240, 55, 12, QPen(Qt::black), QBrush(Qt::darkGray));
    escena->addEllipse(15, 215, 26, 26, QPen(Qt::black), QBrush(QColor(30, 64, 175)));

    escena->addRect(anchoEscena - 55, 240, 55, 12, QPen(Qt::black), QBrush(Qt::darkGray));
    escena->addEllipse(anchoEscena - 41, 215, 26, 26, QPen(Qt::black), QBrush(QColor(4, 120, 87)));

    // Parámetros de física para los bloques: coefRestitucion = 0.65, factorDanio = 0.045
    double e = 0.65;
    double k = 0.045;
    QColor colorColumna(253, 230, 138);
    QColor colorTecho(226, 232, 240);

    // --- FORTALEZA JUGADOR 1 (Izquierda) ---
    // Columnas laterales (200) y techo (100)
    bloques.push_back(new Bloque(1, 60, 350, 55, 170, 200.0, e, k, colorColumna));
    bloques.push_back(new Bloque(1, 225, 350, 55, 170, 200.0, e, k, colorColumna));
    bloques.push_back(new Bloque(1, 60, 295, 220, 55, 100.0, e, k, colorTecho));
    rival1 = new Rival(1, 152, 460, 36, 60);

    // --- FORTALEZA JUGADOR 2 (Derecha) ---
    bloques.push_back(new Bloque(2, 720, 350, 55, 170, 200.0, e, k, colorColumna));
    bloques.push_back(new Bloque(2, 885, 350, 55, 170, 200.0, e, k, colorColumna));
    bloques.push_back(new Bloque(2, 720, 295, 220, 55, 100.0, e, k, colorTecho));
    rival2 = new Rival(2, 812, 460, 36, 60);

    for (Bloque* b : bloques) {
        escena->addItem(b);
    }
    escena->addItem(rival1);
    escena->addItem(rival2);

    turnoActual = 1;
    disparoEnCurso = false;
    juegoTerminado = false;
    btnDisparar->setEnabled(true);
    lblTurno->setText("TURNO: Jugador 1 (Izquierda)");
    lblTurno->setStyleSheet("font-weight: bold; font-size: 14px; color: #1d4ed8;");
}

void MainWindow::onDispararClicked() {
    if (disparoEnCurso || juegoTerminado) return;

    double anguloRad = spinAngulo->value() * M_PI / 180.0;
    double v0 = spinVelocidad->value();
    double masaProyectil = 5.0;
    double radioProyectil = 9.0;

    double xInicio, yInicio, vx, vy;

    if (turnoActual == 1) {
        // Dispara desde el cañón izquierdo hacia la derecha
        xInicio = 45.0;
        yInicio = 220.0;
        vx = v0 * std::cos(anguloRad);
        vy = -v0 * std::sin(anguloRad); // Negativo porque Y crece hacia abajo en Qt
    } else {
        // Dispara desde el cañón derecho hacia la izquierda
        xInicio = anchoEscena - 45.0;
        yInicio = 220.0;
        vx = -v0 * std::cos(anguloRad);
        vy = -v0 * std::sin(anguloRad);
    }

    if (proyectilActivo) {
        escena->removeItem(proyectilActivo);
        delete proyectilActivo;
    }

    proyectilActivo = new Proyectil(xInicio, yInicio, vx, vy, masaProyectil, radioProyectil);
    escena->addItem(proyectilActivo);

    disparoEnCurso = true;
    rebotesProyectil = 0;
    btnDisparar->setEnabled(false);
    lblEstado->setText("Proyectil en el aire...");
    timer->start(static_cast<int>(dt * 1000));
}

void MainWindow::onReiniciarClicked() {
    timer->stop();
    construirEscenario();
    lblEstado->setText("Partida reiniciada. Turno del Jugador 1.");
}

void MainWindow::actualizarFisica() {
    if (!proyectilActivo || !proyectilActivo->isActivo()) return;

    proyectilActivo->mover(dt, gravedad);

    verificarColisionesParedes();
    verificarColisionesBloques();
    verificarColisionRivales();

    // Si ya rebotó demasiadas veces o perdió casi toda su velocidad, termina el turno
    if (disparoEnCurso && !juegoTerminado) {
        if (rebotesProyectil >= 6 || (proyectilActivo->getY() >= altoEscena - proyectilActivo->getRadio() - 1.0 && proyectilActivo->getRapidez() < 45.0)) {
            finalizarDisparo();
        }
    }
}

void MainWindow::verificarColisionesParedes() {
    double x = proyectilActivo->getX();
    double y = proyectilActivo->getY();
    double vx = proyectilActivo->getVx();
    double vy = proyectilActivo->getVy();
    double r = proyectilActivo->getRadio();
    bool reboto = false;

    // Paredes laterales (Colisión perfectamente elástica)
    if (x - r <= 0.0) {
        x = r;
        vx = -vx;
        reboto = true;
    } else if (x + r >= anchoEscena) {
        x = anchoEscena - r;
        vx = -vx;
        reboto = true;
    }

    // Techo y suelo (Colisión perfectamente elástica)
    if (y - r <= 0.0) {
        y = r;
        vy = -vy;
        reboto = true;
    } else if (y + r >= altoEscena) {
        y = altoEscena - r;
        vy = -vy;
        reboto = true;
    }

    if (reboto) {
        proyectilActivo->setPosicion(x, y);
        proyectilActivo->setVelocidad(vx, vy);
        rebotesProyectil++;
    }
}

void MainWindow::verificarColisionesBloques() {
    double px = proyectilActivo->getX();
    double py = proyectilActivo->getY();
    double r = proyectilActivo->getRadio();

    for (Bloque* b : bloques) {
        if (b->isDestruido()) continue;

        double xMin = b->x();
        double yMin = b->y();
        double xMax = xMin + b->rect().width();
        double yMax = yMin + b->rect().height();

        double closestX = std::max(xMin, std::min(px, xMax));
        double closestY = std::max(yMin, std::min(py, yMax));

        double dx = px - closestX;
        double dy = py - closestY;

        if ((dx * dx + dy * dy) <= (r * r)) {
            double rapidezImpacto = proyectilActivo->getRapidez();
            double e = b->getCoefRestitucion();
            double vx = proyectilActivo->getVx();
            double vy = proyectilActivo->getVy();

            // Determinar cara de impacto
            double centroX = (xMin + xMax) / 2.0;
            double centroY = (yMin + yMax) / 2.0;
            double normX = (px - centroX) / (b->rect().width() / 2.0);
            double normY = (py - centroY) / (b->rect().height() / 2.0);

            if (std::abs(normX) > std::abs(normY)) {
                vx = -e * vx;
                px = (normX > 0) ? (xMax + r) : (xMin - r);
            } else {
                vy = -e * vy;
                py = (normY > 0) ? (yMax + r) : (yMin - r);
            }

            proyectilActivo->setPosicion(px, py);
            proyectilActivo->setVelocidad(vx, vy);
            rebotesProyectil++;

            // Aplicar daño proporcional al momento lineal (p = m * v)
            bool destruido = b->recibirImpacto(proyectilActivo->getMasa(), rapidezImpacto);
            lblEstado->setText(destruido ? "¡Bloque destruido!" : "¡Impacto en la infraestructura!");
            break;
        }
    }
}

void MainWindow::verificarColisionRivales() {
    Rival* objetivo = (turnoActual == 1) ? rival2 : rival1;
    Rival* propio = (turnoActual == 1) ? rival1 : rival2;

    if (proyectilActivo->collidesWithItem(objetivo)) {
        timer->stop();
        juegoTerminado = true;
        disparoEnCurso = false;
        proyectilActivo->setActivo(false);
        lblEstado->setText(QString("¡VICTORIA DEL JUGADOR %1!").arg(turnoActual));
        QMessageBox::information(this, "¡Fin de la partida!",
                                 QString("¡El Jugador %1 ha vulnerado al representante enemigo y gana la partida!").arg(turnoActual));
    } else if (proyectilActivo->collidesWithItem(propio)) {
        // Si por un rebote se golpea a sí mismo
        int ganador = (turnoActual == 1) ? 2 : 1;
        timer->stop();
        juegoTerminado = true;
        disparoEnCurso = false;
        proyectilActivo->setActivo(false);
        lblEstado->setText(QString("¡Autogol! Gana el Jugador %1").arg(ganador));
        QMessageBox::information(this, "¡Fin de la partida!",
                                 QString("El Jugador %1 impactó su propio representante. ¡Gana el Jugador %2!").arg(turnoActual).arg(ganador));
    }
}

void MainWindow::finalizarDisparo() {
    timer->stop();
    disparoEnCurso = false;
    if (proyectilActivo) {
        proyectilActivo->setActivo(false);
    }
    cambiarTurno();
}

void MainWindow::cambiarTurno() {
    turnoActual = (turnoActual == 1) ? 2 : 1;
    if (turnoActual == 1) {
        lblTurno->setText("TURNO: Jugador 1 (Izquierda)");
        lblTurno->setStyleSheet("font-weight: bold; font-size: 14px; color: #1d4ed8;");
    } else {
        lblTurno->setText("TURNO: Jugador 2 (Derecha)");
        lblTurno->setStyleSheet("font-weight: bold; font-size: 14px; color: #047857;");
    }
    lblEstado->setText(QString("Turno del Jugador %1. Configura tu disparo.").arg(turnoActual));
    btnDisparar->setEnabled(true);
}