from __future__ import annotations

import heapq
import math
from dataclasses import dataclass, field


@dataclass(order=True)
class NodoAsignacion:
    """Nodo del árbol de estados ordenado por cota inferior (min-heap)."""

    cota: int
    trabajador: int = field(compare=False)
    coste_real: int = field(compare=False)
    tarea_usada: tuple[bool, ...] = field(compare=False)
    asignacion: tuple[int, ...] = field(compare=False)


def calcular_cota_inferior(
    costes: list[list[int]],
    trabajador_actual: int,
    coste_acumulado: int,
    tarea_usada: tuple[bool, ...],
) -> int:
    """Suma el coste acumulado más el mínimo disponible para cada trabajador restante."""
    n = len(costes)
    cota = coste_acumulado
    for trabajador in range(trabajador_actual + 1, n):
        min_fila = min(
            costes[trabajador][tarea]
            for tarea in range(n)
            if not tarea_usada[tarea]
        )
        cota += min_fila
    return cota


def resolver_asignacion_bb(costes: list[list[int]]) -> tuple[int, tuple[int, ...]]:
    """Resuelve el Problema de Asignación de Tareas mediante Ramificación y Poda."""
    n = len(costes)
    usada_inicial = (False,) * n
    asig_inicial = (-1,) * n
    cota_raiz = calcular_cota_inferior(costes, -1, 0, usada_inicial)

    cola: list[NodoAsignacion] = [
        NodoAsignacion(
            cota=cota_raiz,
            trabajador=-1,
            coste_real=0,
            tarea_usada=usada_inicial,
            asignacion=asig_inicial,
        )
    ]

    mejor_coste: float = math.inf
    mejor_asignacion: tuple[int, ...] = ()

    while cola:
        actual = heapq.heappop(cola)
        if actual.cota >= mejor_coste:
            break

        sig_trabajador = actual.trabajador + 1
        for tarea in range(n):
            if actual.tarea_usada[tarea]:
                continue

            nuevo_coste = actual.coste_real + costes[sig_trabajador][tarea]
            nueva_usada = list(actual.tarea_usada)
            nueva_usada[tarea] = True
            nueva_usada_tupla = tuple(nueva_usada)

            nueva_asig = list(actual.asignacion)
            nueva_asig[sig_trabajador] = tarea
            nueva_asig_tupla = tuple(nueva_asig)

            if sig_trabajador == n - 1:
                if nuevo_coste < mejor_coste:
                    mejor_coste = nuevo_coste
                    mejor_asignacion = nueva_asig_tupla
            else:
                nueva_cota = calcular_cota_inferior(
                    costes, sig_trabajador, nuevo_coste, nueva_usada_tupla
                )
                if nueva_cota < mejor_coste:
                    heapq.heappush(
                        cola,
                        NodoAsignacion(
                            cota=nueva_cota,
                            trabajador=sig_trabajador,
                            coste_real=nuevo_coste,
                            tarea_usada=nueva_usada_tupla,
                            asignacion=nueva_asig_tupla,
                        ),
                    )

    return int(mejor_coste), mejor_asignacion


if __name__ == "__main__":
    matriz_costes = [
        [9, 2, 7, 8],
        [6, 4, 3, 7],
        [5, 8, 1, 8],
        [7, 6, 9, 4],
    ]

    coste_optimo, asignacion_optima = resolver_asignacion_bb(matriz_costes)
    print(f"Coste mínimo total: {coste_optimo}")
    for trabajador, tarea in enumerate(asignacion_optima):
        print(
            f"  Trabajador {trabajador} -> Tarea {tarea} "
            f"(coste {matriz_costes[trabajador][tarea]})"
        )
