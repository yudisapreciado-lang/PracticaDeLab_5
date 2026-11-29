#include <iostream>
#include "Simulacion.h"

int main() {
    // 1. Crear la simulación: Caja de 100x100 unidades, paso de tiempo dt = 0.05s
    double anchoCaja = 100.0;
    double altoCaja = 100.0;
    double dt = 0.05;

    Simulacion sim(anchoCaja, altoCaja, dt);

    // 2. Agregar los 4 obstáculos cuadrados estáticos (id, x_centro, y_centro, lado, coef_restitucion)
    // Coeficiente de restitución e = 0.7 (pierden 30% de velocidad perpendicular al rebotar)
    sim.agregarObstaculo(Obstaculo(1, 30.0, 30.0, 12.0, 0.7));
    sim.agregarObstaculo(Obstaculo(2, 70.0, 30.0, 12.0, 0.7));
    sim.agregarObstaculo(Obstaculo(3, 30.0, 70.0, 12.0, 0.7));
    sim.agregarObstaculo(Obstaculo(4, 70.0, 70.0, 12.0, 0.7));

    // 3. Agregar al menos 4 partículas (id, x, y, vx, vy, masa, radio)
    // Partícula 1 y 2 van en rumbo de colisión frontal para probar la fusión inelástica
    sim.agregarParticula(Particula(1, 15.0, 50.0,  18.0,  2.0, 5.0, 2.5));
    sim.agregarParticula(Particula(2, 85.0, 52.0, -16.0, -1.0, 8.0, 3.0));

    // Partícula 3 apuntando hacia el obstáculo inferior izquierdo y paredes
    sim.agregarParticula(Particula(3, 12.0, 15.0,  14.0, 12.0, 4.0, 2.0));

    // Partícula 4 apuntando hacia el obstáculo superior derecho
    sim.agregarParticula(Particula(4, 88.0, 85.0, -15.0, -12.0, 6.0, 2.5));

    // Partícula 5 moviéndose rápido en diagonal para generar múltiples rebotes
    sim.agregarParticula(Particula(5, 50.0, 10.0,  10.0, 22.0, 3.5, 2.0));

    // 4. Ejecutar la simulación durante 15 segundos y exportar resultados
    double tiempoTotal = 15.0;
    std::string archivoSalida = "resultados_simulacion.txt";

    std::cout << "Iniciando simulacion fisica..." << std::endl;
    sim.ejecutar(tiempoTotal, archivoSalida);

    return 0;
}