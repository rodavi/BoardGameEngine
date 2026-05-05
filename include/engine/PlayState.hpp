#pragma once
#include "GameState.hpp"
#include "GameObject.hpp"
#include "SDLGameObject.hpp"
#include <vector>

class PlayState : public GameState {
public:
    virtual void update() override;
    virtual void render() override;
    virtual bool onEnter() override;
    virtual bool onExit() override;
    virtual std::string getStateID() const override { return s_playID; }

private:
    // Función auxiliar para detectar colisiones básicas (ej: entre piezas o cursor)
    bool checkCollision(SDLGameObject* p1, SDLGameObject* p2);

    static const std::string s_playID;
    std::vector<GameObject*> m_gameObjects;
};
