#ifndef PACMAN4_TYPEMAP_H
#define PACMAN4_TYPEMAP_H

#include <vector>
#include "./enum/MapType.h"

class TypeMap {
private:
    int width;
    int height;
    std::vector<std::vector<MapType>> typeMap;
public:
    TypeMap(const std::vector<std::vector<MapType>> &typeMap);
public:
    [[nodiscard]] int getWidth() const;
    [[nodiscard]] int getHeight() const;
    [[nodiscard]] MapType get(int row, int col) const;
public:
    void set(int row, int col, MapType type);
};


#endif //PACMAN4_TYPEMAP_H
