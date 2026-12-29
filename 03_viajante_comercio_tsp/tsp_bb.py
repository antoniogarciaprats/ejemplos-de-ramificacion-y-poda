from __future__ import annotations

import heapq
from dataclasses import dataclass, field

INF = 10**9


@dataclass(order=True)
class NodoTSP:
    """Nodo del árbol de estados para el TSP con matriz reducida."""

    cota: int
    nivel: int = field(compare=False)
    ciudad: int = field(compare=False)
    matriz: list[list[int]] = field(compare=False)
    camino: list[int] = field(compare=False)
    visitado: tuple[bool, ...] = field(compare=False)


def reducir_matriz(matriz: list[list[int]]) -> int:
    """Reduce filas y columnas in-place y devuelve el coste total de reducción."""
    n = len(matriz)
    coste_reduccion = 0

    # Reducción por filas
    for i in range(n):
        min_fila = min(matriz[i])
        if 0 < min_fila < INF:
            coste_reduccion += min_fila
            for j in range(n):
                if matriz[i][j] < INF:
                    matriz[i][j] -= min_fila

    # Reducción por columnas
    for j in range(n):
        min_col = min(matriz[i][j] for i in range(n))
        if 0 < min_col < INF:
            coste_reduccion += min_col
            for i in range(n):
                if matriz[i][j] < INF:
                    matriz[i][j] -= min_col

    return coste_reduccion


def resolver_tsp_bb(costes_originales: list[list[int]]) -> tuple[int, list[int]]:
    """Resuelve el TSP mediante Ramificación y Poda con reducción de matrices."""
    n = len(costes_originales)
    matriz_raiz = [fila.copy() for fila in costes_originales]
    cota_raiz = reducir_matriz(matriz_raiz)

    visitado_raiz = tuple(i == 0 for i in range(n))
    cola: list[NodoTSP] = [
        NodoTSP(
            cota=cota_raiz,
            nivel=0,
            ciudad=0,
            matriz=matriz_raiz,
            camino=[0],
            visitado=visitado_raiz,
        )
    ]

    mejor_coste = INF
    mejor_camino: list[int] = []

    while cola:
        actual = heapq.heappop(cola)
        if actual.cota >= mejor_coste:
            break

        if actual.nivel == n - 1:
            if costes_originales[actual.ciudad][0] < INF and actual.cota < mejor_coste:
                mejor_coste = actual.cota
                mejor_camino = [*actual.camino, 0]
            continue

        u = actual.ciudad
        for v in range(n):
            if actual.visitado[v] or actual.matriz[u][v] >= INF:
                continue

            if actual.nivel + 1 == n - 1 and costes_originales[v][0] >= INF:
                continue

            mat_hijo = [fila.copy() for fila in actual.matriz]
            for k in range(n):
                mat_hijo[u][k] = INF
                mat_hijo[k][v] = INF

            # Evita cerrar subciclos prematuros hacia el origen
            if actual.nivel + 1 < n - 1:
                mat_hijo[v][0] = INF

            coste_red = reducir_matriz(mat_hijo)
            nueva_cota = actual.cota + actual.matriz[u][v] + coste_red

            if nueva_cota < mejor_coste:
                nuevo_visitado = list(actual.visitado)
                nuevo_visitado[v] = True
                heapq.heappush(
                    cola,
                    NodoTSP(
                        cota=nueva_cota,
                        nivel=actual.nivel + 1,
                        ciudad=v,
                        matriz=mat_hijo,
                        camino=[*actual.camino, v],
                        visitado=tuple(nuevo_visitado),
                    ),
                )

    return mejor_coste, mejor_camino


if __name__ == "__main__":
    grafo = [
        [INF, 20, 30, 10, 11],
        [15, INF, 16, 4, 2],
        [3, 5, INF, 2, 4],
        [19, 6, 18, INF, 3],
        [16, 4, 7, 16, INF],
    ]

    coste_minimo, ruta_optima = resolver_tsp_bb(grafo)
    print(f"Coste mínimo del recorrido: {coste_minimo}")
    print("Ruta óptima:", " -> ".join(map(str, ruta_optima)))
