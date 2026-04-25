#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define MAX_LINE_LENGTH 256

// Структура для елемента стеку
struct StackNode {
    char line[MAX_LINE_LENGTH];
    StackNode* next;
};

// Функція для створення нового елемента стеку
StackNode* createNode(const char* line) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode) {
        strncpy(newNode->line, line, MAX_LINE_LENGTH);
        newNode->next = nullptr;
    }
    return newNode;
}

// Функція для додавання елемента в стек
void push(StackNode** top, const char* line) {
    StackNode* newNode = createNode(line);
    newNode->next = *top;
    *top = newNode;
}

// Функція для видалення елемента зі стеку
StackNode* pop(StackNode** top) {
    if (*top == nullptr) {
        return nullptr;
    }
    StackNode* temp = *top;
    *top = (*top)->next;
    return temp;
}

// Функція для читання файлу в стек
void LoadFileToStack(const char* filename, StackNode** top) {
    FILE* file = fopen(filename, "r");
    if (file == nullptr) {
        perror("Не вдалося відкрити файл");
        return;
    }

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, sizeof(buffer), file)) {
        // Видаляємо символ нового рядка, якщо він є
        buffer[strcspn(buffer, "\n")] = 0;
        push(top, buffer);
    }

    fclose(file);
}

// Функція для перенумерації рядків у стеку
void renumber(StackNode* top) {
    int lineNumber = 1;
    StackNode* current = top;
    while (current != nullptr) {
        char temp[MAX_LINE_LENGTH];
        snprintf(temp, sizeof(temp), "%d: %s", lineNumber++, current->line);
        strncpy(current->line, temp, MAX_LINE_LENGTH);
        current = current->next;
    }
}

// Функція для виводу та очищення стеку
void purge(StackNode** top) {
    StackNode* current = *top;
    while (current != nullptr) {
        StackNode* temp = current;
        printf("%s\n", current->line);
        current = current->next;
        free(temp);
    }
    *top = nullptr;
}

int main() {
    StackNode* stack = nullptr;

    // Зчитування файлу в стек
    LoadFileToStack("input.txt", &stack);

    // Перенумерація рядків
    renumber(stack);

    // Вивід вмісту стеку та очищення
    purge(&stack);

    return 0;
}