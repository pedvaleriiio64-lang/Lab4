#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define MAX 10

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int m, n;
    double A[MAX][MAX];

    srand((unsigned int)time(NULL));

    // Введення розмірів матриці
    printf("Введіть кількість рядків m (від 7 до 10): ");
    if (scanf("%d", &m) != 1) {
        printf("Помилка введення кількості рядків.\n");
        return 1;
    }

    printf("Введіть кількість стовпців n (від 7 до 10): ");
    if (scanf("%d", &n) != 1) {
        printf("Помилка введення кількості стовпців.\n");
        return 1;
    }

    // Перевірка розмірів матриці
    if (m < 7 || m > 10 || n < 7 || n > 10) {
        printf("Помилка: розміри матриці мають бути від 7 до 10.\n");
        return 1;
    }

    // Перший стовпець: усі числа більші за 5
    A[0][0] = 10.0;

    for (int i = 1; i < m; i++) {
        double decrease = (rand() % 6) / 10.0;
        A[i][0] = A[i - 1][0] - decrease;
    }

    // Другий стовпець: усі числа менші за 0
    A[0][1] = -0.1 - (rand() % 20) / 10.0;

    for (int i = 1; i < m; i++) {
        double decrease = (rand() % 6) / 10.0;
        A[i][1] = A[i - 1][1] - decrease;
    }

    // Створення інших стовпчиків
    // Шукане число повторюється тричі поспіль
    int middle = (m - 1) / 2;

    for (int j = 2; j < n; j++) {
        int repeatStart;

        if (j == 2) {
            repeatStart = 0;
        } else if (j == 3) {
            repeatStart = middle - 1;
        } else if (j == 4) {
            repeatStart = middle;
        } else if (j == 5) {
            repeatStart = m - 3;
        } else {
            repeatStart = (j - 6) % (m - 2);
        }

        // Числа перед шуканим елементом
        for (int i = 0; i < repeatStart; i++) {
            A[i][j] = 10.0 - 0.5 * i;
        }

        // Випадкове число з діапазону [0; 5]
        double target = (rand() % 51) / 10.0;

        // Три однакові числа поспіль
        for (int i = repeatStart; i < repeatStart + 3; i++) {
            A[i][j] = target;
        }

        // Числа після шуканого елемента
        if (repeatStart + 3 < m) {
            A[repeatStart + 3][j] =
                -0.1 - (rand() % 20) / 10.0;

            for (int i = repeatStart + 4; i < m; i++) {
                double decrease = (rand() % 31) / 10.0;
                A[i][j] = A[i - 1][j] - decrease;
            }
        }
    }

    // Виведення матриці
    printf("\nВипадково створена матриця:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%8.2f", A[i][j]);
        }
        printf("\n");
    }

    // Двійковий пошук у кожному стовпчику
    printf("\nРезультати пошуку чисел з діапазону [0; 5]:\n");

    for (int j = 0; j < n; j++) {
        int left = 0;
        int right = m - 1;
        int found = 0;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (A[mid][j] >= 0.0 && A[mid][j] <= 5.0) {
                printf("Стовпець %d: знайдено %.2f, "
                       "місцезнаходження: рядок %d, стовпець %d.\n",
                       j + 1, A[mid][j], mid + 1, j + 1);

                found = 1;
                break;
            }
            else if (A[mid][j] > 5.0) {
                left = mid + 1;
            }
            else {
                right = mid - 1;
            }
        }

        if (found == 0) {
            printf("Стовпець %d: чисел з діапазону [0; 5] "
                   "не знайдено.\n", j + 1);
        }
    }

    return 0;
}