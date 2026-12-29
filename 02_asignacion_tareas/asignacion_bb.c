#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 4

typedef struct {
    int trabajador;
    int coste_real;
    int cota;
    bool tarea_usada[N];
    int asignacion[N];
} NodoAsig;

typedef struct {
    NodoAsig *datos;
    int tam;
    int cap;
} MinHeap;

static void heap_init(MinHeap *h, int cap_inicial) {
    h->datos = (NodoAsig *)malloc((size_t)cap_inicial * sizeof(NodoAsig));
    h->tam = 0;
    h->cap = cap_inicial;
}

static void heap_push(MinHeap *h, NodoAsig nodo) {
    if (h->tam == h->cap) {
        h->cap *= 2;
        h->datos = (NodoAsig *)realloc(h->datos, (size_t)h->cap * sizeof(NodoAsig));
    }
    int i = h->tam++;
    h->datos[i] = nodo;
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (h->datos[padre].cota <= h->datos[i].cota) break;
        NodoAsig tmp = h->datos[padre];
        h->datos[padre] = h->datos[i];
        h->datos[i] = tmp;
        i = padre;
    }
}

static NodoAsig heap_pop(MinHeap *h) {
    NodoAsig cima = h->datos[0];
    h->datos[0] = h->datos[--h->tam];
    int i = 0;
    while (true) {
        int izq = 2 * i + 1;
        int der = 2 * i + 2;
        int menor = i;
        if (izq < h->tam && h->datos[izq].cota < h->datos[menor].cota) menor = izq;
        if (der < h->tam && h->datos[der].cota < h->datos[menor].cota) menor = der;
        if (menor == i) break;
        NodoAsig tmp = h->datos[i];
        h->datos[i] = h->datos[menor];
        h->datos[menor] = tmp;
        i = menor;
    }
    return cima;
}

static int calcular_cota(const int costes[N][N], int trab_actual,
                         int coste_acum, const bool tarea_usada[N]) {
    int cota = coste_acum;
    for (int i = trab_actual + 1; i < N; i++) {
        int min_fila = INT_MAX;
        for (int j = 0; j < N; j++) {
            if (!tarea_usada[j] && costes[i][j] < min_fila) {
                min_fila = costes[i][j];
            }
        }
        cota += min_fila;
    }
    return cota;
}

int main(void) {
    const int costes[N][N] = {
        {9, 2, 7, 8},
        {6, 4, 3, 7},
        {5, 8, 1, 8},
        {7, 6, 9, 4}
    };

    MinHeap cola;
    heap_init(&cola, 32);

    NodoAsig raiz;
    raiz.trabajador = -1;
    raiz.coste_real = 0;
    for (int i = 0; i < N; i++) {
        raiz.tarea_usada[i] = false;
        raiz.asignacion[i] = -1;
    }
    raiz.cota = calcular_cota(costes, -1, 0, raiz.tarea_usada);
    heap_push(&cola, raiz);

    int mejor_coste = INT_MAX;
    int mejor_asignacion[N] = {0};

    while (cola.tam > 0) {
        NodoAsig actual = heap_pop(&cola);
        if (actual.cota >= mejor_coste) break;

        int sig_trab = actual.trabajador + 1;
        for (int tarea = 0; tarea < N; tarea++) {
            if (actual.tarea_usada[tarea]) continue;

            NodoAsig hijo = actual;
            hijo.trabajador = sig_trab;
            hijo.coste_real = actual.coste_real + costes[sig_trab][tarea];
            hijo.tarea_usada[tarea] = true;
            hijo.asignacion[sig_trab] = tarea;

            if (sig_trab == N - 1) {
                if (hijo.coste_real < mejor_coste) {
                    mejor_coste = hijo.coste_real;
                    memcpy(mejor_asignacion, hijo.asignacion, sizeof(mejor_asignacion));
                }
            } else {
                hijo.cota = calcular_cota(costes, sig_trab, hijo.coste_real, hijo.tarea_usada);
                if (hijo.cota < mejor_coste) {
                    heap_push(&cola, hijo);
                }
            }
        }
    }

    printf("Coste minimo total: %d\n", mejor_coste);
    for (int i = 0; i < N; i++) {
        printf("  Trabajador %d -> Tarea %d (coste %d)\n",
               i, mejor_asignacion[i], costes[i][mejor_asignacion[i]]);
    }

    free(cola.datos);
    return 0;
}
