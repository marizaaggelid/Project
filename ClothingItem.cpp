#include "ClothingItem.h"
#include "sgg/graphics.h"
#include "Game.h"

ClothingItem::ClothingItem(const std::string& name, float x, float y)
    : GameObject(name, x, y, 1.7f, 1.7f) {
}

void ClothingItem::update(float dt) {}

void ClothingItem::draw() {
    graphics::Brush br;
    br.outline_opacity = 0.0f;
    br.texture = (m_name == "Hat") ? "assets/hat.png" : "assets/gloves.png";
    graphics::drawRect(m_x, m_y, 1.7f, 1.7f, br);
}

void ClothingItem::onClick(Game& game) {
    Player& player = game.getPlayer();
    if (m_name == "Hat") player.hasHat = true;
    else player.hasGloves = true;
    setActive(false);
    game.setMessage(player.isDressed() ? "Ready! Go to the door." : "Good! One more.");
}