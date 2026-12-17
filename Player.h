#pragma once
#include <cmath>
#include <algorithm>
#include "GameObject.h"
#include "sgg/graphics.h"

// Το κοριτσάκι. Τα m_x, m_y είναι το σημείο ανάμεσα στα πόδια της.
class Player : public GameObject {
private:
    float m_targetX, m_targetY;

public:
    void onClick(Game& game) override {}
    bool hasHat = false;
    bool hasGloves = false;

    Player(float x, float y)
        : GameObject("Girl", x, y, 1.2f, 3.0f), m_targetX(x), m_targetY(y) {
    }

    void walkTo(float x, float y) {
        m_targetX = std::clamp(x, 1.0f, 15.0f);
        m_targetY = std::clamp(y, 6.8f, 8.6f); // μένει πάνω στο πάτωμα
    }

    void placeAt(float x, float y) {
        m_x = m_targetX = x;
        m_y = m_targetY = y;
    }

    bool hasArrived() const { return m_x == m_targetX && m_y == m_targetY; }
    bool isDressed() const { return hasHat && hasGloves; }

    void update(float dt) override {
        float dx = m_targetX - m_x;
        float dy = m_targetY - m_y;
        float distance = std::sqrt(dx * dx + dy * dy);
        float step = 0.005f * dt; // το dt είναι σε milliseconds

        if (distance <= step) {
            m_x = m_targetX;
            m_y = m_targetY;
        }
        else {
            m_x += dx / distance * step;
            m_y += dy / distance * step;
        }
    }

    void draw() override {
        graphics::Brush br;
        br.outline_opacity = 0.0f;

        float w = 2.2f;          // πλάτος
        float h = w * 2.0f;      // ύψος, για να μην παραμορφώνεται
        float cy = m_y - h / 2;  // τα πόδια μένουν στο πάτωμα

        br.texture = "assets/girl.png";
        graphics::drawRect(m_x, cy, w, h, br);
        if (hasGloves) {
            br.texture = "assets/girl_gloves.png";
            graphics::drawRect(m_x, cy, w, h, br);
        }
        if (hasHat) {
            br.texture = "assets/girl_hat.png";
            graphics::drawRect(m_x, cy, w, h, br);
        }
    }
};
