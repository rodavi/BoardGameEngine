#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h> // Obligatorio en SDL3 para el punto de entrada [2]
#include "engine/Game.hpp"
#include "engine/MainMenuState.hpp"
#include <iostream>

// Definición de constantes para el control de tiempo [1]
const int FPS = 60;
const float DELAY_TIME = 1000.0f / FPS;

int main(int argc, char* argv[]) {
    Uint32 frameStart, frameTime;

    std::cout << "Iniciando el motor del juego...\n";

    // 1. Inicializar la instancia única del Juego (Singleton) [3, 4]
    if (TheGame::Instance()->init("Brass Birmingham - Motor Test", 1024, 768, false)) {
        
        // 2. Establecer el estado inicial (Menú Principal)
        // La GameStateMachine se encargará de gestionar este objeto a partir de ahora [5]
        TheGame::Instance()->getStateMachine()->changeState(new MainMenuState());

        // 3. Bucle de Juego Principal [6, 7]
        while (TheGame::Instance()->running()) {
            frameStart = SDL_GetTicks(); // Tiempo al inicio del frame [7]

            // Procesamiento de entrada, lógica y renderizado
            TheGame::Instance()->handleEvents();
            TheGame::Instance()->update();
            TheGame::Instance()->render();

            // 4. Gestión de FPS (Capping) [7]
            frameTime = SDL_GetTicks() - frameStart;
            if (frameTime < DELAY_TIME) {
                // SDL3 maneja retardos en milisegundos con precisión [7, 8]
                SDL_Delay((Uint32)(DELAY_TIME - frameTime));
            }
        }
    } else {
        std::cerr << "Error crítico: El motor no pudo inicializarse: " << SDL_GetError() << "\n";
        return -1;
    }

    std::cout << "Cerrando el motor de forma segura...\n";
    
    // 5. Limpieza y liberación de recursos de todas las capas [9]
    TheGame::Instance()->clean();

    return 0;
}
