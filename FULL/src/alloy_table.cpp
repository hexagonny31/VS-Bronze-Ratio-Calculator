#include "hutils.h"
#include "calculations.h"
#include "json.hpp"

#include <fstream>

namespace fs = std::filesystem;
using json = nlohmann::json;

std::optional<std::vector<AlloyDefinition>> parseAlloyTable(const std::string &fileName){
    std::ifstream file(fileName);
    if(!file.is_open()) return std::nullopt;
    
    json j;
    file >> j;
    
    std::vector<AlloyDefinition> result;

    for (auto& entry : j) {
        AlloyDefinition def;
        def.name = entry["name"].get<std::string>();
        if(entry.contains("color"))   def.color = entry["color"].get<std::string>();
        if(entry.contains("aliases")) def.aliases = entry["aliases"].get<std::vector<std::string>>();

        auto comps = entry["components"];
        for(size_t i = 0; i < comps.size() && i < 3; i++) {
            Component c;
            c.metal = comps[i].value("metal", "");
            c.color = comps[i].value("color", "black");
            c.min = comps[i].value("percent_min", 0);
            c.max = comps[i].value("percent_max", 0);
            def.component[i] = c;
        }
        result.push_back(def);
    }
    return result;
}