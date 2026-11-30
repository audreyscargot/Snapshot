//
// Created by sushi on 27/11/2026.
//

#ifndef SNAPSHOT_GUIDMAKER_H
#define SNAPSHOT_GUIDMAKER_H
#include <random>


class GUIDMaker {
    public:
    GUIDMaker();
    static unsigned char randomChar();
    static std::string GUID(const int n);
};


#endif //SNAPSHOT_GUIDMAKER_H
