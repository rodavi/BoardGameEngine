#include "engine/StateParser.hpp"
#include "engine/TextureManager.hpp"
#include "engine/Game.hpp"
#include "engine/GameObjectFactory.hpp"

using namespace tinyxml2;

bool StateParser::parseState(const char* stateFile, std::string stateID, 
                            std::vector<GameObject*> *pObjects, 
                            std::vector<std::string> *pTextureIDs) {
    XMLDocument xmlDoc;
    if (xmlDoc.LoadFile(stateFile) != XML_SUCCESS) {
        return false;
    }

    XMLElement* pRoot = xmlDoc.RootElement(); // <STATES>
    XMLElement* pStateRoot = nullptr;

    // Buscar el nodo del estado actual (ej: <MENU> o <PLAY>)
    for (XMLElement* e = pRoot->FirstChildElement(); e != nullptr; e = e->NextSiblingElement()) {
        if (e->Value() == stateID) {
            pStateRoot = e;
            break;
        }
    }

    if (pStateRoot) {
        parseTextures(pStateRoot->FirstChildElement("TEXTURES"), pTextureIDs);
        parseObjects(pStateRoot->FirstChildElement("OBJECTS"), pObjects);
    }
    return true;
}

void StateParser::parseTextures(XMLElement* pTextureRoot, std::vector<std::string> *pTextureIDs) {
    for (XMLElement* e = pTextureRoot->FirstChildElement(); e != nullptr; e = e->NextSiblingElement()) {
        std::string filename = e->Attribute("filename");
        std::string id = e->Attribute("ID");
        pTextureIDs->push_back(id);
        TheTextureManager::Instance()->load(filename, id, TheGame::Instance()->getRenderer());
    }
}

void StateParser::parseObjects(XMLElement* pObjectRoot, std::vector<GameObject*> *pObjects) {
    for (XMLElement* e = pObjectRoot->FirstChildElement(); e != nullptr; e = e->NextSiblingElement()) {
        int x=0, y=0, width=0, height=0, numFrames=1, callbackID=0, animSpeed=0;
        e->QueryIntAttribute("x", &x);
        e->QueryIntAttribute("y", &y);
        e->QueryIntAttribute("width", &width);
        e->QueryIntAttribute("height", &height);
        e->QueryIntAttribute("numFrames", &numFrames);
        e->QueryIntAttribute("callbackID", &callbackID);
        e->QueryIntAttribute("animSpeed", &animSpeed);
        // ... Cargar el resto de atributos (width, height, etc) [3]

        std::string type = e->Attribute("type");
        std::string textureID = e->Attribute("textureID");

        // Usamos la Factoría de la Capa 3 para crear el objeto por nombre
        GameObject* pGameObject = TheGameObjectFactory::Instance()->create(type);
        pGameObject->load(new LoaderParams((float)x, (float)y, width, height, textureID, numFrames, callbackID, animSpeed));
        pObjects->push_back(pGameObject);
    }
}
