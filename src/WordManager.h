#ifndef WORDMANAGER_H
#define WORDMANAGER_H

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
#include "Word.h"

class WordManager {
private:
    std::vector<Word> words;
    std::vector<std::string> wordsList;
    float speed;
    int health;
    sf::Font font;
    float speedIncrementRate;
    float maxSpeed;
    float speedMultiplier;
    void spawnWord(const sf::FloatRect& restrictedZone);

public:
    WordManager(float initialSpeed, int initialHealth);
    ~WordManager() = default;

    void loadWordsFromFile(const std::string& filePath);
    void update(float deltaTime, const sf::FloatRect& restrictedZone);
    void render(sf::RenderWindow& window) const;
    void setSpeedMultiplier(float multiplier);
    int getHealth() const;
    float getSpeed() const;
    void filterWordsByLength(int minLength, int maxLength);
    void handleInput(const std::string& input, int& score);
};

#endif