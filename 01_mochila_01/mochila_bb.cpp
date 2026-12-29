#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

struct Objeto {
    int id;
    int peso;
    int valor;

    double ratio() const {
        return static_cast<double>(valor) / peso;
    }
};

struct NodoMochila {
    int nivel;
    int peso;
    int beneficio;
    double cota;
    std::vector<int> seleccion;

    bool operator<(const NodoMochila& otro) const {
        return cota < otro.cota; // Max-heap por cota superior
    }
};

double calcularCota(int nivel, int pesoActual, int beneficioActual,
                    int capacidad, const std::vector<Objeto>& objetos) {
    if (pesoActual > capacidad) return 0.0;

    double cota = static_cast<double>(beneficioActual);
    int pesoTotal = pesoActual;
    std::size_t idx = static_cast<std::size_t>(nivel + 1);

    while (idx < objetos.size() && pesoTotal + objetos[idx].peso <= capacidad) {
        pesoTotal += objetos[idx].peso;
        cota += objetos[idx].valor;
        ++idx;
    }
    if (idx < objetos.size()) {
        cota += (capacidad - pesoTotal) * objetos[idx].ratio();
    }
    return cota;
}

int main() {
    const int capacidad = 10;
    std::vector<Objeto> objetos = {
        {1, 2, 40},
        {2, 3, 50},
        {3, 4, 60},
        {4, 5, 70}
    };

    std::sort(objetos.begin(), objetos.end(),
              [](const Objeto& a, const Objeto& b) { return a.ratio() > b.ratio(); });

    std::priority_queue<NodoMochila> cola;
    double cotaRaiz = calcularCota(-1, 0, 0, capacidad, objetos);
    cola.push({-1, 0, 0, cotaRaiz, {}});

    int mejorBeneficio = 0;
    std::vector<int> mejorSeleccion;

    while (!cola.empty()) {
        NodoMochila actual = cola.top();
        cola.pop();

        if (actual.cota <= mejorBeneficio) break;
        if (actual.nivel == static_cast<int>(objetos.size()) - 1) continue;

        int sigNivel = actual.nivel + 1;
        const Objeto& obj = objetos[sigNivel];

        // Rama izquierda: incluir objeto
        int pesoIzq = actual.peso + obj.peso;
        int benefIzq = actual.beneficio + obj.valor;
        if (pesoIzq <= capacidad) {
            auto selIzq = actual.seleccion;
            selIzq.push_back(obj.id);

            if (benefIzq > mejorBeneficio) {
                mejorBeneficio = benefIzq;
                mejorSeleccion = selIzq;
            }
            double cotaIzq = calcularCota(sigNivel, pesoIzq, benefIzq, capacidad, objetos);
            if (cotaIzq > mejorBeneficio) {
                cola.push({sigNivel, pesoIzq, benefIzq, cotaIzq, std::move(selIzq)});
            }
        }

        // Rama derecha: excluir objeto
        double cotaDer = calcularCota(sigNivel, actual.peso, actual.beneficio, capacidad, objetos);
        if (cotaDer > mejorBeneficio) {
            cola.push({sigNivel, actual.peso, actual.beneficio, cotaDer, actual.seleccion});
        }
    }

    std::sort(mejorSeleccion.begin(), mejorSeleccion.end());
    std::cout << "Beneficio maximo: " << mejorBeneficio << "\n";
    std::cout << "Objetos seleccionados (IDs): ";
    for (int id : mejorSeleccion) std::cout << id << " ";
    std::cout << "\n";
    return 0;
}
