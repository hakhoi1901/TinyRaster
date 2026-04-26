#include "model_loader.h"
#include <fstream>
#include <sstream>

model_data load_model(const std::string& filename) {
    model_data model;
    std::ifstream file(filename);
    if (!file.is_open()) return model;
    
    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines or comments starting with #
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string type;
        ss >> type;
        if (type == "v") {
            vertex_out v;
            v.pos.w = 1.0f;
            ss >> v.pos.x >> v.pos.y >> v.pos.z;
            
            // Try to read color (R G B), default to white if not provided
            if (!(ss >> v.col.r >> v.col.g >> v.col.b)) {
                v.col = {1.0f, 1.0f, 1.0f};
            }
            model.vertices.push_back(v);
        } else if (type == "e") {
            edge_def e;
            ss >> e.start_idx >> e.end_idx;
            model.edges.push_back(e);
        } else if (type == "f") {
            face_def f;
            ss >> f.v0 >> f.v1 >> f.v2;
            model.faces.push_back(f);
        }
    }
    return model;
}
