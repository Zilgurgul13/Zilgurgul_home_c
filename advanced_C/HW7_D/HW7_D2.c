/*Найти брата
В программе описано двоичное дерево:
typedef struct tree {
datatype key;
struct tree *left, *right;
struct tree *parent; //ссылка на родителя
} tree;
Требуется реализовать функцию, которая по ключу возвращает адрес соседнего элемента - брата. 
Если такого ключа нет или у узла нет брата, то необходимо вернуть 0.
Прототип функции:

tree * findBrother(tree *root, int key)*/


static tree *find_node_by_key(tree *root, int key)
{
    if (root == NULL) {
        return NULL;
    }

    if (root->key == key) {
        return root;
    }

    tree *found = find_node_by_key(root->left, key);
    if (found != NULL) {
        return found;
    }

    return find_node_by_key(root->right, key);
}

tree *findBrother(tree *root, int key)
{
    tree *node = find_node_by_key(root, key);

    if (node == NULL || node->parent == NULL) {
        return 0;
    }

    tree *parent = node->parent;

    if (parent->left == node) {
        return parent->right;
    }

    if (parent->right == node) {
        return parent->left;
    }

    return 0;
}