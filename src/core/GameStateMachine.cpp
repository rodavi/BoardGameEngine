#include "engine/GameStateMachine.hpp"
#include <iostream>

void GameStateMachine::pushState(GameState* pState) {
    m_gameStates.push_back(pState);
    if (!m_gameStates.back()->onEnter()) {
        std::cerr << "Error al entrar en el estado: " << pState->getStateID() << std::endl;
    }
}

void GameStateMachine::popState() {
    if (!m_gameStates.empty()) {
        // Llamamos al ciclo de limpieza del estado antes de borrarlo
        if (m_gameStates.back()->onExit()) {
            delete m_gameStates.back();
            m_gameStates.pop_back();
        }
    }
}

void GameStateMachine::changeState(GameState* pState) {
    if (!m_gameStates.empty()) {
        // Evitar recargar el mismo estado si ya es el activo
        if (m_gameStates.back()->getStateID() == pState->getStateID()) {
            return;
        }

        // Salir y eliminar el estado actual
        if (m_gameStates.back()->onExit()) {
            delete m_gameStates.back();
            m_gameStates.pop_back();
        }
    }

    // Insertar el nuevo estado y ejecutar su inicialización
    m_gameStates.push_back(pState);
    m_gameStates.back()->onEnter();
}

void GameStateMachine::update() {
    if (!m_gameStates.empty()) {
        // Solo actualizamos el estado que está en la cima (cima de la pila)
        m_gameStates.back()->update();
    }
}

void GameStateMachine::render() {
    if (!m_gameStates.empty()) {
        // Solo renderizamos el estado superior
        // NOTA: Para estados transparentes (como Pause), podrías iterar y renderizar 
        // los últimos dos estados si fuera necesario.
        m_gameStates.back()->render();
    }
}

void GameStateMachine::clean() {
    // Vaciamos toda la pila llamando a los destructores apropiados
    while (!m_gameStates.empty()) {
        popState();
    }
}