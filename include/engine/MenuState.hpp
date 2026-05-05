#pragma once

#include "GameState.hpp"
#include <vector>
#include <functional>

/**
 * @brief Clase base para estados que contienen elementos de interfaz de usuario.
 * Proporciona el "contrato" para estados que manejan botones con funciones de retorno.
 */
class MenuState : public GameState {
protected:
    // Definimos el tipo Callback para facilitar la legibilidad [2]
    // Se utiliza std::function para permitir lambdas y funciones estáticas
    typedef std::function<void()> Callback;

    /**
     * @brief Vincula los identificadores numéricos provenientes del XML/JSON 
     * con las funciones reales de C++ definidas en el estado concreto [2].
     * 
     * @param callbacks Vector que contiene las funciones asignadas a cada botón.
     */
    virtual void setCallbacks(const std::vector<Callback>& callbacks) = 0;

    // Almacena la lista de funciones disponibles para los botones de este estado [2]
    std::vector<Callback> m_callbacks;

    // Nota: Hereda m_textureIDList de GameState para la limpieza de recursos [3]
};