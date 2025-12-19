#include <stdio.h>
#include "laba_1.h"
#include "laba_2.h"
#include "laba_3.h"
#include "laba_4.h"

#define MAXV 20
#define INF 1000000000

static int V;              /* реальное количество вершин */
static int g[MAXV][MAXV];  /* матрица из файла */

/* чтение матрицы из файла */
static int read_graph(const char *fname) {
    FILE *f = fopen(fname, "r");
    if (!f) {
        printf("Не удалось открыть файл графа %s\n", fname);
        return 0;
    }
    if (fscanf(f, "%d", &V) != 1 || V <= 0 || V > MAXV) {
        printf("Некорректное число вершин в файле\n");
        fclose(f);
        return 0;
    }
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (fscanf(f, "%d", &g[i][j]) != 1) {
                printf("Ошибка чтения матрицы смежности\n");
                fclose(f);
                return 0;
            }
        }
    }
    fclose(f);
    return 1;
}

static int min_dist(int dist[], int used[]) {
    int min = INF, idx = -1;
    for (int i = 0; i < V; ++i)
        if (!used[i] && dist[i] < min) {
            min = dist[i];
            idx = i;
        }
    return idx;
}

static void dijkstra(int src, int dist[], int parent[]) {
    int used[MAXV] = {0};
    for (int i = 0; i < V; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int it = 0; it < V - 1; ++it) {
        int v = min_dist(dist, used);
        if (v == -1) break;
        used[v] = 1;
        for (int u = 0; u < V; ++u) {
            if (g[v][u] < INF && dist[v] + g[v][u] < dist[u]) {
                dist[u] = dist[v] + g[v][u];
                parent[u] = v;
            }
        }
    }
}

static void bellman_ford(int src, int dist[], int parent[]) {
    for (int i = 0; i < V; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int k = 0; k < V - 1; ++k) {
        for (int u = 0; u < V; ++u) {
            for (int v = 0; v < V; ++v) {
                if (g[u][v] < INF && dist[u] != INF &&
                    dist[u] + g[u][v] < dist[v]) {
                    dist[v] = dist[u] + g[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}

static void print_path(int parent[], int v) {
    if (v == -1) return;
    if (parent[v] != -1) {
        print_path(parent, parent[v]);
    }
    printf("%d ", v + 1);
}

void laba_5(void) {
    char fname[64] = "graph.txt";
    if (!read_graph(fname)) {
        return;
    }

    int src = 0; 
    int dst = 2; 
    int dist1[MAXV], parent1[MAXV];
    int dist2[MAXV], parent2[MAXV];
    dijkstra(src, dist1, parent1);
    printf("Min distance %d->%d = %d\n", src + 1, dst + 1, dist1[dst]);
    printf("Path: ");
    print_path(parent1, dst);
    printf("\n");

    bellman_ford(src, dist2, parent2);
    printf("Min distance %d->%d = %d\n", src + 1, dst + 1, dist2[dst]);
    printf("Path: ");
    print_path(parent2, dst);
    printf("\n");
}

int main(void) {
    int choice;
    do {
        printf("1\n");
        printf("2\n");
        printf("3\n");
        printf("4\n");
        printf("5\n");
        printf("0\n");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }

        switch (choice) {
        case 1: laba_1(); break;
        case 2: laba_2(); break;
        case 3: laba_3(); break;
        case 4: laba_4(); break;
        case 5: laba_5(); break;
        case 0: printf("exit.\n"); break;
        default: printf("incorrect choice.\n");
        }
    } while (choice != 0);

    return 0;
}
