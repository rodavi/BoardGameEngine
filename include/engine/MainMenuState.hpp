#pragma once
#include "MenuState.hpp"
#include "GameObject.hpp"
#include <vector>

class MainMenuState : public MenuState {
public:
    virtual void update() override;
    virtual void render() override;
    virtual bool onEnter() override;
    virtual bool onExit() override;
    virtual std::string getStateID() const override { return s_menuID; }

private:
    // Vincula los IDs del XML con las funciones de C++ [3]
    virtual void setCallbacks(const std::vector<Callback>& callbacks) override;

    // Funciones de los botones
    static void s_menuToPlay();
    static void s_exitFromMenu();

    static const std::string s_menuID;
    std::vector<GameObject*> m_gameObjects;
};