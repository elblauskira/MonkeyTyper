#include "GameConfig.h"
#include <SFML/Graphics.hpp>
#include <stdexcept>

GameConfig::GameConfig() {
    difficulties[0] = {"Normal", {2, 10}, 1.0f};
    difficulties[1] = {"Easy", {2, 4}, 1.0f};
    difficulties[2] = {"Medium", {3, 5}, 1.5f};
    difficulties[3] = {"Hard", {7, 10}, 1.5f};

    GameConfigFont.loadFromFile("../assets/fonts/Bebas.ttf");

    backgroundTexture.loadFromFile("../assets/images/option.png");

    background.setSize(sf::Vector2f(1920.f, 1080.f));
    background.setTexture(&backgroundTexture);

    background.setPosition(-100.f, 0.f);

    text.setFont(GameConfigFont);
    text.setString("Choose game difficulty:");
    text.setCharacterSize(80);
    text.setFillColor(sf::Color(139, 69, 19));
    text.setPosition(400.f, 200.f);

    float lineSpacing = GameConfigFont.getLineSpacing(70);

    options[0].setFont(GameConfigFont);
    options[0].setString("Normal game - (default)");
    options[0].setCharacterSize(70);
    options[0].setFillColor(sf::Color::White);
    options[0].setPosition(400.f, 300.f);

    options[1].setFont(GameConfigFont);
    options[1].setString("Easy game - (2-4 letters)");
    options[1].setCharacterSize(70);
    options[1].setFillColor(sf::Color::White);
    options[1].setPosition(400.f, 300.f + lineSpacing);

    options[2].setFont(GameConfigFont);
    options[2].setString("Medium game - (3-5 letters)");
    options[2].setCharacterSize(70);
    options[2].setFillColor(sf::Color::White);
    options[2].setPosition(400.f, 300.f + 2 * lineSpacing);

    options[3].setFont(GameConfigFont);
    options[3].setString("Hard game - (7-10 letters)");
    options[3].setCharacterSize(70);
    options[3].setFillColor(sf::Color::White);
    options[3].setPosition(400.f, 300.f + 3 * lineSpacing);

    options[0].setFillColor(sf::Color(0, 51, 0));
}

std::pair<int, int> GameConfig::getWordLengthRange() const {
    return difficulties[GameConfigSelected].wordLengthRange;
}

float GameConfig::getWordSpeedMultiplier() const {
    return difficulties[GameConfigSelected].speedMultiplier;
}

std::string GameConfig::getSelectedDifficulty() const {
    return difficulties[GameConfigSelected].name;
}

GameConfig::~GameConfig() = default;

void GameConfig::MoveUp() {
    options[GameConfigSelected].setFillColor(sf::Color::White);

    GameConfigSelected = (GameConfigSelected - 1 + 4) % 4;

    options[GameConfigSelected].setFillColor(sf::Color(0, 51, 0));
}

void GameConfig::MoveDown() {
    options[GameConfigSelected].setFillColor(sf::Color::White);

    GameConfigSelected = (GameConfigSelected + 1) % 4;

    options[GameConfigSelected].setFillColor(sf::Color(0, 51, 0));
}

void GameConfig::draw(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(text);
    for (int i = 0; i < 4; ++i) {
        window.draw(options[i]);
    }
}