// программа 1
// линковка к impl1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contract.h"

int main(void) {
    char cmd[16];

    printf("1 A B e - интеграл\n");
    printf("2 N a1 ... aN - сортировка\n");

    while (scanf("%15s", cmd) == 1) {
        if (strcmp(cmd, "1") == 0) {
            // интеграл
            float a, b, e;
            if (scanf("%f %f %f", &a, &b, &e) == 3 && e > 0.0f) {
                printf("Интеграл: %f\n", SinIntegral(a, b, e));
            } else {
                printf("Неверные аргументы\n");
            }
        } else if (strcmp(cmd, "2") == 0) {
            // сортировка
            int n;
            if (scanf("%d", &n) == 1 && n > 0) {
                int* arr = malloc((size_t)n * sizeof(int));
                if (!arr) { printf("Нет памяти\n"); return 1; }
                for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
                Sort(arr, n);
                printf("Отсортировано: ");
                for (int i = 0; i < n; i++) printf("%d%s", arr[i], i + 1 < n ? " " : "\n");
                free(arr);
            } else {
                printf("Неверный размер массива\n");
            }
        } else if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "q") == 0) {
            break;
        }
    }
    return 0;
}
