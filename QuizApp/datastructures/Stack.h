#ifndef STACK_H
#define STACK_H

#include "../models/Question.h"

struct StackNode {
    Question data;
    StackNode* next;
};

class QuestionStack {
public:
    StackNode* top;

    QuestionStack() : top(nullptr) {}

    void push(const Question& q) {
        StackNode* node = new StackNode;
        node->data = q;
        node->next = top;
        top = node;
    }

    bool pop(Question& out) {
        if (!top) return false;
        out = top->data;
        StackNode* temp = top;
        top = top->next;
        delete temp;
        return true;
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    ~QuestionStack() {
        while (top) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

#endif // STACK_H