#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Word {
private:
    sf::Text text;
    float speed;
    bool processed;

public:
    Word(const std::string& wordStr, sf::Font& font, float x, float y, float wordSpeed);

    void move(float deltaTime);

    void render(sf::RenderWindow& window) const;

    bool operator==(const Word& other) const {
        return this->text.getString() == other.text.getString();
    }

    sf::Text& getText();
    const sf::Text& getText() const;
    sf::Vector2f getPosition() const;
    void setProcessed(bool value);
    bool isProcessed() const;
};