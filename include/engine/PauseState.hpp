#pragma once

#include "MenuState.hpp"
#include "GameObject.hpp"
#include <vector>

/**
 * @brief Estado de pausa del juego.
 * Este estado se apila sobre el PlayState permitiendo regresar a la partida
 * o volver al menú principal. Hereda de MenuState para manejar botones.
 */
class PauseState : public MenuState {
public:
    virtual void update() override;
    virtual void render() override;
    
    // Ciclo de vida: Carga recursos desde XML al entrar y libera al salir
    virtual bool onEnter() override;
    virtual bool onExit() override;

    virtual std::string getStateID() const override { return s_pauseID; }

private:
    /**
     * @brief Asigna las funciones lógicas a los botones cargados por el StateParser.
     * @param callbacks Vector de funciones (std::function).
     */
    virtual void setCallbacks(const std::vector<Callback>& callbacks) override;

    // Funciones estáticas para los botones (Callbacks)
    static void s_pauseToMain(); // Regresa al MainMenuState
    static void s_resumePlay();  // Elimina este estado de la pila (Resume)

    static const std::string s_pauseID;
    
    // Lista de objetos cargados (Botones de Resume, Quit, etc.)
    std::vector<GameObject*> m_gameObjects;
};
