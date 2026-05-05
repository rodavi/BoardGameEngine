#pragma once
#include "LoaderParams.hpp"
#include <memory>

class GameObject {
public:
    virtual ~GameObject() {}

    // Métodos virtuales puros: el "contrato" de la Capa 3 [6]
    virtual void draw() = 0;
    virtual void update() = 0;
    virtual void clean() = 0;
    virtual void load(const LoaderParams* pParams) = 0;

protected:
    GameObject() {}
};