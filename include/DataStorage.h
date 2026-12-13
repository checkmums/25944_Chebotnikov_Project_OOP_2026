#ifndef GLUKHAR_DATA_STORAGE_H
#define GLUKHAR_DATA_STORAGE_H

#include "Catalog.h"

#include <string>

class DataStorage {
public:
    static void save(const Catalog& catalog, const std::string& fileName);
    static bool load(Catalog& catalog, const std::string& fileName);
};

#endif
