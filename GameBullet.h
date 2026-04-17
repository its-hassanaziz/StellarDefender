#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class BulletNode {
private:
    Sprite sprite;
    Vector2f position;
    bool active;
    Vector2f velocity;
    bool isPlayerOwner;
    bool isFireType;
    BulletNode* next;
public:
    BulletNode(float x, float y, float vx, float vy, bool p, bool f, Texture& tex) {
        next = nullptr;
        position = Vector2f(x, y); 
        velocity = Vector2f(vx, vy); 
        isPlayerOwner = p; 
        isFireType = f; 
        active = true;
        sprite.setTexture(tex);
        sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
        sprite.setScale(0.08f, 0.08f);
        sprite.setPosition(position);
    }

    void move(Vector2f d) {
        position += d;
        sprite.setPosition(position);
    }

    Vector2f getPosition() const { 
        return position; 
    }
    bool isActive() const { 
        return active; 
    }
    void setActive(bool a) { 
        active = a; 
    }

    Vector2f getVelocity() const { 
        return velocity; 
    }
    bool isPlayer() const { 
        return isPlayerOwner; 
    }
    bool isFire() const { 
        return isFireType; 
    }

    BulletNode* getNext() const { 
        return next; 
    }
    void setNext(BulletNode* n) { 
        next = n; 
    }

    void draw(RenderWindow& w) { 
        if (active) 
            w.draw(sprite); 
    }
};

class BulletManager {
public:
    BulletNode* head;

    BulletManager() {
        head = nullptr;
    }

    void add(float x, float y, float vx, float vy, bool p, bool f, Texture& t) {
        BulletNode* newNode = new BulletNode(x, y, vx, vy, p, f, t);
        newNode->setNext(head); 
        head = newNode;
    }

    void update(float dt) {
        BulletNode* c = head;
        while (c) {
            if (c->isActive()) {
                c->move(c->getVelocity() * dt);
                Vector2f pos = c->getPosition();
                if (pos.y < -50 || pos.y > 650 || pos.x < -10 || pos.x > 810) 
                    c->setActive(false);
            }
            c = c->getNext();
        }
        clean();
    }

    void clean() {
        while (head && !head->isActive()) { 
            BulletNode* t = head; 
            head = head->getNext(); 
            delete t; 
        }
        BulletNode* c = head;
        while (c && c->getNext()) {
            if (!c->getNext()->isActive()) {
                BulletNode* t = c->getNext();
                c->setNext(c->getNext()->getNext());
                delete t;
            }
            else 
                c = c->getNext();
        }
    }

    void render(RenderWindow& w) {
        BulletNode* c = head; 
        while (c) { 
            c->draw(w); 
            c = c->getNext(); 
        }
    }

    void clearAll() { 
        while (head) { 
            BulletNode* t = head; 
            head = head->getNext(); 
            delete t; 
        } 
    }
};