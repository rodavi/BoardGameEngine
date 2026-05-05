# 1. Definición mínima y políticas [15]
cmake_minimum_required(VERSION 3.20)
project(BoardGameEngine 
    VERSION 1.0.0 
    LANGUAGES CXX) # Solo C++ para optimizar la detección [16, 17]

# 2. Configuración del estándar de C++ (mínimo C++17 recomendado) [18, 19]
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Evitar extensiones de compilador para portabilidad [20]

# 3. Evitar compilaciones "in-source" para mantener limpio el proyecto [21, 22]
if(${PROJECT_SOURCE_DIR} STREQUAL ${PROJECT_BINARY_DIR})
    message(FATAL_ERROR "In-source builds no están permitidos. Crea un folder 'build'.")
endif()

# 4. Gestión de dependencias (Ejemplo: FetchContent para ImGui/SDL3) [13]
include(FetchContent)

# Ejemplo para SDL3 (requiere Git instalado) [23, 24]
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG main # O una versión específica estable
)

# 2. Traer SDL3_image (Esta es la pieza que te falta)
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG main
)

FetchContent_MakeAvailable(SDL3 SDL3_image)

add_subdirectory(extern/imgui)

# Crear el target para la librería externa
add_library(tinyxml2 STATIC 
    extern/tinyxml2/tinyxml2.cpp 
    extern/tinyxml2/tinyxml2.h
) # [5, 6]

target_include_directories(tinyxml2 PUBLIC 
    extern/tinyxml2
) # [7, 8]

# 5. Organización por subdirectorios [25, 26]
# El motor se compila como una librería lógica (Target)
add_library(Engine_Core STATIC 
        src/core/Game.cpp
        src/core/GameStateMachine.cpp
)

# 6. Definición de fuentes y requerimientos de uso (Transitive Requirements) [27]
target_sources(Engine_Core
    PRIVATE
        src/core/Game.cpp
        src/core/GameStateMachine.cpp
        src/core/InputHandler.cpp
        src/core/StateParser.cpp
        src/core/Vector2D.cpp
        src/core/GameObjectFactory.cpp
        src/entities/MenuButton.cpp
        src/entities/SDLGameObject.cpp
        src/rendering/Renderer.cpp
        src/rendering/TextureManager.cpp
        src/states/MainMenuStates.cpp
        src/states/PauseState.cpp
        src/states/PlayState.cpp
)

target_include_directories(Engine_Core
    PUBLIC 
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> # Para el motor [28]
        $<INSTALL_INTERFACE:include> # Para cuando se instale [28]
)

# 7. Linkear dependencias a nivel de Target [10, 27, 29]
target_link_libraries(Engine_Core
    PUBLIC 
        tinyxml2
        SDL3::SDL3       # SDL3 usa namespaces para sus targets [30]
        SDL3_image::SDL3_image
        imgui::imgui     # Depende de cómo configures ImGui
        
)

# 8. Ejecutable final
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Engine_Core)

# Gestión de Recursos: Copia la carpeta assets al directorio de ejecución
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets
    COMMENT "Copiando carpeta de recursos al build tree..."
)