#pragma once
#include "display.hpp"
#include "tilt_direction.hpp"

#include <vector>
#include <cstdint>

struct Point
{
	int x, y;
};


struct RenderDiff {
    bool eraseTail;
    Point tail;

    bool drawHead;
    Point head;

    bool drawFood;
    Point food;

    bool gameOver;
};

class SnakeGame
{
public:
    SnakeGame(Display &display);

    RenderDiff update();
    void render(const RenderDiff& diff);
    void onInput(uint8_t direction);
    uint8_t getSnakeLength() const;
    bool isGameOver() const { return gameOver_; }

private:

    Display &display_;
    std::vector<Point> snake_;
    Point food_;
    uint8_t dir_;      // direction
    uint8_t nextDir_;  // buffered direction
    uint8_t cellSize_; // pixels per grid cell
    uint8_t gridW_, gridH_;
    bool gameOver_;

    void drawCell(const Point &p, uint16_t color);
    void spawnFood();
    bool checkCollision(const Point &p);
    void renderFull();
};
