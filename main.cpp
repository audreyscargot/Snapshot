#include <iostream>
#include "SaveableObject.h"
#include "SaveSystem.h"

int main() {
    std::vector<Data> world;
    std::vector<SaveableObject*> worldObject;
    SaveSystem saveSystem;

    if (saveSystem.Load("C:/Users/sushi/Documents/CppLion/Snapshot/test.txt", world)) {
        std::cout << "Successfully loaded" << std::endl;
    }

    //test : créer 5 obj et save
    else {
        for (int i = 0; i < 5; i++) {
            SaveableObject saveableObject;
            saveableObject.Initialize();
            std::cout << saveableObject.GetData().ID << std::endl;
            world.push_back(saveableObject.GetData());
        }
        saveSystem.Save("C:/Users/sushi/Documents/CppLion/Snapshot/test.txt", world);
        std::cerr << "Successfully saved" << std::endl;
    }
}
