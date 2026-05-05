#pragma once
#include "SDLGameObject.hpp"
#include "engine/GameObjectFactory.hpp"
#include <functional>

// Enumeración para los frames de la hoja de sprites del botón [3]
enum button_state {
    MOUSE_OUT = 0,
    MOUSE_OVER = 1,
    CLICKED = 2
};

class MenuButton : public SDLGameObject {
public:
    MenuButton();
    
    virtual void draw() override;
    virtual void update() override;
    virtual void clean() override;
    virtual void load(const LoaderParams* pParams) override;

    // Métodos para el sistema de callbacks [4]
    void setCallback(std::function<void()> callback) { m_callback = callback; }
    int getCallbackID() const { return m_callbackID; }

private:
    std::function<void()> m_callback; // Callback usando std::function para mayor flexibilidad
    int m_callbackID;
    bool m_bReleased; // Control de liberación del mouse [5]
};

// Clase encargada de fabricar instancias de MenuButton
class MenuButtonCreator : public BaseCreator {
public:
    virtual GameObject* createGameObject() const override {
        return new MenuButton();
    }
};