#include "engine/SDLGameObject.hpp"
#include "engine/TextureManager.hpp"
#include "engine/Game.hpp"

SDLGameObject::SDLGameObject() : GameObject(), 
    m_position(0,0), m_velocity(0,0), m_acceleration(0,0) {}

void SDLGameObject::load(const LoaderParams* pParams) {
    m_position = Vector2D(pParams->getX(), pParams->getY());
    m_width = pParams->getWidth();
    m_height = pParams->getHeight();
    m_textureID = pParams->getTextureID();
    m_numFrames = pParams->getNumFrames();
    m_currentRow = 1;
    m_currentFrame = 0;
}

void SDLGameObject::draw() {
    // SDL3 usa SDL_RenderTexture para precisión float [9]
    TheTextureManager::Instance()->drawFrame(m_textureID, 
        m_position.getX(), m_position.getY(), 
        m_width, m_height, m_currentRow, m_currentFrame, 
        TheGame::Instance()->getRenderer());
}

void SDLGameObject::update() {
    m_velocity += m_acceleration;
    m_position += m_velocity;
}