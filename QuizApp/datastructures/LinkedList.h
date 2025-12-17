#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "../models/Question.h"
#include <cstring>

struct QNode {
    Question data;
    QNode* next;
};

class QuestionList {
public:
    QNode* head;

    QuestionList() : head(nullptr) {}

    ~QuestionList() {
        clear();
    }

    void clear() {
        QNode* current = head;
        while (current) {
            QNode* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

    void insert(const Question& q) {
        QNode* newNode = new QNode;
        newNode->data = q;
        newNode->next = head;
        head = newNode;
    }

    bool find(int id) {
        QNode* current = head;
        while (current) {
            if (current->data.id == id) return true;
            current = current->next;
        }
        return false;
    }

    bool remove(int id) {
        QNode* current = head;
        QNode* prev = nullptr;

        while (current) {
            if (current->data.id == id) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    head = current->next;
                }
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }
    
    // Helper to get question by index (needed for QuizEngine probably)
    Question* getByIndex(int index) {
        QNode* current = head;
        int count = 0;
        while (current) {
            if (count == index) return &current->data;
            count++;
            current = current->next;
        }
        return nullptr;
    }
    
    int count() {
        int c = 0;
        QNode* curr = head;
        while(curr) { c++; curr=curr->next; }
        return c;
    }
};

#endif
