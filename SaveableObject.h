//
// Created by sushi on 23/11/2026.
//

#ifndef SNAPSHOT_SAVEABLEOBJECT_H
#define SNAPSHOT_SAVEABLEOBJECT_H
#include "nlohmann/json.hpp"
#include <array>
#include <string>
#include <vector>
using json = nlohmann::json;

//INFORMATIONS A ECRIRE DANS LE JSON
struct Data {
    std::string ID;
    std::string type;
    std::array<float,3> position = {0,0,0};
    unsigned int state = 0;
    std::vector<std::string> references = {"25F7CA42B848CDD"};
};

//FONCTIONS DE CREATIONS DE L'OBJET JSON
void to__json(json& file, const Data& data);

void from__json(const json& file,Data& data);



//-------------------------------------
class SaveableObject {

    protected:
    Data data;
    std::vector<SaveableObject*> refs;

public:
    SaveableObject();
    virtual ~SaveableObject();

    Data GetData();
    void SetData(const Data& data);

    std::vector<SaveableObject*> GetRefs() const;
    void AddRefs(SaveableObject* ref);

    void Initialize();
    void OnLoadInit(const Data& data);
};


#endif //SNAPSHOT_SAVEABLEOBJECT_H