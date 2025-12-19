/* laba_3.c */
#include <stdio.h>
#include <stdlib.h>
#include "laba_3.h"

typedef struct Node {
    double data;
    struct Node* next;
} Node;

static Node* createNode(double value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Ошибка выделения памяти\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

static void appendNode(Node** head, double value) {
    Node* newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }
}

static void freeList(Node** head) {
    Node* current = *head;
    while (current) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

static double findMax(Node* head) {
    if (!head) return 0;
    double max = head->data;
    Node* temp = head->next;
    while (temp) {
        if (temp->data > max) max = temp->data;
        temp = temp->next;
    }
    return max;
}

static void transformList(Node* head, double max) {
    Node* temp = head;
    while (temp) {
        if (temp->data > 0) {
            temp->data += max;
        }
        temp = temp->next;
    }
}

static void printList(Node* head) {
    Node* temp = head;
    printf("Список: ");
    while (temp) {
        printf("%.2lf ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void laba_3(void) {
    Node* list = NULL;
    int n;
    printf("Введите количество элементов списка: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректное количество.\n");
        return;
    }

    for (int i = 0; i < n; ++i) {
        double val;
        printf("Введите элемент %d: ", i + 1);
        scanf("%lf", &val);
        appendNode(&list, val);
    }

    printf("Исходный ");
    printList(list);

    double max = findMax(list);
    transformList(list, max);

    printf("Преобразованный ");
    printList(list);

    freeList(&list);
    printf("Лаба 3 завершена\n");
}
