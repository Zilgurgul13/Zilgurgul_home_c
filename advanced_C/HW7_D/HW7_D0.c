/*Отсортировать слова
Дана строка, состоящая из английских букв и пробелов. В конце строки символ точка. Все слова разделены одним пробелом. 
Необходимо составить из слов односвязный список и упорядочить по алфавиту. Список необходимо удалить в конце программы. 
Для сравнение строк можно использовать strcmp. Необходимо использовать данную структуры организации списка.
struct list {
char word[20];
struct list *next;
}
Необходимо реализовать односвязный список и обслуживающие его функции.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct list {
    char word[20];
    struct list *next;
};

struct list *add_to_list(struct list *head, const char *word)
{
    struct list *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return NULL;
    }

    strcpy(new_node->word, word);
    new_node->next = NULL;

    if (head == NULL) {
        return new_node;
    }

    struct list *current = head;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_node;
    return head;
}

void swap_elements(struct list *first, struct list *second)
{
    char temporary[20];

    strcpy(temporary, first->word);
    strcpy(first->word, second->word);
    strcpy(second->word, temporary);
}

void print_list(const struct list *head)
{
    while (head != NULL) {
        printf("%s", head->word);

        if (head->next != NULL) {
            printf(" ");
        }

        head = head->next;
    }

    printf("\n");
}

void delete_list(struct list *head)
{
    while (head != NULL) {
        struct list *next = head->next;
        free(head);
        head = next;
    }
}

void sort_list(struct list *head)
{
    if (head == NULL) {
        return;
    }

    int swapped;

    do {
        swapped = 0;
        struct list *current = head;

        while (current->next != NULL) {
            if (strcmp(current->word, current->next->word) > 0) {
                swap_elements(current, current->next);
                swapped = 1;
            }

            current = current->next;
        }
    } while (swapped);
}

int main(void)
{
    char input[1000];
    struct list *head = NULL;

    if (fgets(input, sizeof input, stdin) == NULL) {
        return 1;
    }

    char *word = strtok(input, " .\n");

    while (word != NULL) {
        /* В структуре для слова отведено 20 байт, включая '\0'. */
        if (strlen(word) >= sizeof ((struct list *)0)->word) {
            fprintf(stderr, "Слишком длинное слово: %s\n", word);
            delete_list(head);
            return 1;
        }

        struct list *new_head = add_to_list(head, word);
        if (new_head == NULL) {
            fprintf(stderr, "Не удалось выделить память\n");
            delete_list(head);
            return 1;
        }

        head = new_head;
        word = strtok(NULL, " .\n");
    }

    sort_list(head);
    print_list(head);
    delete_list(head);

    return 0;
}