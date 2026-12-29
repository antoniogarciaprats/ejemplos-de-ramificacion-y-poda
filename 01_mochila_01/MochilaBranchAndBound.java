import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;

public class MochilaBranchAndBound {

    static class Objeto {
        final int id;
        final int peso;
        final int valor;

        Objeto(int id, int peso, int valor) {
            this.id = id;
            this.peso = peso;
            this.valor = valor;
        }

        double ratio() {
            return (double) valor / peso;
        }
    }

    static class Nodo {
        final int nivel;
        final int peso;
        final int beneficio;
        final double cota;
        final List<Integer> seleccion;

        Nodo(int nivel, int peso, int beneficio, double cota, List<Integer> seleccion) {
            this.nivel = nivel;
            this.peso = peso;
            this.beneficio = beneficio;
            this.cota = cota;
            this.seleccion = seleccion;
        }
    }

    private static double calcularCota(int nivel, int pesoActual, int beneficioActual,
                                       int capacidad, Objeto[] objetos) {
        if (pesoActual > capacidad) {
            return 0.0;
        }
        double cota = beneficioActual;
        int pesoTotal = pesoActual;
        int i = nivel + 1;

        while (i < objetos.length && pesoTotal + objetos[i].peso <= capacidad) {
            pesoTotal += objetos[i].peso;
            cota += objetos[i].valor;
            i++;
        }
        if (i < objetos.length) {
            cota += (capacidad - pesoTotal) * objetos[i].ratio();
        }
        return cota;
    }

    public static void main(String[] args) {
        int capacidad = 10;
        Objeto[] objetos = {
            new Objeto(1, 2, 40),
            new Objeto(2, 3, 50),
            new Objeto(3, 4, 60),
            new Objeto(4, 5, 70)
        };

        Arrays.sort(objetos, Comparator.comparingDouble(Objeto::ratio).reversed());

        PriorityQueue<Nodo> cola = new PriorityQueue<>(
            Comparator.comparingDouble((Nodo n) -> n.cota).reversed()
        );

        double cotaRaiz = calcularCota(-1, 0, 0, capacidad, objetos);
        cola.add(new Nodo(-1, 0, 0, cotaRaiz, new ArrayList<>()));

        int mejorBeneficio = 0;
        List<Integer> mejorSeleccion = new ArrayList<>();

        while (!cola.isEmpty()) {
            Nodo actual = cola.poll();
            if (actual.cota <= mejorBeneficio) {
                break;
            }
            if (actual.nivel == objetos.length - 1) {
                continue;
            }

            int sigNivel = actual.nivel + 1;
            Objeto obj = objetos[sigNivel];

            // Rama izquierda: incluir objeto
            int pesoIzq = actual.peso + obj.peso;
            int benefIzq = actual.beneficio + obj.valor;
            if (pesoIzq <= capacidad) {
                List<Integer> selIzq = new ArrayList<>(actual.seleccion);
                selIzq.add(obj.id);
                if (benefIzq > mejorBeneficio) {
                    mejorBeneficio = benefIzq;
                    mejorSeleccion = selIzq;
                }
                double cotaIzq = calcularCota(sigNivel, pesoIzq, benefIzq, capacidad, objetos);
                if (cotaIzq > mejorBeneficio) {
                    cola.add(new Nodo(sigNivel, pesoIzq, benefIzq, cotaIzq, selIzq));
                }
            }

            // Rama derecha: excluir objeto
            double cotaDer = calcularCota(sigNivel, actual.peso, actual.beneficio, capacidad, objetos);
            if (cotaDer > mejorBeneficio) {
                cola.add(new Nodo(sigNivel, actual.peso, actual.beneficio, cotaDer,
                    new ArrayList<>(actual.seleccion)));
            }
        }

        Collections.sort(mejorSeleccion);
        System.out.println("Beneficio máximo: " + mejorBeneficio);
        System.out.println("Objetos seleccionados (IDs): " + mejorSeleccion);
    }
}
