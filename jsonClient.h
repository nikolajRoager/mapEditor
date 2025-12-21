//
// Created by Nikolaj Christensen on 19/12/2025.
//

#ifndef MAPEDITOR_JSONEXPORTER_H
#define MAPEDITOR_JSONEXPORTER_H

#include <filesystem>

#include "base.h"

namespace fs = std::filesystem;
#include"include/json.hpp"

///A helper class which only knows how to export a json object
class jsonClient {
public:

    explicit jsonClient(fs::path path);
    void save(const std::vector<base>& bases,const std::vector<country>& countries);
    void load(std::vector<base>& bases,const std::vector<country>& countries);
private:



    fs::path jsonFilePath;
};


#endif //MAPEDITOR_JSONEXPORTER_H