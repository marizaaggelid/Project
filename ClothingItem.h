#pragma once
#include <string>
#include "GameObject.h"

// Αντικείμενο που μαζεύεται (σκούφος ή γάντια)
class ClothingItem : public GameObject {
public:
    ClothingItem(const std::string& name, float x, float y);

    void update(float dt) override;
    void draw() override;
    void onClick(Game& game) override;
};
