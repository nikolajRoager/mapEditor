//
// Created by Nikolaj Christensen on 19/12/2025.
//

#include "jsonExporter.h"

#include "include/json.hpp"
#include"include/json.hpp"

jsonExporter::jsonExporter(fs::path path) {
    jsonFilePath = path;
}

void jsonExporter::save(const std::vector<base> &bases) {
    nlohmann::json result = nlohmann::json::array();

    for (const auto& base : bases) {

    }
}

