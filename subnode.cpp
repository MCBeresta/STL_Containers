#include <iostream>
#include <random>
#include <chrono>
#include <climits>
using std::cout;
using std::endl;

struct subset_node {
    int key;
    subset_node* left;
    subset_node* right;
    subset_node* parent;
};

void destructor(subset_node** sn) {

    if (sn == NULL || (*sn) == NULL) return;

    destructor(&((*sn)->left));
    delete (*sn);
    destructor(&((*sn)->right));

    return;

}

bool init(subset_node** sn) {
    *sn = NULL;
    return true;
}

bool insert(subset_node** sn, int k) {

    subset_node* active = (*sn);
    subset_node** needed = NULL;
    if (active != NULL) {
        for (;;) {

            if (k == active->key) return false;
            if (k < active->key && active->left == NULL) {
                needed = (&(active->left));
                break;
            }
            if (k > active->key && active->right == NULL) {
                needed = (&(active->right));
                break;
            }
            active = (k > active->key) ? active->right : active->left;

        }
    }
    else needed = sn;

    (*needed) = new subset_node;
    (*needed)->left = NULL;
    (*needed)->right = NULL;
    (*needed)->parent = active;
    (*needed)->key = k;
    return true;

}

unsigned int size(subset_node* sn) {

    if (sn == NULL) return 0;
    return size(sn->left) + 1 + size(sn->right);

}

unsigned int height(subset_node* sn) {

    if (sn == NULL) return 0;

    unsigned int left_height = height(sn->left);
    unsigned int right_height = height(sn->right);

    return (left_height >= right_height ? 1 + left_height : 1 + right_height);

}

subset_node* find(subset_node* sn, int k) {

    if (sn == NULL) return NULL;
    if (k == sn->key) return sn;
    if (k < sn->key) {
        return find(sn->left, k);
    }
    if (k > sn->key) {
        return find(sn->right, k);
    }
    return NULL;

}

bool remove(subset_node** sn, int k) {

    if (sn == NULL || (*sn) == NULL) return false;

    subset_node* target = find(*sn, k);
    if (target == NULL) return false;

    // it contains link to the parent's link to it's child, that is indeed target
    subset_node** needed_link_to_child_from_parent = NULL;
    if (target->parent != NULL)
        needed_link_to_child_from_parent = (target->parent->key > target->key) ? (&(target->parent->left)) : (&(target->parent->right));

    subset_node* needed_child = (target->left == NULL) ? (target->right) : (target->left);
    if (needed_link_to_child_from_parent == NULL) 
        (*sn) = needed_child;
    else 
        (*needed_link_to_child_from_parent) = needed_child;

    if (needed_child != NULL) 
        needed_child->parent = target->parent;

    // if target has two kids, we finding the most righter node in the target->left
    if (target->left != NULL && target->right != NULL) {
        subset_node* most_righter = target->left;
        for (; most_righter->right != NULL; most_righter = most_righter->right) {}
        most_righter->right = target->right;
        target->right->parent = most_righter;
    }
    delete target;
    return true;

}

unsigned int vsp_DFS(subset_node* sn, int* res, unsigned int current_index) {

    if (sn == NULL) return current_index;

    current_index = vsp_DFS(sn->left, res, current_index);
    res[current_index] = sn->key;
    current_index = vsp_DFS(sn->right, res, current_index + 1);

    return current_index;

}

int* DFS(subset_node* sn) {

    if (sn == NULL) return NULL;

    int* res = new int[size(sn)];
    vsp_DFS(sn, res, 0);

    return res;

}

