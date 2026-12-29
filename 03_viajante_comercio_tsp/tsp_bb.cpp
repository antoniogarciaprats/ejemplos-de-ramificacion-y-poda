#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

constexpr int INF = 1'000'000'000;

struct NodoTSP {
    int cota;
    int nivel;
    int ciudad;
    std::vector<std::vector<int>> matriz;
    std::vector<int> camino;
    std::vector<bool> visitado;

    bool operator>(const NodoTSP& otro) const {
        return cota > otro.cota; // Min-heap por cota inferior
    }
};

int reducirMatriz(std::vector<std::vector<int>>& m) {
    const int n = static_cast<int>(m.size());
    int reduccion = 0;

    for (int i = 0; i < n; ++i) {
        int minFila = *std::min_element(m[i].begin(), m[i].end());
        if (minFila > 0 && minFila < INF) {
            reduccion += minFila;
            for (int j = 0; j < n; ++j) {
                if (m[i][j] < INF) m[i][j] -= minFila;
            }
        }
    }

    for (int j = 0; j < n; ++j) {
        int minCol = INF;
        for (int i = 0; i < n; ++i) {
            minCol = std::min(minCol, m[i][j]);
        }
        if (minCol > 0 && minCol < INF) {
            reduccion += minCol;
            for (int i = 0; i < n; ++i) {
                if (m[i][j] < INF) m[i][j] -= minCol;
            }
        }
    }
    return reduccion;
}

int main() {
    const std::vector<std::vector<int>> grafo = {
        {INF, 20,  30,  10,  11},
        {15,  INF, 16,  4,   2 },
        {3,   5,   INF, 2,   4 },
        {19,  6,   18,  INF, 3 },
        {16,  4,   7,   16,  INF}
    };
    const int n = static_cast<int>(grafo.size());

    auto matrizRaiz = grafo;
    int cotaRaiz = reducirMatriz(matrizRaiz);

    std::vector<bool> visRaiz(n, false);
    visRaiz[0] = true;

    std::priority_queue<
        NodoTSP,
        std::vector<NodoTSP>,
        std::greater<NodoTSP>
    > cola;
    cola.push({cotaRaiz, 0, 0, std::move(matrizRaiz), {0}, std::move(visRaiz)});

    int mejorCoste = INF;
    std::vector<int> mejorCamino;

    while (!cola.empty()) {
        NodoTSP actual = cola.top();
        cola.pop();

        if (actual.cota >= mejorCoste) break;

        if (actual.nivel == n - 1) {
            if (grafo[actual.ciudad][0] < INF && actual.cota < mejorCoste) {
                mejorCoste = actual.cota;
                mejorCamino = actual.camino;
                mejorCamino.push_back(0);
            }
            continue;
        }

        int u = actual.ciudad;
        for (int v = 0; v < n; ++v) {
            if (actual.visitado[v] || actual.matriz[u][v] >= INF) continue;
            if (actual.nivel + 1 == n - 1 && grafo[v][0] >= INF) continue;

            auto matHijo = actual.matriz;
            for (int k = 0; k < n; ++k) {
                matHijo[u][k] = INF;
                matHijo[k][v] = INF;
            }
            if (actual.nivel + 1 < n - 1) {
                matHijo[v][0] = INF;
            }

            int red = reducirMatriz(matHijo);
            int nuevaCota = actual.cota + actual.matriz[u][v] + red;

            if (nuevaCota < mejorCoste) {
                auto nuevoCamino = actual.camino;
                nuevoCamino.push_back(v);
                auto nuevoVis = actual.visitado;
                nuevoVis[v] = true;

                cola.push({nuevaCota, actual.nivel + 1, v,
                           std::move(matHijo), std::move(nuevoCamino), std::move(nuevoVis)});
            }
        }
    }

    std::cout << "Coste minimo del recorrido: " << mejorCoste << "\n";
    std::cout << "Ruta optima: ";
    for (std::size_t i = 0; i < mejorCamino.size(); ++i) {
        std::cout << mejorCamino[i] << (i + 1 < mejorCamino.size() ? " -> " : "\n");
    }
    return 0;
}
