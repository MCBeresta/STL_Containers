#include <iostream>
#include <random>
#include <chrono>

struct subvector {
    int* mas;
    unsigned int top;
    unsigned int capacity;
};

bool init(subvector* qv) {

    qv->mas = NULL;
    qv->capacity = 0;
    qv->top = 0;
    return true;

}

void destructor(subvector* qv) {
    delete[] qv->mas;
    init(qv);
}

bool resize(subvector* qv, unsigned int new_capacity) {

    if (new_capacity == 0) {
        destructor(qv);
        return true;
    }
    if (qv->capacity == new_capacity) {
        return true;
    }
    if (qv->top > new_capacity) {
        
        qv->capacity = new_capacity;
        int* mas_new = new int[new_capacity];

        for (unsigned int i = 0; i < new_capacity; i++) {
            mas_new[i] = qv->mas[i];
        }

        delete[] qv->mas;
        qv->mas = mas_new;
        qv->top = new_capacity;
        return true;

    }
    
    int* mas_new = new int[new_capacity];

    for (unsigned int i = 0; i < qv->top; i++) {
        mas_new[i] = qv->mas[i];
    }

    delete[] qv->mas;
    qv->capacity = new_capacity;
    qv->mas = mas_new;
    return true;

}

bool push_back(subvector* qv, int d) {
    
    if (qv->top == qv->capacity) {
        
        resize(qv, qv->capacity + 1);
		
    }

    qv->mas[qv->top] = d;
    qv->top++;
    return true;

}

int pop_back(subvector* qv) {

    if (qv->top == 0) return 0;
    if (qv->top == 1) {

        int res = qv->mas[0];
        destructor(qv);
        return res;

    }

    qv->top--;
    return qv->mas[qv->top];

}

void shrink_to_fit(subvector* qv) {

    if (qv->top == 0) {
        destructor(qv);
    }
    else if (qv->top < qv->capacity) {

        resize(qv, qv->top);

    }

}

void clear(subvector* qv) {

    delete[] qv->mas;
    qv->mas = new int[qv->capacity];
    qv->top = 0;

}

