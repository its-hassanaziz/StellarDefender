#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Spaceship {
private:
    Sprite sprite;
    Vector2f position;
    int lives;
    int score;
    bool active;
    float shootCooldown; 
    float invulnTimer;
    bool powerUpMode; 
    float powerUpTimer;
    bool fireMode; 
    float fireTimer;
public:
    Spaceship(float x, float y, Texture& tex) {
        position = Vector2f(x, y); 
        lives = 3; 
        score = 0; 
        active = true; 
        shootCooldown = 0; 
        invulnTimer = 0;
        powerUpMode = false; 
        powerUpTimer = 0; 
        fireMode = false; 
        fireTimer = 0;
        sprite.setTexture(tex); 
        sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
        sprite.setScale(0.2f, 0.2f); 
        sprite.setPosition(position);
    }

    void update(float dt) {
        shootCooldown -= dt; 
        if (invulnTimer > 0) 
            invulnTimer -= dt;
        if (powerUpMode) { 
            powerUpTimer -= dt; 
            if (powerUpTimer <= 0) 
                powerUpMode = false; 
        }
        if (fireMode) { 
            fireTimer -= dt; 
            if (fireTimer <= 0) 
                fireMode = false; 
        }

        if (Keyboard::isKeyPressed(Keyboard::Left)) 
            position.x -= 300 * dt;
        if (Keyboard::isKeyPressed(Keyboard::Right)) 
            position.x += 300 * dt;
        if (Keyboard::isKeyPressed(Keyboard::Up)) 
            position.y -= 300 * dt;
        if (Keyboard::isKeyPressed(Keyboard::Down)) 
            position.y += 300 * dt;

        if (position.x < 0) 
            position.x = 800; 
        if (position.x > 800) 
            position.x = 0;
        if (position.y < 0) 
            position.y = 600; 
        if (position.y > 600) 
            position.y = 0;

        sprite.setPosition(position);
        if (invulnTimer > 0) 
            sprite.setColor(Color(255, 255, 255, 128)); 
        else 
            sprite.setColor(Color::White);
    }

    void draw(RenderWindow& w) { 
        if (active) 
            w.draw(sprite); 
    }
    bool canShoot() { 
        float coolTime = powerUpMode ? 0.1f : 0.3f; 
        if (shootCooldown <= 0) { 
            shootCooldown = coolTime; 
            return true; 
        } 
        return false; 
    }
    void takeDamage() { 
        if (invulnTimer <= 0) { 
            lives--; 
            invulnTimer = 2.0f; 
            if (lives <= 0) 
                active = false; 
        } 
    }

    void applyPowerUp(int t) {
        if (t == 3) 
            lives++;
        if (t == 0) { 
            powerUpMode = true; 
            powerUpTimer = 5.0f;
        } 
        if (t == 1) { 
            fireMode = true; 
            fireTimer = 5.0f; 
        }
        if (t == 2) 
            takeDamage();
    }
    void addScore(int s) { 
        score += s; 
    }
    bool isActive() const { 
        return active; 
    } 
    int getLives() const { 
        return lives; 
    } 
    int getScore() const { 
        return score; 
    }
    bool isPowerUp() const { 
        return powerUpMode; 
    } 
    bool isFire() const { 
        return fireMode; 
    }
    Vector2f getPos() const { 
        return position; 
    } 
    float getRadius() const { 
        return 12.0f; 
    }
};