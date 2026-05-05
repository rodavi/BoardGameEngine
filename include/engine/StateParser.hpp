#pragma once
#include <vector>
#include <string>
#include "tinyxml2.h" // Usaremos TinyXML2 por su ligereza en C++
#include "GameObject.hpp"

class StateParser {
public:
    // Carga texturas y objetos de un estado específico desde un XML
    bool parseState(const char* stateFile, std::string stateID, 
                    std::vector<GameObject*> *pObjects, 
                    std::vector<std::string> *pTextureIDs);

private:
    // Funciones auxiliares para delegar la carga
    void parseObjects(tinyxml2::XMLElement* pStateRoot, std::vector<GameObject*> *pObjects);
    void parseTextures(tinyxml2::XMLElement* pStateRoot, std::vector<std::string> *pTextureIDs);
};