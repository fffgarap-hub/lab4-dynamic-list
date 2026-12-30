#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <locale.h>

typedef struct Node {
    float data;
    struct Node* next;
    struct Node* prev;
} Node;

Node* head = NULL;
void error() {
    int c;

    printf("Ошибка! Неверный ввод.\n");

    while ((c = getchar()) != '\n' && c != EOF);
}

void addNode(float value) {
    Node* newNode;

    newNode = (Node*)malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    newNode->data = value;

    if (head == NULL) {
        head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    }
    else {
        Node* last = head->prev;

        newNode->next = head;
        newNode->prev = last;

        last->next = newNode;
        head->prev = newNode;
    }

    printf("Элемент добавлен!\n");
}

void deleteNode(float value) {
    Node* current;

    if (head == NULL) {
        printf("Список пуст!\n");
        return;
    }

    current = head;

    do {
        if (current->data == value) {

            if (current->next == current) {
                head = NULL;
            }
            else {
                current->prev->next = current->next;
                current->next->prev = current->prev;

                if (current == head) {
                    head = current->next;
                }
            }

            free(current);

            printf("Элемент удалён!\n");
            return;
        }

        current = current->next;

    } while (current != head);

    printf("Такого элемента нет!\n");
}
void showList() {
    Node* current;

    if (head == NULL) {
        printf("Список пуст!\n");
        return;
    }

    current = head;

    printf("Список: ");

    do {
        printf("%.2f ", current->data);
        current = current->next;

    } while (current != head);

    printf("\n");
}
void clearList() {
    Node* current;
    Node* temp;

    if (head == NULL) {
        return;
    }

    current = head->next;

    while (current != head) {
        temp = current;
        current = current->next;
        free(temp);
    }

    free(head);
    head = NULL;
}
int main() {
    setlocale(LC_ALL, "Rus");

    int selected = 0;
    int key;
    float value;

    char* items[] = {
        "Добавить элемент",
        "Удалить элемент",
        "Показать список",
        "Выход"
    };

    while (1) {
        system("cls");

        printf("ЦИКЛИЧЕСКИЙ ДВУСВЯЗНЫЙ СПИСОК\n\n");

        for (int i = 0; i < 4; i++) {
            if (i == selected) {
                printf(" -> %s\n", items[i]);
            }
            else {
                printf("    %s\n", items[i]);
            }
        }

        printf("\nСтрелки - перемещение, ENTER - выбор\n");

        key = _getch();

        if (key == 224) {
            key = _getch();

            if (key == 72 && selected > 0) {
                selected--;
            }

            if (key == 80 && selected < 3) {
                selected++;
            }
        }

        else if (key == 13) {
            system("cls");

            switch (selected) {

            case 0:
                printf("Введите значение: ");

                if (scanf("%f", &value) != 1) {
                    error();
                }
                else {
                    addNode(value);
                }
                break;

            case 1:
                printf("Введите значение для удаления: ");

                if (scanf("%f", &value) != 1) {
                    error();
                }
                else {
                    deleteNode(value);
                }
                break;

            case 2:
                showList();
                break;

            case 3:
                clearList();
                return 0;
            }

            printf("\nНажмите любую клавишу...");
            _getch();
        }
    }

    return 0;
}