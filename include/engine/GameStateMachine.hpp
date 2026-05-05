#pragma once

#include "GameState.hpp"
#include <vector>

/**
 * @brief Máquina de Estados Finitos (FSM) para el motor.
 * Gestiona una pila de estados permitiendo transiciones, 
 * estados superpuestos (pausa) y limpieza de memoria.
 */
class GameStateMachine {
public:
    GameStateMachine() {}
    ~GameStateMachine() {}

    // Agrega un estado sin eliminar el anterior (útil para menús de Pausa o Mercado)
    void pushState(GameState* pState);
    
    // Cambia el estado actual por uno nuevo (ej. de Menú Principal a Era de los Canales)
    void changeState(GameState* pState);
    
    // Elimina el estado superior y regresa al anterior en la pila
    void popState();

    // Delegación del bucle de juego al estado activo en la cima
    void update();
    void render();

    // Limpieza total de la pila al cerrar el juego
    void clean();

    // Getter para depuración: saber cuántos estados hay en la pila
    size_t getStackSize() const { return m_gameStates.size(); }

private:
    // Pila de punteros a estados. El último elemento es el estado activo.
    std::vector<GameState*> m_gameStates;
};
