#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>
#include <queue>
#include <chrono>

using namespace std;

#define MAX 70

volatile int result = 0;

void generateMatrix(int a[MAX][MAX], int n, int p) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (rand() % 100 < p) {
                a[i][j] = 1;
                a[j][i] = 1;
            }
        }
    }
}

void printMatrix(int a[MAX][MAX], int n) {
    printf("\nAdjacency matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
}

int bfsMatrix(int a[MAX][MAX], int n, int start, bool show) {
    bool visited[MAX] = { false };
    queue<int> q;

    int count = 0;

    if (show) {
        printf("\nBFS traversal by matrix: ");
    }

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;

        if (visited[source]) {
            continue;
        }

        visited[source] = true;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            count++;

            if (show) {
                printf("%d ", v + 1);
            }

            for (int i = 0; i < n; i++) {
                if (a[v][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
    }

    if (show) {
        printf("\n");
    }

    return count;
}

struct Node {
    int vertex;
    Node* next;
};

void createLists(int a[MAX][MAX], Node* list[], int n) {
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
}

void printLists(Node* list[], int n) {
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

int bfsLists(Node* list[], int n, int start, bool show) {
    bool visited[MAX] = { false };
    queue<int> q;

    int count = 0;

    if (show) {
        printf("\nBFS traversal by adjacency lists: ");
    }

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;

        if (visited[source]) {
            continue;
        }

        visited[source] = true;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            count++;

            if (show) {
                printf("%d ", v + 1);
            }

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
    }

    if (show) {
        printf("\n");
    }

    return count;
}

void deleteLists(Node* list[], int n) {
    for (int i = 0; i < n; i++) {
        Node* temp = list[i];

        while (temp != NULL) {
            Node* next = temp->next;
            delete temp;
            temp = next;
        }
    }
}

struct QueueNode {
    int data;
    QueueNode* next;
};

struct MyQueue {
    QueueNode* head;
    QueueNode* tail;
};

void push(MyQueue& q, int value) {
    QueueNode* temp = new QueueNode;

    temp->data = value;
    temp->next = NULL;

    if (q.tail == NULL) {
        q.head = temp;
        q.tail = temp;
    }
    else {
        q.tail->next = temp;
        q.tail = temp;
    }
}

int pop(MyQueue& q) {
    QueueNode* temp = q.head;
    int value = temp->data;

    q.head = q.head->next;

    if (q.head == NULL) {
        q.tail = NULL;
    }

    delete temp;

    return value;
}

bool queueEmpty(MyQueue& q) {
    return q.head == NULL;
}

int bfsMyQueue(int a[MAX][MAX], int n, int start, bool show) {
    bool visited[MAX] = { false };

    MyQueue q;
    q.head = NULL;
    q.tail = NULL;

    int count = 0;

    if (show) {
        printf("\nBFS traversal with custom queue: ");
    }

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;

        if (visited[source]) {
            continue;
        }

        visited[source] = true;
        push(q, source);

        while (!queueEmpty(q)) {
            int v = pop(q);

            count++;

            if (show) {
                printf("%d ", v + 1);
            }

            for (int i = 0; i < n; i++) {
                if (a[v][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    push(q, i);
                }
            }
        }
    }

    if (show) {
        printf("\n");
    }

    return count;
}

double timeStandard(int a[MAX][MAX], int n, int repeats) {
    auto start = chrono::steady_clock::now();

    for (int i = 0; i < repeats; i++) {
        result = result + bfsMatrix(a, n, 0, false);
    }

    auto end = chrono::steady_clock::now();

    chrono::duration<double> elapsed = end - start;

    return elapsed.count();
}

double timeMyQueue(int a[MAX][MAX], int n, int repeats) {
    auto start = chrono::steady_clock::now();

    for (int i = 0; i < repeats; i++) {
        result = result + bfsMyQueue(a, n, 0, false);
    }

    auto end = chrono::steady_clock::now();

    chrono::duration<double> elapsed = end - start;

    return elapsed.count();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    srand((unsigned)time(NULL));

    int n, p, start;

    printf("Enter the number of vertices (from 1 to %d): ", MAX);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    printf("Enter the probability of an edge appearing (from 0 to 100): ");

    if (scanf("%d", &p) != 1 || p < 0 || p > 100) {
        printf("Invalid probability!\n");
        return 1;
    }

    printf("Enter the starting vertex (from 1 to %d): ", n);

    if (scanf("%d", &start) != 1 || start < 1 || start > n) {
        printf("Invalid starting vertex!\n");
        return 1;
    }

    start--;

    int a[MAX][MAX];

    generateMatrix(a, n, p);
    printMatrix(a, n);

    bfsMatrix(a, n, start, true);

    Node* list[MAX];

    createLists(a, list, n);
    printLists(list, n);

    bfsLists(list, n, start, true);

    bfsMyQueue(a, n, start, true);

    deleteLists(list, n);

    printf("\n============================================\n");
    printf("BFS PERFORMANCE COMPARISON\n");
    printf("Number of repetitions: 1000\n");
    printf("Time is measured in seconds.\n");
    printf("============================================\n\n");

    printf("%-15s %-25s %-25s\n",
        "Vertices",
        "Standard queue",
        "Custom queue");

    int repeats = 1000;

    for (int size = 1; size <= n; size++) {
        int testMatrix[MAX][MAX];

        generateMatrix(testMatrix, size, p);

        double standardTime = timeStandard(testMatrix, size, repeats);
        double myTime = timeMyQueue(testMatrix, size, repeats);

        printf("%-15d %-25.6f %-25.6f\n",
            size,
            standardTime,
            myTime);
    }

    printf("\nProgram finished.\n");

    return 0;
}