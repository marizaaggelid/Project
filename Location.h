#pragma once
#include <string>
#include <vector>
#include "GameObject.h"

class Location {
private:
    std::string m_id;
    std::string m_background;
    std::vector<GameObject*> m_objects; // Δομή STL

public:
    Location(const std::string& id, const std::string& bg = "");
    ~Location();

    void addObject(GameObject* obj);
    void update(float dt);
    void draw();

    const std::string& getId() const { return m_id; }
    const std::vector<GameObject*>& getObjects() const { return m_objects; }
};