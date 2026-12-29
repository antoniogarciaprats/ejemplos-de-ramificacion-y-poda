from __future__ import annotations

import heapq
from dataclasses import dataclass, field


@dataclass(frozen=True)
class Objeto:
    """Representa un elemento candidato para la mochila 0/1."""

    id_obj: int
    peso: int
    valor: int

    @property
    def ratio(self) -> float:
        return self.valor / self.peso


@dataclass(order=True)
class NodoMochila:
    """Nodo del árbol de estados ordenado por cota superior (max-heap simulado)."""

    prioridad: float
    nivel: int = field(compare=False)
    peso: int = field(compare=False)
    beneficio: int = field(compare=False)
    cota: float = field(compare=False)
    seleccion: list[int] = field(default_factory=list, compare=False)


def calcular_cota_superior(
    nivel: int,
    peso_actual: int,
    beneficio_actual: int,
    capacidad: int,
    objetos: list[Objeto],
) -> float:
    """Calcula la cota optimista mediante relajación fraccional."""
    if peso_actual > capacidad:
        return 0.0

    cota = float(beneficio_actual)
    peso_total = peso_actual
    indice = nivel + 1
    total_objetos = len(objetos)

    while indice < total_objetos and peso_total + objetos[indice].peso <= capacidad:
        peso_total += objetos[indice].peso
        cota += objetos[indice].valor
        indice += 1

    if indice < total_objetos:
        cota += (capacidad - peso_total) * objetos[indice].ratio

    return cota


def resolver_mochila_bb(
    capacidad: int, objetos: list[Objeto]
) -> tuple[int, list[int]]:
    """Resuelve el problema de la mochila 0/1 mediante Ramificación y Poda (LC-Search)."""
    ordenados = sorted(objetos, key=lambda obj: obj.ratio, reverse=True)
    total_objetos = len(ordenados)

    cota_raiz = calcular_cota_superior(-1, 0, 0, capacidad, ordenados)
    raiz = NodoMochila(
        prioridad=-cota_raiz,
        nivel=-1,
        peso=0,
        beneficio=0,
        cota=cota_raiz,
        seleccion=[],
    )

    cola: list[NodoMochila] = [raiz]
    mejor_beneficio = 0
    mejor_seleccion: list[int] = []

    while cola:
        actual = heapq.heappop(cola)

        if actual.cota <= mejor_beneficio:
            break

        if actual.nivel == total_objetos - 1:
            continue

        sig_nivel = actual.nivel + 1
        obj = ordenados[sig_nivel]

        # Rama izquierda: incluir el objeto actual
        peso_izq = actual.peso + obj.peso
        benef_izq = actual.beneficio + obj.valor
        if peso_izq <= capacidad:
            sel_izq = [*actual.seleccion, obj.id_obj]
            if benef_izq > mejor_beneficio:
                mejor_beneficio = benef_izq
                mejor_seleccion = sel_izq

            cota_izq = calcular_cota_superior(
                sig_nivel, peso_izq, benef_izq, capacidad, ordenados
            )
            if cota_izq > mejor_beneficio:
                heapq.heappush(
                    cola,
                    NodoMochila(
                        prioridad=-cota_izq,
                        nivel=sig_nivel,
                        peso=peso_izq,
                        beneficio=benef_izq,
                        cota=cota_izq,
                        seleccion=sel_izq,
                    ),
                )

        # Rama derecha: excluir el objeto actual
        cota_der = calcular_cota_superior(
            sig_nivel, actual.peso, actual.beneficio, capacidad, ordenados
        )
        if cota_der > mejor_beneficio:
            heapq.heappush(
                cola,
                NodoMochila(
                    prioridad=-cota_der,
                    nivel=sig_nivel,
                    peso=actual.peso,
                    beneficio=actual.beneficio,
                    cota=cota_der,
                    seleccion=actual.seleccion.copy(),
                ),
            )

    return mejor_beneficio, sorted(mejor_seleccion)


if __name__ == "__main__":
    capacidad_mochila = 10
    catalogo = [
        Objeto(id_obj=1, peso=2, valor=40),
        Objeto(id_obj=2, peso=3, valor=50),
        Objeto(id_obj=3, peso=4, valor=60),
        Objeto(id_obj=4, peso=5, valor=70),
    ]

    beneficio_optimo, elegidos = resolver_mochila_bb(capacidad_mochila, catalogo)
    print(f"Beneficio máximo: {beneficio_optimo}")
    print(f"Objetos seleccionados (IDs): {elegidos}")
