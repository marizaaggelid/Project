#include "sgg/graphics.h"
#include "Game.h"

Game* g_game = nullptr;

void draw() {
    if (g_game) g_game->draw();
}

void update(float dt) {
    if (g_game) g_game->update(dt);
}

int main(int argc, char** argv) {
    graphics::createWindow(1280, 720, "Point & Click Adventure");

    g_game = new Game();
    g_game->init();

    graphics::setDrawFunction(draw);
    graphics::setUpdateFunction(update);

    graphics::setCanvasSize(16.0f, 9.0f);
    graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

    graphics::startMessageLoop();

    delete g_game;
    return 0;
}