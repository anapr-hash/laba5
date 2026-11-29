#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <locale.h>

#define MAX_N 20

int generate_random_edges(int edges[MAX_N * MAX_N][2], int n, int probability, int directed) {
    int i, j, e = 0;

    for (i = 0; i < n; i++) {
        if ((rand() % 100 + 1) <= probability) {
            edges[e][0] = i;
            edges[e][1] = i;
            e++;
        }
    }

    if (!directed) {
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if ((rand() % 100 + 1) <= probability) {
                    edges[e][0] = i;
                    edges[e][1] = j;
                    e++;
                }
            }
        }
    }
    else {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (i == j) continue; // петли в 1 блоке
                if ((rand() % 100 + 1) <= probability) {
                    edges[e][0] = i;
                    edges[e][1] = j;
                    e++; // общ кол соз ребер
                }
            }
        }
    }
    return e;
}

void build_incidence_matrix(int inc[MAX_N][MAX_N * MAX_N], int edges[MAX_N * MAX_N][2], int num_edges, int n, int directed) {
    int i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < num_edges; j++)
            inc[i][j] = 0;

    for (j = 0; j < num_edges; j++) {
        int v1 = edges[j][0];
        int v2 = edges[j][1];

        if (v1 == v2) {
            inc[v1][j] = 2;
        }
        else {
            if (!directed) {
                inc[v1][j] = 1;
                inc[v2][j] = 1;
            }
            else {
                inc[v1][j] = -1;
                inc[v2][j] = 1;
            }
        }
    }
}

void print_incidence_matrix(int inc[MAX_N][MAX_N * MAX_N], int edges[MAX_N * MAX_N][2], int num_edges, int n, int directed) {
    int i, j;
    printf("Матрица инцидентности%s:\n\n", directed ? " (ориентированный)" : "");

    printf("     ");
    for (j = 0; j < num_edges; j++)
        printf("e%-2d ", j + 1);
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("v%-2d |", i + 1);
        for (j = 0; j < num_edges; j++)
            printf(" %2d ", inc[i][j]);
        printf("\n");
    }
}

void analyze_graph(int inc[MAX_N][MAX_N * MAX_N], int edges[MAX_N * MAX_N][2], int num_edges, int n, int directed) {
    int i, j, u;
    int isolated[MAX_N], terminal[MAX_N], dominating[MAX_N]; // ном верш
    int n_iso = 0, n_term = 0, n_dom = 0;

    printf("2. Размер графа = %d\n\n", num_edges);

    printf("3. Степени вершин:\n");
    for (i = 0; i < n; i++) {
        int out_deg = 0, in_deg = 0, deg = 0;
        int adj_out[MAX_N] = { 0 };
        int adj_any[MAX_N] = { 0 };

        for (j = 0; j < num_edges; j++) {
            if (inc[i][j] == 0) continue;

            int v1 = edges[j][0];
            int v2 = edges[j][1];

            if (v1 == v2) {
                out_deg += 1;
                in_deg += 1;
                deg += 2;
            }
            else {
                if (!directed) {
                    if (v1 == i) adj_any[v2] = 1;
                    if (v2 == i) adj_any[v1] = 1;
                    deg += 1;
                }
                else {
                    if (v1 == i) {
                        out_deg++;
                        deg++;
                        adj_out[v2] = 1;
                        adj_any[v2] = 1;
                    }
                    if (v2 == i) {
                        in_deg++;
                        deg++;
                        adj_any[v1] = 1;
                    }
                }
            }
        }

        if (!directed) {
            printf("   deg(v%d) = %d\n", i + 1, deg);
        }
        else {
            printf("   v%d: out = %d, in = %d, total = %d\n", i + 1, out_deg, in_deg, deg);
        }

        if (deg == 0)
            isolated[n_iso++] = i + 1;
        else if (deg == 1)
            terminal[n_term++] = i + 1;

        if (n > 1) {
            int is_dom = 1;
            for (u = 0; u < n; u++) {
                if (u == i)continue;

                if (!directed) {
                    if (!adj_any[u]) { is_dom = 0; break; }
                }
                else {
                    if (!adj_out[u]) { is_dom = 0; break; }
                }
            }
            if (is_dom)
                dominating[n_dom++] = i + 1;
        }
    }

    printf("\nРезультаты поиска:\n");

    printf("  Изолированные (deg=0):   ");
    if (n_iso == 0) printf("нет\n");
    else {
        for (i = 0; i < n_iso; i++) printf("v%d ", isolated[i]);
        printf("\n");
    }

    printf("  Концевые (deg=1):        ");
    if (n_term == 0) printf("нет\n");
    else {
        for (i = 0; i < n_term; i++) printf("v%d ", terminal[i]);
        printf("\n");
    }

    if (!directed) {
        printf("  Доминирующие (смежны со всеми):  ");
    }
    else {
        printf("  Доминирующие (дуги во все):      ");
    }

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

    int edges[MAX_N * MAX_N][2];
    int incidence[MAX_N][MAX_N * MAX_N];
    int num_edges;
    int n, probability, directed;

    srand((unsigned)time(NULL));

    printf("ЗАДАНИЕ 2\n\n");

    printf("Введите количество вершин графа (от 1 до %d): ", MAX_N);
    if (scanf_s("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Ошибка ввода.\n");
        return 1;
    }

    printf("Введите вероятность появления ребра (от 0 до 100 %%): ");
    if (scanf_s("%d", &probability) != 1 || probability < 0 || probability > 100) {
        printf("Ошибка ввода.\n");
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

    num_edges = generate_random_edges(edges, n, probability, directed);

    build_incidence_matrix(incidence, edges, num_edges, n, directed);

    printf("\nПорядок графа (количество вершин) = %d\n\n", n);

    printf("1. ");
    print_incidence_matrix(incidence, edges, num_edges, n, directed);

    analyze_graph(incidence, edges, num_edges, n, directed);

    return 0;
}
