#include "Simulacion.h"
#include <cmath>
#include <algorithm>
#include <iostream>

Simulacion::Simulacion(double anchoCaja, double altoCaja, double dt)
    : anchoCaja(anchoCaja), altoCaja(altoCaja), dt(dt), tiempoActual(0.0) {}

Simulacion::~Simulacion() {
    if (archivoSalida.is_open()) {
        archivoSalida.close();
    }
}

void Simulacion::agregarParticula(const Particula& p) {
    particulas.push_back(p);
}

void Simulacion::agregarObstaculo(const Obstaculo& obs) {
    obstaculos.push_back(obs);
}

void Simulacion::ejecutar(double tiempoTotal, const std::string& nombreArchivo) {
    archivoSalida.open(nombreArchivo);
    if (!archivoSalida.is_open()) {
        std::cerr << "Error al abrir el archivo de salida." << std::endl;
        return;
    }

    // Encabezado explicativo en el archivo
    archivoSalida << "# Formato POS: POS,tiempo,id,x,y,vx,vy,masa,radio\n";
    archivoSalida << "# Formato COL: COL,tiempo,tipo,detalle\n";

    // Guardamos el estado inicial (t = 0)
    registrarEstado();

    while (tiempoActual < tiempoTotal) {
        tiempoActual += dt;

        // 1. Mover todas las partículas activas
        for (auto& p : particulas) {
            if (p.isActiva()) {
                p.mover(dt);
            }
        }

        // 2. Verificar los 3 tipos de colisiones
        verificarColisionesParedes();
        verificarColisionesObstaculos();
        verificarColisionesParticulas();

        // 3. Guardar posiciones actuales en el archivo
        registrarEstado();
    }

    archivoSalida.close();
    std::cout << "Simulacion completada. Datos guardados en: " << nombreArchivo << std::endl;
}

void Simulacion::verificarColisionesParedes() {
    for (auto& p : particulas) {
        if (!p.isActiva()) continue;

        double x = p.getX();
        double y = p.getY();
        double vx = p.getVx();
        double vy = p.getVy();
        double r = p.getRadio();
        bool choco = false;

        // Pared izquierda o derecha (Colisión elástica: invierte vx)
        if (x - r <= 0.0) {
            x = r;
            vx = -vx;
            choco = true;
        } else if (x + r >= anchoCaja) {
            x = anchoCaja - r;
            vx = -vx;
            choco = true;
        }

        // Pared inferior o superior (Colisión elástica: invierte vy)
        if (y - r <= 0.0) {
            y = r;
            vy = -vy;
            choco = true;
        } else if (y + r >= altoCaja) {
            y = altoCaja - r;
            vy = -vy;
            choco = true;
        }

        if (choco) {
            p.setPosicion(x, y);
            p.setVelocidad(vx, vy);
            archivoSalida << "COL," << tiempoActual << ",PARED,Particula_" << p.getId() << "\n";
        }
    }
}

void Simulacion::verificarColisionesObstaculos() {
    for (auto& p : particulas) {
        if (!p.isActiva()) continue;

        for (const auto& obs : obstaculos) {
            // Punto más cercano del cuadrado al centro de la partícula
            double closestX = std::max(obs.getXMin(), std::min(p.getX(), obs.getXMax()));
            double closestY = std::max(obs.getYMin(), std::min(p.getY(), obs.getYMax()));

            double dx = p.getX() - closestX;
            double dy = p.getY() - closestY;
            double distanciaSq = (dx * dx) + (dy * dy);

            if (distanciaSq <= (p.getRadio() * p.getRadio())) {
                double e = obs.getCoefRestitucion();
                double vx = p.getVx();
                double vy = p.getVy();
                double x = p.getX();
                double y = p.getY();
                double r = p.getRadio();

                // Determinar con qué lado chocó comparando distancias desde el centro del obstáculo
                double diffX = x - obs.getX();
                double diffY = y - obs.getY();

                if (std::abs(diffX) > std::abs(diffY)) {
                    // Impacto en cara lateral (izquierda o derecha): vx es perpendicular, vy es paralela
                    vx = -e * vx;
                    x = (diffX > 0) ? (obs.getXMax() + r) : (obs.getXMin() - r);
                } else {
                    // Impacto en cara horizontal (arriba o abajo): vy es perpendicular, vx es paralela
                    vy = -e * vy;
                    y = (diffY > 0) ? (obs.getYMax() + r) : (obs.getYMin() - r);
                }

                p.setPosicion(x, y);
                p.setVelocidad(vx, vy);
                archivoSalida << "COL," << tiempoActual << ",OBSTACULO,Particula_"
                              << p.getId() << "_vs_Obs_" << obs.getId() << "\n";
            }
        }
    }
}

void Simulacion::verificarColisionesParticulas() {
    for (size_t i = 0; i < particulas.size(); ++i) {
        if (!particulas[i].isActiva()) continue;

        for (size_t j = i + 1; j < particulas.size(); ++j) {
            if (!particulas[j].isActiva()) continue;

            double dx = particulas[j].getX() - particulas[i].getX();
            double dy = particulas[j].getY() - particulas[i].getY();
            double distancia = std::sqrt(dx * dx + dy * dy);
            double sumaRadios = particulas[i].getRadio() + particulas[j].getRadio();

            if (distancia <= sumaRadios) {
                double m1 = particulas[i].getMasa();
                double m2 = particulas[j].getMasa();
                double masaTotal = m1 + m2;

                // Conservación del momento lineal: v' = (m1*v1 + m2*v2) / (m1 + m2)
                double nuevoVx = (m1 * particulas[i].getVx() + m2 * particulas[j].getVx()) / masaTotal;
                double nuevoVy = (m1 * particulas[i].getVy() + m2 * particulas[j].getVy()) / masaTotal;

                // Centro de masa para la nueva posición
                double nuevoX = (m1 * particulas[i].getX() + m2 * particulas[j].getX()) / masaTotal;
                double nuevoY = (m1 * particulas[i].getY() + m2 * particulas[j].getY()) / masaTotal;

                // Nuevo radio conservando el área total (A = pi*r^2)
                double nuevoRadio = std::sqrt(std::pow(particulas[i].getRadio(), 2) +
                                              std::pow(particulas[j].getRadio(), 2));

                // Actualizar partícula i y desactivar partícula j
                particulas[i].setMasa(masaTotal);
                particulas[i].setVelocidad(nuevoVx, nuevoVy);
                particulas[i].setPosicion(nuevoX, nuevoY);
                particulas[i].setRadio(nuevoRadio);

                particulas[j].setActiva(false);

                archivoSalida << "COL," << tiempoActual << ",PARTICULA,Particula_"
                              << particulas[i].getId() << "_absorbe_Particula_" << particulas[j].getId() << "\n";
            }
        }
    }
}

void Simulacion::registrarEstado() {
    for (const auto& p : particulas) {
        if (p.isActiva()) {
            archivoSalida << "POS," << tiempoActual << "," << p.getId() << ","
                          << p.getX() << "," << p.getY() << ","
                          << p.getVx() << "," << p.getVy() << ","
                          << p.getMasa() << "," << p.getRadio() << "\n";
        }
    }
}