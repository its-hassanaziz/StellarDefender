#pragma once
#include <string>
#include <iostream>

using namespace std;

class BSTNode {
private:
    string name;
    int score;
    string badge;
    BSTNode* left;
    BSTNode* right;
public:
    BSTNode(string n, int s, string b) {
        name = n;
        score = s;
        badge = b;
        left = nullptr;
        right = nullptr;
    }

    string getName() const {
        return name;
    }
    int getScore() const {
        return score;
    }
    string getBadge() const {
        return badge;
    }
    BSTNode* getLeft() const {
        return left;
    }
    BSTNode* getRight() const {
        return right;
    }
    void setLeft(BSTNode* n) {
        left = n;
    }
    void setRight(BSTNode* n) {
        right = n;
    }
};

class ScoreEntry {
public:
    string name;
    int score;
    string badge;
};

class HighScoreBST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, string name, int score, string badge) {
        if (!node) 
            return new BSTNode(name, score, badge);
        if (score < node->getScore()) 
            node->setLeft(insert(node->getLeft(), name, score, badge));
        else 
            node->setRight(insert(node->getRight(), name, score, badge));
        return node;
    }

    void traverse(BSTNode* node, ScoreEntry arr[], int& count, int maxLimit) {
        if (!node || count >= maxLimit) 
            return;
        traverse(node->getRight(), arr, count, maxLimit);
        if (count < maxLimit) {
            arr[count].name = node->getName();
            arr[count].score = node->getScore();
            arr[count].badge = node->getBadge();
            count++;
        }
        traverse(node->getLeft(), arr, count, maxLimit);
    }

public:
    HighScoreBST() {
        root = nullptr;
    }

    void addScore(string name, int score, string badge) {
        root = insert(root, name, score, badge);
    }

    int getTopScores(ScoreEntry arr[], int maxLimit) {
        int count = 0;
        traverse(root, arr, count, maxLimit);
        return count;
    }

    bool isEmpty() { 
        return root == nullptr; 
    }
};