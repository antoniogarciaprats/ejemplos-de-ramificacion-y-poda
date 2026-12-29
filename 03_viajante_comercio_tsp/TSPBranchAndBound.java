import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;

public class TSPBranchAndBound {

    private static final int INF = 1_000_000_000;

    static class NodoTSP {
        final int cota;
        final int nivel;
        final int ciudad;
        final int[][] matriz;
        final List<Integer> camino;
        final boolean[] visitado;

        NodoTSP(int cota, int nivel, int ciudad, int[][] matriz,
                List<Integer> camino, boolean[] visitado) {
            this.cota = cota;
            this.nivel = nivel;
            this.ciudad = ciudad;
            this.matriz = matriz;
            this.camino = camino;
            this.visitado = visitado;
        }
    }

    private static int[][] copiarMatriz(int[][] origen) {
        int n = origen.length;
        int[][] copia = new int[n][n];
        for (int i = 0; i < n; i++) {
            copia[i] = Arrays.copyOf(origen[i], n);
        }
        return copia;
    }

    private static int reducirMatriz(int[][] m) {
        int n = m.length;
        int reduccion = 0;

        for (int i = 0; i < n; i++) {
            int minFila = INF;
            for (int j = 0; j < n; j++) {
                if (m[i][j] < minFila) {
                    minFila = m[i][j];
                }
            }
            if (minFila > 0 && minFila < INF) {
                reduccion += minFila;
                for (int j = 0; j < n; j++) {
                    if (m[i][j] < INF) {
                        m[i][j] -= minFila;
                    }
                }
            }
        }

        for (int j = 0; j < n; j++) {
            int minCol = INF;
            for (int i = 0; i < n; i++) {
                if (m[i][j] < minCol) {
                    minCol = m[i][j];
                }
            }
            if (minCol > 0 && minCol < INF) {
                reduccion += minCol;
                for (int i = 0; i < n; i++) {
                    if (m[i][j] < INF) {
                        m[i][j] -= minCol;
                    }
                }
            }
        }
        return reduccion;
    }

    public static void main(String[] args) {
        int[][] grafo = {
            {INF, 20,  30,  10,  11},
            {15,  INF, 16,  4,   2 },
            {3,   5,   INF, 2,   4 },
            {19,  6,   18,  INF, 3 },
            {16,  4,   7,   16,  INF}
        };
        int n = grafo.length;

        int[][] matrizRaiz = copiarMatriz(grafo);
        int cotaRaiz = reducirMatriz(matrizRaiz);

        boolean[] visRaiz = new boolean[n];
        visRaiz[0] = true;
        List<Integer> caminoRaiz = new ArrayList<>();
        caminoRaiz.add(0);

        PriorityQueue<NodoTSP> cola = new PriorityQueue<>(Comparator.comparingInt(nodo -> nodo.cota));
        cola.add(new NodoTSP(cotaRaiz, 0, 0, matrizRaiz, caminoRaiz, visRaiz));

        int mejorCoste = INF;
        List<Integer> mejorCamino = new ArrayList<>();

        while (!cola.isEmpty()) {
            NodoTSP actual = cola.poll();
            if (actual.cota >= mejorCoste) {
                break;
            }

            if (actual.nivel == n - 1) {
                if (grafo[actual.ciudad][0] < INF && actual.cota < mejorCoste) {
                    mejorCoste = actual.cota;
                    mejorCamino = new ArrayList<>(actual.camino);
                    mejorCamino.add(0);
                }
                continue;
            }

            int u = actual.ciudad;
            for (int v = 0; v < n; v++) {
                if (actual.visitado[v] || actual.matriz[u][v] >= INF) {
                    continue;
                }
                if (actual.nivel + 1 == n - 1 && grafo[v][0] >= INF) {
                    continue;
                }

                int[][] matHijo = copiarMatriz(actual.matriz);
                for (int k = 0; k < n; k++) {
                    matHijo[u][k] = INF;
                    matHijo[k][v] = INF;
                }
                if (actual.nivel + 1 < n - 1) {
                    matHijo[v][0] = INF;
                }

                int red = reducirMatriz(matHijo);
                int nuevaCota = actual.cota + actual.matriz[u][v] + red;

                if (nuevaCota < mejorCoste) {
                    List<Integer> nuevoCamino = new ArrayList<>(actual.camino);
                    nuevoCamino.add(v);
                    boolean[] nuevoVis = Arrays.copyOf(actual.visitado, n);
                    nuevoVis[v] = true;

                    cola.add(new NodoTSP(nuevaCota, actual.nivel + 1, v,
                        matHijo, nuevoCamino, nuevoVis));
                }
            }
        }

        System.out.println("Coste mínimo del recorrido: " + mejorCoste);
        System.out.print("Ruta óptima: ");
        for (int i = 0; i < mejorCamino.size(); i++) {
            System.out.print(mejorCamino.get(i) + (i + 1 < mejorCamino.size() ? " -> " : "\n"));
        }
    }
}
