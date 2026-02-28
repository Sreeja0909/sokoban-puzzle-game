// Copyright Sreeja Kaleru

#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>



namespace SB {

enum class Direction { Up, Down, Left, Right };

class Sokoban : public sf::Drawable {
 public:
    Sokoban();

    int width() const;
    int height() const;
    sf::Vector2i playerLoc() const;
    void movePlayer(Direction dir);
    bool isWon() const;
    void reset();
    int turnCount() const;

    friend std::istream& operator>>(std::istream& in, Sokoban& soko);

 protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

 private:
    int w = 0, h = 0;
    std::vector<std::string> grid;
    sf::Vector2i playerPos;
    int turnCount_ = 0;

    sf::Texture texWall, texFloor, texBox, texStorage;
    sf::Texture texPlayerFront, texPlayerBack, texPlayerLeft, texPlayerRight;

    sf::Sprite sprWall, sprFloor, sprBox, sprStorage;
    sf::Sprite sprPlayer;

    void loadTextures();
};

std::istream& operator>>(std::istream& in, Sokoban& soko);

}  // namespace SB
