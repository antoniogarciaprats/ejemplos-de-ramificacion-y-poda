#include <iostream>
#include <limits>
#include <queue>
#include <vector>

struct NodoAsignacion {
    int trabajador;
    int costeReal;
    int cota;
    std::vector<bool> tareaUsada;
    std::vector<int> asignacion;

    bool operator>(const NodoAsignacion& otro) const {
        return cota > otro.cota; // Min-heap por cota inferior
    }
};

int calcularCota(const std::vector<std::vector<int>>& costes,
                 int trabajadorActual,
                 int costeAcumulado,
                 const std::vector<bool>& tareaUsada) {
    int n = static_cast<int>(costes.size());
    int cota = costeAcumulado;
    for (int i = trabajadorActual + 1; i < n; ++i) {
        int minFila = std::numeric_limits<int>::max();
        for (int j = 0; j < n; ++j) {
            if (!tareaUsada[j] && costes[i][j] < minFila) {
                minFila = costes[i][j];
            }
        }
        cota += minFila;
    }
    return cota;
}

int main() {
    const std::vector<std::vector<int>> costes = {
        {9, 2, 7, 8},
        {6, 4, 3, 7},
        {5, 8, 1, 8},
        {7, 6, 9, 4}
    };
    const int n = static_cast<int>(costes.size());

    std::priority_queue<
        NodoAsignacion,
        std::vector<NodoAsignacion>,
        std::greater<NodoAsignacion>
    > cola;

    std::vector<bool> usadaInicial(n, false);
    int cotaRaiz = calcularCota(costes, -1, 0, usadaInicial);
    cola.push({-1, 0, cotaRaiz, usadaInicial, std::vector<int>(n, -1)});

    int mejorCoste = std::numeric_limits<int>::max();
    std::vector<int> mejorAsignacion;

    while (!cola.empty()) {
        NodoAsignacion actual = cola.top();
        cola.pop();

        if (actual.cota >= mejorCoste) break;

        int sigTrabajador = actual.trabajador + 1;
        for (int tarea = 0; tarea < n; ++tarea) {
            if (actual.tareaUsada[tarea]) continue;

            auto nuevaUsada = actual.tareaUsada;
            nuevaUsada[tarea] = true;

            auto nuevaAsig = actual.asignacion;
            nuevaAsig[sigTrabajador] = tarea;

            int nuevoCoste = actual.costeReal + costes[sigTrabajador][tarea];

            if (sigTrabajador == n - 1) {
                if (nuevoCoste < mejorCoste) {
                    mejorCoste = nuevoCoste;
                    mejorAsignacion = std::move(nuevaAsig);
                }
            } else {
                int nuevaCota = calcularCota(costes, sigTrabajador, nuevoCoste, nuevaUsada);
                if (nuevaCota < mejorCoste) {
                    cola.push({sigTrabajador, nuevoCoste, nuevaCota,
                               std::move(nuevaUsada), std::move(nuevaAsig)});
                }
            }
        }
    }

    std::cout << "Coste minimo total: " << mejorCoste << "\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  Trabajador " << i << " -> Tarea " << mejorAsignacion[i]
                  << " (coste " << costes[i][mejorAsignacion[i]] << ")\n";
    }
    return 0;
}
