#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "GameConfig.h"
#include "Game.h"
#include <stdexcept>
#include <iostream>


enum AppState { MENU, GAME, OPTIONS };

int main() {
    freopen("/dev/null", "w", stderr); // remove stderr

    const int WINDOW_WIDTH = 1920;
    const int WINDOW_HEIGHT = 1080;
    const std::string WINDOW_TITLE = "MonkeyTyper";

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_TITLE);
    window.setFramerateLimit(60);

    sf::Font font;
    font.loadFromFile("../assets/fonts/Bebas.ttf");

    Menu menu(font);
    GameConfig options;
    Game* game = nullptr;
    AppState state = MENU;


    sf::RectangleShape menuBackground(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    sf::Texture menuBackgroundTexture;
    menuBackgroundTexture.loadFromFile("../assets/images/monkey.png");

    menuBackground.setTexture(&menuBackgroundTexture);

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            switch (state) {
                case MENU: {
                    if (event.type == sf::Event::KeyPressed) {
                        menu.handleInput(event.key.code);

                        if (event.key.code == sf::Keyboard::Enter) {
                            int selectedOption = menu.getSelectedOption();

                            if (selectedOption == 0) {
                                if (game != nullptr) {
                                    delete game;
                                    game = nullptr;
                                }

                                game = new Game(options);
                                state = GAME;
                                clock.restart();
                            } else if (selectedOption == 1) {
                                state = OPTIONS;
                            } else if (selectedOption == 3) {
                                window.close();
                            }
                        }
                    }
                    break;
                }

                case GAME: {
                    if (!game) break;

                    if (event.type == sf::Event::TextEntered) {
                        if (event.text.unicode == 8 && !game->getInput().getString().isEmpty()) {
                            std::string currentInput = game->getInput().getString();
                            currentInput.pop_back();
                            game->setInput(currentInput);

                        } else if (event.text.unicode >= 32 && event.text.unicode < 128) {
                            char typedChar = static_cast<char>(event.text.unicode);
                            typedChar = std::tolower(typedChar);

                            std::string currentInput = game->getInput().getString();
                            currentInput += typedChar;

                            game->setInput(currentInput);
                        }
                    }

                    if (event.type == sf::Event::KeyPressed) {
                        if (event.key.code == sf::Keyboard::Enter) {
                            if (!game->getInput().getString().isEmpty()) {
                                int currentScore = game->getScore();
                                game->getWordManager().handleInput(game->getInput().getString(), currentScore);
                                game->setScore(currentScore);
                                game->setInput("");
                            }
                        } else if (event.key.code == sf::Keyboard::Escape) {
                            state = MENU;
                            if (game) {
                                delete game;
                                game = nullptr;
                            }
                        } else if (event.key.code == sf::Keyboard::R) {
                            if (game && game->getWordManager().getHealth() <= 0) {
                                delete game;
                                game = new Game(options);
                                clock.restart();
                            }
                        }

                    }

                    if (game) {
                        game->update(clock, options);
                        game->draw(window);
                    }
                    break;
                }

                case OPTIONS: {
                    if (event.type == sf::Event::KeyPressed) {
                        if (event.key.code == sf::Keyboard::Escape) {
                            state = MENU;
                        } else if (event.key.code == sf::Keyboard::Up) {
                            options.MoveUp();
                        } else if (event.key.code == sf::Keyboard::Down) {
                            options.MoveDown();
                        } else if (event.key.code == sf::Keyboard::Enter) {
                            state = MENU;
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }

        window.clear();

        switch (state) {
            case MENU: {
                window.draw(menuBackground);
                menu.render(window);
                break;
            }

            case GAME: {
                if (game) {
                    game->update(clock, options);
                    game->draw(window);
                }
                break;
            }

            case OPTIONS: {
                options.draw(window);
                break;
            }

            default:
                break;
        }

        window.display();
    }

    if (game != nullptr) {
        delete game;
        game = nullptr;
    }

    return 0;
}