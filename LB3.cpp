#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
#else
#include <stdlib.h>
#define CLEAR_SCREEN() system("clear")
#endif

// Структура элемента списка
struct node {
    char inf[256];
    int priority;
    struct node* next;
};

// Глобальные указатели
struct node* priority_head = NULL;
struct node* queue_head = NULL;
struct node* queue_tail = NULL;
struct node* stack_top = NULL;

// Функция очистки буфера ввода
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Функция для отрисовки разделителя
void print_separator() {
    printf("============================================================\n");
}

void print_header(const char* title) {
    printf("\n");
    print_separator();
    printf("%s\n", title);
    print_separator();
}

void print_menu(const char* options[], int count) {
    printf("\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", options[i]);
    }
    print_separator();
}

// Функция создания элемента
struct node* get_struct(void) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (p == NULL) {
        printf("Ошибка распределения памяти\n");
        return NULL;
    }

    char s[256];
    int prio;

    printf("Введите название объекта: ");
    scanf("%255s", s);
    clear_input_buffer();

    printf("Введите приоритет: ");
    scanf("%d", &prio);
    clear_input_buffer();

    if (strlen(s) == 0) {
        printf("Пустая строка\n");
        free(p);
        return NULL;
    }

    strcpy(p->inf, s);
    p->priority = prio;
    p->next = NULL;

    return p;
}

// Функция создания элемента без приоритета
struct node* get_struct_simple(void) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (p == NULL) {
        printf("Ошибка распределения памяти\n");
        return NULL;
    }

    char s[256];
    printf("Введите название объекта: ");
    scanf("%255s", s);
    clear_input_buffer();

    if (strlen(s) == 0) {
        printf("Пустая строка\n");
        free(p);
        return NULL;
    }

    strcpy(p->inf, s);
    p->priority = 0;
    p->next = NULL;

    return p;
}

// ===== ПРИОРИТЕТНАЯ ОЧЕРЕДЬ =====
void add_to_priority_queue(void) {
    struct node* p = get_struct();
    if (p == NULL) return;

    if (priority_head == NULL || p->priority > priority_head->priority) {
        p->next = priority_head;
        priority_head = p;
    }
    else {
        struct node* current = priority_head;
        while (current->next != NULL && current->next->priority >= p->priority) {
            current = current->next;
        }
        p->next = current->next;
        current->next = p;
    }
    printf("Элемент добавлен в приоритетную очередь\n");
}

void review_priority_queue(void) {
    struct node* struc = priority_head;
    if (priority_head == NULL) {
        printf("Приоритетная очередь пуста\n");
        return;
    }

    printf("\nПриоритетная очередь:\n");
    print_separator();
    int count = 1;
    while (struc) {
        printf("%2d. %-30s [приоритет: %2d]\n", count++, struc->inf, struc->priority);
        struc = struc->next;
    }
    print_separator();
}

void remove_from_priority_queue(void) {
    if (priority_head == NULL) {
        printf("Очередь пуста\n");
        return;
    }

    struct node* temp = priority_head;
    priority_head = priority_head->next;
    printf("Удален: %s (приоритет: %d)\n", temp->inf, temp->priority);
    free(temp);
}

// ===== ОЧЕРЕДЬ (FIFO) =====
void enqueue(void) {
    struct node* p = get_struct_simple();
    if (p == NULL) return;

    if (queue_head == NULL) {
        queue_head = p;
        queue_tail = p;
    }
    else {
        queue_tail->next = p;
        queue_tail = p;
    }
    printf("Элемент добавлен в очередь\n");
}

void dequeue(void) {
    if (queue_head == NULL) {
        printf("Очередь пуста\n");
        return;
    }

    struct node* temp = queue_head;
    queue_head = queue_head->next;
    if (queue_head == NULL) queue_tail = NULL;

    printf("Удален: %s\n", temp->inf);
    free(temp);
}

void review_queue(void) {
    struct node* struc = queue_head;
    if (queue_head == NULL) {
        printf("Очередь пуста\n");
        return;
    }

    printf("\nОчередь (FIFO):\n");
    print_separator();
    int count = 1;
    while (struc) {
        printf("%2d. %-45s\n", count++, struc->inf);
        struc = struc->next;
    }
    print_separator();
}

// ===== СТЕК (LIFO) =====
void push(void) {
    struct node* p = get_struct_simple();
    if (p == NULL) return;

    p->next = stack_top;
    stack_top = p;
    printf("Элемент добавлен в стек\n");
}

void pop(void) {
    if (stack_top == NULL) {
        printf("Стек пуст\n");
        return;
    }

    struct node* temp = stack_top;
    stack_top = stack_top->next;
    printf("Удален: %s\n", temp->inf);
    free(temp);
}

void review_stack(void) {
    struct node* struc = stack_top;
    if (stack_top == NULL) {
        printf("Стек пуст\n");
        return;
    }

    printf("\nСтек (LIFO):\n");
    print_separator();
    int count = 1;
    while (struc) {
        printf("%2d. %-45s\n", count++, struc->inf);
        struc = struc->next;
    }
    print_separator();
}

// Функция для отображения статуса всех структур
void show_status() {
    printf("\nСтатус структур данных:\n");
    print_separator();

    // Считаем элементы
    int prio_count = 0, queue_count = 0, stack_count = 0;
    struct node* temp;

    for (temp = priority_head; temp != NULL; temp = temp->next) prio_count++;
    for (temp = queue_head; temp != NULL; temp = temp->next) queue_count++;
    for (temp = stack_top; temp != NULL; temp = temp->next) stack_count++;

    printf("Приоритетная очередь: %2d элементов\n", prio_count);
    printf("Очередь (FIFO):       %2d элементов\n", queue_count);
    printf("Стек (LIFO):          %2d элементов\n", stack_count);
    print_separator();
}

// Освобождение памяти
void free_all_memory() {
    struct node* temp;

    while (priority_head != NULL) {
        temp = priority_head;
        priority_head = priority_head->next;
        free(temp);
    }

    while (queue_head != NULL) {
        temp = queue_head;
        queue_head = queue_head->next;
        free(temp);
    }

    while (stack_top != NULL) {
        temp = stack_top;
        stack_top = stack_top->next;
        free(temp);
    }
}

// Функция для ожидания нажатия Enter с очисткой экрана
void wait_for_enter() {
    printf("\nНажмите Enter для продолжения...");
    clear_input_buffer();
    CLEAR_SCREEN();
}

// ===== ОСНОВНАЯ ПРОГРАММА =====
int main() {
    setlocale(LC_ALL, "Russian");

    int main_choice, inner_choice;
    int back_to_main;

    // Очистка экрана при запуске
    CLEAR_SCREEN();
    print_header("Лабораторная работа №3: Динамические списки");

    while (1) {
        const char* main_menu[] = {
            "1. Приоритетная очередь",
            "2. Очередь (FIFO)",
            "3. Стек (LIFO)",
            "4. Показать статус",
            "5. Выход"
        };

        print_menu(main_menu, 5);
        printf("Выберите опцию: ");

        if (scanf("%d", &main_choice) != 1) {
            printf("Ошибка ввода!\n");
            clear_input_buffer();
            wait_for_enter();
            continue;
        }
        clear_input_buffer();

        if (main_choice == 5) break;
        if (main_choice == 4) {
            show_status();
            wait_for_enter();
            continue;
        }

        back_to_main = 0;

        while (!back_to_main) {
            const char* menu_options[5];
            const char* title;

            switch (main_choice) {
            case 1:
                title = "ПРИОРИТЕТНАЯ ОЧЕРЕДЬ";
                menu_options[0] = "1. Добавить элемент";
                menu_options[1] = "2. Удалить элемент (наивысший приоритет)";
                menu_options[2] = "3. Просмотреть очередь";
                menu_options[3] = "4. Вернуться в главное меню";
                break;
            case 2:
                title = "ОЧЕРЕДЬ (FIFO)";
                menu_options[0] = "1. Добавить элемент (enqueue)";
                menu_options[1] = "2. Удалить элемент (dequeue)";
                menu_options[2] = "3. Просмотреть очередь";
                menu_options[3] = "4. Вернуться в главное меню";
                break;
            case 3:
                title = "СТЕК (LIFO)";
                menu_options[0] = "1. Добавить элемент (push)";
                menu_options[1] = "2. Удалить элемент (pop)";
                menu_options[2] = "3. Просмотреть стек";
                menu_options[3] = "4. Вернуться в главное меню";
                break;
            default:
                back_to_main = 1;
                continue;
            }

            CLEAR_SCREEN();
            print_header(title);
            print_menu(menu_options, 4);
            printf("Выберите операцию: ");

            if (scanf("%d", &inner_choice) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                wait_for_enter();
                continue;
            }
            clear_input_buffer();

            switch (main_choice) {
            case 1:
                switch (inner_choice) {
                case 1: add_to_priority_queue(); break;
                case 2: remove_from_priority_queue(); break;
                case 3: review_priority_queue(); break;
                case 4: back_to_main = 1; break;
                default: printf("Неверный выбор\n");
                }
                break;
            case 2:
                switch (inner_choice) {
                case 1: enqueue(); break;
                case 2: dequeue(); break;
                case 3: review_queue(); break;
                case 4: back_to_main = 1; break;
                default: printf("Неверный выбор\n");
                }
                break;
            case 3:
                switch (inner_choice) {
                case 1: push(); break;
                case 2: pop(); break;
                case 3: review_stack(); break;
                case 4: back_to_main = 1; break;
                default: printf("Неверный выбор\n");
                }
                break;
            }

            if (!back_to_main && inner_choice != 4) {
                wait_for_enter();
            }
        }

        // Очистка экрана при возврате в главное меню
        CLEAR_SCREEN();
        print_header("Лабораторная работа №3: Динамические списки");
    }

    free_all_memory();
    CLEAR_SCREEN();
    print_header("Программа завершена. До свидания!");
    return 0;
}