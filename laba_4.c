/* laba_4.c */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "laba_4.h"

struct Branch {
    struct Branch* previous;
    char* pattern;
};

struct TreeNode {
    int value;
    struct TreeNode* leftChild;
    struct TreeNode* rightChild;
};

static void displayBranches(struct Branch* p) {
    if (p == NULL) return;
    displayBranches(p->previous);
    printf("%s", p->pattern);
}

static void displayTree(struct TreeNode* root, struct Branch* previous, int isRight) {
    if (root == NULL) return;

    char* previous_pattern = " ";
    struct Branch* branch = (struct Branch*)malloc(sizeof(struct Branch));
    branch->previous = previous;
    branch->pattern = previous_pattern;

    displayTree(root->rightChild, branch, 1);

    if (!previous) {
        branch->pattern = "---->";
    } else if (isRight) {
        branch->pattern = "|---->";
        previous_pattern = " |";
    } else {
        branch->pattern = "|---->";
        previous->pattern = previous_pattern;
    }

    displayBranches(branch);
    printf(" %d\n", root->value);

    if (previous) {
        previous->pattern = previous_pattern;
    }
    branch->pattern = " |";

    displayTree(root->leftChild, branch, 0);
    free(branch);
}

static struct TreeNode* createTreeNode(int val) {
    struct TreeNode* newNode = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    newNode->value = val;
    newNode->leftChild = newNode->rightChild = NULL;
    return newNode;
}

static void removeTree(struct TreeNode* root) {
    if (root == NULL) return;
    removeTree(root->leftChild);
    removeTree(root->rightChild);
    free(root);
}

static int countTreeNodes(struct TreeNode* root) {
    if (root == NULL) return 0;
    return 1 + countTreeNodes(root->leftChild) + countTreeNodes(root->rightChild);
}

static struct TreeNode* addToRoot(struct TreeNode* root, int val) {
    if (root == NULL) return createTreeNode(val);

    if (val < root->value) {
        root->leftChild = addToRoot(root->leftChild, val);
        struct TreeNode* newRoot = root->leftChild;
        root->leftChild = newRoot->rightChild;
        newRoot->rightChild = root;
        return newRoot;
    } else if (val > root->value) {
        root->rightChild = addToRoot(root->rightChild, val);
        struct TreeNode* newRoot = root->rightChild;
        root->rightChild = newRoot->leftChild;
        newRoot->leftChild = root;
        return newRoot;
    }
    return root;
}

static struct TreeNode* randoming(struct TreeNode* root, int val) {
    if (root == NULL) return createTreeNode(val);

    int nodeCount = countTreeNodes(root);
    if (rand() % (nodeCount + 1) == 0) {
        return addToRoot(root, val);
    }

    if (val < root->value)
        root->leftChild = randoming(root->leftChild, val);
    else if (val > root->value)
        root->rightChild = randoming(root->rightChild, val);

    return root;
}

static int highback(struct TreeNode* node) {
    if (node == NULL) return 0;
    int leftHeight = highback(node->leftChild);
    int rightHeight = highback(node->rightChild);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

static struct TreeNode* deletepoysloviy(struct TreeNode* root) {
    if (root == NULL) return NULL;

    root->leftChild = deletepoysloviy(root->leftChild);
    root->rightChild = deletepoysloviy(root->rightChild);

    int leftHeight = highback(root->leftChild);
    int rightHeight = highback(root->rightChild);
    int heightDifference = abs(leftHeight - rightHeight);

    if (heightDifference >= 2) {
        if (root->leftChild != NULL) {
            removeTree(root->leftChild);
        }
        if (root->rightChild != NULL) {
            removeTree(root->rightChild);
        }
        free(root);
        return NULL;
    }
    return root;
}

static struct TreeNode* Treeondisplay(const char* filename) {
    FILE* inputFile = fopen(filename, "r");
    if (inputFile == NULL) {
        printf("Не удалось открыть файл %s\n", filename);
        return NULL;
    }

    struct TreeNode* root = NULL;
    int num;

    while (fscanf(inputFile, "%d", &num) == 1) {
        printf("%d ", num);
        root = randoming(root, num);
    }
    printf("\n");

    fclose(inputFile);
    return root;
}

static void showHeights(struct TreeNode* root) {
    if (root == NULL) return;

    int leftH = highback(root->leftChild);
    int rightH = highback(root->rightChild);
    printf("Узел %d: L = %d, R= %d, dif = %d\n",
           root->value, leftH, rightH, abs(leftH - rightH));

    showHeights(root->leftChild);
    showHeights(root->rightChild);
}

void laba_4(void) {
    srand((unsigned)time(NULL));

    struct TreeNode* treeRoot = Treeondisplay("dataset.txt");

    if (treeRoot == NULL) {
        printf("Не удалось построить дерево. Создайте файл dataset.txt с числами.\n");
        return;
    }

    printf("Исходное дерево:\n");
    displayTree(treeRoot, NULL, 0);
    showHeights(treeRoot);

    treeRoot = deletepoysloviy(treeRoot);

    printf("\nИтог:\n");
    if (treeRoot != NULL) {
        displayTree(treeRoot, NULL, 0);
        showHeights(treeRoot);
    } else {
        printf("Дерево полностью удалено\n");
    }

    removeTree(treeRoot);
    printf("\nОчистка завершена (лаба 4)\n");
}
