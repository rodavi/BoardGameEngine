#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h> // Nota: Ruta actualizada para SDL3
#include <string>
#include <map>

class TextureManager{
    public:

        static TextureManager* Instance();
        
        bool load(std::string filename, std::string id, SDL_Renderer* pRenderer);
        // Dibuja una textura completa
        void draw(std::string id, float x, float y, float width, float height, 
                SDL_Renderer* pRenderer, SDL_FlipMode flip = SDL_FLIP_NONE);

        // Dibuja un frame específico de un sprite sheet (ideal para industrias/animaciones)
        void drawFrame(std::string id, float x, float y, float width, float height, 
                    int currentRow, int currentFrame, SDL_Renderer* pRenderer, 
                    double angle = 0, int alpha = 255, SDL_FlipMode flip = SDL_FLIP_NONE);

        // Elimina una textura específica para liberar memoria
        void clearFromTextureMap(std::string id);
        
        // Limpia todas las texturas (llamado al cerrar el motor)
        void clean();

private:
    TextureManager() {}
    ~TextureManager() {}

    std::map<std::string, SDL_Texture*> m_textureMap;
    static TextureManager* s_pInstance;

};

typedef TextureManager TheTextureManager;
#endif