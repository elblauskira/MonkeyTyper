#include "Word.h"



Word::Word(const std::string& wordStr, sf::Font& font, float x, float y, float wordSpeed)
    : speed(wordSpeed), processed(false) {
    text.setFont(font);
    text.setString(wordStr);
    text.setCharacterSize(40);
    text.setFillColor(sf::Color::White);
    text.setPosition(x, y);
}

void Word::move(float deltaTime) {
    sf::Vector2f position = text.getPosition();
    position.x += speed * deltaTime;
    text.setPosition(position);
}

void Word::render(sf::RenderWindow& window) const {
    window.draw(text);
}

sf::Text& Word::getText() {
    return text;
}

const sf::Text& Word::getText() const {
    return text;
}

sf::Vector2f Word::getPosition() const {
    return text.getPosition();
}

void Word::setProcessed(bool value) {
    processed = value;
}

bool Word::isProcessed() const {
    return processed;
}
