#include <stdio.h>
#include <stdlib.h>
#include <time.h> //time() - получение текущего времени в секундах

#define MAX_SIZE 100

//функция для быстрой сортировки
void QuickSort(int arr[], int low, int high) {
    if (low < high) { //проверка: больше одного эл в массиве
        int pivot = arr[high]; //опорный эл
        int i = (low - 1); //отслеживает позицию, где заканчиваются эл < опорного
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                //помещаем в левую часть
                i++; //сдвиг границы для меньших эл
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
        //помещение опорного после всех меньших
        int tmp = arr[i+1];
        arr[i+1] = arr[high];
        arr[high] = tmp;

        int p = i + 1; //индекс опорного в окончательной позиции

        QuickSort(arr, low, p-1); //для левой части
        QuickSort(arr, p+1, high); //для правой части
    }
}
//функция для пузырьковой сортировки
void BubleSort(int arr[], int max_len) {
    for (int i = 0; i < max_len - 1; i++) {
        for (int j = 0; j < max_len - i - 1; j++) {
            if (arr[j] > arr[j+1]) {
                int tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
}

//функция для генерации массива с рандомными числами
void GenerateRandomArray(int arr[], int max_len) {
    srand(time(NULL));
/*
    time(NULL) - возвращает текущее время в секундах
    srand() - устанавливает это значение как seed (зерно) для генератора
Это гарантирует, что при каждом запуске программы будут разные 
последовательности случайных чисел
*/
    for (int i = 0; i < max_len; i++) {
        arr[i] = rand() % 1000; //случайные числа от 0 до 999
    }
}
//функция для генерации массива с помощью ручного ввода
void InpurArray(int arr[], int max_len) {
    printf("Enter %d elements of the array:\n", max_len);
    for (int i = 0; i < max_len; i++) scanf("%d", &arr[i]);
}
//функция для генерации массива при чтении файла
void ReadArrayFromFile(int arr[], int *max_len, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    *max_len = 0;
    while (fscanf(file, "%d", &arr[*max_len]) != EOF) (*max_len)++;
    fclose(file);
}
//функция для вывода результата-массива
void printArray(int arr[], int max_len) {
    for (int i = 0; i < max_len; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main(void) {
    int arr[MAX_SIZE];
    int max_len;
    int choice, method;

    printf("Enter the maximum length of the array (max %d): ", MAX_SIZE);
    scanf("%d", &max_len);
    printf("Choose a way to set the array:\n1. Random number generation\n2. Keyboard input\n3. Reading from a file\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            GenerateRandomArray(arr, max_len);
            break;
        case 2:
            InpurArray(arr, max_len);
            break;
        case 3:
            printf("Enter the filename:\n ");
            char filename[100];
            scanf("%s", filename);
            ReadArrayFromFile(arr, &max_len, filename);
            break;
        default:
            printf("Wrong choice\n");
            return 1;
    }
    printf("Choose a sorting method:\n1. Quick sorting\n2. Buble sorting\n");
    scanf("%d", &method);
    switch (method) {
        case 1:
            QuickSort(arr, 0, max_len - 1);
            printf("Array after quick sorting:\n");
            printArray(arr, max_len);
            break;
        case 2:
            BubleSort(arr, max_len);
            printf("Array after buble sorting:\n");
            printArray(arr, max_len);
            break;
        default:
            printf("Wrong choice\n");
            return 1;
    }
    return 0;
}
