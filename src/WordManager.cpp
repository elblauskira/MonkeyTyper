#include "WordManager.h"
#include <fstream>
#include <random>
#include <iostream>
#include <algorithm>



WordManager::WordManager(float initialSpeed, int initialHealth)
    : speed(initialSpeed), health(initialHealth), speedIncrementRate(2.0f),
      maxSpeed(500.0f), speedMultiplier(1.0f) {

    font.loadFromFile("../assets/fonts/Underdog.ttf");

}

void WordManager::loadWordsFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    file.is_open();

    wordsList.clear();
    std::string word;
    while (file >> word) {
        wordsList.push_back(word);
    }


    std::shuffle(wordsList.begin(), wordsList.end(), std::mt19937(std::random_device()()));
}

void WordManager::filterWordsByLength(int minLength, int maxLength) {
    std::vector<std::string> backup = wordsList;

    wordsList.erase(
        std::remove_if(wordsList.begin(), wordsList.end(),
            [minLength, maxLength](const std::string& word) {
                return word.length() < minLength || word.length() > maxLength;
            }),
        wordsList.end()
    );

    if (wordsList.empty()) {
        wordsList = backup;
    }
}

void WordManager::handleInput(const std::string& input, int& score) {
    for (auto it = words.begin(); it != words.end();) {
        if (it->getText().getString() == input) {
            score++;
            it = words.erase(it);
        } else {
            ++it;
        }
    }
}

void WordManager::setSpeedMultiplier(float multiplier) {
    speedMultiplier = multiplier;
}

int WordManager::getHealth() const {
    return health;
}

void WordManager::update(float deltaTime, const sf::FloatRect& restrictedZone) {
    static float spawnTimer = 0.0f;
    spawnTimer += deltaTime;

    if (spawnTimer >= 1.0f) {
        spawnTimer = 0.0f;
        spawnWord(restrictedZone);
    }

    for (auto it = words.begin(); it != words.end();) {
        it->move(deltaTime);

        sf::Vector2f pos = it->getPosition();

        if (pos.x >= 1100.f) {
            it->getText().setFillColor(sf::Color(128, 0, 0));
        } else if (pos.x >= 640.f) {
            it->getText().setFillColor(sf::Color(250, 128, 114));
        } else {
            it->getText().setFillColor(sf::Color::White);
        }

        if (pos.y >= 690.f && pos.y <= 710.f) {
            it = words.erase(it);
        } else if (pos.x > restrictedZone.width - 450) {
            if (health > 0) health--;
            it = words.erase(it);
        } else {
            ++it;
        }
    }
}

void WordManager::render(sf::RenderWindow& window) const {
    for (const auto& word : words) {
        word.render(window);
    }

    sf::RectangleShape restrictedZone;
    restrictedZone.setFillColor(sf::Color::Transparent);
    restrictedZone.setPosition(0.f, 690.f);
    restrictedZone.setSize(sf::Vector2f(1920.f, 10.f));
    window.draw(restrictedZone);
}

void WordManager::spawnWord(const sf::FloatRect& restrictedZone) {
    if (wordsList.empty()) return;

    std::string word = wordsList.back();
    wordsList.pop_back();
    wordsList.insert(wordsList.begin(), word);

    float posY;
    do {
        posY = restrictedZone.top + static_cast<float>(rand()) / RAND_MAX * restrictedZone.height;

    } while ((posY >= 690.f && posY <= 750.f) || (posY > 750.f));

    words.emplace_back(word, font, restrictedZone.left - 100.f, posY, speed * speedMultiplier);
}