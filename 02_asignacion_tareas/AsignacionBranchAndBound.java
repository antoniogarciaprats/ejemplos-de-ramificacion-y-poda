import java.util.Arrays;
import java.util.Comparator;
import java.util.PriorityQueue;

public class AsignacionBranchAndBound {

    static class Nodo {
        final int trabajador;
        final int costeReal;
        final int cota;
        final boolean[] tareaUsada;
        final int[] asignacion;

        Nodo(int trabajador, int costeReal, int cota, boolean[] tareaUsada, int[] asignacion) {
            this.trabajador = trabajador;
            this.costeReal = costeReal;
            this.cota = cota;
            this.tareaUsada = tareaUsada;
            this.asignacion = asignacion;
        }
    }

    private static int calcularCota(int[][] costes, int trabActual,
                                    int costeAcum, boolean[] tareaUsada) {
        int n = costes.length;
        int cota = costeAcum;
        for (int i = trabActual + 1; i < n; i++) {
            int minFila = Integer.MAX_VALUE;
            for (int j = 0; j < n; j++) {
                if (!tareaUsada[j] && costes[i][j] < minFila) {
                    minFila = costes[i][j];
                }
            }
            cota += minFila;
        }
        return cota;
    }

    public static void main(String[] args) {
        int[][] costes = {
            {9, 2, 7, 8},
            {6, 4, 3, 7},
            {5, 8, 1, 8},
            {7, 6, 9, 4}
        };
        int n = costes.length;

        PriorityQueue<Nodo> cola = new PriorityQueue<>(Comparator.comparingInt(nodo -> nodo.cota));
        boolean[] usadaInicial = new boolean[n];
        int[] asigInicial = new int[n];
        Arrays.fill(asigInicial, -1);

        int cotaRaiz = calcularCota(costes, -1, 0, usadaInicial);
        cola.add(new Nodo(-1, 0, cotaRaiz, usadaInicial, asigInicial));

        int mejorCoste = Integer.MAX_VALUE;
        int[] mejorAsignacion = new int[n];

        while (!cola.isEmpty()) {
            Nodo actual = cola.poll();
            if (actual.cota >= mejorCoste) {
                break;
            }

            int sigTrab = actual.trabajador + 1;
            for (int tarea = 0; tarea < n; tarea++) {
                if (actual.tareaUsada[tarea]) {
                    continue;
                }

                boolean[] nuevaUsada = Arrays.copyOf(actual.tareaUsada, n);
                nuevaUsada[tarea] = true;

                int[] nuevaAsig = Arrays.copyOf(actual.asignacion, n);
                nuevaAsig[sigTrab] = tarea;

                int nuevoCoste = actual.costeReal + costes[sigTrab][tarea];

                if (sigTrab == n - 1) {
                    if (nuevoCoste < mejorCoste) {
                        mejorCoste = nuevoCoste;
                        mejorAsignacion = nuevaAsig;
                    }
                } else {
                    int nuevaCota = calcularCota(costes, sigTrab, nuevoCoste, nuevaUsada);
                    if (nuevaCota < mejorCoste) {
                        cola.add(new Nodo(sigTrab, nuevoCoste, nuevaCota, nuevaUsada, nuevaAsig));
                    }
                }
            }
        }

        System.out.println("Coste mínimo total: " + mejorCoste);
        for (int i = 0; i < n; i++) {
            System.out.printf("  Trabajador %d -> Tarea %d (coste %d)%n",
                i, mejorAsignacion[i], costes[i][mejorAsignacion[i]]);
        }
    }
}
