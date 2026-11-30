//
// Created by sushi on 23/11/2026.
//

#include "SaveableObject.h"

#include <iostream>

#include "GUIDMaker.h"

const int len = 15;

void to__json(json& file, const Data& data) {
    file = json{
        {"id", data.ID},
{"type", data.type},
{"position", data.position},
{"state", data.state},
{"references", data.references}
    };
}

void from__json(const json& file,Data& data) {
    file.at("id").get_to(data.ID);
    file.at("type").get_to(data.type);
    file.at("position").get_to(data.position);
    file.at("state").get_to(data.state);
    file.at("references").get_to(data.references);
}


//------------------------------------------------------------
SaveableObject::SaveableObject() {
}

SaveableObject::~SaveableObject() = default;

Data SaveableObject::GetData() {
    return data;
}

void SaveableObject::SetData(const Data &data) {
    this->data = data;
}

std::vector<SaveableObject*> SaveableObject::GetRefs() const {
    return refs;
}

void SaveableObject::AddRefs(SaveableObject* ref) {
    refs.push_back(ref);
}

void SaveableObject::Initialize() {
    data.ID = GUIDMaker::GUID(len);
}

void SaveableObject::OnLoadInit(const Data& data) {
    SetData(data);
}
