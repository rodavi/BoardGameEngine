#include "engine/InputHandler.hpp"
#include "engine/Game.hpp"

InputHandler* InputHandler::s_pInstance = nullptr;

InputHandler* InputHandler::Instance() {
    if (s_pInstance == nullptr) {
        s_pInstance = new InputHandler();
    }
    return s_pInstance;
}

InputHandler::InputHandler() : m_keystates(nullptr), m_mousePosition{0.0f, 0.0f} {
    // Inicializar botones del ratón (por defecto falsos) [5]
    for (int i = 0; i < 3; i++) {
        m_mouseButtonStates.push_back(false);
    }
}

void InputHandler::update() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // Integración con ImGui (Opcional pero recomendado en Capa 1)
        // ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
            case SDL_EVENT_QUIT: // Cambio en SDL3 [11]
                TheGame::Instance()->clean();
                break;

            case SDL_EVENT_MOUSE_MOTION:
                onMouseMove(event);
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                onMouseButtonDown(event);
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                onMouseButtonUp(event);
                break;

            case SDL_EVENT_KEY_DOWN:
                onKeyDown();
                break;

            case SDL_EVENT_KEY_UP:
                onKeyUp();
                break;

            default:
                break;
        }
    }
}

bool InputHandler::isKeyDown(SDL_Scancode key) const {
    if (m_keystates != nullptr) {
        return m_keystates[key]; // SDL3 devuelve bool [7]
    }
    return false;
}

void InputHandler::onKeyDown() {
    m_keystates = SDL_GetKeyboardState(nullptr);
}

void InputHandler::onKeyUp() {
    m_keystates = SDL_GetKeyboardState(nullptr);
}

void InputHandler::onMouseMove(SDL_Event& event) {
    // SDL3 usa coordenadas flotantes para el ratón [9]
    m_mousePosition.x = event.motion.x;
    m_mousePosition.y = event.motion.y;
}

void InputHandler::onMouseButtonDown(SDL_Event& event) {
    if (event.button.button == SDL_BUTTON_LEFT) m_mouseButtonStates[LEFT] = true;
    if (event.button.button == SDL_BUTTON_MIDDLE) m_mouseButtonStates[MIDDLE] = true;
    if (event.button.button == SDL_BUTTON_RIGHT) m_mouseButtonStates[RIGHT] = true;
}

void InputHandler::onMouseButtonUp(SDL_Event& event) {
    if (event.button.button == SDL_BUTTON_LEFT) m_mouseButtonStates[LEFT] = false;
    if (event.button.button == SDL_BUTTON_MIDDLE) m_mouseButtonStates[MIDDLE] = false;
    if (event.button.button == SDL_BUTTON_RIGHT) m_mouseButtonStates[RIGHT] = false;
}

bool InputHandler::getMouseButtonState(int buttonNumber) const {
    return m_mouseButtonStates[buttonNumber];
}

void InputHandler::clean() {
    // Limpieza de recursos si hubiera mandos abiertos (SDL_CloseGamepad) [12]
}

void InputHandler::reset() {
    // 1. Resetear estados de los botones del mouse (LEFT, MIDDLE, RIGHT)
    // Basado en el vector definido en la arquitectura del motor [4]
    for (int i = 0; i < m_mouseButtonStates.size(); i++) {
        m_mouseButtonStates[i] = false;
    }

    // 2. Resetear estados de los botones de todos los joysticks conectados
    // m_buttonStates es un vector de vectores (un vector por cada mando) [5]
    /*for (int i = 0; i < m_buttonStates.size(); i++) {
        for (int j = 0; j < m_buttonStates[i].size(); j++) {
            m_buttonStates[i][j] = false;
        }
    }*/
    
    // Opcional: Podrías resetear también los valores de los ejes (sticks) 
    // a 0 si tu lógica de juego lo requiere para evitar movimientos infinitos.
}