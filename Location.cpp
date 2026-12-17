#include "Location.h"
#include "sgg/graphics.h"

Location::Location(const std::string& id, const std::string& bg)
    : m_id(id), m_background(bg) {
}

Location::~Location() {
    for (GameObject* obj : m_objects) {
        delete obj;
    }
    m_objects.clear();
}

void Location::addObject(GameObject* obj) {
    if (obj) {
        m_objects.push_back(obj);
    }
}

void Location::update(float dt) {
    for (GameObject* obj : m_objects) {
        if (obj && obj->isActive()) {
            obj->update(dt);
        }
    }
}

void Location::draw() {
    graphics::Brush br;
    br.outline_opacity = 0.0f;

    if (!m_background.empty()) {
        br.texture = m_background;
        br.fill_color[0] = 1.0f;
        br.fill_color[1] = 1.0f;
        br.fill_color[2] = 1.0f;
        graphics::drawRect(8.0f, 4.5f, 16.0f, 9.0f, br);
    }
    else {
        br.fill_color[0] = 0.14f;
        br.fill_color[1] = 0.16f;
        br.fill_color[2] = 0.22f;
        graphics::drawRect(8.0f, 4.5f, 16.0f, 9.0f, br);
    }

    for (GameObject* obj : m_objects) {
        if (obj && obj->isActive()) {
            obj->draw();
        }
    }
}