#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <iostream>

// Enumeración para botones del ratón (Capa 1 abstrae el hardware) [5]
enum mouse_buttons {
    LEFT = 0,
    MIDDLE = 1,
    RIGHT = 2
};

class InputHandler {
public:
    static InputHandler* Instance();

    // Actualiza el estado de todos los dispositivos (llamado en el Game Loop) [6]
    void update();
    void clean();

    // Consultas de teclado (SDL3 usa puntero a bool) [7]
    bool isKeyDown(SDL_Scancode key) const;

    // Consultas de ratón (SDL3 usa precisión de punto flotante) [8, 9]
    bool getMouseButtonState(int buttonNumber) const;
    const SDL_FPoint& getMousePosition() const { return m_mousePosition; }

    /**
     * @brief Restablece todos los estados de los botones a 'false'.
     * Útil al cambiar de estado para evitar que una pulsación en un menú
     * se transmita accidentalmente a la lógica del juego.
     */
    void reset();
    
private:
    InputHandler();
    ~InputHandler() {}

    // Manejo interno de eventos específicos [10]
    void onKeyDown();
    void onKeyUp();
    void onMouseMove(SDL_Event& event);
    void onMouseButtonDown(SDL_Event& event);
    void onMouseButtonUp(SDL_Event& event);

    // Estados de los dispositivos
    const bool* m_keystates; // SDL3: bool* en lugar de Uint8* [7]
    std::vector<bool> m_mouseButtonStates;
    SDL_FPoint m_mousePosition; // SDL3: Coordenadas flotantes para precisión [9]

    static InputHandler* s_pInstance;
};

typedef InputHandler TheInputHandler;