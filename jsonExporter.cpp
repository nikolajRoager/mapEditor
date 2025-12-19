//
// Created by Nikolaj Christensen on 19/12/2025.
//

#include "jsonExporter.h"

#include <fstream>

#include "include/json.hpp"
#include"include/json.hpp"

jsonExporter::jsonExporter(fs::path path) {
    jsonFilePath = path;
}

void jsonExporter::save(const std::vector<base> &bases) {
    nlohmann::json result = nlohmann::json::array();

    for (const auto& base : bases) {
        nlohmann::json neighbours = nlohmann::json::array();
        for (const auto& neighbour : base.getNeighbours()) {
            neighbours.push_back(neighbour);
        }
        nlohmann::json base_json=
        {
            {"id",base.getId()},
            {"owner",base.getOwner()},
            {"name",base.getName()},
            {"provinceName",base.getProvinceName()},
            {"income",base.getIncome()},
            {"neighbours",neighbours}
        };
        result.push_back(base_json);
    }
    std::ofstream f(jsonFilePath,std::ios_base::trunc|std::ios_base::out);
    f<<result;
}

