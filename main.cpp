#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BORDER_LEFT = 130;
const int BORDER_RIGHT = 670;
const int RACER_WIDTH = 50;
const int RACER_HEIGHT = 80;

int getRandomX(int a = BORDER_LEFT, int b = BORDER_RIGHT) {
    static bool seeded = false;
    if (!seeded) { srand(time(nullptr)); seeded = true; }
    int x = a + rand() % (b - a + 1);
    return (x / 10) * 10;
}

class Player {
public:
    Sprite sprite;
    float x, y;

    Player(const Texture& texture) {
        sprite.setTexture(texture);
        x = SCREEN_WIDTH / 2;
        y = SCREEN_HEIGHT - RACER_HEIGHT;
    }

    void moveLeft() {
        if (x > BORDER_LEFT) x -= 20;
    }

    void moveRight() {
        if (x < BORDER_RIGHT) x += 20;
    }

    void moveUp() {
        if (y > 0) y -= 20;
    }

    void moveDown() {
        if (y < SCREEN_HEIGHT - 70) y += 20;
    }

    void update() {
        sprite.setPosition(x, y);
    }

    FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }
};

class Obstacle {
public:
    Sprite sprite;
    float x, y;
    float speed;
    bool isBonus;

    Obstacle(const Texture& texture, float speed = 0.3f, bool isBonus = false)
        : speed(speed), isBonus(isBonus) {
        sprite.setTexture(texture);
        reset();
    }

    void reset() {
        x = getRandomX();
        y = -300 - rand() % 300; 
        sprite.setPosition(x, y);
        sprite.setScale(1, 1);
    }

    void update() {
        y += speed;
        if (y > SCREEN_HEIGHT)
            reset();
        sprite.setPosition(x, y);
    }

    FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    void hide() {
        sprite.setScale(0, 0);
    }
};


class Background {
public:
    Sprite bg1, bg2;
    float y1 = 0, y2 = -600;

    Background(const Texture& texture) {
        bg1.setTexture(texture);
        bg2.setTexture(texture);
    }

    void update() {
        y1 += 0.1f;
        y2 += 0.1f;
        if (y2 > 0) {
            y1 = 0;
            y2 = -600;
        }
        bg1.setPosition(0, y1);
        bg2.setPosition(0, y2);
    }

    void draw(RenderWindow& window) {
        window.draw(bg1);
        window.draw(bg2);
    }
};

class Game {
private:
    Texture startBgTex;
    Sprite startBg;
    RenderWindow window;
    Font font;
    Texture bgTex, playerTex, obs1Tex, obs2Tex, obs3Tex, bonusTex, gameoverTex, winTex;
    Player* player;
    vector<Obstacle*> obstacles;
    Obstacle* bonus;
    Background* background;
    int score = 0;
    float gameSpeed = 0.4f;

public:
    Game() : window(VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Car Racing") {
        font.loadFromFile("font/xirod.ttf");
        startBgTex.loadFromFile("images/MENU AWAL FIX.png");
        startBg.setTexture(startBgTex);
        startBg.setPosition(0, 0);
        bgTex.loadFromFile("images/BACKGROUND FIX.png");
        playerTex.loadFromFile("images/CAR PLAYER FIX.png");
        obs1Tex.loadFromFile("images/TRUCK NPC.png");
        obs2Tex.loadFromFile("images/AMBULANCE NPC.png");
        obs3Tex.loadFromFile("images/POLISI NPC.png");
        bonusTex.loadFromFile("images/KOIN.png");
        gameoverTex.loadFromFile("images/GAME OVER.png");
        winTex.loadFromFile("images/WIN.png");

        player = new Player(playerTex);
        background = new Background(bgTex);

        obstacles.push_back(new Obstacle(obs1Tex));
        obstacles.push_back(new Obstacle(obs2Tex));
        obstacles.push_back(new Obstacle(obs3Tex));

        bonus = new Obstacle(bonusTex, gameSpeed, true);
    }

    ~Game() {
        delete player;
        delete background;
        for (auto obs : obstacles) delete obs;
        delete bonus;
    }

    void run() {
        showStartScreen();

        while (window.isOpen()) {
            processEvents();
            update();
            render();
        }
    }

private:
void showStartScreen() {
    Text title("", font, 40);
    title.setPosition(200, 200);

    Text instruction("", font, 25);
    instruction.setPosition(250, 260);

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed)
                window.close();
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Enter)
                return;
        }

        window.clear();
        window.draw(startBg);        
        window.draw(title);
        window.draw(instruction);
        window.display();
    }
}


    void showEndScreen(bool winGame) {
        Sprite screen(winGame ? winTex : gameoverTex);
        Text finalScore("YOUR SCORE: " + to_string(score), font, 30);
        finalScore.setPosition(210, 450);

        while (window.isOpen()) {
            Event e;
            while (window.pollEvent(e)) {
                if (e.type == Event::Closed)
                    window.close();
            }
            window.clear();
            window.draw(screen);
            window.draw(finalScore);
            window.display();
        }
    }

    void processEvents() {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::Left) player->moveLeft();
                if (event.key.code == Keyboard::Right) player->moveRight();
                if (event.key.code == Keyboard::Up) player->moveUp();
                if (event.key.code == Keyboard::Down) player->moveDown();
            }
        }
    }

void update() {
    if (score > 10) gameSpeed = 0.1f;
    if (score > 40) gameSpeed = 0.2f;
    if (score > 70) gameSpeed = 0.3f;

    for (auto obs : obstacles) obs->speed = gameSpeed;
    bonus->speed = gameSpeed;

    player->update();
    for (auto obs : obstacles) obs->update();
    bonus->update();
    background->update();

    for (auto obs : obstacles) {
        if (obs->getBounds().intersects(player->getBounds())) {
            showEndScreen(false);
        }
    }

    if (player->x < BORDER_LEFT || player->x > BORDER_RIGHT - RACER_WIDTH) {
        showEndScreen(false);
    }

    if (bonus->getBounds().intersects(player->getBounds())) {
        bonus->hide();
        score += 10;
    }

    if (score > 90) {
        showEndScreen(true);
    }
}



    void render() {
        window.clear();
        background->draw(window);

        for (auto obs : obstacles) window.draw(obs->sprite);
        window.draw(bonus->sprite);
        window.draw(player->sprite);

        Text scoreText("SCORE: " + to_string(score), font, 15);
        scoreText.setPosition(5, 0);
        window.draw(scoreText);

        window.display();
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
