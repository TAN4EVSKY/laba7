#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_VERTICES 10

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    Node* adj_list[MAX_VERTICES];
    int n;
} Graph;

void init_graph(Graph* g, int n);
void generate_adjacency_matrix(Graph* g);
void print_adjacency_matrix(Graph* g);
void matrix_to_adjacency_list(Graph* g);
void print_adjacency_list(Graph* g);
void free_adjacency_list(Graph* g);

void dfs_matrix_recursive(Graph* g, int start_vertex);
void dfs_matrix_iterative(Graph* g, int start_vertex);
void dfs_adj_list_iterative(Graph* g, int start_vertex);

void dfs_matrix_recursive_util(Graph* g, int v, int visited[]);
void push(int stack[], int* top, int value);
int pop(int stack[], int* top);
int is_empty(int top);
int get_start_vertex(Graph* g);

int main() {
    setlocale(LC_ALL, "Russian");
    printf("==================================================\n");
    printf("           ОБХОД ГРАФА В ГЛУБИНУ\n");
    printf("==================================================\n");

    srand(time(NULL));
    Graph g;
    int n = 6;

    init_graph(&g, n);

    printf("\n1. ГЕНЕРАЦИЯ МАТРИЦЫ СМЕЖНОСТИ\n");
    generate_adjacency_matrix(&g);
    print_adjacency_matrix(&g);

    matrix_to_adjacency_list(&g);
    print_adjacency_list(&g);

    int start_vertex = get_start_vertex(&g);

    printf("\n2. ОБХОД В ГЛУБИНУ (матрица, рекурсивный)\n");
    dfs_matrix_recursive(&g, start_vertex);

    printf("\n3. ОБХОД В ГЛУБИНУ (список смежности, нерекурсивный)\n");
    dfs_adj_list_iterative(&g, start_vertex);

    printf("\n4. ОБХОД В ГЛУБИНУ (матрица, нерекурсивный)\n");
    dfs_matrix_iterative(&g, start_vertex);

    free_adjacency_list(&g);

    return 0;
}

int get_start_vertex(Graph* g) {
    int start_vertex;
    int valid_input = 0;

    while (!valid_input) {
        printf("\nВведите вершину начала обхода: ", g->n - 1);

        if (scanf("%d", &start_vertex) == 1) {
            if (start_vertex >= 0 && start_vertex < g->n) {
                valid_input = 1;
            }
            else {
                printf("Ошибка: вершина должна быть в диапазоне от 0 до %d!\n", g->n - 1);
            }
        }
        else {
            printf("Ошибка: введите целое число!\n");
            while (getchar() != '\n');
        }
    }

    return start_vertex;
}

void init_graph(Graph* g, int n) {
    g->n = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            g->adj_matrix[i][j] = 0;
        }
        g->adj_list[i] = NULL;
    }
}

void generate_adjacency_matrix(Graph* g) {
    for (int i = 0; i < g->n; i++) {
        for (int j = i + 1; j < g->n; j++) {
            if (rand() % 100 < 30) {
                g->adj_matrix[i][j] = 1;
                g->adj_matrix[j][i] = 1;
            }
        }
    }
}

void print_adjacency_matrix(Graph* g) {
    printf("Матрица смежности:\n    ");

    for (int i = 0; i < g->n; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < g->n; i++) {
        printf("%2d: ", i);
        for (int j = 0; j < g->n; j++) {
            printf("%2d ", g->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

void matrix_to_adjacency_list(Graph* g) {
    free_adjacency_list(g);

    for (int i = 0; i < g->n; i++) {
        Node** current = &(g->adj_list[i]);

        for (int j = 0; j < g->n; j++) {
            if (g->adj_matrix[i][j] == 1) {
                Node* new_node = (Node*)malloc(sizeof(Node));
                new_node->vertex = j;
                new_node->next = NULL;

                if (*current == NULL) {
                    *current = new_node;
                }
                else {
                    Node* temp = *current;
                    while (temp->next != NULL) {
                        temp = temp->next;
                    }
                    temp->next = new_node;
                }
            }
        }
    }
}

void print_adjacency_list(Graph* g) {
    printf("\nСписок смежности:\n");
    for (int i = 0; i < g->n; i++) {
        printf("Вершина %d: ", i);
        Node* current = g->adj_list[i];
        while (current != NULL) {
            printf("%d ", current->vertex);
            current = current->next;
        }
        printf("\n");
    }
}

void free_adjacency_list(Graph* g) {
    for (int i = 0; i < g->n; i++) {
        Node* current = g->adj_list[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
        g->adj_list[i] = NULL;
    }
}

void dfs_matrix_recursive(Graph* g, int start_vertex) {
    int visited[MAX_VERTICES] = { 0 };
    printf("Порядок обхода из вершины %d: ", start_vertex);
    dfs_matrix_recursive_util(g, start_vertex, visited);
    printf("\n");

    int visited_count = 0;
    for (int i = 0; i < g->n; i++) {
        if (visited[i]) visited_count++;
    }

    if (visited_count == g->n) {
        printf("Граф связный - посещены все вершины\n");
    }
    else {
        printf("Граф несвязный - посещено %d из %d вершин\n", visited_count, g->n);
    }
}

void dfs_matrix_recursive_util(Graph* g, int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);

    for (int i = 0; i < g->n; i++) {
        if (g->adj_matrix[v][i] == 1 && !visited[i]) {
            dfs_matrix_recursive_util(g, i, visited);
        }
    }
}

void dfs_matrix_iterative(Graph* g, int start_vertex) {
    int visited[MAX_VERTICES] = { 0 };
    int stack[MAX_VERTICES];
    int top = -1;

    printf("Порядок обхода из вершины %d: ", start_vertex);

    push(stack, &top, start_vertex);

    while (!is_empty(top)) {
        int v = pop(stack, &top);

        if (!visited[v]) {
            visited[v] = 1;
            printf("%d ", v);

            for (int i = g->n - 1; i >= 0; i--) {
                if (g->adj_matrix[v][i] == 1 && !visited[i]) {
                    push(stack, &top, i);
                }
            }
        }
    }
    printf("\n");
}

void dfs_adj_list_iterative(Graph* g, int start_vertex) {
    int visited[MAX_VERTICES] = { 0 };
    int stack[MAX_VERTICES];
    int top = -1;

    printf("Порядок обхода из вершины %d: ", start_vertex);

    push(stack, &top, start_vertex);

    while (!is_empty(top)) {
        int v = pop(stack, &top);

        if (!visited[v]) {
            visited[v] = 1;
            printf("%d ", v);

            Node* current = g->adj_list[v];
            int temp_stack[MAX_VERTICES];
            int temp_top = -1;

            while (current != NULL) {
                if (!visited[current->vertex]) {
                    push(temp_stack, &temp_top, current->vertex);
                }
                current = current->next;
            }

            while (!is_empty(temp_top)) {
                int neighbor = pop(temp_stack, &temp_top);
                push(stack, &top, neighbor);
            }
        }
    }
    printf("\n");
}

void push(int stack[], int* top, int value) {
    if (*top < MAX_VERTICES - 1) {
        stack[++(*top)] = value;
    }
}

int pop(int stack[], int* top) {
    if (*top >= 0) {
        return stack[(*top)--];
    }
    return -1;
}

int is_empty(int top) {
    return top == -1;
}
