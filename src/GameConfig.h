#pragma once
#include <SFML/Graphics.hpp>

class GameConfig {
public:
    GameConfig();

    void draw(sf::RenderWindow& window);
    void MoveUp();
    void MoveDown();

    std::pair<int, int> getWordLengthRange() const;
    float getWordSpeedMultiplier() const;
    std::string getSelectedDifficulty() const;

    ~GameConfig();

private:
    sf::Font GameConfigFont;
    sf::Text text;
    sf::Text options[4];

    sf::RectangleShape background;
    sf::Texture backgroundTexture;

    int GameConfigSelected = 0;

    struct Difficulty {
        std::string name;
        std::pair<int, int> wordLengthRange;
        float speedMultiplier;
    };
    Difficulty difficulties[4];
};