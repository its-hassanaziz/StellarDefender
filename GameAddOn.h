#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class AddOnNode {
private:
    Sprite sprite;
    Vector2f position;
    bool active;
    int type;
    AddOnNode* next;
public:
    AddOnNode(float x, float y, int t, Texture& tex){
        next = nullptr;
        position = Vector2f(x, y);
        type = t;
        active = true;
        sprite.setTexture(tex);
        sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
        sprite.setScale(0.12f, 0.12f);
        sprite.setPosition(position);
    }

    void move(float dx, float dy) {
        position.x += dx;
        position.y += dy;
        sprite.setPosition(position);
    }

    Vector2f getPosition() const { 
        return position; 
    }
    void setPosition(float x, float y) { 
        position = { x, y }; 
        sprite.setPosition(position); 
    }

    bool isActive() const { 
        return active; 
    }
    void setActive(bool a) { 
        active = a;
    }

    int getType() const {
        return type; 
    }

    AddOnNode* getNext() const { 
        return next; 
    }
    void setNext(AddOnNode* n) { 
        next = n; 
    }

    void draw(RenderWindow& w) {
        if (active) 
            w.draw(sprite); 
    }
};

class AddOnManager {
public:
    AddOnNode* head;
    AddOnManager(){
        head = nullptr;
    }

    void add(float x, float y, int t, Texture& tex) {
        AddOnNode* n = new AddOnNode(x, y, t, tex);
        n->setNext(head);
        head = n;
    }

    void update(float dt) {
        AddOnNode* c = head;
        while (c) {
            if (c->isActive()) {
                c->move(0, 80 * dt);
                if (c->getPosition().y > 620) 
                    c->setActive(false);
            }
            c = c->getNext();
        }
        clean();
    }

    void clean() {
        while (head && !head->isActive()) { 
            AddOnNode* t = head;
            head = head->getNext(); 
            delete t;
        }
        AddOnNode* c = head;
        while (c && c->getNext()) {
            if (!c->getNext()->isActive()) {
                AddOnNode* t = c->getNext();
                c->setNext(c->getNext()->getNext());
                delete t;
            }
            else c = c->getNext();
        }
    }

    void render(RenderWindow& w) {
        AddOnNode* c = head; 
        while (c) { 
            c->draw(w); 
            c = c->getNext(); 
        }
    }

    void clearAll() {
        while (head) { 
            AddOnNode* t = head; 
            head = head->getNext(); 
            delete t; 
        }
    }
};