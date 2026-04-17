#pragma once
#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class StackNode {
private:
    string action;
    int score;
    StackNode* next;
public:
    StackNode(string a, int s) {
        action = a;
        score = s;
        next = nullptr;
    }
    string getAction() const {
        return action; 
    }
    int getScore() const {
        return score;
    }
    StackNode* getNext() const { 
        return next; 
    }
    void setNext(StackNode* n) { 
        next = n; 
    }
};

class GameStack {
private:
    StackNode* top;
public:
    GameStack() {
        top = nullptr; 
    }

    void push(string action, int score) {

        StackNode* newNode = new StackNode(action, score);

        newNode->setNext(top);
        top = newNode;
    }

    void render(RenderWindow& window, Font& font, float x, float y) {
        StackNode* curr = top;
        int count = 0;
        Text text("", font, 14);
        text.setFillColor(Color::Yellow); 
        text.setString("--- Recent Logs (STACK) ---");
        text.setPosition(x, y);
        window.draw(text);

        while (curr != nullptr && count < 5) {
            string s = "> " + curr->getAction() + (curr->getScore() > 0 ? ": " + to_string(curr->getScore()) : "");
            text.setString(s);
            text.setPosition(x, y + 25 + (count * 20));
            window.draw(text);
            curr = curr->getNext();
            count++;
        }
    }
};