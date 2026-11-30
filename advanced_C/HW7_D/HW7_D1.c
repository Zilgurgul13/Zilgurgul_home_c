/*Вид сверху
В программе описана структура для хранения двоичного дерева:
typedef struct tree {
datatype key;
struct tree *left, *right;
} tree;
Необходимо реализовать функцию, которая печатает вид дерева сверху. Функция должна строго соответствовать прототипу:

void btUpView(tree *root)*/

#include <stdio.h>
#include <stdlib.h>

typedef int datatype;

typedef struct tree {
    datatype key;
    struct tree *left;
    struct tree *right;
} tree;

typedef struct {
    datatype key;
    int hd;       /* горизонтальное смещение */
    int depth;    /* глубина узла */
} ViewItem;

typedef struct {
    ViewItem *items;
    size_t count;
    size_t capacity;
} View;

/* Вставка ключа в двоичное дерево поиска. */
tree *insert(tree *root, datatype key)
{
    if (root == NULL) {
        tree *new_node = malloc(sizeof *new_node);
        if (new_node == NULL) {
            return NULL;
        }

        new_node->key = key;
        new_node->left = NULL;
        new_node->right = NULL;
        return new_node;
    }

    if (key < root->key) {
        tree *child = insert(root->left, key);
        if (child == NULL) {
            return NULL;
        }
        root->left = child;
    } else if (key > root->key) {
        tree *child = insert(root->right, key);
        if (child == NULL) {
            return NULL;
        }
        root->right = child;
    }
    /* Повторяющиеся ключи не добавляем. */

    return root;
}

/* Сохраняет узел, если на этой вертикали он ближе к корню. */
static int save_if_visible(View *view, datatype key, int hd, int depth)
{
    for (size_t i = 0; i < view->count; ++i) {
        if (view->items[i].hd == hd) {
            if (depth < view->items[i].depth) {
                view->items[i].key = key;
                view->items[i].depth = depth;
            }
            return 1;
        }
    }

    if (view->count == view->capacity) {
        size_t new_capacity = view->capacity == 0 ? 16 : view->capacity * 2;
        ViewItem *new_items =
            realloc(view->items, new_capacity * sizeof *view->items);

        if (new_items == NULL) {
            return 0;
        }

        view->items = new_items;
        view->capacity = new_capacity;
    }

    view->items[view->count++] = (ViewItem){key, hd, depth};
    return 1;
}

static int collect_view(tree *root, int hd, int depth, View *view)
{
    if (root == NULL) {
        return 1;
    }

    if (!save_if_visible(view, root->key, hd, depth)) {
        return 0;
    }

    return collect_view(root->left, hd - 1, depth + 1, view)
        && collect_view(root->right, hd + 1, depth + 1, view);
}

/* Сортировка сохранённых узлов слева направо. */
static void sort_view(View *view)
{
    for (size_t i = 1; i < view->count; ++i) {
        ViewItem current = view->items[i];
        size_t j = i;

        while (j > 0 && view->items[j - 1].hd > current.hd) {
            view->items[j] = view->items[j - 1];
            --j;
        }

        view->items[j] = current;
    }
}

/* Печать вида дерева сверху. */
void btUpView(tree *root)
{
    if (root == NULL) {
        printf("\n");
        return;
    }

    View view = {NULL, 0, 0};

    if (!collect_view(root, 0, 0, &view)) {
        fprintf(stderr, "Ошибка: не удалось выделить память\n");
        free(view.items);
        return;
    }

    sort_view(&view);

    for (size_t i = 0; i < view.count; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", view.items[i].key);
    }
    printf("\n");

    free(view.items);
}

/* Освобождение всех узлов дерева. */
void delete_tree(tree *root)
{
    if (root == NULL) {
        return;
    }

    delete_tree(root->left);
    delete_tree(root->right);
    free(root);
}

int main(void)
{
    tree *root = NULL;
    int value;

    while (scanf("%d", &value) == 1 && value != 0) {
        tree *new_root = insert(root, value);

        if (new_root == NULL) {
            fprintf(stderr, "Ошибка: не удалось выделить память\n");
            delete_tree(root);
            return 1;
        }

        root = new_root;
    }

    btUpView(root);
    delete_tree(root);

    return 0;
}