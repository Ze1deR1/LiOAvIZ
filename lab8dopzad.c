#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>
#include <chrono>

using namespace std;

#define MAX 100

volatile int result = 0;

// собственная очередь(лаб. №3)
struct node
{
    int inf;            
    struct node* next;  
};

struct node* head = NULL, * last = NULL;
int dlinna = 0;

void initQueue(void) {
    head = NULL;
    last = NULL;
    dlinna = 0;
}

bool queueEmpty(void) {
    return head == NULL;
}

void push(int value) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (!p) { printf("Memory allocation error\n"); exit(1); }
    p->inf = value;
    p->next = NULL;

    if (!head) {
        head = last = p;
    }
    else {
        last->next = p;
        last = p;
    }
    dlinna++;
}

int pop(void) {
    struct node* t = head;
    int value = t->inf;
    head = head->next;
    if (!head) last = NULL;
    free(t);
    dlinna--;
    return value;
}

// освобождение памяти очереди
void freeQueue(void) {
    while (head) {
        struct node* t = head;
        head = head->next;
        free(t);
    }
    last = NULL;
    dlinna = 0;
}

int** createMatrix(int n) {
    int** a = (int**)malloc(n * sizeof(int*));
    if (!a) { printf("Memory allocation error\n"); exit(1); }
    for (int i = 0; i < n; i++) {
        a[i] = (int*)calloc(n, sizeof(int));  
        if (!a[i]) { printf("Memory allocation error\n"); exit(1); }
    }
    return a;
}

// освобождение матрицы
void freeMatrix(int** a, int n) {
    if (!a) return;
    for (int i = 0; i < n; i++) free(a[i]);
    free(a);
}

void generateMatrix(int** a, int n, int p) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((rand() % 100) < p) {
                a[i][j] = 1;
                a[j][i] = 1;
            }
        }
    }
}

void printMatrix(int** a, int n) {
    printf("\nAdjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
}

// списки смежности
struct Node {
    int vertex;
    Node* next;
};

Node** createLists(int** a, int n) {
    Node** list = (Node**)malloc(n * sizeof(Node*));
    if (!list) { printf("Memory allocation error\n"); exit(1); }

    for (int i = 0; i < n; i++) {
        list[i] = NULL;
        for (int j = n - 1; j >= 0; j--) {
            if (a[i][j] == 1) {
                Node* temp = new Node;
                temp->vertex = j;
                temp->next = list[i];
                list[i] = temp;
            }
        }
    }
    return list;
}

void printLists(Node** list, int n) {
    printf("\nAdjacency lists:\n");
    for (int i = 0; i < n; i++) {
        printf("%d -> ", i + 1);
        Node* temp = list[i];
        while (temp != NULL) {
            printf("%d ", temp->vertex + 1);
            temp = temp->next;
        }
        printf("\n");
    }
}

// освобождение списков
void deleteLists(Node** list, int n) {
    if (!list) return;
    for (int i = 0; i < n; i++) {
        Node* temp = list[i];
        while (temp != NULL) {
            Node* next = temp->next;
            delete temp;
            temp = next;
        }
    }
    free(list);
}

// BFS по матрице со стандартной очередью
int bfsMatrix(int** a, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    queue<int> q;

    visited[start] = true;
    q.push(start);

    int count = 0;
    if (show) printf("\nBFS (matrix + std::queue): ");

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        count++;
        if (show) printf("%d ", v + 1);

        for (int i = 0; i < n; i++) {
            if (a[v][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

// BFS по матрице с собственной очередью
int bfsMyQueue(int** a, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));

    initQueue();
    visited[start] = true;
    push(start);

    int count = 0;
    if (show) printf("\nBFS (matrix + custom queue): ");

    while (!queueEmpty()) {
        int v = pop();
        count++;
        if (show) printf("%d ", v + 1);

        for (int i = 0; i < n; i++) {
            if (a[v][i] == 1 && !visited[i]) {
                visited[i] = true;
                push(i);
            }
        }
    }

    if (show) printf("\n");
    freeQueue();
    free(visited);
    return count;
}

// BFS по спискам со стандартной очередью
int bfsLists(Node** list, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    queue<int> q;

    visited[start] = true;
    q.push(start);

    int count = 0;
    if (show) printf("\nBFS (lists + std::queue): ");

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        count++;
        if (show) printf("%d ", v + 1);

        Node* temp = list[v];
        while (temp != NULL) {
            int u = temp->vertex;
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
            temp = temp->next;
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

// BFS по спискам с собственной очередью
int bfsMyQueueLists(Node** list, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));

    initQueue();
    visited[start] = true;
    push(start);

    int count = 0;
    if (show) printf("\nBFS (lists + custom queue): ");

    while (!queueEmpty()) {
        int v = pop();
        count++;
        if (show) printf("%d ", v + 1);

        Node* temp = list[v];
        while (temp != NULL) {
            int u = temp->vertex;
            if (!visited[u]) {
                visited[u] = true;
                push(u);
            }
            temp = temp->next;
        }
    }

    if (show) printf("\n");
    freeQueue();
    free(visited);
    return count;
}

// замер времени: матрица + queue
double timeMatrixStd(int** a, int n, int repeats) {
    auto s = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++)
        result = result + bfsMatrix(a, n, 0, false);
    auto e = chrono::steady_clock::now();
    return chrono::duration<double>(e - s).count();
}

// замер времени: матрица + собственная очередь
double timeMatrixCustom(int** a, int n, int repeats) {
    auto s = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++)
        result = result + bfsMyQueue(a, n, 0, false);
    auto e = chrono::steady_clock::now();
    return chrono::duration<double>(e - s).count();
}

// замер времени: списки + queue
double timeListsStd(Node** list, int n, int repeats) {
    auto s = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++)
        result = result + bfsLists(list, n, 0, false);
    auto e = chrono::steady_clock::now();
    return chrono::duration<double>(e - s).count();
}

// замер времени: списки + собственная очередь
double timeListsCustom(Node** list, int n, int repeats) {
    auto s = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++)
        result = result + bfsMyQueueLists(list, n, 0, false);
    auto e = chrono::steady_clock::now();
    return chrono::duration<double>(e - s).count();
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    while (true) {
        int n, p, start;

        printf("Enter number of vertices (1..%d): ", MAX);
        if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
            printf("Invalid number of vertices!\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Enter edge probability (0..100): ");
        if (scanf("%d", &p) != 1 || p < 0 || p > 100) {
            printf("Invalid probability!\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Enter start vertex (1..%d): ", n);
        if (scanf("%d", &start) != 1 || start < 1 || start > n) {
            printf("Invalid start vertex!\n");
            while (getchar() != '\n');
            continue;
        }
        start--;

        // динамическое выделение
        int** a = createMatrix(n);
        generateMatrix(a, n, p);
        printMatrix(a, n);

        Node** list = createLists(a, n);
        printLists(list, n);

        bfsMatrix(a, n, start, true);
        bfsMyQueue(a, n, start, true);
        bfsLists(list, n, start, true);
        bfsMyQueueLists(list, n, start, true);

        int repeats = 1000;
        printf("Repeats: %d\n", repeats);
        printf("Time is in seconds.\n\n");

        double tMatrixStd = timeMatrixStd(a, n, repeats);
        double tMatrixCustom = timeMatrixCustom(a, n, repeats);
        double tListsStd = timeListsStd(list, n, repeats);
        double tListsCustom = timeListsCustom(list, n, repeats);

        printf("%-30s %-15.6f\n", "Matrix + std::queue:", tMatrixStd);
        printf("%-30s %-15.6f\n", "Matrix + custom queue:", tMatrixCustom);
        printf("%-30s %-15.6f\n", "Lists  + std::queue:", tListsStd);
        printf("%-30s %-15.6f\n", "Lists  + custom queue:", tListsCustom);

        // освобождение
        deleteLists(list, n);
        freeMatrix(a, n);

        char restart;
        printf("\nDo you want to run the program again? (y/n): ");
        scanf(" %c", &restart);

        if (restart == 'y' || restart == 'Y') {
            printf("\n");
            continue;
        }
        else {
            printf("Exiting program. Goodbye!\n");
            break;
        }
    }

    return 0;
}