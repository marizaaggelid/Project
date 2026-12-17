#include "Game.h"
#include "ClothingItem.h"
#include "sgg/graphics.h"

// Αόρατη περιοχή πάνω στην πόρτα της φωτογραφίας
class Door : public GameObject {
private:
    int m_target;    // σε ποια πίστα οδηγεί
    float m_startX;  // πού εμφανίζεται το κορίτσι

public:
    Door(const std::string& name, float x, float y, float w, float h, int target, float startX)
        : GameObject(name, x, y, w, h), m_target(target), m_startX(startX) {
    }

    void update(float dt) override {}
    void draw() override {}

    void onClick(Game& game) override {
        if (game.getPlayer().isDressed()) {
            game.goTo(m_target, m_startX);
            game.setMessage("Great!");
        }
        else {
            game.setMessage("It is cold! Wear your hat and gloves first.");
        }
    }
};
Game::Game() {}

Game::~Game() {
    for (Location* loc : m_locations) {
        delete loc;
    }
    delete m_player;
}

void Game::init() {
    graphics::setFont("assets/font.ttf");

    Location* room = new Location("Room", "assets/room.png");
    room->addObject(new ClothingItem("Hat", 2.7f, 7.7f));
    room->addObject(new ClothingItem("Gloves", 12.2f, 7.1f));
    room->addObject(new Door("DoorToHall", 9.35f, 4.9f, 1.7f, 5.0f, 1, 3.5f));

    Location* hall = new Location("Hall", "assets/hallway.png");
    hall->addObject(new Door("DoorOutside", 8.2f, 4.1f, 2.9f, 6.4f, 2, 8.0f));

    Location* yard = new Location("Snow Yard", "assets/snow.png");

    m_locations = { room, hall, yard };
    m_player = new Player(6.5f, 8.3f);
}

void Game::goTo(int index, float startX) {
    m_currentLocationIndex = index;
    m_player->placeAt(startX, 8.3f);
}

void Game::update(float dt) {
    if (m_locations.empty()) return;

    Location* current = m_locations[m_currentLocationIndex];
    current->update(dt);

    graphics::MouseState ms;
    graphics::getMouseState(ms);

    if (ms.button_left_pressed) {
        float mx = graphics::windowToCanvasX((float)ms.cur_pos_x);
        float my = graphics::windowToCanvasY((float)ms.cur_pos_y);

        m_pending = nullptr;
        for (GameObject* obj : current->getObjects()) {
            if (obj->contains(mx, my)) m_pending = obj;
        }
        m_player->walkTo(mx, my);
    }

    m_player->update(dt);

    if (m_pending && m_player->hasArrived()) {
        GameObject* target = m_pending;
        m_pending = nullptr;
        target->onClick(*this);
    }
}

void Game::draw() {
    if (m_locations.empty()) return;

    m_locations[m_currentLocationIndex]->draw();
    m_player->draw();

    graphics::Brush panel;
    panel.fill_color[0] = panel.fill_color[1] = panel.fill_color[2] = 0.0f;
    panel.fill_opacity = 0.6f;
    panel.outline_opacity = 0.0f;
    graphics::drawRect(8.0f, 0.5f, 16.0f, 1.0f, panel);

    graphics::Brush text;
    graphics::drawText(0.4f, 0.65f, 0.4f, m_statusMessage, text);
}