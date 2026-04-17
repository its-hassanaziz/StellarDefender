#pragma once
#include <string>
#include <iostream>
#include "GameBST.h" 

using namespace std;
using namespace sf;

class AdjNode {
private:
    int destIndex;
    AdjNode* next;
public:
    AdjNode(int d) {
        destIndex = d;
        next = nullptr;
    }

    int getDestIndex() const { 
        return destIndex; 
    }
    AdjNode* getNext() const { 
        return next; 
    }
    void setNext(AdjNode* n) { 
        next = n; 
    }
};

class IntQueueNode {
private:
    int val;
    IntQueueNode* next;
public:
    IntQueueNode(int v) {
        val = v;
        next = nullptr;
    }

    int getVal() const { 
        return val; 
    }
    IntQueueNode* getNext() const { 
        return next; 
    }
    void setNext(IntQueueNode* n) { 
        next = n; 
    }
};

class BFSQueue {
    IntQueueNode* front;
    IntQueueNode* rear;
public:
    BFSQueue() {
        front = nullptr;
        rear = nullptr;
    }

    void enqueue(int val) {
        IntQueueNode* n = new IntQueueNode(val);
        if (!rear) { 
            front = rear = n; 
        }
        else { 
            rear->setNext(n); 
            rear = n; 
        }
    }

    int dequeue() {
        if (!front) 
            return -1;
        IntQueueNode* t = front;
        int v = t->getVal();
        front = front->getNext();
        if (!front) 
            rear = nullptr;
        delete t;
        return v;
    }

    bool isEmpty() { 
        return front == nullptr; 
    }
};

class SkillGraph {
private:
    static const int MAX_NODES = 20;
    AdjNode* adjList[MAX_NODES];
    string playerNames[MAX_NODES];
    int playerScores[MAX_NODES];
    int nodeCount;
public:
    SkillGraph() {
        nodeCount = 0;
        for (int i = 0; i < MAX_NODES; i++) 
            adjList[i] = nullptr;
    }

    void clear() {
        for (int i = 0; i < MAX_NODES; i++) {
            AdjNode* curr = adjList[i];
            while (curr) {
                AdjNode* temp = curr;
                curr = curr->getNext();
                delete temp;
            }
            adjList[i] = nullptr;
        }
        nodeCount = 0;
    }

    void addEdge(int u, int v) {
        AdjNode* n1 = new AdjNode(v);
        n1->setNext(adjList[u]);
        adjList[u] = n1;

        AdjNode* n2 = new AdjNode(u);
        n2->setNext(adjList[v]);
        adjList[v] = n2;
    }

    void buildGraph(ScoreEntry scores[], int count) {
        clear();
        nodeCount = (count > MAX_NODES) ? MAX_NODES : count;
        for (int i = 0; i < nodeCount; i++) {
            playerNames[i] = scores[i].name;
            playerScores[i] = scores[i].score;
        }

        for (int i = 0; i < nodeCount; i++) {
            for (int j = i + 1; j < nodeCount; j++) {
                if (abs(playerScores[i] - playerScores[j]) <= 500) {
                    addEdge(i, j);
                }
            }
        }
    }

    void renderClusters(RenderWindow& window, Font& font, float xPos, float yPos) {
        Text t("", font, 14);
        t.setFillColor(Color::Cyan);
        t.setString("<--- Skill Clusters (GRAPH BFS) --->");
        t.setPosition(xPos, yPos);
        window.draw(t);

        bool visited[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) 
            visited[i] = false;

        float currentY = yPos + 30;
        int clusterNum = 1;

        for (int i = 0; i < nodeCount; i++) {
            if (!visited[i]) {
                string line = "Group " + to_string(clusterNum++) + ": ";
                string printed[20];
                int pCount = 0;

                BFSQueue q;
                q.enqueue(i);
                visited[i] = true;

                while (!q.isEmpty()) {
                    int curr = q.dequeue();
                    bool found = false;
                    for (int k = 0; k < pCount; k++) {
                        if (printed[k] == playerNames[curr])
                            found = true;
                    }

                    if (!found) {
                        line += "[" + playerNames[curr] + "] ";
                        printed[pCount++] = playerNames[curr];
                    }

                    AdjNode* temp = adjList[curr];
                    while (temp) {
                        int neighbor = temp->getDestIndex();
                        if (!visited[neighbor]) {
                            visited[neighbor] = true;
                            q.enqueue(neighbor);
                        }
                        temp = temp->getNext();
                    }
                }

                t.setString(line);
                t.setPosition(xPos, currentY);
                window.draw(t);
                currentY += 25;
            }
        }
    }
};