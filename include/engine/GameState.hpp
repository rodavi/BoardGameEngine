#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

#include <string>
#include <vector>

class GameState {
public:
    virtual ~GameState() {}

    // Llamados en cada frame por el Game Loop
    virtual void update() = 0;
    virtual void render() = 0;

    // Ciclo de vida del estado
    virtual bool onEnter() = 0; // Carga de recursos
    virtual bool onExit() = 0;  // Limpieza de recursos

    // Identificador único para evitar duplicados
    /**
     * @brief Identificador único del estado para evitar duplicados en la pila.
     */
    virtual std::string getStateID() const = 0;

protected:
    /**
     * @brief Lista de IDs de texturas cargadas específicamente para este estado.
     * Se utiliza para limpiar el TextureManager automáticamente al salir [1].
     */
    std::vector<std::string> m_textureIDList;
};

#endif