#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура узла дерева
struct Node {
    int key;
    struct Node* left; 
    struct Node* right;
    int height; // Высота поддерева
};

// Функция для создания нового узла
struct Node* createNode(int key) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;
    return newNode;
}

// Вспомогательная функция для получения высоты узла
int getHeight(struct Node* node) {
    if (node == NULL)
        return 0;
    return node->height;
}

// Вспомогательная функция для получения максимума
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Функция для правого поворота
struct Node* rightRotate(struct Node* y) {
    struct Node* x = y->left;
    struct Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Функция для левого поворота
struct Node* leftRotate(struct Node* x) {
    struct Node* y = x->right;
    struct Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Получение баланс-фактора узла
int getBalance(struct Node* node) {
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
    // Положительный баланс = левое поддерево выше
    // Отрицательный баланс = правое поддерево выше

}

// Функция вставки узла в AVL-дерево
struct Node* insertAVL(struct Node* node, int key) {
    if (node == NULL)
        return createNode(key);

    if (key < node->key)
        node->left = insertAVL(node->left, key);
    else if (key > node->key)
        node->right = insertAVL(node->right, key);
    else
        return node; // Дубликаты не допускаются

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    // Левый левый случай
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Правый правый случай
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Левый правый случай
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Правый левый случай
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Функция поиска уровня узла с заданным ключом
int findNodeLevel(struct Node* root, int key, int level) {
    if (root == NULL)
        return -1;
    
    if (root->key == key)
        return level;
    
    if (key < root->key)
        return findNodeLevel(root->left, key, level + 1);
    else
        return findNodeLevel(root->right, key, level + 1);
}

// Функция подсчета узлов (не-листьев) на заданном уровне
int countNodesAtLevel(struct Node* root, int targetLevel, int currentLevel) {
    if (root == NULL)
        return 0;
    
    if (currentLevel == targetLevel) {
        // Узел считается не-листом, если у него есть хотя бы один потомок
        if (root->left != NULL || root->right != NULL)
            return 1;
        else
            return 0;
    }
    
    return countNodesAtLevel(root->left, targetLevel, currentLevel + 1) +
           countNodesAtLevel(root->right, targetLevel, currentLevel + 1);
}

// Основная функция для решения задачи - подсчет узлов на том же уровне (исключая наш)
int countNodesSameLevel(struct Node* root, int targetKey) {
    int targetLevel = findNodeLevel(root, targetKey, 0);
    
    if (targetLevel == -1) {
        printf("Узел с ключом %d не найден в дереве.\n", targetKey);
        return -1;
    }
    
    printf("Узел с ключом %d находится на уровне %d\n", targetKey, targetLevel);
    
    // Не считаем сам узел, если он является не-листом
    int count = countNodesAtLevel(root, targetLevel, 0);
    
    // Проверяем, является ли целевой узел не-листом
    struct Node* targetNode = root;
    // Найдем наш узел
    while (targetNode != NULL && targetNode->key != targetKey) {
        if (targetKey < targetNode->key)
            targetNode = targetNode->left;
        else
            targetNode = targetNode->right;
    }
    // Проверим
    if (targetNode != NULL && (targetNode->left != NULL || targetNode->right != NULL)) {
        count--; // Исключаем сам целевой узел из подсчета
    }
    
    return count;
}

// Функция удаления дерева
void deleteTree(struct Node* root) {
    if (root == NULL)
        return;
    
    deleteTree(root->left);
    deleteTree(root->right);
    free(root);
}

// Функция для чтения данных из файла и построения дерева
struct Node* buildTreeFromFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка открытия файла %s\n", filename);
        return NULL;
    }
    
    struct Node* root = NULL; // Создаем пустое дерево
    int key;
    
    while (fscanf(file, "%d", &key) == 1) {
        root = insertAVL(root, key); // Возвращает новый корень (может измениться после балансировки)
        printf("Добавлен узел: %d\n", key);
    }
    
    fclose(file);
    return root; // Возвращает указатель на корень построенного дерева
}

// Структура для отображения дерева
struct Trunk {
    struct Trunk* prev; // Ссылка на предыдущую ветку
    const char* str;  // Строка для отображения - тип линии
};

void showTrunks(struct Trunk* p) {
    if (p == NULL) {
        return;
    }
    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(struct Node* root, struct Trunk* prev, int isLeft) {
    if (root == NULL) { 
        return;
    }
    
    const char* prev_str = "    ";
    // Создаем ветку для текущего узла, связывая его с предыдущим
    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk));
    trunk->prev = prev;
    trunk->str = prev_str;
    
    printTree(root->right, trunk, 1);
    
    if (!prev) {
        trunk->str = "———"; // Корень дерева
    }
    else if (isLeft) {
        trunk->str = ".———"; // Левый потомок
        prev_str = "   |";
    }
    else {
        trunk->str = "`———"; // Правый потомок
        prev->str = prev_str;
    }
    
    showTrunks(trunk); // Выводим все линии от корня
    printf(" %d\n", root->key); // Выводим значение узла
    // Подготавливаем линии для левого поддерева
    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "   |";
    
    printTree(root->left, trunk, 0);
    free(trunk);
}

// Основная функция
int main() {
    const char* filename = "tree_data.txt";
    
    printf("=== Программа для работы с бинарными деревьями ===\n");
    
    // Построение дерева из файла
    printf("\nПостроение дерева из файла %s...\n", filename);
    struct Node* root = buildTreeFromFile(filename);
    
    if (root == NULL) {
        printf("Не удалось построить дерево. Проверьте файл %s\n", filename);
        return 1;
    }
    
    // Отображение дерева
    printf("\nПостроенное AVL-дерево:\n");
    printTree(root, NULL, 0);
    printf("\n");
    
    // Ввод ключа для поиска
    int targetKey;
    printf("Введите ключ узла для поиска: ");
    scanf("%d", &targetKey);
    
    // Подсчет узлов (не-листьев) на том же уровне (искл наш)
    int result = countNodesSameLevel(root, targetKey);
    
    if (result >= 0) {
        printf("Количество узлов на том же уровне: %d\n", result);
    }
    
    // Освобождение памяти
    printf("\nОсвобождение памяти...\n");
    deleteTree(root);
    printf("Программа завершена.\n");
    
    return 0;
}