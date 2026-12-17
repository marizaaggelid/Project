#pragma once
#include <vector>
#include <string>
#include "Location.h"
#include "Player.h"

class Game {
private:
    std::vector<Location*> m_locations;
    int m_currentLocationIndex = 0;
    Player* m_player = nullptr;
    GameObject* m_pending = nullptr; // το αντικείμενο προς το οποίο περπατάει
    std::string m_statusMessage = "Put on your hat and gloves!";


public:
    Game();
    ~Game();

    void init();
    void update(float dt);
    void draw();
    Player& getPlayer() { return *m_player; }
    void setMessage(const std::string& msg) { m_statusMessage = msg; }
    void goTo(int index, float startX);
};
