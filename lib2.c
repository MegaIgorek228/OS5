#include "contract.h"
#include <math.h>

// трапеции
float SinIntegral(float A, float B, float e) {
    float sum = 0.0f;
    for (float x = A; x < B; x += e) {
        float x2 = (x + e < B) ? x + e : B; // конец отрезка
        sum += (sinf(x) + sinf(x2)) / 2.0f * (x2 - x);
    }
    return sum;
}

// сортировка Хоара
static void swapInt(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

static int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // опорный
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swapInt(&arr[i], &arr[j]);
        }
    }
    swapInt(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int* Sort(int* array, int size) {
    if (size > 1) {
        quickSort(array, 0, size - 1);
    }
    return array;
}
