#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8

void printMatrix(int A[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                printf("[%3d] ", A[i][j]);
            } else {
                printf(" %3d  ", A[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void shakerSortMainDiagonal(int A[N][N]) {
    int left = 0;
    int right = N - 1;
    int lastSwap;
    int temp;
    int comparisons = 0;
    int swaps = 0;

    while (left < right) {
        lastSwap = left;
        for (int i = left; i < right; i++) {
            comparisons++;
            if (A[i][i] < A[i + 1][i + 1]) {
                temp = A[i][i];
                A[i][i] = A[i + 1][i + 1];
                A[i + 1][i + 1] = temp;
                lastSwap = i;
                swaps++;
            }
        }
        right = lastSwap;

        if (left >= right) {
            break;
        }

        lastSwap = right;
        for (int i = right; i > left; i--) {
            comparisons++;
            if (A[i - 1][i - 1] < A[i][i]) {
                temp = A[i - 1][i - 1];
                A[i - 1][i - 1] = A[i][i];
                A[i][i] = temp;
                lastSwap = i;
                swaps++;
            }
        }
        left = lastSwap;
    }

    printf("Кількість порівнянь: %d | Кількість обмінів: %d\n", comparisons, swaps);
}

void fillMatrix(int A[N][N], int mode) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                if (mode == 1) {
                    A[i][j] = (N - i) * 10;
                } else if (mode == 2) {
                    A[i][j] = rand() % 100;
                } else {
                    A[i][j] = (i + 1) * 10;
                }
            } else {
                A[i][j] = rand() % 90 + 10; 
            }
        }
    }
}

void runTest(const char *title, int mode) {
    int A[N][N];
    printf("==================================================\n");
    printf("%s\n", title);
    printf("==================================================\n");

    fillMatrix(A, mode);
    printf("Початкова матриця:\n");
    printMatrix(A);

    shakerSortMainDiagonal(A);

    printf("Матриця після сортування головної діагоналі:\n");
    printMatrix(A);
}

int main() {
    srand((unsigned int)time(NULL));

    runTest("ТЕСТ 1: Головна діагональ ВЖЕ ВІДСОРТОВАНА (за незбільшенням)", 1);
    runTest("ТЕСТ 2: Головна діагональ НЕВІДСОРТОВАНА (випадкові числа)", 2);
    runTest("ТЕСТ 3: Головна діагональ ОБЕРНЕНО ВІДСОРТОВАНА (за зростанням)", 3);

    return 0;
}