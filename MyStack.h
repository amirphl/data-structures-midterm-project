#ifndef MIDTERMPRO_MYSTACK_H
#define MIDTERMPRO_MYSTACK_H

#include "Service.h"

const int MAX_SIZE = 1000;

class MyStack {
private:
    Node *s = new Node[MAX_SIZE];
    int index = 0;
public:
    ~MyStack() {
        delete[] s;
    }

    MyStack(const MyStack &) = delete;
    MyStack &operator=(const MyStack &) = delete;

    Node *top() {
        return index == 0 ? nullptr : &s[index - 1];
    }

    int pop() {
        if (index == 0)
            return -1;
        index--;
        return 0;
    }

    bool empty() const {
        return index == 0;
    }

    bool push(const Node *node) {
        if (!node || index == MAX_SIZE)
            return false;
        s[index++] = *node;
        return true;
    }
};

#endif //MIDTERMPRO_MYSTACK_H
