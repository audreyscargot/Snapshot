//
// Created by sushi on 28/11/2026.
//

#ifndef SNAPSHOT_SAVESYSTEM_H
#define SNAPSHOT_SAVESYSTEM_H
#include <string>
#include <vector>
#include "SaveableObject.h"


class SaveSystem {

    public:
    static bool Save(const std::string& filename, const std::vector<Data>& world);
    static bool Load(const std::string& filename, std::vector<Data>& world);
    static void RestoreWorld(const json& data, std::vector<Data>& world);

    static bool RestoreReferences(const std::map<std::string, SaveableObject*> &objMap, std::vector<SaveableObject*>& world);
};


#endif //SNAPSHOT_SAVESYSTEM_H
