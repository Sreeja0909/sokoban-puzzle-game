// Copyright Sreeja Kaleru
#include <iostream>
#include <string>
#include <fstream>
#include "Sokoban.hpp"
#include <SFML/Graphics.hpp>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: ./Sokoban <level file>\n";
        return 1;
    }

    std::string filename(argv[1]);
    if (filename.length() < 4 ||
            filename.substr(filename.length() - 4) != ".lvl") {
        std::cerr << "Level file must have .lvl extension: " <<
            filename << "\n";
        return 1;
    }

    // Check if level file exists and is readable
    std::ifstream testFile(filename);
    if (!testFile.is_open()) {
        std::cerr << "Cannot open level file: " << filename << "\n";
        return 1;
    }
    testFile.close();

    SB::Sokoban game;
    std::ifstream in(filename);
    if (!in || !(in >> game)) {
        std::cerr << "Failed to parse level file: " << filename << "\n";
        return 1;
    }

    // Set window size exactly to play area
    int width = game.width() * 64;
    int height = game.height() * 64;
    sf::RenderWindow window(sf::VideoMode(width, height),
              "Sokoban", sf::Style::Close);
    window.setView(sf::View(sf::FloatRect(0, 0, static_cast<float>(width),
                   static_cast<float>(height))));

    // Check if font file exists and is readable
    std::ifstream fontTest("arial.ttf");
    if (!fontTest.is_open()) {
        std::cerr << "Cannot open font file: arial.ttf\n";
        return 1;
    }
    fontTest.close();

    // Load font for turn counter and win message
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font file: arial.ttf\n";
        return 1;
    }

    sf::Text turnText;
    turnText.setFont(font);
    turnText.setCharacterSize(20);
    turnText.setFillColor(sf::Color::White);
    turnText.setPosition(10, 10);

    sf::Text winText;
    winText.setFont(font);
    winText.setCharacterSize(30);
    winText.setFillColor(sf::Color::Green);
    winText.setPosition(width / 4.f, height / 2.f);
    winText.setString("You Won!");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed && !game.isWon()) {
                if (event.key.code == sf::Keyboard::Up)
                    game.movePlayer(SB::Direction::Up);
                else if (event.key.code == sf::Keyboard::Down)
                    game.movePlayer(SB::Direction::Down);
                else if (event.key.code == sf::Keyboard::Left)
                    game.movePlayer(SB::Direction::Left);
                else if (event.key.code == sf::Keyboard::Right)
                    game.movePlayer(SB::Direction::Right);
            }
        }

        window.clear();
        window.draw(game);

        // Draw turn counter (moves)
        turnText.setString("Turns: " + std::to_string(game.turnCount()));
        window.draw(turnText);

        // Draw win message if game is won
        if (game.isWon()) {
            window.draw(winText);
        }

        window.display();
    }

    return 0;
}
