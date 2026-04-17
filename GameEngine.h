#pragma once
#include <SFML/Graphics.hpp>
#include <ctime>
#include <fstream>
#include "GameStack.h"
#include "GameQueue.h"
#include "PlayerHashTable.h"
#include "GameBST.h"
#include "GameGraph.h"
#include "GameAddOn.h"
#include "GameBullet.h"
#include "GameEnemy.h"
#include "GameSpaceShip.h"

using namespace sf;
using namespace std;

bool checkCircleCollision(Vector2f p1, float r1, Vector2f p2, float r2);
string getBadge(int s);

class GameEngine {
private:
    RenderWindow window;
    Font font;
    Spaceship* player;
    BulletManager bulletList;
    EnemyManager enemyList;
    AddOnManager addOns;

    Texture tPlayer, tBulletP, tBulletE, tBulletF, tAlpha, tBeta, tGamma, tMonster, tDragon, tBack;
    Texture tAddonP, tAddonF, tAddonD, tAddonL;
    Sprite sBack;

    bool isPlaying;
    bool isGameOver;
    bool isEnteringName;
    string playerNameInput;
    int level;
    float addOnSpawnTimer;

    GameStack sessionLog;
    GameQueue scoreBuffer;
    PlayerHashTable playerStats;
    HighScoreBST leaderboard;
    SkillGraph graph;

    void loadAssets() {
        font.loadFromFile("Images/arial.ttf");
        tPlayer.loadFromFile("Images/spaceship.png");
        tBulletP.loadFromFile("Images/player_bullet.png");
        tBulletE.loadFromFile("Images/enemy_bullet.png");
        tBulletF.loadFromFile("Images/fire_bullet.png");
        tAlpha.loadFromFile("Images/alpha_invader.png");
        tBeta.loadFromFile("Images/beta_invader.png");
        tGamma.loadFromFile("Images/gamma_invader.png");
        tMonster.loadFromFile("Images/monster.png");
        tDragon.loadFromFile("Images/dragon.png");
        tBack.loadFromFile("Images/background.png");
        tAddonP.loadFromFile("Images/power_up.png");
        tAddonF.loadFromFile("Images/fire_addon.png");
        tAddonD.loadFromFile("Images/danger_addon.png");
        tAddonL.loadFromFile("Images/lives_addon.png");
        sBack.setTexture(tBack); 
        sBack.setScale(800.0f / tBack.getSize().x, 600.0f / tBack.getSize().y);
    }

    void initLevel() {
        enemyList.clearAll(); 
        bulletList.clearAll(); 
        addOns.clearAll();
        int count = 5 + level * 2;
        for (int i = 0; i < count; i++) {
            float x = 50 + (i % 8) * 90; 
            float y = 50 + (i / 8) * 80;
            int r = rand() % 3;

            int t = (r == 0) ? 0 : (r == 1) ? 1 : 2;
            Texture& tex = (t == 0) ? tAlpha : (t == 1) ? tBeta : tGamma;
            enemyList.add(x, y, t, level, tex);
        }
    }

    void loadData() {
        ifstream bsFile("highscores.txt");
        if (bsFile.is_open()) {
            string n, b;
            int s;
            while (bsFile >> n >> s >> b) {
                leaderboard.addScore(n, s, b);
            }
            bsFile.close();
        }

        ifstream hsFile("player_stats.txt");
        if (hsFile.is_open()) {
            string n;
            int g;
            while (hsFile >> n >> g) {
                playerStats.setPlayer(n, g);
            }
            hsFile.close();
        }
    }

    void saveGameData() {
        string n;
        int s;
        while (scoreBuffer.dequeue(n, s)) {
            string b = getBadge(s);
            leaderboard.addScore(n, s, b);

            playerStats.incrementPlayerGame(n);

            ofstream hFile("highscores.txt", ios::app);
            hFile << n << " " << s << " " << b << endl;
            hFile.close();

            playerStats.saveAllToFile();
        }
    }

public:
    GameEngine() : window(VideoMode(800, 600), "Stellar Defender") {
        srand(time(0));
        loadAssets();
        loadData();
        player = new Spaceship(400, 500, tPlayer);
        isPlaying = false; 
        isGameOver = false; 
        isEnteringName = false; 
        level = 1; 
        addOnSpawnTimer = 0;
    }

    void run() {
        Clock clock;
        while (window.isOpen()) {
            float dt = clock.restart().asSeconds();
            handleEvents();
            if (isPlaying && !isGameOver) 
                update(dt);
            render();
        }
    }

    void handleEvents() {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) 
                window.close();
            if (isEnteringName && e.type == Event::TextEntered) {
                if (e.text.unicode == 8 && !playerNameInput.empty()) 
                    playerNameInput.pop_back();
                else if (e.text.unicode < 128 && e.text.unicode > 31) 
                    playerNameInput += (char)e.text.unicode;
            }   
            if (e.type == Event::KeyPressed) {
                if (!isPlaying && !isGameOver) {
                    if (e.key.code == Keyboard::Enter) { 
                        isPlaying = true; 
                        level = 1; 
                        initLevel();
                    }
                }
                else if (isGameOver && isEnteringName) {
                    if (e.key.code == Keyboard::Enter) {
                        scoreBuffer.enqueue(playerNameInput, player->getScore());
                        sessionLog.push("Game Over: " + playerNameInput, player->getScore());
                        saveGameData();
                        isEnteringName = false; 
                        isPlaying = false; 
                        isGameOver = false;
                        delete player; 
                        player = new Spaceship(400, 500, tPlayer);
                    }
                }
            }
        }
    }

    void update(float dt) {
        player->update(dt); 
        addOns.update(dt); 
        addOnSpawnTimer += dt;
        if (addOnSpawnTimer > 5.0f) {
            if (rand() % 100 < 50) {
                int r = rand() % 4; 
                int pt = (r == 0) ? 0 : (r == 1) ? 1 : (r == 2) ? 2 : 3;
                Texture& tex = (pt == 0) ? tAddonP : (pt == 1) ? tAddonF : (pt == 2) ? tAddonD : tAddonL;
                addOns.add(rand() % 760 + 20, -20, pt, tex);
            }
            addOnSpawnTimer = 0;
        }
        if (rand() % 1000 < 2) {
            if (rand() % 2 == 0) 
                enemyList.add(400, 50, 3, level, tMonster);
            else 
                enemyList.add(400, 50, 4, level, tDragon);
        }
        if (Keyboard::isKeyPressed(Keyboard::Space) && player->canShoot()) {
            if (player->isPowerUp()) {
                for (int i = 0; i < 7; i++) {
                    float angle = -60 + i * 20; 
                    float rad = angle * 3.14159f / 180.f;
                    float vx = sin(rad) * 300; 
                    float vy = -cos(rad) * 300;
                    Texture& t = player->isFire() ? tBulletF : tBulletP;
                    bulletList.add(player->getPos().x, player->getPos().y, vx, vy, true, player->isFire(), t);
                }
            }
            else {
                Texture& t = player->isFire() ? tBulletF : tBulletP;
                bulletList.add(player->getPos().x, player->getPos().y, 0, -400, true, player->isFire(), t);
            }
        }
        bulletList.update(dt); 
        enemyList.update(dt, bulletList, tBulletE);

        BulletNode* bNode = bulletList.head;
        while (bNode) {
            if (bNode->isActive()) {
                if (bNode->isPlayer()) {
                    EnemyNode* eNode = enemyList.head;
                    while (eNode) {
                        if (eNode->isActive() && checkCircleCollision(bNode->getPosition(), 5, eNode->getPosition(), 15)) {
                            bNode->setActive(false); 
                            eNode->setActive(false); 
                            player->addScore(eNode->getScoreVal());
                            if (rand() % 100 < 15) {
                                int r = rand() % 4; 
                                int pt = (r == 0) ? 0 : (r == 1) ? 1 : (r == 2) ? 2 : 3;
                                Texture& tex = (pt == 0) ? tAddonP : (pt == 1) ? tAddonF : (pt == 2) ? tAddonD : tAddonL;
                                addOns.add(eNode->getPosition().x, eNode->getPosition().y, pt, tex);
                            }
                        }
                        eNode = eNode->getNext();
                    }
                }
                else {
                    if (checkCircleCollision(bNode->getPosition(), 4, player->getPos(), player->getRadius())) { 
                        bNode->setActive(false); 
                        player->takeDamage(); 
                    }
                }
            }
            bNode = bNode->getNext();
        }

        AddOnNode* aNode = addOns.head;
        while (aNode) {
            if (aNode->isActive() && checkCircleCollision(aNode->getPosition(), 15, player->getPos(), player->getRadius())) {
                player->applyPowerUp(aNode->getType());
                aNode->setActive(false);
            }
            aNode = aNode->getNext();
        }

        EnemyNode* eNode = enemyList.head;
        while (eNode) {
            if (eNode->isActive() && checkCircleCollision(eNode->getPosition(), 15, player->getPos(), player->getRadius())) {
                player->takeDamage(); 
                eNode->setActive(false);
            }
            eNode = eNode->getNext();
        }

        if (enemyList.isEmpty()) { 
            level++; 
            sessionLog.push("Cleared Level " + to_string(level - 1), 0); 
            initLevel(); 
        }
        if (!player->isActive()) { 
            isGameOver = true; 
            isEnteringName = true; 
            playerNameInput = ""; 
        }
    }

    void render() {
        window.clear(Color::Black);
        window.draw(sBack);
        if (!isPlaying && !isGameOver) {
            Text t("STELLAR DEFENDER", font, 36); 
            t.setPosition(250, 40);
            window.draw(t);

            ScoreEntry topScores[10]; 
            int count = leaderboard.getTopScores(topScores, 10);
            graph.buildGraph(topScores, count);
            Text listT("Top Ranks (BST) & Stats (Hash Table):", font, 20); 
            listT.setPosition(50, 100); 
            window.draw(listT);

            if (count == 0) {
                Text noData("No Records Found. Play a game to save scores!", font, 18);
                noData.setPosition(100, 150); 
                window.draw(noData);
            }
            else {
 
                int headerY = 140;
                int rowStartY = 170;
                int rowHeight = 30;

                int xNo = 50, xName = 100, xScore = 250, xBadge = 350, xGames = 460;

                Text hNo("No.", font, 18); hNo.setFillColor(Color::Cyan); hNo.setPosition(xNo, headerY);
                Text hName("Name", font, 18); hName.setFillColor(Color::Cyan); hName.setPosition(xName, headerY);
                Text hScore("Score", font, 18); hScore.setFillColor(Color::Cyan); hScore.setPosition(xScore, headerY);
                Text hBadge("Badge", font, 18); hBadge.setFillColor(Color::Cyan); hBadge.setPosition(xBadge, headerY);
                Text hGames("Games", font, 18); hGames.setFillColor(Color::Cyan); hGames.setPosition(xGames, headerY);

                window.draw(hNo); 
                window.draw(hName); 
                window.draw(hScore); 
                window.draw(hBadge); 
                window.draw(hGames);

                for (int i = 0; i < count; i++) {
                    int games = playerStats.getGamesPlayed(topScores[i].name);
                    int currentY = rowStartY + (i * rowHeight);

                    Text tNo(to_string(i + 1) + ".", font, 16); 
                    tNo.setPosition(xNo, currentY);
                    Text tName(topScores[i].name, font, 16); 
                    tName.setPosition(xName, currentY);
                    Text tScore(to_string(topScores[i].score), font, 16); 
                    tScore.setPosition(xScore, currentY);
                    Text tBadge(topScores[i].badge, font, 16); 
                    tBadge.setPosition(xBadge, currentY);
                    Text tGames(to_string(games), font, 16); 
                    tGames.setPosition(xGames, currentY);

                    window.draw(tNo); 
                    window.draw(tName); 
                    window.draw(tScore);
                    window.draw(tBadge);
                    window.draw(tGames);
                }

                graph.renderClusters(window, font, 530, 100);
            }
            Text grp("Developed By: Muhammad Hassan Aziz", font, 16);
            grp.setFillColor(Color::Yellow); 
            grp.setPosition(100, 560); 
            window.draw(grp);

            Text info("Press ENTER to Start", font, 24); 
            info.setPosition(280, 500); 
            window.draw(info);
        }
        else if (isGameOver) {
            Text t("GAME OVER", font, 40); 
            t.setPosition(300, 100); 
            t.setFillColor(Color::Red);
            window.draw(t);

            Text s("Score: " + to_string(player->getScore()), font, 30);
            s.setPosition(320, 160); 
            window.draw(s);

            if (isEnteringName) {
                bool exists = playerStats.playerExists(playerNameInput);
                string status = exists ? " (Welcome Back!)" : " (New Player)";
                Color c = exists ? Color::Green : Color::Yellow;
                Text p("Enter Name: " + playerNameInput, font, 25); 
                p.setPosition(250, 220); 
                window.draw(p);

                if (!playerNameInput.empty()) {
                    Text statusT(status, font, 20); 
                    statusT.setPosition(250, 260); 
                    statusT.setFillColor(c); 
                    window.draw(statusT);
                }
            }
            sessionLog.render(window, font, 300, 300);
        }
        else {
            player->draw(window); 
            enemyList.render(window); 
            addOns.render(window); 
            bulletList.render(window);
            Text scoreT("Score: " + to_string(player->getScore()), font, 20); scoreT.setPosition(10, 10);
            Text livesT("Lives: " + to_string(player->getLives()), font, 20); livesT.setPosition(10, 35);
            Text levelT("Level: " + to_string(level), font, 20); levelT.setPosition(10, 60);
            window.draw(scoreT); window.draw(livesT); window.draw(levelT);
        }
        window.display();
    }
};