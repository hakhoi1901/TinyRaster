#ifndef MODEL_LOADER_H
#define MODEL_LOADER_H

#include <vector>
#include <string>
#include "math_3d.h"

struct edge_def { int start_idx; int end_idx; };
struct face_def { int v0; int v1; int v2; };

struct model_data {
    std::vector<vertex_out> vertices;
    std::vector<edge_def> edges;
    std::vector<face_def> faces;
};

model_data load_model(const std::string& filename);

#endif
