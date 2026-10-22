#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "C");
    srand((unsigned)time(NULL));

    int n, G1[50][50], G2[50][50], R[50][50];
    char choice;

    do {
        printf("Enter n (2..50): ");
        scanf_s("%d", &n);

        // Проверка на корректность ввода
        if (n < 2 || n > 50) {
            printf("Invalid size! Please enter a number from 2 to 50.\n\n");
            continue; // Возвращаемся в начало цикла (заново просим n)
        }

        // Очистка матриц
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                G1[i][j] = G2[i][j] = 0;

        // Генерация графов (вероятность 50% для каждого ребра)
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                if (rand() % 2) G1[i][j] = G1[j][i] = 1;
                if (rand() % 2) G2[i][j] = G2[j][i] = 1;
            }

        // Вывод исходного графа G1
        printf("\nG1:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf("%d ", G1[i][j]);
            printf("\n");
        }

        // Вывод исходного графа G2
        printf("G2:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf("%d ", G2[i][j]);
            printf("\n");
        }

        // 1. Объединение (побитовое ИЛИ)
        printf("\nUnion:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                R[i][j] = G1[i][j] | G2[i][j];
                printf("%d ", R[i][j]);
            }
            printf("\n");
        }

        // 2. Пересечение (побитовое И)
        printf("\nIntersection:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                R[i][j] = G1[i][j] & G2[i][j];
                printf("%d ", R[i][j]);
            }
            printf("\n");
        }

        // 3. Кольцевая сумма (исключающее ИЛИ)
        printf("\nRing sum:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                R[i][j] = G1[i][j] ^ G2[i][j];
                printf("%d ", R[i][j]);
            }
            printf("\n");
        }

        // Запрос на перегенерацию
        printf("\nDo you want to generate new graphs? (y/n): ");
        scanf_s(" %c", &choice); 

    } while (choice == 'y' || choice == 'Y');

    return 0;
}