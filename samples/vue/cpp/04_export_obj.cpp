// 4. Build triangle meshes and write them as OBJ + MTL, one group per node, with colors.
//    Coordinates are written as stored in the model: meters, Z up.
#include "samples.h"
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <set>
#include <stdexcept>

namespace fs = std::filesystem;

static std::string materialName(int color)          // packed color: 0x0TRRGGBB, T = transparency
{
    char name[16];
    std::snprintf(name, sizeof name, "m%08X", (unsigned)color);
    return name;
}

void exportObj(const std::string& path, const std::string& out)
{
    const fs::path objPath = fs::u8path(out);
    fs::path mtlPath = objPath;
    mtlPath.replace_extension(".mtl");

    vuesdk::Document doc(path);
    vuesdk::MeshOptions options;                    // filled with defaults
    options.quality = 1.0;                          // 2.0 = twice as many segments on round parts
    options.sub_mask = VUE_SUBMASK_GEOMETRY;        // add VUE_SUBMASK_INSULATION to include insulation
    doc.buildMesh(&options);

    std::ofstream obj(objPath), mtl(mtlPath);
    if (!obj || !mtl) throw std::runtime_error("cannot write " + out);
    obj << std::fixed << std::setprecision(6) << "mtllib " << mtlPath.filename().u8string() << "\n";

    std::set<int> colors;
    long long firstVertex = 1, triangles = 0;       // OBJ indices start at 1 and count through the file
    for (int n = -1; n < doc.nodeCount(); ++n) {    // -1 = triangles that belong to no node
        const vue_mesh_view mesh = doc.mesh(n);
        if (mesh.triangle_count == 0) continue;

        obj << "g " << (n < 0 ? "unassigned" : doc.node(n).id) << "\n";
        for (int v = 0; v < mesh.vertex_count; ++v)
            obj << "v " << mesh.position[v * 3] << ' ' << mesh.position[v * 3 + 1] << ' ' << mesh.position[v * 3 + 2] << "\n";

        bool first = true;
        int current = 0;
        for (int t = 0; t < mesh.triangle_count; ++t) {
            const int color = mesh.tri_rgb[t] < 0 ? 0xB0B0B0 : mesh.tri_rgb[t];     // negative = no color
            if (first || color != current) {
                obj << "usemtl " << materialName(color) << "\n";
                colors.insert(color);
                current = color;
                first = false;
            }
            const uint32_t* i = mesh.index + (std::size_t)t * 3;
            obj << "f " << firstVertex + i[0] << ' ' << firstVertex + i[1] << ' ' << firstVertex + i[2] << "\n";
        }
        firstVertex += mesh.vertex_count;
        triangles += mesh.triangle_count;
    }

    mtl << std::fixed << std::setprecision(4);
    for (const int c : colors)
        mtl << "newmtl " << materialName(c) << "\nKd " << ((c >> 16) & 0xFF) / 255.0 << ' ' << ((c >> 8) & 0xFF) / 255.0
            << ' ' << (c & 0xFF) / 255.0 << "\nd " << vuesdk::alphaOf(c) << "\n";

    obj.close();
    mtl.close();
    if (!obj || !mtl) throw std::runtime_error("cannot finish writing " + out);
    std::printf("%lld triangles, %lld vertices, %d materials\n", triangles, firstVertex - 1, (int)colors.size());
}
