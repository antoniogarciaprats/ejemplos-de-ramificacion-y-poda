#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 5
#define INF 1000000000

typedef struct {
    int cota;
    int nivel;
    int ciudad;
    int matriz[N][N];
    int camino[N];
    bool visitado[N];
} NodoTSP;

typedef struct {
    NodoTSP **datos;
    int tam;
    int cap;
} MinHeapTSP;

static void heap_init(MinHeapTSP *h, int cap_inicial) {
    h->datos = (NodoTSP **)malloc((size_t)cap_inicial * sizeof(NodoTSP *));
    h->tam = 0;
    h->cap = cap_inicial;
}

static void heap_push(MinHeapTSP *h, NodoTSP *nodo) {
    if (h->tam == h->cap) {
        h->cap *= 2;
        h->datos = (NodoTSP **)realloc(h->datos, (size_t)h->cap * sizeof(NodoTSP *));
    }
    int i = h->tam++;
    h->datos[i] = nodo;
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (h->datos[padre]->cota <= h->datos[i]->cota) break;
        NodoTSP *tmp = h->datos[padre];
        h->datos[padre] = h->datos[i];
        h->datos[i] = tmp;
        i = padre;
    }
}

static NodoTSP *heap_pop(MinHeapTSP *h) {
    NodoTSP *cima = h->datos[0];
    h->datos[0] = h->datos[--h->tam];
    int i = 0;
    while (true) {
        int izq = 2 * i + 1;
        int der = 2 * i + 2;
        int menor = i;
        if (izq < h->tam && h->datos[izq]->cota < h->datos[menor]->cota) menor = izq;
        if (der < h->tam && h->datos[der]->cota < h->datos[menor]->cota) menor = der;
        if (menor == i) break;
        NodoTSP *tmp = h->datos[i];
        h->datos[i] = h->datos[menor];
        h->datos[menor] = tmp;
        i = menor;
    }
    return cima;
}

static int reducir_matriz(int m[N][N]) {
    int reduccion = 0;

    for (int i = 0; i < N; i++) {
        int min_f = INF;
        for (int j = 0; j < N; j++) {
            if (m[i][j] < min_f) min_f = m[i][j];
        }
        if (min_f > 0 && min_f < INF) {
            reduccion += min_f;
            for (int j = 0; j < N; j++) {
                if (m[i][j] < INF) m[i][j] -= min_f;
            }
        }
    }

    for (int j = 0; j < N; j++) {
        int min_c = INF;
        for (int i = 0; i < N; i++) {
            if (m[i][j] < min_c) min_c = m[i][j];
        }
        if (min_c > 0 && min_c < INF) {
            reduccion += min_c;
            for (int i = 0; i < N; i++) {
                if (m[i][j] < INF) m[i][j] -= min_c;
            }
        }
    }

    return reduccion;
}

int main(void) {
    const int grafo[N][N] = {
        {INF, 20,  30,  10,  11},
        {15,  INF, 16,  4,   2 },
        {3,   5,   INF, 2,   4 },
        {19,  6,   18,  INF, 3 },
        {16,  4,   7,   16,  INF}
    };

    MinHeapTSP cola;
    heap_init(&cola, 32);

    NodoTSP *raiz = (NodoTSP *)calloc(1, sizeof(NodoTSP));
    memcpy(raiz->matriz, grafo, sizeof(grafo));
    raiz->cota = reducir_matriz(raiz->matriz);
    raiz->nivel = 0;
    raiz->ciudad = 0;
    raiz->camino[0] = 0;
    raiz->visitado[0] = true;
    heap_push(&cola, raiz);

    int mejor_coste = INF;
    int mejor_camino[N + 1] = {0};

    while (cola.tam > 0) {
        NodoTSP *actual = heap_pop(&cola);
        if (actual->cota >= mejor_coste) {
            free(actual);
            break;
        }

        if (actual->nivel == N - 1) {
            if (grafo[actual->ciudad][0] < INF && actual->cota < mejor_coste) {
                mejor_coste = actual->cota;
                memcpy(mejor_camino, actual->camino, N * sizeof(int));
                mejor_camino[N] = 0;
            }
            free(actual);
            continue;
        }

        int u = actual->ciudad;
        for (int v = 0; v < N; v++) {
            if (actual->visitado[v] || actual->matriz[u][v] >= INF) continue;
            if (actual->nivel + 1 == N - 1 && grafo[v][0] >= INF) continue;

            NodoTSP *hijo = (NodoTSP *)malloc(sizeof(NodoTSP));
            memcpy(hijo, actual, sizeof(NodoTSP));
            hijo->nivel = actual->nivel + 1;
            hijo->ciudad = v;
            hijo->camino[hijo->nivel] = v;
            hijo->visitado[v] = true;

            for (int k = 0; k < N; k++) {
                hijo->matriz[u][k] = INF;
                hijo->matriz[k][v] = INF;
            }
            if (hijo->nivel < N - 1) {
                hijo->matriz[v][0] = INF;
            }

            int red = reducir_matriz(hijo->matriz);
            hijo->cota = actual->cota + actual->matriz[u][v] + red;

            if (hijo->cota < mejor_coste) {
                heap_push(&cola, hijo);
            } else {
                free(hijo);
            }
        }
        free(actual);
    }

    while (cola.tam > 0) {
        free(heap_pop(&cola));
    }
    free(cola.datos);

    printf("Coste minimo del recorrido: %d\n", mejor_coste);
    printf("Ruta optima: ");
    for (int i = 0; i <= N; i++) {
        printf("%d%s", mejor_camino[i], (i < N) ? " -> " : "\n");
    }
    return 0;
}
