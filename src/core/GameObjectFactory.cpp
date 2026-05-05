#include "engine/GameObjectFactory.hpp"
#include <iostream>

// 1. Inicialización del puntero estático (Cimiento del Singleton)
GameObjectFactory* GameObjectFactory::s_pInstance = nullptr;

/**
 * @brief Retorna la instancia única de la factoría.
 */
GameObjectFactory* GameObjectFactory::Instance() {
    if (s_pInstance == nullptr) {
        s_pInstance = new GameObjectFactory();
    }
    return s_pInstance;
}

/**
 * @brief Registra un nuevo tipo de objeto vinculándolo a su clase creadora.
 * @param typeID Nombre del tipo (ej: "Player", "MenuButton").
 * @param pCreator Puntero al objeto creador específico.
 */
bool GameObjectFactory::registerType(std::string typeID, BaseCreator* pCreator) {
    // Intentamos encontrar si el tipo ya existe en el mapa
    auto it = m_creators.find(typeID);
    
    // Si el tipo ya está registrado, eliminamos el creador para evitar fugas y salimos
    if (it != m_creators.end()) {
        delete pCreator; 
        return false;
    }
    
    // Si es nuevo, lo añadimos al mapa de creadores registrados
    m_creators[typeID] = pCreator;
    return true;
}

/**
 * @brief Crea una instancia de un GameObject basada en su ID de tipo.
 * @param typeID El identificador del tipo de objeto a instanciar.
 */
GameObject* GameObjectFactory::create(std::string typeID) {
    // Buscamos el creador correspondiente en nuestro mapa
    auto it = m_creators.find(typeID);
    
    if (it == m_creators.end()) {
        std::cout << "Error: No se pudo encontrar el tipo de objeto: " << typeID << "\n";
        return nullptr;
    }
    
    // Recuperamos el creador (BaseCreator*) y llamamos a su método de fabricación
    BaseCreator* pCreator = it->second;
    return pCreator->createGameObject();
}