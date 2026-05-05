#pragma once
#include <SDL3/SDL.h>
#include "GameStateMachine.hpp"
#include "TextureManager.hpp"

class Game {
public:
    static Game* Instance();
    bool init(const char* title, int width, int height, bool fullscreen);
    void render();
    void update();
    void handleEvents();
    void clean();
    bool running() { return m_bRunning; }
    SDL_Renderer* getRenderer() const { return m_pRenderer; }

    GameStateMachine* getStateMachine() { return m_pGameStateMachine; }

    void quit() { m_bRunning = false; }

private:
    Game() : m_pWindow(nullptr), m_pRenderer(nullptr), m_bRunning(false) {}
    ~Game() {}
    static Game* s_pInstance;
    SDL_Window* m_pWindow;
    SDL_Renderer* m_pRenderer;
    GameStateMachine* m_pGameStateMachine;
    bool m_bRunning;
};
typedef Game TheGame;