#ifndef QUEUE_H
#define QUEUE_H

struct Attempt {
    char name[20];
    int score;
};

struct QueueNode {
    Attempt data;
    QueueNode* next;
};

class AttemptQueue {
public:
    QueueNode* front;
    QueueNode* rear;

    AttemptQueue() : front(nullptr), rear(nullptr) {}

    void enqueue(const Attempt& a) {
        QueueNode* node = new QueueNode;
        node->data = a;
        node->next = nullptr;
        if (!rear) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
    }

    bool dequeue(Attempt& out) {
        if (!front) return false;
        out = front->data;
        QueueNode* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return true;
    }

    ~AttemptQueue() {
        while (front) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

#endif // QUEUE_H