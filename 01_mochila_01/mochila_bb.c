#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBJETOS 32

typedef struct {
    int id;
    int peso;
    int valor;
} Objeto;

typedef struct {
    int nivel;
    int peso;
    int beneficio;
    double cota;
    bool incluido[MAX_OBJETOS];
} Nodo;

typedef struct {
    Nodo *datos;
    int tam;
    int cap;
} MaxHeap;

static int comparar_objetos(const void *a, const void *b) {
    const Objeto *o1 = (const Objeto *)a;
    const Objeto *o2 = (const Objeto *)b;
    double r1 = (double)o1->valor / o1->peso;
    double r2 = (double)o2->valor / o2->peso;
    if (r1 < r2) return 1;
    if (r1 > r2) return -1;
    return 0;
}

static void heap_init(MaxHeap *h, int cap_inicial) {
    h->datos = (Nodo *)malloc((size_t)cap_inicial * sizeof(Nodo));
    h->tam = 0;
    h->cap = cap_inicial;
}

static void heap_push(MaxHeap *h, Nodo nodo) {
    if (h->tam == h->cap) {
        h->cap *= 2;
        h->datos = (Nodo *)realloc(h->datos, (size_t)h->cap * sizeof(Nodo));
    }
    int i = h->tam++;
    h->datos[i] = nodo;
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (h->datos[padre].cota >= h->datos[i].cota) break;
        Nodo tmp = h->datos[padre];
        h->datos[padre] = h->datos[i];
        h->datos[i] = tmp;
        i = padre;
    }
}

static Nodo heap_pop(MaxHeap *h) {
    Nodo cima = h->datos[0];
    h->datos[0] = h->datos[--h->tam];
    int i = 0;
    while (true) {
        int izq = 2 * i + 1;
        int der = 2 * i + 2;
        int mayor = i;
        if (izq < h->tam && h->datos[izq].cota > h->datos[mayor].cota) mayor = izq;
        if (der < h->tam && h->datos[der].cota > h->datos[mayor].cota) mayor = der;
        if (mayor == i) break;
        Nodo tmp = h->datos[i];
        h->datos[i] = h->datos[mayor];
        h->datos[mayor] = tmp;
        i = mayor;
    }
    return cima;
}

static double calcular_cota(int nivel, int peso_act, int benef_act, int cap,
                            const Objeto *objs, int n) {
    if (peso_act > cap) return 0.0;
    double cota = (double)benef_act;
    int peso_tot = peso_act;
    int j = nivel + 1;

    while (j < n && peso_tot + objs[j].peso <= cap) {
        peso_tot += objs[j].peso;
        cota += objs[j].valor;
        j++;
    }
    if (j < n) {
        cota += (double)(cap - peso_tot) * ((double)objs[j].valor / objs[j].peso);
    }
    return cota;
}

int main(void) {
    int capacidad = 10;
    Objeto objetos[] = {
        {1, 2, 40},
        {2, 3, 50},
        {3, 4, 60},
        {4, 5, 70}
    };
    int n = (int)(sizeof(objetos) / sizeof(objetos[0]));

    qsort(objetos, (size_t)n, sizeof(Objeto), comparar_objetos);

    MaxHeap cola;
    heap_init(&cola, 32);

    Nodo raiz;
    memset(&raiz, 0, sizeof(Nodo));
    raiz.nivel = -1;
    raiz.cota = calcular_cota(-1, 0, 0, capacidad, objetos, n);
    heap_push(&cola, raiz);

    int mejor_beneficio = 0;
    bool mejor_sel[MAX_OBJETOS] = {false};

    while (cola.tam > 0) {
        Nodo actual = heap_pop(&cola);
        if (actual.cota <= (double)mejor_beneficio) break;
        if (actual.nivel == n - 1) continue;

        int sig = actual.nivel + 1;

        /* Rama izquierda: incluir objeto */
        Nodo izq = actual;
        izq.nivel = sig;
        izq.peso = actual.peso + objetos[sig].peso;
        izq.beneficio = actual.beneficio + objetos[sig].valor;
        izq.incluido[sig] = true;

        if (izq.peso <= capacidad) {
            if (izq.beneficio > mejor_beneficio) {
                mejor_beneficio = izq.beneficio;
                memcpy(mejor_sel, izq.incluido, sizeof(mejor_sel));
            }
            izq.cota = calcular_cota(sig, izq.peso, izq.beneficio, capacidad, objetos, n);
            if (izq.cota > (double)mejor_beneficio) {
                heap_push(&cola, izq);
            }
        }

        /* Rama derecha: excluir objeto */
        Nodo der = actual;
        der.nivel = sig;
        der.incluido[sig] = false;
        der.cota = calcular_cota(sig, der.peso, der.beneficio, capacidad, objetos, n);
        if (der.cota > (double)mejor_beneficio) {
            heap_push(&cola, der);
        }
    }

    printf("Beneficio maximo: %d\n", mejor_beneficio);
    printf("Objetos seleccionados (IDs): ");
    for (int i = 0; i < n; i++) {
        if (mejor_sel[i]) {
            printf("%d ", objetos[i].id);
        }
    }
    printf("\n");

    free(cola.datos);
    return 0;
}
