#include "TypeMap.h"

TypeMap::TypeMap(const std::vector<std::vector<MapType>> &typeMap)
: width((int)typeMap.at(0).size()), height((int)typeMap.size()), typeMap(typeMap) {
}

MapType TypeMap::get(int row, int col) const {
    return typeMap[col][row];
}
