#pragma once
#include <string>

using namespace std;

class QueueNode {
private:
    string name;
    int score;
    QueueNode* next;
public:
    QueueNode(string n, int s) {
        name = n; 
        score = s; 
        next = nullptr;
    }

    string getName() const { 
        return name; 
    }
    int getScore() const { 
        return score; 
    }
    QueueNode* getNext() const { 
        return next; 
    }
    void setNext(QueueNode* n) { 
        next = n; 
    }
};

class GameQueue {
private:
    QueueNode* front;
    QueueNode* rear;
public:
    GameQueue() {
        front = nullptr; 
        rear = nullptr;
    }

    void enqueue(string name, int score) {
        QueueNode* newNode = new QueueNode(name, score);
        if (rear == nullptr) {
            front = rear = newNode;
            return;
        }
        rear->setNext(newNode);
        rear = newNode;
    }

    bool dequeue(string& outName, int& outScore) {
        if (front == nullptr) 
            return false;

        QueueNode* temp = front;
        outName = temp->getName();
        outScore = temp->getScore();
        front = front->getNext();
        if (front == nullptr) 
            rear = nullptr;
        delete temp;
        return true;
    }
};