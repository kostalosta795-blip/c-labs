/* laba_2.c */
#include <stdio.h>
#include <stdlib.h>
#include "laba_2.h"

#define MAX_SIZE 1000

static void printArray(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

static void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void fillManual(int arr[], int size) {
    printf("Введите %d целых чисел, нажимая Enter после каждого:\n", size);
    for (int i = 0; i < size; i++) {
        printf("Элемент #%d: ", i + 1);
        if (scanf("%d", &arr[i]) != 1) {
            printf("Ошибка ввода. Пожалуйста, введите целое число.\n");
            while (getchar() != '\n');
            i--;
        }
    }
}

static void fillRandom(int arr[], int size) {
    srand(1);
    printf("Генерация случайных чисел...\n");
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
}

static void fillFromFile(int arr[], int size) {
    char filename[50];
    printf("Введите имя файла (например, data.txt). Файл должен быть в той же папке: ");
    scanf("%49s", filename);

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка: Не удалось открыть файл \"%s\".\n", filename);
        for (int i = 0; i < size; i++) arr[i] = 0;
        return;
    }

    int count = 0;
    for (int i = 0; i < size; i++) {
        if (fscanf(file, "%d", &arr[i]) == 1) {
            count++;
        } else {
            printf("Предупреждение: В файле найдено только %d чисел. Остальные элементы заполнены нулями.\n", count);
            for (int j = i; j < size; j++) arr[j] = 0;
            break;
        }
    }
    fclose(file);
}

static void shellSort(int arr[], int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

static void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }
}

void laba_2(void) {
    int array[MAX_SIZE];
    int size = 0;
    int choice_method;
    int choice_fill;

    do {
        printf("Введите размер массива (от 1 до %d): ", MAX_SIZE);
        if (scanf("%d", &size) != 1 || size <= 0 || size > MAX_SIZE) {
            printf("Ошибка: Введите корректное число от 1 до %d.\n", MAX_SIZE);
            while (getchar() != '\n');
            size = 0;
        }
    } while (size <= 0 || size > MAX_SIZE);

    printf("\nВыбор способа задания исходных данных:\n");
    printf("1. Ввод с клавиатуры\n");
    printf("2. Генерация случайных чисел\n");
    printf("3. Чтение из файла\n");

    do {
        printf("Ваш выбор (1-3): ");
        if (scanf("%d", &choice_fill) != 1 || choice_fill < 1 || choice_fill > 3) {
            printf("Ошибка: Выберите 1, 2 или 3.\n");
            while (getchar() != '\n');
            choice_fill = 0;
        }
    } while (choice_fill < 1 || choice_fill > 3);

    switch (choice_fill) {
    case 1: fillManual(array, size); break;
    case 2: fillRandom(array, size); break;
    case 3: fillFromFile(array, size); break;
    }

    printf("\nИсходный массив:\n");
    printArray(array, size);

    int array_copy[MAX_SIZE];
    for (int i = 0; i < size; i++) {
        array_copy[i] = array[i];
    }

    printf("\nВыбор метода сортировки:\n");
    printf("1. Сортировка Шелла\n");
    printf("2. Пузырьковая сортировка\n");

    do {
        printf("Ваш выбор (1-2): ");
        if (scanf("%d", &choice_method) != 1 || choice_method < 1 || choice_method > 2) {
            printf("Ошибка: Выберите 1 или 2.\n");
            while (getchar() != '\n');
            choice_method = 0;
        }
    } while (choice_method < 1 || choice_method > 2);

    int* current_array;

    if (choice_method == 1) {
        printf("Метод: Сортировка Шелла.\n");
        shellSort(array, size);
        current_array = array;
    } else {
        printf("Метод: Пузырьковая сортировка.\n");
        bubbleSort(array_copy, size);
        current_array = array_copy;
    }

    printf("Отсортированный массив:\n");
    printArray(current_array, size);

    printf("\nЛаба 2 завершена\n");
}
