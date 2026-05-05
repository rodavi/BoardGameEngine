#include "engine/TextureManager.hpp"
#include <iostream>

TextureManager* TextureManager::s_pInstance = nullptr;

TextureManager* TextureManager::Instance() {
    if (s_pInstance == nullptr) {
        s_pInstance = new TextureManager();
    }
    return s_pInstance;
}

bool TextureManager::load(std::string fileName, std::string id, SDL_Renderer* pRenderer) {
    // SDL3_image: IMG_Load devuelve una superficie
    SDL_Surface* pTempSurface = IMG_Load(fileName.c_str());
    if (pTempSurface == nullptr) {
        SDL_Log("Error cargando imagen %s: %s", fileName.c_str(), SDL_GetError());
        return false;
    }

    // Crear textura desde superficie
    SDL_Texture* pTexture = SDL_CreateTextureFromSurface(pRenderer, pTempSurface);
    
    // En SDL3, SDL_FreeSurface ha sido renombrada a SDL_DestroySurface
    SDL_DestroySurface(pTempSurface);

    if (pTexture != nullptr) {
        m_textureMap[id] = pTexture;
        return true;
    }

    return false;
}

void TextureManager::drawFrame(std::string id, float x, float y, float width, float height, 
                               int currentRow, int currentFrame, SDL_Renderer* pRenderer, 
                               double angle, int alpha, SDL_FlipMode flip) {
    
    // Definir el cuadro de origen (parte de la imagen que queremos)
    SDL_FRect srcRect;
    srcRect.x = width * currentFrame;
    srcRect.y = height * currentRow;
    srcRect.w = width;
    srcRect.h = height;

    // Definir el destino en la pantalla (coordenadas flotantes en SDL3)
    SDL_FRect destRect;
    destRect.x = x;
    destRect.y = y;
    destRect.w = width;
    destRect.h = height;

    // SDL3: Aplicar modulación de alpha y dibujar con rotación
    SDL_SetTextureAlphaMod(m_textureMap[id], (Uint8)alpha);
    
    // En SDL3 se usa SDL_RenderTextureRotated en lugar de RenderCopyEx
    SDL_RenderTextureRotated(pRenderer, m_textureMap[id], &srcRect, &destRect, 
                             angle, nullptr, flip);
}

void TextureManager::clean() {
    for (auto const& [id, texture] : m_textureMap) {
        SDL_DestroyTexture(texture);
    }
    m_textureMap.clear();
}

/**
 * @brief Elimina una textura específica del mapa y libera su memoria en la GPU.
 * @param id El identificador único de la textura a eliminar.
 */
void TextureManager::clearFromTextureMap(std::string id) {
    // 1. Buscar la textura en el mapa para evitar errores de acceso
    auto it = m_textureMap.find(id);
    
    if (it != m_textureMap.end()) {
        // 2. Liberar el recurso de SDL3 (importante para evitar fugas de VRAM)
        // SDL_DestroyTexture sigue siendo el estándar en SDL3 para limpiar texturas [2, 4]
        SDL_DestroyTexture(it->second);
        
        // 3. Eliminar la entrada del std::map
        m_textureMap.erase(it);
        
        std::cout << "Textura con ID: '" << id << "' eliminada correctamente.\n";
    } else {
        std::cerr << "Advertencia: Se intento eliminar la textura '" << id 
                  << "', pero no existe en el mapa.\n";
    }
}