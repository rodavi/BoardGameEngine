#include "engine/PlayState.hpp"
#include "engine/StateParser.hpp"
#include "engine/Game.hpp"
#include "engine/InputHandler.hpp"
#include "engine/PauseState.hpp"
#include "engine/TextureManager.hpp"
#include <iostream>

const std::string PlayState::s_playID = "PLAY";

bool PlayState::onEnter() {
    StateParser stateParser;
    // Cargamos el estado desde el XML (tablero, piezas de industria, etc.) [9]
    stateParser.parseState("assets/data/play_state.xml", s_playID, &m_gameObjects, &m_textureIDList);
    
    std::cout << "Entrando en PlayState (Fase de Juego)\n";
    return true;
}

void PlayState::update() {
    // Si se pulsa ESC, "empujamos" el estado de pausa sin destruir el juego [10]
    if (TheInputHandler::Instance()->isKeyDown(SDL_SCANCODE_ESCAPE)) {
        TheGame::Instance()->getStateMachine()->pushState(new PauseState());
    }

    // Actualizar todos los objetos del tablero (piezas, marcadores)
    for (auto pObj : m_gameObjects) {
        pObj->update();
    }
}

void PlayState::render() {
    // Dibujar todos los elementos del juego
    for (auto pObj : m_gameObjects) {
        pObj->draw();
    }
}

bool PlayState::onExit() {
    // Limpieza de recursos al salir de la partida [11]
    for (auto pObj : m_gameObjects) {
        pObj->clean();
        delete pObj;
    }
    m_gameObjects.clear();

    // Limpiar texturas específicas del mapa
    for (const auto& id : m_textureIDList) {
        TheTextureManager::Instance()->clearFromTextureMap(id);
    }
    
    std::cout << "Saliendo de PlayState\n";
    return true;
}