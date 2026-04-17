#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "GameBullet.h"

using namespace sf;
using namespace std;

class EnemyNode {
private:
    Sprite sprite;
    Vector2f position;
    bool active;
    Vector2f velocity;
    int type;
    float shootTimer;
    float timer;
    int direction;
    int scoreVal;
    EnemyNode* next;

public:
    EnemyNode(float x, float y, int t, int lvl, Texture& tex) {
        next = nullptr;
        position = Vector2f(x, y); 
        type = t; 
        active = true; 
        direction = 1; 
        shootTimer = (rand() % 20) / 10.0f; 
        timer = 0;

        sprite.setTexture(tex);
        sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);

        if (t == 0) { 
            scoreVal = 10 * lvl; 
            sprite.setScale(0.06f, 0.06f); 
            velocity = { 30.f,30.f };
        }
        else if (t == 1) { 
            scoreVal = 20 * lvl; 
            sprite.setScale(0.14f, 0.14f); 
            velocity = { 0,30.f }; 
        }
        else if (t == 2) { 
            scoreVal = 30 * lvl; 
            sprite.setScale(0.08f, 0.08f); 
            velocity = { 0,30.f }; 
        }
        else if (t == 3) { 
            scoreVal = 100; 
            sprite.setScale(0.25f, 0.25f);
            velocity = { 100.f,20.f }; 
        }
        else { 
            scoreVal = 200; 
            sprite.setScale(0.06f, 0.06f); 
            velocity = { 0,0 }; 
        }
        sprite.setPosition(position);
    }

    void move(float dx, float dy) {
        position.x += dx;
        position.y += dy;
        sprite.setPosition(position);
    }

    void setPosition(float x, float y) { 
        position = { x, y }; 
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

    int getType() const { 
        return type; 
    }
    Vector2f getVelocity() const { 
        return velocity; 
    }
    void setVelocity(Vector2f v) { 
        velocity = v; 
    }
    void setVelocityY(float vy) { 
        velocity.y = vy; 
    }

    int getDirection() const { 
        return direction; 
    }
    void setDirection(int d) { 
        direction = d; 
    }

    float getShootTimer() const { 
        return shootTimer; 
    }
    void setShootTimer(float t) { 
        shootTimer = t; 
    }

    float getTimer() const { 
        return timer; 
    }
    void setTimer(float t) { 
        timer = t; 
    }

    int getScoreVal() const { 
        return scoreVal; 
    }

    EnemyNode* getNext() const { 
        return next; 
    }
    void setNext(EnemyNode* n) { 
        next = n; 
    }

    void draw(RenderWindow& w) { 
        if (active) 
            w.draw(sprite); 
    }
};

class EnemyManager {
public:
    EnemyNode* head;
    EnemyManager() {
        head = nullptr;
    }

    void add(float x, float y, int t, int lvl, Texture& tex) {
        EnemyNode* newNode = new EnemyNode(x, y, t, lvl, tex);
        newNode->setNext(head); 
        head = newNode;
    }

    void update(float dt, BulletManager& bullets, Texture& tBullet) {
        EnemyNode* c = head;
        while (c) {
            if (c->isActive()) {
                c->setShootTimer(c->getShootTimer() - dt);
                c->setTimer(c->getTimer() + dt);
                Vector2f pos = c->getPosition();
                int type = c->getType();

                if (type == 0) { 
                    c->move(c->getVelocity().x * c->getDirection() * dt, c->getVelocity().y * dt);
                    if (c->getPosition().x < 20 || c->getPosition().x > 780) 
                        c->setDirection(c->getDirection() * -1);
                }
                else if (type == 1) { 
                    c->move(50.0f * sin(pos.y * 0.01f) * dt, c->getVelocity().y * dt);
                }
                else if (type == 2) { 
                    c->move(40.0f * cos(c->getTimer() * 2.0f) * dt, c->getVelocity().y * dt);
                }
                else if (type == 3) {
                    c->move(c->getVelocity().x * c->getDirection() * dt, c->getVelocity().y * dt);
                    if (c->getPosition().x <= 15 || c->getPosition().x >= 785) 
                        c->setDirection(c->getDirection() * -1);
                    if (c->getPosition().y > 580) { 
                        c->setPosition(100 + rand() % 600, 50); 
                    }
                }
                else if (type == 4) {
                    c->move(60.0f * sin(c->getTimer()) * dt, 40.0f * cos(c->getTimer() * 0.5f) * dt);
                }

                pos = c->getPosition();
                if (pos.y > 580 && type != 3 && type != 4) 
                    c->setVelocityY(-abs(c->getVelocity().y));
                if (pos.y < 50 && type != 3 && type != 4) 
                    c->setVelocityY(abs(c->getVelocity().y));
                if (type == 4) {
                    if (pos.x < 0) 
                        c->setPosition(800, pos.y);
                    if (pos.x > 800) 
                        c->setPosition(0, pos.y);
                }

                if (c->getShootTimer() <= 0) {
                    bullets.add(pos.x, pos.y, 0, 200, false, false, tBullet);
                    c->setShootTimer(2.0f + (rand() % 3));
                }
            }
            c = c->getNext();
        }
        clean();
    }

    void clean() {
        while (head && !head->isActive()) { 
            EnemyNode* t = head; 
            head = head->getNext(); 
            delete t; 
        }

        EnemyNode* c = head;
        while (c && c->getNext()) {
            if (!c->getNext()->isActive()) {
                EnemyNode* t = c->getNext();
                c->setNext(c->getNext()->getNext());
                delete t;
            }
            else 
                c = c->getNext();
        }
    }

    void render(RenderWindow& w) { 
        EnemyNode* c = head; 
        while (c) { 
            c->draw(w); 
            c = c->getNext(); 
        } 
    }
    void clearAll() { 
        while (head) { 
            EnemyNode* t = head; 
            head = head->getNext(); 
            delete t; 
        } 
    }
    bool isEmpty() { 
        return head == nullptr; 
    }
};