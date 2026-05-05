#include "engine/MenuButton.hpp"
#include "engine/InputHandler.hpp"

MenuButton::MenuButton() : SDLGameObject(), m_callback(nullptr), m_bReleased(true) {}

void MenuButton::load(const LoaderParams* pParams) {
    SDLGameObject::load(pParams);
    m_callbackID = pParams->getCallbackID();
    m_currentFrame = MOUSE_OUT;
}

void MenuButton::draw() {
    SDLGameObject::draw(); // Utiliza el renderizado base de la Capa 3 [7]
}

void MenuButton::update() {
    // Obtener posición del mouse (SDL3 usa SDL_FPoint) [6]
    const SDL_FPoint& mousePos = TheInputHandler::Instance()->getMousePosition();

    // Comprobación de colisión (AABB) entre el mouse y el botón [7, 8]
    if (mousePos.x < (m_position.getX() + m_width) && mousePos.x > m_position.getX() &&
        mousePos.y < (m_position.getY() + m_height) && mousePos.y > m_position.getY()) 
    {
        if (TheInputHandler::Instance()->getMouseButtonState(LEFT) && m_bReleased) {
            m_currentFrame = CLICKED;
            
            if (m_callback != nullptr) {
                m_callback(); // Ejecutar la función vinculada [5]
            }
            m_bReleased = false; 
        } 
        else if (!TheInputHandler::Instance()->getMouseButtonState(LEFT)) {
            m_bReleased = true;
            m_currentFrame = MOUSE_OVER;
        }
    } 
    else {
        m_currentFrame = MOUSE_OUT;
    }
}

void MenuButton::clean() {
    SDLGameObject::clean();
}