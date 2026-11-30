//
// Created by sushi on 28/11/2026.
//

#include "SaveSystem.h"
#include <fstream>
#include <iostream>

bool SaveSystem::Save(const std::string& filename, const std::vector<Data> &world) {
    std::ofstream file(filename, std::ios::trunc);
    if (!file) {
        std::cerr << "Could not open file " << filename << std::endl;
        return false;
    }
    json data = json::array();
    data.push_back({{"format", 1}});
    for (auto it : world) {
        data.push_back({{"ID", it.ID}, {"position", it.position}, {"state", it.state}, {"type", it.type}, {"references", it.references}});
    }

    file << std::setw(4) << data << std::endl;
    file.close();
    return true;
}

bool SaveSystem::Load(const std::string &filename, std::vector<Data> &world) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Could not open file " << filename << std::endl;
        return false;
    }
    json data = json::parse(file);

    if (data[0]["format"] != 1) {
        std::cerr << "Format is incorrect" << std::endl;
        return false; //si pas la bonne version, on skip pour l'instant
    }

    RestoreWorld(data, world);
    return true;
}

void SaveSystem::RestoreWorld(const json& data, std::vector<Data> &world) {
    std::map<std::string, SaveableObject*> tempSaveable;
    std::vector<SaveableObject *> tempWorld;

    //1ère passe : on crée tous les objets et on les ajoute à une map temporaire
    for (auto it : data) {
        if (it == data[0]) continue; //on check si c'est l'informartion version de sauvegarde, si oui, on skip

        auto svo = new SaveableObject();
        Data temp;
        temp= {.ID = it["ID"], .type = it["type"], .position = it["position"], .state = it["state"], .references = it["references"]};

        svo->OnLoadInit(temp);
        tempSaveable.insert({it["ID"], svo});
    }

    //2ème passe : pour chaque élt de la map, on fait le lien entre les références ID et les nouveaux obj crées
    if (!RestoreReferences(tempSaveable, tempWorld)) {
        std::cerr << "Could not load references" << std::endl;
    }
}

bool SaveSystem::RestoreReferences(const std::map<std::string,SaveableObject*> &objMap,
    std::vector<SaveableObject *> &world) {
    for (auto it : objMap) {
        for (const auto& refID : it.second->GetData().references) {
            if (SaveableObject* refObj  = objMap.find(refID)->second) {
                it.second->AddRefs(refObj);
                world.push_back(it.second);
                continue;
            }
            std::cout << "reference not found" << std::endl;
            world.clear();
            return false;
        }
    }
    return true;
}
