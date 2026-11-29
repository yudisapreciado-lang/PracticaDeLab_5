#ifndef SIMULACION_H
#define SIMULACION_H

#include <vector>
#include <string>
#include <fstream>
#include "Particula.h"
#include "Obstaculo.h"

class Simulacion {
private:
    double anchoCaja;
    double altoCaja;
    double dt;
    double tiempoActual;
    std::vector<Particula> particulas;
    std::vector<Obstaculo> obstaculos;
    std::ofstream archivoSalida;

    // Métodos internos para cada tipo de colisión
    void verificarColisionesParedes();
    void verificarColisionesObstaculos();
    void verificarColisionesParticulas();
    void registrarEstado();

public:
    Simulacion(double anchoCaja, double altoCaja, double dt);
    ~Simulacion();

    void agregarParticula(const Particula& p);
    void agregarObstaculo(const Obstaculo& obs);

    // Ejecuta toda la simulación hasta tiempoTotal y guarda en nombreArchivo
    void ejecutar(double tiempoTotal, const std::string& nombreArchivo);
};

#endif // SIMULACION_H
