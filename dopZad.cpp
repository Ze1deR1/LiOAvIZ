#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <queue>
#include <climits>

#ifdef _WIN32
#include <windows.h>
#endif

//Создание / освобождение матрицы
int** create_matrix(int n) {
    if (n <= 0) return NULL;
    int** matrix = (int**)malloc((size_t)n * sizeof(int*));
    if (!matrix) return NULL;
    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc((size_t)n * sizeof(int));
        if (!matrix[i]) {
            for (int k = 0; k < i; k++) free(matrix[k]);
            free(matrix);
            return NULL;
        }
        memset(matrix[i], 0, (size_t)n * sizeof(int));
    }
    return matrix;
}

void free_matrix(int** matrix, int n) {
    if (matrix != NULL) {
        for (int i = 0; i < n; i++) free(matrix[i]);
        free(matrix);
    }
}

// Генерация графа
void generate_graph(int** matrix, int n, int is_directed, int is_weighted) {
    if (is_directed == 0) {
        for (int i = 0; i < n; i++) {
            matrix[i][i] = 0;
            for (int j = i + 1; j < n; j++) {
                int val = 0;
                if (rand() % 2 == 1) {
                    val = (is_weighted == 1) ? (1 + rand() % 5) : 1;
                }
                matrix[i][j] = val;
                matrix[j][i] = val;
            }
        }
    }
    else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    matrix[i][j] = 0;
                }
                else if (rand() % 2 == 1) {
                    matrix[i][j] = (is_weighted == 1) ? (1 + rand() % 5) : 1;
                }
                else {
                    matrix[i][j] = 0;
                }
            }
        }
    }
}

//   Печать матрицы смежности
void print_matrix(int** matrix, int n, int is_directed, int is_weighted) {
    printf("\nAdjacency matrix G (%s, %s):\n    ",
        is_directed ? "directed" : "undirected",
        is_weighted ? "weighted" : "unweighted");

    for (int j = 0; j < n; j++) printf("%3d", j + 1);
    printf("\n----");
    for (int j = 0; j < n; j++) printf("---");
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d|", i + 1);
        for (int j = 0; j < n; j++) {
            printf("%3d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

//BFSD по ЛР10
void reset_dist(int* DIST, int n, int start_v) {
    for (int i = 0; i < n; i++) DIST[i] = -1;
    DIST[start_v] = 0;
}

void print_dist(int* DIST, int n, int start_v) {
    printf("\nDistances from vertex %d:\n", start_v + 1);
    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1) {
            printf("  To vertex %2d: no path (-1)\n", i + 1);
        }
        else {
            printf("  To vertex %2d: %d\n", i + 1, DIST[i]);
        }
    }
    printf("\n");
}

void along_the_width(int start_v, int n, int** matrix, int* DIST) {
    std::queue<int> q;
    q.push(start_v);
    DIST[start_v] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int i = 0; i < n; i++) {
            if (matrix[v][i] > 0 && DIST[i] == -1) {
                DIST[i] = DIST[v] + matrix[v][i];
                q.push(i);
            }
        }
    }
}

//Матрица всех кратчайших расстояний
void all_pairs_distances(int n, int** matrix, int** dist_matrix) {
    for (int i = 0; i < n; i++) {
        reset_dist(dist_matrix[i], n, i);
        along_the_width(i, n, matrix, dist_matrix[i]);
    }
}

void print_dist_matrix(int** dist_matrix, int n) {
    printf("\nDistance matrix:\n    ");
    for (int j = 0; j < n; j++) printf("%3d", j + 1);
    printf("\n----");
    for (int j = 0; j < n; j++) printf("---");
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d|", i + 1);
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] == -1) {
                printf("  -");
            }
            else {
                printf("%3d", dist_matrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Анализ
void analyze_graph(int** dist_matrix, int n) {
    int* ecc = (int*)malloc((size_t)n * sizeof(int));
    if (!ecc) return;

    // Эксцентриситет
    for (int i = 0; i < n; i++) {
        ecc[i] = 0;
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] != -1 && dist_matrix[i][j] > ecc[i]) {
                ecc[i] = dist_matrix[i][j];
            }
        }
    }

    printf("Vertex eccentricities:\n");
    for (int i = 0; i < n; i++) {
        int unreachable_from_i = 0;
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] == -1) { unreachable_from_i = 1; break; }
        }
        if (unreachable_from_i) {
            printf("  Vertex %2d: infinity (unreachable vertices exist)\n", i + 1);
        }
        else {
            printf("  Vertex %2d: %d\n", i + 1, ecc[i]);
        }
    }

    int diameter = 0;
    int radius = -1;
    for (int i = 0; i < n; i++) {
        int unreachable_from_i = 0;
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] == -1) { unreachable_from_i = 1; break; }
        }
        if (unreachable_from_i) continue; 

        if (ecc[i] > diameter) diameter = ecc[i];
        if (radius == -1 || ecc[i] < radius) radius = ecc[i];
    }

    if (radius == -1) {
        printf("\nGraph has no valid radius/diameter (all vertices have unreachable ones).\n\n");
        free(ecc);
        return;
    }

    printf("\nGraph radius r(G): %d\n", radius);
    printf("Graph diameter D(G): %d\n", diameter);

    printf("Central vertices: ");
    for (int i = 0; i < n; i++) {
        int unreachable_from_i = 0;
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] == -1) { unreachable_from_i = 1; break; }
        }
        if (!unreachable_from_i && ecc[i] == radius) printf("%d ", i + 1);
    }
    printf("\n");

    printf("Peripheral vertices: ");
    for (int i = 0; i < n; i++) {
        int unreachable_from_i = 0;
        for (int j = 0; j < n; j++) {
            if (dist_matrix[i][j] == -1) { unreachable_from_i = 1; break; }
        }
        if (!unreachable_from_i && ecc[i] == diameter) printf("%d ", i + 1);
    }
    printf("\n\n");

    free(ecc);
}

//
int read_int(const char* prompt, int default_val) {
    char buf[256];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return default_val;
    int val;
    if (sscanf(buf, "%d", &val) == 1) return val;
    return default_val;
}

//Обработка одного графа
void process_graph(int n, int is_directed, int is_weighted, const char* title) {
    printf("  %s\n", title);

    int** matrix = create_matrix(n);
    if (!matrix) {
        printf("Memory allocation error for adjacency matrix!\n");
        return;
    }

    generate_graph(matrix, n, is_directed, is_weighted);
    print_matrix(matrix, n, is_directed, is_weighted);

    printf("Computing distances from each vertex (BFSD):\n");
    int* DIST = (int*)malloc((size_t)n * sizeof(int));
    if (DIST) {
        for (int i = 0; i < n; i++) {
            reset_dist(DIST, n, i);
            along_the_width(i, n, matrix, DIST);
            print_dist(DIST, n, i);
        }
        free(DIST);
    }

    printf("All-pairs shortest distance matrix:\n");
    int** dist_matrix = create_matrix(n);
    if (dist_matrix) {
        all_pairs_distances(n, matrix, dist_matrix);
        print_dist_matrix(dist_matrix, n);

        printf("Graph characteristics analysis:\n");
        analyze_graph(dist_matrix, n);

        free_matrix(dist_matrix, n);
    }

    free_matrix(matrix, n);
}

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    int is_weighted = 1;
    int is_directed = 0;
    int directed_set = 0;
    int weighted_set = 0;

    //-h
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Avaliable parameters:\n");
            printf("  -h, --help    help message\n");
            printf("  -w [0|1]      Set graph weighting (0 - no, 1 - yes)\n");
            printf("  -d [0|1]      Set graph orientation (0 - no, 1 - yes)\n\n");

            return 0;  // Завершаем программу после вывода справки
        }

        // параметры
        if (strcmp(argv[i], "-w") == 0 && i + 1 < argc) {
            is_weighted = (atoi(argv[i + 1]) != 0) ? 1 : 0;
            weighted_set = 1;
            i++;
        }
        else if (strcmp(argv[i], "-d") == 0 && i + 1 < argc) {
            is_directed = (atoi(argv[i + 1]) != 0) ? 1 : 0;
            directed_set = 1;
            i++;
        }
    }

    int n = read_int("Enter the number of graph vertices (default 6) : ", 6);
    if (n < 1) n = 6;

    // Спрашиваем про взвешенность, если не задано в командной строке
    if (!weighted_set) {
        int temp_w = read_int("Is the graph weighted? (1 - yes, 0 - no): ", is_weighted);
        is_weighted = (temp_w != 0) ? 1 : 0;
    }

    // Спрашиваем про ориентированность, если не задано в командной строке
    if (!directed_set) {
        int temp_d = read_int("Is the graph directed? (1 - yes, 0 - no): ", is_directed);
        is_directed = (temp_d != 0) ? 1 : 0;
    }

    printf("\nNumber of vertices: %d\n", n);
    printf("Weighted: %s\n", is_weighted ? "yes" : "no");
    printf("Directed: %s\n", is_directed ? "yes" : "no");

    // Строим граф выбранного типа
    if (is_directed) {
        process_graph(n, 1, is_weighted, "DIRECTED GRAPH");
    }
    else {
        process_graph(n, 0, is_weighted, "UNDIRECTED GRAPH");
    }

    return 0;
}
