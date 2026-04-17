#pragma once
#include <string>
#include <fstream>
#include <iostream>

using namespace std;

class HashNode {
private:
    string name;
    int gamesPlayed;
    HashNode* next;
public:
    HashNode(string n, int g) {
        name = n;
        gamesPlayed = g;
        next = nullptr;
    }
    string getName() const {
        return name;
    }
    int getGamesPlayed() const {
        return gamesPlayed;
    }
    void setGamesPlayed(int g) {
        gamesPlayed = g;
    }
    void incrementGames() {
        gamesPlayed++;
    }
    HashNode* getNext() const {
        return next;
    }
    void setNext(HashNode* n) {
        next = n;
    }
};

class PlayerHashTable {
private:
    static const int TABLE_SIZE = 50;
    HashNode* table[TABLE_SIZE];

    int hashFunc(string name) {
        int sum = 0;
        for (char c : name) 
            sum += c;
        return sum % TABLE_SIZE;
    }
    
public:
    PlayerHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) 
            table[i] = nullptr;
    }

    void setPlayer(string name, int games) {
        int idx = hashFunc(name);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            if (curr->getName() == name) {
                curr->setGamesPlayed(games);
                return;
            }
            curr = curr->getNext();
        }
        HashNode* newNode = new HashNode(name, games);
        newNode->setNext(table[idx]);
        table[idx] = newNode;
    }

    void incrementPlayerGame(string name) {
        int idx = hashFunc(name);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            if (curr->getName() == name) {
                curr->incrementGames();
                return;
            }
            curr = curr->getNext();
        }
        HashNode* newNode = new HashNode(name, 1);
        newNode->setNext(table[idx]);
        table[idx] = newNode;
    }

    bool playerExists(string name) {
        int idx = hashFunc(name);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            if (curr->getName() == name) 
                return true;
            curr = curr->getNext();
        }
        return false;
    }

    int getGamesPlayed(string name) {
        int idx = hashFunc(name);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            if (curr->getName() == name) 
                return curr->getGamesPlayed();
            curr = curr->getNext();
        }
        return 0;
    }

    void saveAllToFile() {
        ofstream file("player_stats.txt");
        if (file.is_open()) {
            for (int i = 0; i < TABLE_SIZE; i++) {
                HashNode* curr = table[i];
                while (curr) {
                    file << curr->getName() << " " << curr->getGamesPlayed() << endl;
                    curr = curr->getNext();
                }
            }
            file.close();
        }
    }
};