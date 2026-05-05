#include "engine/MainMenuState.hpp"
#include "engine/StateParser.hpp"
#include "engine/Game.hpp"
#include "engine/MenuButton.hpp"
#include "engine/PlayState.hpp"
#include <iostream>

const std::string MainMenuState::s_menuID = "MENU";

bool MainMenuState::onEnter() {
    StateParser stateParser;
    // Cargamos el estado desde el archivo externo [4]
    stateParser.parseState("assets/data/main_menu.xml", s_menuID, &m_gameObjects, &m_textureIDList);

    // Registramos las funciones que los botones pueden ejecutar [4]
    m_callbacks.push_back(0); // El ID 0 no se usa
    m_callbacks.push_back(s_menuToPlay);   // ID 1 en el XML
    m_callbacks.push_back(s_exitFromMenu); // ID 2 en el XML

    setCallbacks(m_callbacks);
    return true;
}

void MainMenuState::setCallbacks(const std::vector<Callback>& callbacks) {
    for (auto pObj : m_gameObjects) {
        // Si el objeto es un botón, le asignamos su función según su callbackID [3]
        if (MenuButton* pButton = dynamic_cast<MenuButton*>(pObj)) {
            int id = pButton->getCallbackID();
            
            // Comprobación de seguridad para evitar el Assertion Error
            if (id >= 0 && id < callbacks.size()) {
                pButton->setCallback(callbacks[id]);
            } 
            else {
                std::cerr << "Error: ID de callback " << id 
                          << " fuera de rango para el objeto " 
                          << "\n";
            }
        }
    }
}

void MainMenuState::update() {
    for (auto pObj : m_gameObjects) {
        pObj->update();
    }
}

void MainMenuState::render() {
    for (auto pObj : m_gameObjects) {
        pObj->draw();
    }
}

bool MainMenuState::onExit() {
    // Limpieza de objetos y texturas para liberar memoria [6, 7]
    for (auto pObj : m_gameObjects) {
        pObj->clean();
        delete pObj;
    }
    m_gameObjects.clear();
    return true;
}

// Lógica de transición de estados [8]
void MainMenuState::s_menuToPlay() {
    TheGame::Instance()->getStateMachine()->changeState(new PlayState());
}

void MainMenuState::s_exitFromMenu() {
    TheGame::Instance()->quit();
}
