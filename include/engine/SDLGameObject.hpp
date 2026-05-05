#pragma once
#include "GameObject.hpp"
#include "Vector2D.hpp" // Asumiendo que implementaste la clase Vector2D previa
#include <string>

class SDLGameObject : public GameObject {
public:
    SDLGameObject();
    virtual void draw() override;
    virtual void update() override;
    virtual void clean() override {}
    virtual void load(const LoaderParams* pParams) override;

protected:
    Vector2D m_position;
    Vector2D m_velocity;
    Vector2D m_acceleration;

    int m_width, m_height;
    int m_currentRow, m_currentFrame;
    int m_numFrames;
    std::string m_textureID;
};