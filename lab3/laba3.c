#include <stdio.h>
#include <stdlib.h>

//структура для узла списка
typedef struct Node {
    double data;
    struct Node* next; //ссылка на следующий узел
} Node;

// Добавление элемента в список L1
void append(Node** head, double value) {
    //создаем новый узел
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
        return;
    }
    //ищем последний узел
    Node* last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    //добавляем новый узел после последнего
    last->next = new_node;
}

// Сортировка вставками
void sorted_insert(Node** head, double value) {
    //создаем ный узел
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
//malloc - выделение памяти динамической памяти
//calloc - содержит нулевые значения
//realloc - добавляет байты
    if (*head == NULL || (*head)->data >= value) {
        new_node->next = *head;
        *head = new_node;
        return;
    }

    Node* current = *head;
    while (current->next != NULL && current->next->data < value) {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;
}

// Освобождение памяти
void free_list(Node* head) {
    Node* tmp; //временный указатель для хранения узла
    while (head != NULL) {
        tmp = head; //запоминаем текущий узел
        head = head->next;
        free(tmp);
    }
}

// Печать списка
void print_list(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%.3lf ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Node* L1 = NULL; //указатель на голову 1ого списка (пока пуст)
    Node* L2 = NULL;
    double input; //переменная для вводимого числа
    char buffer[100]; //буфер для чтения строки

    printf("Введите числа для списка L1 (для завершения введите 'q' или другой нечисловой символ):\n");

    // Ввод данных с явным условием завершения
    while (1) {
        printf("Введите число с точностью до тысячных (или 'q' для завершения): ");
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break; //если ошибка чтения - выходим
        }

        // Проверяем, не введен ли 'q' для выхода
        if (buffer[0] == 'q' || buffer[0] == 'Q') {
            break;
        }
        
        // Пробуем преобразовать в число
        if (sscanf(buffer, "%lf", &input) == 1) {
            append(&L1, input); //добавляем число в L1
            printf("Добавлено: %.3lf\n", input); 
        } else {
            printf("Завершение ввода.\n");
            break; //если не число - выходим
        }
    }

    // Проверяем, не пуст ли список
    if (L1 == NULL) {
        printf("Список L1 пуст!\n");
        return 0;
    }

    // Создание отсортированного списка L2
    Node* current = L1; //указатель для прохода по L1
    while (current != NULL) {
        sorted_insert(&L2, current->data);
        current = current->next;
    }

    // Вывод результатов
    printf("\nСписок L1 (исходный): ");
    print_list(L1);
    printf("Список L2 (отсортированный): ");
    print_list(L2);

    // Освобождение памяти
    free_list(L1);
    free_list(L2);

    return 0;
}