#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameConfig.h"
#include "WordManager.h"

class Game {
public:
    Game(const GameConfig& config);
    ~Game();

    void update(sf::Clock& clock, GameConfig config);
    void draw(sf::RenderWindow& window);
    const sf::Text& getInput() const;
    void setInput(const std::string& text);

    WordManager& getWordManager();
    int& getScore();
    void setScore(int newScore);
    void setWordSpeedMultiplier(float multiplier);

private:
    void setupUIText();

    sf::Font wordsFont;
    sf::Font uiFont;
    sf::Font inputFont;
    sf::Text gameOverText;
    sf::Text restartText;
    sf::Text leaveText;

    sf::SoundBuffer gameOverBuffer;
    sf::Sound gameOverSound;
    bool gameOverSoundPlayed = false;

    int score;
    int health;
    float speed;
    float displaySpeed;

    // UI elements
    sf::Text speedText;
    sf::Text healthText;
    sf::Text scoreText;
    sf::Text input;
    sf::Text h;
    sf::Text s;
    sf::RectangleShape rect;

    WordManager wordManager;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
};