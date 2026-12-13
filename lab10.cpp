#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <queue>

#define SMALL_N 20
#define MAX_WEIGHT 10

void generate_adjacency_matrix(int** matrix, int n, int probability,
    int directed, int weighted) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            matrix[i][j] = 0;

    for (int i = 0; i < n; i++)
        for (int j = directed ? 0 : i + 1; j < n; j++) {
            if (i == j) continue;
            if (rand() % 100 < probability) {
                int w = weighted ? (rand() % MAX_WEIGHT + 1) : 1;
                matrix[i][j] = w;
                if (!directed)
                    matrix[j][i] = w;
            }
        }
}

void print_matrix(int** matrix, int n) {
    printf("\nМатрица смежности графа G:\n\n     ");
    for (int j = 0; j < n; j++) printf("v%-3d", j + 1);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("v%-2d |", i + 1);
        for (int j = 0; j < n; j++) printf("%3d ", matrix[i][j]);
        printf("\n");
    }
    printf("\n");
}

int has_edges(int** matrix, int n, int v) {
    for (int i = 0; i < n; i++)
        if (matrix[v][i] > 0) return 1;
    return 0;
}

int has_any_incoming(int** matrix, int n, int v) {
    for (int i = 0; i < n; i++)
        if (matrix[i][v] > 0) return 1;
    return 0;
}

void Dist_BFS(int** matrix, int n, int start, int* dist, int print) {
    std::queue<int> q;
    for (int i = 0; i < n; i++) dist[i] = -1;

    q.push(start);
    dist[start] = 0;

    if (print) printf("Порядок обхода: ");
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (print) printf("v%d ", v + 1);
        for (int i = 0; i < n; i++)
            if (matrix[v][i] > 0 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + matrix[v][i];
            }
    }

    if (!print) return;

    printf("\n\nРасстояния от вершины v%d:\n", start + 1);
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1) printf("v%d: -1 (недостижима)\n", i + 1);
        else printf("v%d: %d\n", i + 1, dist[i]);
    }
}

void analyze_graph(int** matrix, int n) {
    int ecc[SMALL_N], dist[SMALL_N];
    int radius = -1, diameter = 0, complete = 1;

    printf("\nЭксцентриситеты:\n");
    for (int v = 0; v < n; v++) {
        Dist_BFS(matrix, n, v, dist, 0);
        ecc[v] = 0;
        for (int i = 0; i < n; i++) {
            if (dist[i] == -1) complete = 0;
            else if (dist[i] > ecc[v]) ecc[v] = dist[i];
        }
        printf("e(v%d) = %d\n", v + 1, ecc[v]);

        if (ecc[v] > diameter) diameter = ecc[v];
        if (ecc[v] > 0 && (radius == -1 || ecc[v] < radius)) radius = ecc[v];
    }

    if (radius == -1) {
        printf("В графе нет ребер: радиус и диаметр не определены\n");
        return;
    }
    if (!complete)
        printf("Внимание: не все вершины достижимы друг из друга, "
            "учитываются только достижимые\n");

    printf("Радиус: %d\nДиаметр: %d\n", radius, diameter);

    printf("Центральные вершины: ");
    for (int v = 0; v < n; v++)
        if (ecc[v] == radius) printf("v%d ", v + 1);
    printf("\nПериферийные вершины: ");
    for (int v = 0; v < n; v++)
        if (ecc[v] == diameter) printf("v%d ", v + 1);
    printf("\n");
}

int parse_args(int argc, char* argv[],
    int* n, int* probability, int* directed, int* weighted, int* start,
    int* has_n, int* has_p, int* has_s, int* has_d, int* has_w) {
    *directed = 0;
    *weighted = 1;
    *n = 0;
    *probability = -1;
    *start = 0;
    *has_n = 0;
    *has_p = 0;
    *has_s = 0;
    *has_d = 0;
    *has_w = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-w") == 0) {
            if (i + 1 >= argc) return 0;
            *weighted = atoi(argv[++i]);
            if (*weighted != 0 && *weighted != 1) return 0;
            *has_w = 1;
        }
        else if (strcmp(argv[i], "-d") == 0) {
            if (i + 1 >= argc) return 0;
            *directed = atoi(argv[++i]);
            if (*directed != 0 && *directed != 1) return 0;
            *has_d = 1;
        }
        else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 >= argc)return 0;
            *n = atoi(argv[++i]);
            *has_n = 1;
        }
        else if (strcmp(argv[i], "-p") == 0) {
            if (i + 1 >= argc) return 0;
            *probability = atoi(argv[++i]);
            *has_p = 1;
        }
        else if (strcmp(argv[i], "-s") == 0) {
            if (i + 1 >= argc) return 0;
            *start = atoi(argv[++i]);
            *has_s = 1;
        }
        else {
            printf("Неизвестный параметр: %s\n", argv[i]);
            return 0;
        }
    }
    return 1;
}

void print_usage() {
    printf("Использование: program.exe [-w 0|1] [-d 0|1] [-n N] [-p P] [-s S]\n");
    printf("  -w 0|1  — взвешенный граф (1) или нет (0), по умолчанию 1\n");
    printf("  -d 0|1  — ориентированный граф (1) или нет (0), по умолчанию 0\n");
    printf("  -n N    — количество вершин (1..%d)\n", SMALL_N);
    printf("  -p P    — вероятность ребра в процентах (0..100)\n");
    printf("  -s S    — стартовая вершина (1..N)\n");
    printf("\nЕсли параметры не указаны, программа запросит их интерактивно.\n");
    printf("Пример: program.exe -w 1 -d 1 -n 6 -p 40 -s 2\n");
}

int is_isolated(int** matrix, int n, int v, int directed) {
    if (!has_edges(matrix, n, v)) {
        if (directed && has_any_incoming(matrix, n, v)) return 0;
        return 1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n = 0, start = 0, probability = -1;
    int directed = 0, weighted = 1;
    int has_n = 0, has_p = 0, has_s = 0, has_d = 0, has_w = 0;

    if (argc > 1) {
        if (!parse_args(argc, argv,
            &n, &probability, &directed, &weighted, &start,
            &has_n, &has_p, &has_s, &has_d, &has_w)) {
            print_usage();
            return 1;
        }
    }

    if (!has_w) {
        printf("Тип графа по весам (0 - невзвешенный, 1 - взвешенный): ");
        if (scanf_s("%d", &weighted) != 1 || (weighted != 0 && weighted != 1)) {
            printf("Неверное число\n");
            return 1;
        }
    }
    if (!has_d) {
        printf("Тип графа по ориентации (0 - неориентированный, 1 - ориентированный): ");
        if (scanf_s("%d", &directed) != 1 || (directed != 0 && directed != 1)) {
            printf("Неверное число\n");
            return 1;
        }
    }

    if (!has_n) {
        printf("Введите количество вершин (от 1 до %d): ", SMALL_N);
        if (scanf_s("%d", &n) != 1 || n < 1 || n > SMALL_N) {
            printf("Неверное число\n");
            return 1;
        }
    }
    if (n < 1 || n > SMALL_N) {
        printf("Неверное количество вершин\n");
        return 1;
    }

    if (!has_p) {
        printf("Введите вероятность появления ребра (от 0 до 100 %%): ");
        if (scanf_s("%d", &probability) != 1 || probability < 0 || probability > 100) {
            printf("Неверное число\n");
            return 1;
        }
    }
    if (probability < 0 || probability > 100) {
        printf("Неверная вероятность\n");
        return 1;
    }

    int** matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        matrix[i] = (int*)calloc(n, sizeof(int));

    printf("\n%s %s граф\n",
        directed ? "Ориентированный" : "Неориентированный",
        weighted ? "взвешенный" : "невзвешенный");

    generate_adjacency_matrix(matrix, n, probability, directed, weighted);
    print_matrix(matrix, n);

    int start_ok = 0;

    if (has_s) {
        if (start < 1 || start > n) {
            printf("\n[ОШИБКА] Неверная стартовая вершина: v%d (допустимо 1..%d)\n", start, n);
            printf("Выполнение программы прервано.\n");
            for (int i = 0; i < n; i++) free(matrix[i]);
            free(matrix);
            return 1;
        }
        else if (is_isolated(matrix, n, start - 1, directed)) {
            printf("\n[ОШИБКА] Вершина v%d изолирована (нет рёбер).\n", start);
            printf("Выполнение программы прервано.\n");
            for (int i = 0; i < n; i++) free(matrix[i]);
            free(matrix);
            return 1;
        }
        else {
            start_ok = 1;
        }
    }

    while (!start_ok) {
        printf("Введите вершину для отсчета (1..%d): ", n);
        if (scanf_s("%d", &start) != 1 || start < 1 || start > n) {
            printf("Неверное число. Повторите ввод.\n");
            while (getchar() != '\n');
            continue;
        }
        if (is_isolated(matrix, n, start - 1, directed)) {
            printf("Ошибка: вершина v%d изолирована (нет рёбер). "
                "Выберите другую вершину.\n", start);
            continue;
        }
        start_ok = 1;
    }

    int dist[SMALL_N];
    Dist_BFS(matrix, n, start - 1, dist, 1);
    analyze_graph(matrix, n);

    for (int i = 0; i < n; i++) free(matrix[i]); free(matrix);
    return 0;
}