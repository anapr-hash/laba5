#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <locale.h>

#define MAX_N 20

void generate_adjacency_matrix(int matrix[MAX_N][MAX_N], int n, int probability, int directed) {
    int i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            matrix[i][j] = 0;

    if (!directed) {
        for (i = 0; i < n; i++) {
            if ((rand() % 100 + 1) <= probability) {
                matrix[i][i] = 2;
            }
        }
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if ((rand() % 100 + 1) <= probability) {
                    matrix[i][j] = 1;
                    matrix[j][i] = 1;
                }
            }
        }
    }
    else {
        for (i = 0; i < n; i++) {
            if ((rand() % 100 + 1) <= probability) {
                matrix[i][i] = 1;
            }
        }
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (i == j) continue;
                if ((rand() % 100 + 1) <= probability) {
                    matrix[i][j] = 1;
                }
            }
        }
    }
}

void print_matrix(int matrix[MAX_N][MAX_N], int n) {
    int i, j;

    printf("\nМатрица смежности графа G:\n\n");
    printf("     ");
    for (j = 0; j < n; j++)
        printf("v%-2d ", j + 1);
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("v%-2d |", i + 1);
        for (j = 0; j < n; j++)
            printf(" %d  ", matrix[i][j]);
        printf("\n");
    }
    printf("\n");
}

int graph_size(int matrix[MAX_N][MAX_N], int n, int directed) {
    int i, j, count = 0;

    if (!directed) {
        for (i = 0; i < n; i++)
            count += matrix[i][i] / 2;
        for (i = 0; i < n; i++)
            for (j = i + 1; j < n; j++)
                count += matrix[i][j];
    }
    else {
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                count += matrix[i][j];
    }

    return count;
}

void analyze_vertices(int matrix[MAX_N][MAX_N], int n, int directed) {
    int i, j;
    int isolated[MAX_N], terminal[MAX_N], dominating[MAX_N];
    int n_iso = 0, n_term = 0, n_dom = 0;

    printf("Степени вершин:\n");

    for (i = 0; i < n; i++) {
        if (!directed) {
            int deg = 0;
            int has_edges = 0;

            for (j = 0; j < n; j++) {
                if (i != j) {
                    deg += matrix[i][j];
                    has_edges += matrix[i][j];
                }
            }
            deg += 2 * matrix[i][i];

            printf("  deg(v%d) = %d\n", i + 1, deg);

            if (has_edges == 0) isolated[n_iso++] = i + 1;
            else if (deg == 1) terminal[n_term++] = i + 1;

            if (n > 1) {
                int is_dom = 1;
                for (j = 0; j < n; j++) {
                    if (j == i) continue;
                    if (matrix[i][j] == 0) { is_dom = 0; break; }
                }
                if (is_dom) dominating[n_dom++] = i + 1;
            }
        }
        else {
            int out_deg = 0, in_deg = 0;
            int has_edges = 0;

            for (j = 0; j < n; j++) {
                if (i != j) {
                    out_deg += matrix[i][j];
                    in_deg += matrix[j][i];
                    has_edges += matrix[i][j] + matrix[j][i];
                }
            }
            out_deg += matrix[i][i];
            in_deg += matrix[i][i];

            printf("  v%d: out = %d, in = %d, total = %d\n",
                i + 1, out_deg, in_deg, out_deg + in_deg);

            if (has_edges == 0) isolated[n_iso++] = i + 1;
            else if (out_deg + in_deg == 1) terminal[n_term++] = i + 1;

            if (n > 1) {
                int is_dom = 1;
                for (j = 0; j < n; j++) {
                    if (j == i) continue;
                    if (matrix[i][j] == 0) { is_dom = 0; break; }
                }
                if (is_dom) dominating[n_dom++] = i + 1;
            }
        }
    }

    printf("\nРезультаты анализа:\n");

    printf("  Изолированные:");
    if (n_iso == 0) printf("нет\n");
    else {
        for (i = 0; i < n_iso; i++) printf("v%d ", isolated[i]);
        printf("\n");
    }

    printf("  Концевые:        ");
    if (n_term == 0) printf("нет\n");
    else {
        for (i = 0; i < n_term; i++) printf("v%d ", terminal[i]);
        printf("\n");
    }

    printf("  Доминирующие:    ");
    if (n_dom == 0) printf("нет\n");
    else {
        for (i = 0; i < n_dom; i++) printf("v%d ", dominating[i]);
        printf("\n");
    }
}

int main(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    int matrix[MAX_N][MAX_N];
    int n, probability, size, directed;

    srand((unsigned)time(NULL));

    printf("Введите количество вершин графа (от 1 до %d): ", MAX_N);
    if (scanf_s("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Ошибка: введите число от 1 до %d.\n", MAX_N);
        return 1;
    }

    printf("Введите вероятность появления ребра (от 0 до 100 %%): ");
    if (scanf_s("%d", &probability) != 1 || probability < 0 || probability > 100) {
        printf("Ошибка: вероятность должна быть от 0 до 100.\n");
        return 1;
    }

    printf("Выберите тип графа:\n");
    printf("  1 - неориентированный\n");
    printf("  2 - ориентированный\n");
    printf("Ваш выбор: ");
    if (scanf_s("%d", &directed) != 1 || (directed != 1 && directed != 2)) {
        printf("Ошибка: введите 1 или 2.\n");
        return 1;
    }
    directed = (directed == 2);

    generate_adjacency_matrix(matrix, n, probability, directed);
    print_matrix(matrix, n);

    printf("Тип графа: %s\n", directed ? "ориентированный" : "неориентированный");
    printf("Порядок графа (количество вершин) = %d\n", n);
    size = graph_size(matrix, n, directed);
    printf("Размер графа (количество %s)   = %d\n\n",
        directed ? "дуг" : "ребер", size);

    analyze_vertices(matrix, n, directed);

    return 0;
}