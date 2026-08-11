#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>

class Menu {
private:
    const char* options[4];
    sf::Font& font;
    sf::Text menuTexts[4];
    int selectedIndex;
    size_t optionsCount;

    sf::Texture monkeyTexture;
    sf::Sprite monkeySprite;

public:
    Menu(sf::Font& sharedFont);
    void render(sf::RenderWindow& window);
    void handleInput(sf::Keyboard::Key key);
    int getSelectedOption() const;
};

#endif