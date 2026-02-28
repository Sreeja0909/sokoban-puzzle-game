// copyright
#include "Sokoban.hpp"
#include <iostream>
#include <stdexcept>
#include <fstream>

namespace SB {

Sokoban::Sokoban() {
    loadTextures();
}

void Sokoban::loadTextures() {
    if (!texWall.loadFromFile("block_06.png"))
        throw std::runtime_error("Failed to load block_06.png");
    if (!texFloor.loadFromFile("ground_01.png"))
        throw std::runtime_error("Failed to load ground_01.png");
    if (!texBox.loadFromFile("crate_03.png"))
        throw std::runtime_error("Failed to load crate_03.png");
    if (!texStorage.loadFromFile("ground_04.png"))
        throw std::runtime_error("Failed to load ground_04.png");
    if (!texPlayerFront.loadFromFile("player_05.png"))
        throw std::runtime_error("Failed to load player_05.png");
    if (!texPlayerBack.loadFromFile("player_08.png"))
        throw std::runtime_error("Failed to load player_08.png");
    if (!texPlayerLeft.loadFromFile("player_20.png"))
        throw std::runtime_error("Failed to load player_20.png");
    if (!texPlayerRight.loadFromFile("player_17.png"))
        throw std::runtime_error("Failed to load player_17.png");

    sprWall.setTexture(texWall);
    sprFloor.setTexture(texFloor);
    sprBox.setTexture(texBox);
    sprStorage.setTexture(texStorage);
    sprPlayer.setTexture(texPlayerFront);
}

int Sokoban::width() const { return w; }
int Sokoban::height() const { return h; }
sf::Vector2i Sokoban::playerLoc() const { return playerPos; }
int Sokoban::turnCount() const { return turnCount_; }

void Sokoban::movePlayer(Direction dir) {
    // Update sprite direction
    switch (dir) {
        case Direction::Up:    sprPlayer.setTexture(texPlayerBack); break;
        case Direction::Down:  sprPlayer.setTexture(texPlayerFront); break;
        case Direction::Left:  sprPlayer.setTexture(texPlayerLeft); break;
        case Direction::Right: sprPlayer.setTexture(texPlayerRight); break;
    }

    sf::Vector2i newPos = playerPos;
    sf::Vector2i pushPos = playerPos;

    switch (dir) {
        case Direction::Up:    newPos.y--; pushPos.y -= 2; break;
        case Direction::Down:  newPos.y++; pushPos.y += 2; break;
        case Direction::Left:  newPos.x--; pushPos.x -= 2; break;
        case Direction::Right: newPos.x++; pushPos.x += 2; break;
    }

    if (newPos.x < 0 || newPos.x >= w || newPos.y < 0 || newPos.y >= h)
        return;

    char target = grid[newPos.y][newPos.x];

    if (target == '.' || target == 'a') {
        grid[playerPos.y][playerPos.x] = (grid[playerPos.y][playerPos.x] == '@')
         ? '.' : 'a';
        grid[newPos.y][newPos.x] = '@';
        playerPos = newPos;
        ++turnCount_;
        return;
    }

    if (target == 'A' || target == '1') {
        if (pushPos.x < 0 || pushPos.x >= w || pushPos.y < 0 || pushPos.y >= h)
            return;
        char pushTarget = grid[pushPos.y][pushPos.x];
        if (pushTarget == '.' || pushTarget == 'a') {
            grid[playerPos.y][playerPos.x] =
                      (grid[playerPos.y][playerPos.x] == '@')
             ? '.' : 'a';
            grid[newPos.y][newPos.x] = '@';
            grid[pushPos.y][pushPos.x] = (pushTarget == 'a') ? '1' : 'A';
            playerPos = newPos;
            ++turnCount_;
        }
    }
}

bool Sokoban::isWon() const {
    for (const auto& row : grid)
        for (char ch : row)
            if (ch == 'A') return false;
    return true;
}

void Sokoban::reset() {
    w = h = 0;
    grid.clear();
    playerPos = {0, 0};
    turnCount_ = 0;
    sprPlayer.setTexture(texPlayerFront);
}

void Sokoban::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    const float tileSize = 64.f;
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            char ch = grid[y][x];
            sf::Sprite tile;

            tile = (ch == 'a' || ch == '1') ? sprStorage : sprFloor;
            tile.setPosition(x * tileSize, y * tileSize);
            target.draw(tile, states);

            if (ch == '#') {
                tile = sprWall;
            } else if (ch == '@') {
                tile = sprPlayer;
            } else if (ch == 'A' || ch == '1') {
                tile = sprBox;
            } else {
                continue;
            }
            tile.setPosition(x * tileSize, y * tileSize);
            target.draw(tile, states);
        }
    }
}

std::istream& operator>>(std::istream& in, Sokoban& soko) {
    soko.reset();
    in >> soko.h >> soko.w;
    if (soko.h <= 0 || soko.w <= 0) {
        throw std::runtime_error("Invalid dimensions");
    }
    std::string line;
    std::getline(in, line);

    int playerCount = 0;
    for (int i = 0; i < soko.h; ++i) {
        std::getline(in, line);
        if (line.length() != static_cast<size_t>(soko.w)) {
            throw std::runtime_error("Invalid line width at row " +
                 std::to_string(i + 1));
        }
        for (char ch : line) {
            if (ch != '#' && ch != '.' && ch != 'a'
                && ch != 'A' && ch != '@' && ch != '1') {
                throw std::runtime_error("Invalid character '" +
                    std::string(1, ch) + "' in level file");
            }
        }
        soko.grid.push_back(line);
        for (int j = 0; j < soko.w; ++j) {
            if (line[j] == '@') {
                soko.playerPos = {j, i};
                ++playerCount;
            }
        }
    }
    if (playerCount != 1) {
        throw std::runtime_error("Level must have exactly one player"
                    + std::to_string(playerCount));
    }
    return in;
}

}  // namespace SB
