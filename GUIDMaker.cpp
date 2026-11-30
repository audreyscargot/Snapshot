//
// Created by sushi on 27/11/2026.
//

#include "GUIDMaker.h"

#include <iostream>

GUIDMaker::GUIDMaker() = default;

unsigned char GUIDMaker::randomChar() {
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_int_distribution<int> index(0,15);
    char hex[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
    return hex[index(gen)];
}

std::string GUIDMaker::GUID(const int n) {
    std::string GUID;
    for (auto i = 0; i < n; i++ ) {
        auto rc = randomChar();
        GUID += rc;
    }
    return GUID;
}
