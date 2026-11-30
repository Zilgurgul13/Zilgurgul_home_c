#include <stdio.h>
#include <stdlib.h>

typedef struct {
    datatype key;
    int hd;
    int depth;
} TopViewItem;

static int top_view_add(
    TopViewItem **items,
    size_t *count,
    size_t *capacity,
    datatype key,
    int hd,
    int depth)
{
    for (size_t i = 0; i < *count; ++i) {
        if ((*items)[i].hd == hd) {
            if (depth < (*items)[i].depth) {
                (*items)[i].key = key;
                (*items)[i].depth = depth;
            }
            return 1;
        }
    }

    if (*count == *capacity) {
        size_t new_capacity = (*capacity == 0) ? 16 : *capacity * 2;
        TopViewItem *new_items =
            realloc(*items, new_capacity * sizeof **items);

        if (new_items == NULL) {
            return 0;
        }

        *items = new_items;
        *capacity = new_capacity;
    }

    (*items)[*count].key = key;
    (*items)[*count].hd = hd;
    (*items)[*count].depth = depth;
    ++(*count);

    return 1;
}

static int top_view_collect(
    tree *root,
    int hd,
    int depth,
    TopViewItem **items,
    size_t *count,
    size_t *capacity)
{
    if (root == NULL) {
        return 1;
    }

    if (!top_view_add(items, count, capacity, root->key, hd, depth)) {
        return 0;
    }

    return top_view_collect(
               root->left, hd - 1, depth + 1, items, count, capacity)
        && top_view_collect(
               root->right, hd + 1, depth + 1, items, count, capacity);
}

void btUpView(tree *root)
{
    TopViewItem *items = NULL;
    size_t count = 0;
    size_t capacity = 0;

    if (!top_view_collect(root, 0, 0, &items, &count, &capacity)) {
        free(items);
        return;
    }

    /* Сортировка слева направо по горизонтальному смещению. */
    for (size_t i = 1; i < count; ++i) {
        TopViewItem current = items[i];
        size_t j = i;

        while (j > 0 && items[j - 1].hd > current.hd) {
            items[j] = items[j - 1];
            --j;
        }

        items[j] = current;
    }

    for (size_t i = 0; i < count; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", items[i].key);
    }
    printf("\n");

    free(items);
}