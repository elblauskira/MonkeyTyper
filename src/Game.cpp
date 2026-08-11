#include "Game.h"
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include "GameConfig.h"
#include "WordManager.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

Game::Game(const GameConfig& config)
    : score(0), health(3), speed(60.0f), wordManager(100.0f, 3), displaySpeed(0.0f) {
    wordsFont.loadFromFile("../assets/fonts/Underdog.ttf");
    inputFont.loadFromFile("../assets/fonts/Underdog.ttf");
    uiFont.loadFromFile("../assets/fonts/Bebas.ttf");

    backgroundTexture.loadFromFile("../assets/images/background.png");

    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setScale(static_cast<float>(1920) / backgroundTexture.getSize().x,
                              static_cast<float>(1080) / backgroundTexture.getSize().y);

    setupUIText();

    wordManager.loadWordsFromFile("../src/words.txt");

    auto wordRange = config.getWordLengthRange();
    float speedMultiplier = config.getWordSpeedMultiplier();
    wordManager.filterWordsByLength(wordRange.first, wordRange.second);
    wordManager.setSpeedMultiplier(speedMultiplier);

    scoreText.setString("0");
}

Game::~Game() = default;

void Game::setupUIText() {
    speedText.setFont(uiFont);
    speedText.setString("0.00");
    speedText.setCharacterSize(30);
    speedText.setFillColor(sf::Color::White);
    speedText.setPosition(165.f, 780.f);

    h.setFont(uiFont);
    h.setString("Health:");
    h.setCharacterSize(50);
    h.setFillColor(sf::Color::Red);
    h.setPosition(1150.f, 690.f);

    healthText.setFont(uiFont);
    healthText.setString(std::to_string(health));
    healthText.setCharacterSize(45);
    healthText.setFillColor(sf::Color::Red);
    healthText.setPosition(1340.f, 690.f);

    s.setFont(uiFont);
    s.setString("Score:");
    s.setCharacterSize(50);
    s.setFillColor(sf::Color::Red);
    s.setPosition(130.f, 690.f);

    scoreText.setFont(uiFont);
    scoreText.setString("0");
    scoreText.setCharacterSize(50);
    scoreText.setFillColor(sf::Color::Red);
    scoreText.setPosition(300.f, 690.f);

    rect.setSize(sf::Vector2f(500.f, 50.f));
    rect.setFillColor(sf::Color::White);
    rect.setPosition(500.f, 700.f);

    input.setFont(inputFont);
    input.setString("");
    input.setCharacterSize(30);
    input.setFillColor(sf::Color::Black);
    input.setPosition(505.f, 705.f);

    gameOverText.setFont(uiFont);
    gameOverText.setString("YOU LOSE!");
    gameOverText.setCharacterSize(150);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);
    gameOverText.setPosition(500, 200);

    gameOverBuffer.loadFromFile("../assets/audio/game_over.ogg");
    gameOverSound.setBuffer(gameOverBuffer);

    restartText.setFont(uiFont);
    restartText.setString("Press R to restart");
    restartText.setCharacterSize(50);
    restartText.setFillColor(sf::Color::White);
    restartText.setPosition(550, 400);

    leaveText.setFont(uiFont);
    leaveText.setString("Press ESC to leave");
    leaveText.setCharacterSize(50);
    leaveText.setFillColor(sf::Color::White);
    leaveText.setPosition(550, 450);

}

void Game::update(sf::Clock& clock, GameConfig config) {
    if (wordManager.getHealth() <= 0) {
        if (!gameOverSoundPlayed) {
            gameOverSound.play();
            gameOverSoundPlayed = true;
        }
        return;
    }

    auto wordRange = config.getWordLengthRange();
    float speedMultiplier = config.getWordSpeedMultiplier();
    wordManager.filterWordsByLength(wordRange.first, wordRange.second);
    wordManager.setSpeedMultiplier(speedMultiplier);


    sf::Time elapsed = clock.restart();
    float deltaTime = elapsed.asSeconds();

    wordManager.update(deltaTime, sf::FloatRect(0, 0, 1920, 1080));

    displaySpeed += deltaTime * 10.0f;
    healthText.setString(std::to_string(wordManager.getHealth()));
    speedText.setString(std::to_string(displaySpeed));
}

void Game::draw(sf::RenderWindow& window) {
    window.draw(backgroundSprite);

    if (wordManager.getHealth() > 0) {
        wordManager.render(window);
    } else {
        window.draw(gameOverText);
        window.draw(restartText);
        window.draw(leaveText);
    }

    window.draw(rect);
    window.draw(input);

    window.draw(speedText);
    window.draw(h);
    window.draw(healthText);
    window.draw(s);
    window.draw(scoreText);
}

const sf::Text& Game::getInput() const {
    return input;
}

void Game::setInput(const std::string& text) {
    input.setString(text);
}

WordManager& Game::getWordManager() {
    return wordManager;
}

int& Game::getScore() {
    return score;
}

void Game::setScore(int newScore) {
    score = newScore;
    scoreText.setString(std::to_string(score));
}

void Game::setWordSpeedMultiplier(float multiplier) {
    wordManager.setSpeedMultiplier(multiplier);
}