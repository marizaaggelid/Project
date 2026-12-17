#pragma once
#include <string>
class Game;
class GameObject {
protected:
    std::string m_name;
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_width = 1.0f;
    float m_height = 1.0f;
    bool m_active = true;

public:
    GameObject(const std::string& name, float x, float y, float w, float h)
        : m_name(name), m_x(x), m_y(y), m_width(w), m_height(h) {
    }

    virtual ~GameObject() = default;

    // Καθαρές εικονικές μέθοδοι 
    virtual void update(float dt) = 0;
    virtual void draw() = 0;
    virtual void onClick(Game& game) = 0;

    // Έλεγχος αν έγινε κλικ πάνω στο αντικείμενο 
    bool contains(float px, float py) const {
        return m_active &&
            px >= m_x - m_width / 2.0f && px <= m_x + m_width / 2.0f &&
            py >= m_y - m_height / 2.0f && py <= m_y + m_height / 2.0f;
    }

    const std::string& getName() const { return m_name; }
    bool isActive() const { return m_active; }
    void setActive(bool active) { m_active = active; }
};