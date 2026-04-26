#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <string>

void generateFlatOxy(std::ofstream &ofs, float range, float step, float y) {
    ofs << "# -------------------------" << std::endl;
    ofs << "# FLAT OXY GRID" << std::endl;
    ofs << "# -------------------------" << std::endl;

    int v_idx = 0;
    for (float i = -range; i <= range; i += step) {
        // Z lines
        ofs << "v " << -range << " " << y << " " << i << " 0.2 0.2 0.2" << std::endl;
        ofs << "v " <<  range << " " << y << " " << i << " 0.2 0.2 0.2" << std::endl;
        ofs << "e " << v_idx << " " << v_idx + 1 << std::endl;
        v_idx += 2;

        // X lines
        ofs << "v " << i << " " << y << " " << -range << " 0.2 0.2 0.2" << std::endl;
        ofs << "v " << i << " " << y << " " <<  range << " 0.2 0.2 0.2" << std::endl;
        ofs << "e " << v_idx << " " << v_idx + 1 << std::endl;
        v_idx += 2;
    }
}

void generatePyramid(std::ofstream &ofs, float x, float y, float z, float size, float height) {
    ofs << "# -------------------------" << std::endl;
    ofs << "# PYRAMID" << std::endl;
    ofs << "# -------------------------" << std::endl;

    // Base vertices
    float s = size / 2.0f;
    ofs << "v " << x - s << " " << y << " " << z - s << " 1.0 0.0 0.0" << std::endl; // 0
    ofs << "v " << x + s << " " << y << " " << z - s << " 0.0 1.0 0.0" << std::endl; // 1
    ofs << "v " << x + s << " " << y << " " << z + s << " 0.0 0.0 1.0" << std::endl; // 2
    ofs << "v " << x - s << " " << y << " " << z + s << " 1.0 1.0 0.0" << std::endl; // 3

    // Tip vertex
    ofs << "v " << x << " " << y + height << " " << z << " 1.0 1.0 1.0" << std::endl; // 4

    // Base faces
    ofs << "f 0 2 1" << std::endl;
    ofs << "f 0 3 2" << std::endl;

    // Side faces
    ofs << "f 0 1 4" << std::endl;
    ofs << "f 1 2 4" << std::endl;
    ofs << "f 2 3 4" << std::endl;
    ofs << "f 3 0 4" << std::endl;
    
    // Edges (wireframe)
    ofs << "e 0 1\ne 1 2\ne 2 3\ne 3 0" << std::endl;
    ofs << "e 0 4\ne 1 4\ne 2 4\ne 3 4" << std::endl;
}

void generateCube(std::ofstream &ofs, float x, float y, float z, float size) {
    ofs << "# -------------------------" << std::endl;
    ofs << "# CUBE" << std::endl;
    ofs << "# -------------------------" << std::endl;

    float s = size / 2.0f;

    // Vertices
    ofs << "v " << x - s << " " << y - s << " " << z - s << " 1.0 0.0 0.0" << std::endl; // 0
    ofs << "v " << x + s << " " << y - s << " " << z - s << " 0.0 1.0 0.0" << std::endl; // 1
    ofs << "v " << x + s << " " << y - s << " " << z + s << " 0.0 0.0 1.0" << std::endl; // 2
    ofs << "v " << x - s << " " << y - s << " " << z + s << " 1.0 1.0 0.0" << std::endl; // 3
    ofs << "v " << x - s << " " << y + s << " " << z - s << " 1.0 0.0 1.0" << std::endl; // 4
    ofs << "v " << x + s << " " << y + s << " " << z - s << " 0.0 1.0 1.0" << std::endl; // 5
    ofs << "v " << x + s << " " << y + s << " " << z + s << " 1.0 1.0 1.0" << std::endl; // 6
    ofs << "v " << x - s << " " << y + s << " " << z + s << " 0.5 0.5 0.5" << std::endl; // 7

    // Faces
    ofs << "f 0 2 1\nf 0 3 2" << std::endl; // Bottom
    ofs << "f 4 5 6\nf 4 6 7" << std::endl; // Top
    ofs << "f 0 1 5\nf 0 5 4" << std::endl; // Front
    ofs << "f 3 6 2\nf 3 7 6" << std::endl; // Back
    ofs << "f 0 4 7\nf 0 7 3" << std::endl; // Left
    ofs << "f 1 2 6\nf 1 6 5" << std::endl; // Right

    // Edges (wireframe)
    ofs << "e 0 1\ne 1 2\ne 2 3\ne 3 0" << std::endl; // Bottom
    ofs << "e 4 5\ne 5 6\ne 6 7\ne 7 4" << std::endl; // Top
    ofs << "e 0 4\ne 1 5\ne 2 6\ne 3 7" << std::endl; // Sides
}

void generateSphere(std::ofstream &ofs, float x, float y, float z, float radius, int segments, int rings) {
    ofs << "# -------------------------" << std::endl;
    ofs << "# SPHERE" << std::endl;
    ofs << "# -------------------------" << std::endl;

    const float PI = 3.14159265359f;

    for (int i = 0; i <= rings; ++i) {
        float phi = PI * float(i) / float(rings);
        float sinPhi = std::sin(phi);
        float cosPhi = std::cos(phi);

        for (int j = 0; j <= segments; ++j) {
            float theta = 2.0f * PI * float(j) / float(segments);
            float sinTheta = std::sin(theta);
            float cosTheta = std::cos(theta);

            float vx = x + radius * sinPhi * cosTheta;
            float vy = y + radius * cosPhi;
            float vz = z + radius * sinPhi * sinTheta;

            float cr = std::abs(sinPhi * cosTheta);
            float cg = std::abs(cosPhi);
            float cb = std::abs(sinPhi * sinTheta);

            ofs << "v " << vx << " " << vy << " " << vz << " " << cr << " " << cg << " " << cb << std::endl;
        }
    }

    for (int i = 0; i < rings; ++i) {
        for (int j = 0; j < segments; ++j) {
            int current = i * (segments + 1) + j;
            int next = current + segments + 1;

            ofs << "f " << current << " " << next << " " << current + 1 << std::endl;
            ofs << "f " << current + 1 << " " << next << " " << next + 1 << std::endl;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <output_file> <shape_name> [params...]" << std::endl;
        std::cerr << "Shapes:" << std::endl;
        std::cerr << "  flat_oxy <range> <step> <y>" << std::endl;
        std::cerr << "  pyramid <x> <y> <z> <size> <height>" << std::endl;
        std::cerr << "  cube <x> <y> <z> <size>" << std::endl;
        std::cerr << "  sphere <x> <y> <z> <radius> <segments> <rings>" << std::endl;
        return 1;
    }

    std::string outputFile = argv[1];
    std::string shapeName = argv[2];

    std::ofstream ofs(outputFile);
    if (!ofs.is_open()) {
        std::cerr << "Error opening file: " << outputFile << std::endl;
        return 1;
    }

    if (shapeName == "flat_oxy") {
        if (argc < 6) {
            std::cerr << "Usage: " << argv[0] << " " << outputFile << " flat_oxy <range> <step> <y>" << std::endl;
            return 1;
        }
        float range = std::stof(argv[3]);
        float step = std::stof(argv[4]);
        float y = std::stof(argv[5]);
        generateFlatOxy(ofs, range, step, y);
    } else if (shapeName == "pyramid") {
        if (argc < 8) {
            std::cerr << "Usage: " << argv[0] << " " << outputFile << " pyramid <x> <y> <z> <size> <height>" << std::endl;
            return 1;
        }
        float x = std::stof(argv[3]);
        float y = std::stof(argv[4]);
        float z = std::stof(argv[5]);
        float size = std::stof(argv[6]);
        float height = std::stof(argv[7]);
        generatePyramid(ofs, x, y, z, size, height);
    } else if (shapeName == "cube") {
        if (argc < 7) {
            std::cerr << "Usage: " << argv[0] << " " << outputFile << " cube <x> <y> <z> <size>" << std::endl;
            return 1;
        }
        float x = std::stof(argv[3]);
        float y = std::stof(argv[4]);
        float z = std::stof(argv[5]);
        float size = std::stof(argv[6]);
        generateCube(ofs, x, y, z, size);
    } else if (shapeName == "sphere") {
        if (argc < 9) {
            std::cerr << "Usage: " << argv[0] << " " << outputFile << " sphere <x> <y> <z> <radius> <segments> <rings>" << std::endl;
            return 1;
        }
        float x = std::stof(argv[3]);
        float y = std::stof(argv[4]);
        float z = std::stof(argv[5]);
        float radius = std::stof(argv[6]);
        int segments = std::stoi(argv[7]);
        int rings = std::stoi(argv[8]);
        generateSphere(ofs, x, y, z, radius, segments, rings);
    } else {
        std::cerr << "Unknown shape: " << shapeName << std::endl;
        return 1;
    }

    ofs.close();
    std::cout << "Successfully generated " << shapeName << " into " << outputFile << std::endl;
    return 0;
}