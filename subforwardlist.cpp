#include <iostream>
#include <random>
#include <chrono>
using std::cout;
using std::endl;

struct subforwardlist {

    int data;
    subforwardlist* next;

};

bool init(subforwardlist **sfl) {

    *sfl = NULL;
    return true;

}

bool push_back(subforwardlist **sfl, int d) {
    
    if (!(*sfl)) {
        subforwardlist* tmp = new subforwardlist;
        tmp->data = d;
        tmp->next = NULL;
        *sfl = tmp;
        return true;
    }
    subforwardlist* tmp_active = *sfl;
    for (;;) {
        if (!tmp_active->next) {
            subforwardlist* tmp = new subforwardlist;
            tmp->data = d;
            tmp->next = NULL;
            tmp_active->next = tmp;
            return true;
        }
        tmp_active = tmp_active->next;
    }

}

bool push_forward(subforwardlist** sfl, int d) {

    if (!(*sfl)) {
        subforwardlist* tmp = new subforwardlist;
        tmp->data = d;
        tmp->next = NULL;
        *sfl = tmp;
        return true;
    }
    else {

        subforwardlist* tmp = new subforwardlist;
        tmp->data = d;
        tmp->next = *sfl;
        *sfl = tmp;
        return true;

    }

}

int pop_forward(subforwardlist** sfl) {

    int res;
    if (!(*sfl)) {
        return 0;
    }
    if (!(*sfl)->next) {
        res = (*sfl)->data;
        delete (*sfl);
        init(sfl);
        return res;
    }
    else {
        subforwardlist* tmp = (*sfl)->next;
        res = (*sfl)->data;
        delete (*sfl);
        *sfl = tmp;
        return res;
    }

}

int pop_back(subforwardlist** sfl) {

    int res;
    if (!(*sfl)) {
        return 0;
    }

    subforwardlist* tmp_active = *sfl;
    if (!tmp_active->next) {
        res = (*sfl)->data;
        delete *sfl;
        init(sfl);
        return res;
    }

    subforwardlist* tmp_prev = NULL;
    for (;;) {
        if (!tmp_active->next) {
            res = tmp_active->data;
            delete tmp_active;
            tmp_prev->next = NULL;
            return res;
        }
        tmp_prev = tmp_active;
        tmp_active = tmp_active->next;
    }

}


bool push_where(subforwardlist **sfl, unsigned int where, int d) {

    if (!(*sfl)) {
        subforwardlist* tmp = new subforwardlist;
        tmp->data = d;
        tmp->next = NULL;
        *sfl = tmp;
        return true;
    }
    if (where == 0) {
        push_forward(sfl, d);
        return true;
    }

    subforwardlist* tmp_active = *sfl;
    for (unsigned int k = 0;; k++) {

        if (k + 1 == where) {
            subforwardlist* tmp = new subforwardlist;
            tmp->next = tmp_active->next;
            tmp->data = d;
            tmp_active->next = tmp;
            return true;
        }
        tmp_active = tmp_active->next;

    }

}


int erase_where(subforwardlist **sfl, unsigned int where) {

    int res;
    if (!(*sfl)) {
        return 0;
    }
    if (where == 0) {
        return pop_back(sfl);
    }
    subforwardlist* tmp_active = *sfl;
    for (unsigned int k = 0;; k++) {

        if (!tmp_active->next) {
            return pop_back(sfl);
        }
        if (k + 1 == where) {
            subforwardlist* tmp = tmp_active->next;
            res = tmp->data;
            tmp_active->next = tmp->next;
            delete tmp;
            return res;
        }

        tmp_active = tmp_active->next;

    }

}

unsigned int size(subforwardlist* sfl) {

    if (!sfl) return 0;
    for (unsigned int k = 1;; k++) {
        if (!sfl->next) {
            return k;
        }
        sfl = sfl->next;
    }

}

void clear(subforwardlist **sfl) {

    if (!(*sfl)) {
        return;
    }
    for (;;) {
        pop_forward(sfl);
        if (!(*sfl)->next) {
            pop_forward(sfl);
            return;
        }
    }

}
