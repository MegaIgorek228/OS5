//программа 2
//dlopen/dlsym
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dlfcn.h>

typedef float (*SinIntegralFunc)(float, float, float);
typedef int*  (*SortFunc)(int*, int);

static void* open_lib(const char* name) {
    //поиск: текущая папка, папка исполняемого файла
    char path[1024];
    char exe[1024];
    void* h;

    snprintf(path, sizeof path, "./%s", name);
    h = dlopen(path, RTLD_LAZY);
    if (h) return h;

    if (readlink("/proc/self/exe", exe, sizeof exe - 1) > 0) {
        exe[sizeof exe - 1] = '\0';
        char* slash = strrchr(exe, '/');
        if (slash) {
            *(slash + 1) = '\0';
            snprintf(path, sizeof path, "%s%s", exe, name);
            h = dlopen(path, RTLD_LAZY);
            if (h) return h;
        }
    }
    return NULL;
}

static void* load_lib(const char* name,
                      SinIntegralFunc* calc,
                      SortFunc* sort) {
    //загрузка библиотеки
    void* h = open_lib(name);
    if (!h) {
        fprintf(stderr, "Ошибка dlopen %s: %s\n", name, dlerror());
        return NULL;
    }
    *(void**)calc = dlsym(h, "SinIntegral");
    *(void**)sort = dlsym(h, "Sort");
    if (!*calc || !*sort) {
        fprintf(stderr, "Ошибка dlsym: %s\n", dlerror());
        dlclose(h);
        return NULL;
    }
    return h;
}

int main(void) {
    SinIntegralFunc calc_integral = NULL;
    SortFunc sort_arr = NULL;
    int is_lib1 = 1;

    void* handle = load_lib("libimpl1.so", &calc_integral, &sort_arr);
    if (!handle) return 1;

    printf("0 - переключить реализацию\n");
    printf("1 A B e - интеграл\n");
    printf("2 N a1 ... aN - сортировка\n");

    char cmd[16];
    while (scanf("%15s", cmd) == 1) {
        if (strcmp(cmd, "0") == 0) {
            //переключение
            dlclose(handle);
            if (is_lib1) {
                handle = load_lib("libimpl2.so", &calc_integral, &sort_arr);
                if (handle) printf(">> реализация 2 (трапеции + Хоар)\n");
                is_lib1 = 0;
            } else {
                handle = load_lib("libimpl1.so", &calc_integral, &sort_arr);
                if (handle) printf(">> реализация 1 (прямоугольники + пузырь)\n");
                is_lib1 = 1;
            }
            if (!handle) return 1;
        } else if (strcmp(cmd, "1") == 0) {
            //интеграл
            float a, b, e;
            if (scanf("%f %f %f", &a, &b, &e) == 3 && e > 0.0f) {
                printf("Интеграл: %f\n", calc_integral(a, b, e));
            } else {
                printf("Неверные аргументы\n");
            }
        } else if (strcmp(cmd, "2") == 0) {
            //сортировка
            int n;
            if (scanf("%d", &n) == 1 && n > 0) {
                int* arr = malloc((size_t)n * sizeof(int));
                if (!arr) { printf("Нет памяти\n"); return 1; }
                for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
                sort_arr(arr, n);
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

    dlclose(handle);
    return 0;
}
