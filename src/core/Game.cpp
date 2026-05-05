#include "engine/Game.hpp"
#include "engine/InputHandler.hpp"
#include "engine/TextureManager.hpp"
#include "engine/MainMenuState.hpp"
#include "engine/MenuButton.hpp"
#include "engine/GameObjectFactory.hpp"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include <iostream>

// Inicialización del Singleton
Game* Game::s_pInstance = nullptr;

Game* Game::Instance() {
    if (s_pInstance == nullptr) {
        s_pInstance = new Game();
    }
    return s_pInstance;
}

bool Game::init(const char* title, int width, int height, bool fullscreen) {
    // 1. Inicializar SDL3 (Retorna bool en SDL3 para éxito) [1]
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK)) {
        SDL_Log("No se pudo inicializar SDL: %s", SDL_GetError());
        return false;
    }
    TheInputHandler::Instance();
    TheTextureManager::Instance();
    // 2. Crear Ventana y Renderer (SDL3 no requiere x, y en CreateWindow) [2]
    Uint32 windowFlags = SDL_WINDOW_RESIZABLE;
    if (fullscreen) windowFlags |= SDL_WINDOW_FULLSCREEN;

    m_pWindow = SDL_CreateWindow(title, width, height, windowFlags);
    if (!m_pWindow) return false;

    // Crear renderer con VSync activado para estabilidad [3, 4]
    m_pRenderer = SDL_CreateRenderer(m_pWindow, nullptr);
    if (!m_pRenderer) return false;

    // 3. Configurar Dear ImGui [Source 2, Conversation]
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui_ImplSDL3_InitForSDLRenderer(m_pWindow, m_pRenderer);
    ImGui_ImplSDLRenderer3_Init(m_pRenderer);

    // 4. Inicializar Sistemas del Motor
    m_pGameStateMachine = new GameStateMachine();

    // Registro de tipos en la Factoría (Data-Driven) [5, 6]
    // Aquí registramos los creadores de nuestras piezas de Brass Birmingham
    //TheGameObjectFactory::Instance()->registerType("Player", new PlayerCreator());
    //TheGameObjectFactory::Instance()->registerType("Enemy", new EnemyCreator());

    // REGISTRO DE TIPOS EN LA FACTORÍA (Capa 4)
    // Esto permite que el motor reconozca "MenuButton" en los archivos XML
    TheGameObjectFactory::Instance()->registerType("MenuButton", new MenuButtonCreator());

    // Si ya tienes otros tipos como Player o Enemy, regístralos aquí también:
    // TheGameObjectFactory::Instance()->registerType("Player", new PlayerCreator());

    // ... carga del primer estado ...
    m_pGameStateMachine->changeState(new MainMenuState());

    

    m_bRunning = true;
    return true;
}

void Game::handleEvents() {
    // 1. El InputHandler de la Capa 1 procesa SDL_Events
    TheInputHandler::Instance()->update();

    // 2. Podemos añadir lógica de salida global aquí
    if (TheInputHandler::Instance()->isKeyDown(SDL_SCANCODE_ESCAPE)) {
        m_bRunning = false;
    }
}

void Game::update() {
    // 3. Delegar la actualización a la FSM
    if (m_pGameStateMachine) {
        m_pGameStateMachine->update();
    }
}

void Game::render() {
    SDL_RenderClear(m_pRenderer);
    
    // 4. Delegar el renderizado al estado activo
    if (m_pGameStateMachine) {
        m_pGameStateMachine->render();
    }

    SDL_RenderPresent(m_pRenderer);
}

void Game::clean() {
    std::cout << "Cerrando motor y liberando recursos...\n";

    // Shutdown ImGui [Source 2]
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    // Limpiar FSM y Texturas [11, 12]
    if (m_pGameStateMachine) {
        m_pGameStateMachine->clean();
        delete m_pGameStateMachine;
    }

    TheTextureManager::Instance()->clean();

    // Destruir SDL3 [9]
    SDL_DestroyRenderer(m_pRenderer);
    SDL_DestroyWindow(m_pWindow);
    SDL_Quit();
}