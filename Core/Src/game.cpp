#include <cstdlib>
#include "game.hpp"


SnakeGame::SnakeGame(Display &display)
    : display_(display),
      dir_(1), nextDir_(1),
      cellSize_(5), gameOver_(false)
{
    // Compute how many grid cells fit on screen
    gridW_ = ST7735_WIDTH / cellSize_;
    gridH_ = ST7735_HEIGHT / cellSize_;
    snake_.clear();
	snake_.push_back({gridW_ / 2 - 1, gridH_ / 2});
	snake_.push_back({gridW_ / 2, gridH_ / 2});
	snake_.push_back({gridW_ / 2 + 1, gridH_ / 2});

	spawnFood();
	display_.clear(0x0000); // black background
	gameOver_ = false;

	renderFull();
}

uint8_t SnakeGame::getSnakeLength() const
{
    return snake_.size();
}

void SnakeGame::renderFull()
{
    display_.clear(0x0000);

    drawCell(food_, 0xF800);

    for (auto &seg : snake_)
        drawCell(seg, 0x07E0);
}

void SnakeGame::spawnFood()
{
    food_.x = rand() % gridW_;
    food_.y = rand() % gridH_;
}

void SnakeGame::drawCell(const Point &p, uint16_t color)
{
    display_.fillRect(p.x * cellSize_, p.y * cellSize_, cellSize_ - 1, cellSize_ - 1, color);
}

bool SnakeGame::checkCollision(const Point &p)
{
    for (auto &seg : snake_)
        if (seg.x == p.x && seg.y == p.y)
            return true;

    return false;
}

RenderDiff SnakeGame::update()
{
	RenderDiff diff = {false, {0,0}, false, {0,0}, false, {0,0}, false};

    if (gameOver_)
        return diff;

    dir_ = nextDir_;

    Point head = snake_.back();
    Point newHead = head;

    // move
    if (dir_ == 0) newHead.y--;
    else if (dir_ == 1) newHead.y++;
    else if (dir_ == 2) newHead.x--;
    else if (dir_ == 3) newHead.x++;

    // wrap
    if (newHead.x < 0) newHead.x = gridW_ - 1;
    else if (newHead.x >= gridW_) newHead.x = 0;

    if (newHead.y < 0) newHead.y = gridH_ - 1;
    else if (newHead.y >= gridH_) newHead.y = 0;

    // self collision
    for (auto &seg : snake_) {
        if (seg.x == newHead.x && seg.y == newHead.y) {
            gameOver_ = true;
            diff.gameOver = true;
            return diff;
        }
    }

    // add head segment
    snake_.push_back(newHead);
    diff.drawHead = true;
    diff.head = newHead;

    if (newHead.x == food_.x && newHead.y == food_.y) {
        spawnFood();
        diff.drawFood = true;
        diff.food = food_;
    } else {
        diff.eraseTail = true;
        diff.tail = snake_.front();
        snake_.erase(snake_.begin());
    }

    return diff;
}


void SnakeGame::render(const RenderDiff &diff)
{
    if (diff.eraseTail)
        drawCell(diff.tail, 0x0000);

    if (diff.drawHead)
        drawCell(diff.head, 0x07E0);

    if (diff.drawFood)
        drawCell(diff.food, 0xF800);
}
void SnakeGame::onInput(uint8_t direction)
{
    // prevent 180° reversal
    if ((dir_ == 0 && direction == 1) ||
        (dir_ == 1 && direction == 0) ||
        (dir_ == 2 && direction == 3) ||
        (dir_ == 3 && direction == 2))
        return;

    nextDir_ = direction;
}
