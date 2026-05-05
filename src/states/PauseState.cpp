#include "engine/PauseState.hpp"
#include "engine/StateParser.hpp"
#include "engine/Game.hpp"
#include "engine/InputHandler.hpp"
#include "engine/MenuButton.hpp"
#include "engine/MainMenuState.hpp"
#include "engine/TextureManager.hpp"
#include <iostream>

const std::string PauseState::s_pauseID = "PAUSE";

bool PauseState::onEnter() {
    StateParser stateParser;
    // Cargamos texturas y botones desde el XML específico de pausa
    // m_textureIDList rastreará qué imágenes liberar al salir [3]
    if (!stateParser.parseState("assets/data/pause_state.xml", s_pauseID, &m_gameObjects, &m_textureIDList)) {
        return false;
    }

    // Registramos los punteros a funciones (callbacks)
    // El índice 0 se ignora para coincidir con IDs de XML que empiezan en 1 [4]
    m_callbacks.push_back(nullptr); 
    m_callbacks.push_back(s_pauseToMain); // callbackID="1" en XML
    m_callbacks.push_back(s_resumePlay);  // callbackID="2" en XML

    // Vinculamos la lógica a los objetos botón cargados
    setCallbacks(m_callbacks);

    std::cout << "Entrando en PauseState\n";
    return true;
}

void PauseState::setCallbacks(const std::vector<Callback>& callbacks) {
    for (auto pObj : m_gameObjects) {
        // Verificamos si el objeto es un botón antes de asignar el callback [5]
        if (dynamic_cast<MenuButton*>(pObj)) {
            MenuButton* pButton = dynamic_cast<MenuButton*>(pObj);
            pButton->setCallback(callbacks[pButton->getCallbackID()]);
        }
    }
}

void PauseState::update() {
    for (auto pObj : m_gameObjects) {
        pObj->update();
    }
}

void PauseState::render() {
    // Nota: Al ser una pausa, podrías renderizar un fondo semi-transparente aquí
    for (auto pObj : m_gameObjects) {
        pObj->draw();
    }
}

bool PauseState::onExit() {
    // Limpieza de objetos creados por la factoría en este estado
    for (auto pObj : m_gameObjects) {
        pObj->clean();
        delete pObj;
    }
    m_gameObjects.clear();

    // Liberamos memoria de video de las texturas de los botones de pausa [6]
    for (const auto& id : m_textureIDList) {
        TheTextureManager::Instance()->clearFromTextureMap(id);
    }
    
    // Resetear estados del mouse para evitar clics fantasmales al volver al juego [7]
    TheInputHandler::Instance()->reset();

    std::cout << "Saliendo de PauseState\n";
    return true;
}

// --- Lógica de los Callbacks ---

void PauseState::s_resumePlay() {
    // Simplemente sacamos este estado de la pila (FSM)
    // El control vuelve automáticamente al estado anterior (PlayState) [8]
    TheGame::Instance()->getStateMachine()->popState();
}

void PauseState::s_pauseToMain() {
    // Cambiamos totalmente el estado, limpiando la pila actual
    TheGame::Instance()->getStateMachine()->changeState(new MainMenuState());
}