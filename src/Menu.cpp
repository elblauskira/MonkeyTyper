#include "Menu.h"
#include <iostream>
#include <SFML/Graphics.hpp>

Menu::Menu(sf::Font& sharedFont)
    : font(sharedFont), selectedIndex(0), optionsCount(4) {

    options[0] = "Start";
    options[1] = "Game Settings";
    options[2] = "Leaderboard";
    options[3] = "Exit";

    monkeyTexture.loadFromFile("../assets/images/monkey.png");

    monkeySprite.setTexture(monkeyTexture);

    for (size_t i = 0; i < optionsCount; ++i) {
        menuTexts[i].setFont(font);
        menuTexts[i].setString(options[i]);
        menuTexts[i].setCharacterSize(60);
        menuTexts[i].setFillColor(i == selectedIndex ? sf::Color::Red : sf::Color::White);
        menuTexts[i].setStyle(sf::Text::Bold);
    }
}

void Menu::render(sf::RenderWindow& window) {
    window.clear();
    sf::Vector2u windowSize = window.getSize();

    float scaleX = static_cast<float>(windowSize.x) / monkeyTexture.getSize().x;
    float scaleY = static_cast<float>(windowSize.y) / monkeyTexture.getSize().y;
    monkeySprite.setScale(scaleX, scaleY);
    window.draw(monkeySprite);

    float textStartY = 150.0f;
    float spacing = 160.0f;

    for (size_t i = 0; i < optionsCount; ++i) {
        menuTexts[i].setFillColor(i == selectedIndex ? sf::Color::Red : sf::Color::White);
        sf::FloatRect textBounds = menuTexts[i].getLocalBounds();
        menuTexts[i].setPosition(
            (windowSize.x - textBounds.width) / 2.0f,
            textStartY + i * spacing
        );
        window.draw(menuTexts[i]);
    }
}

void Menu::handleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Up) {
        selectedIndex = (selectedIndex > 0) ? selectedIndex - 1 : optionsCount - 1;
    } else if (key == sf::Keyboard::Down) {
        selectedIndex = (selectedIndex + 1) % optionsCount;
    }
}

int Menu::getSelectedOption() const {
    return selectedIndex;
}