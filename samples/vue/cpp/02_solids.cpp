// 2. Read analytic geometry. A pipe is stored as two end points and a radius, not as triangles,
//    so its length and diameter can be read directly. No mesh is needed.
#include "samples.h"
#include <cstdio>

void solids(const std::string& path)
{
    static const char* const kinds[] = { "Cylinder", "Cone", "Plate", "Elbow", "Weld",
                                         "Head", "EccentricReducer", "Line", "TrimFace" };
    vuesdk::Document doc(path);

    int counts[9] = {};
    for (int i = 0; i < doc.solidCount(); ++i) {
        const int kind = doc.solid(i).kind;
        if (kind >= 0 && kind < 9) ++counts[kind];
    }
    for (int k = 0; k < 9; ++k) std::printf("%-17s %d\n", kinds[k], counts[k]);

    std::puts("\nfirst 10 cylinders (length, diameter in m):");
    int shown = 0;
    for (int i = 0; i < doc.solidCount() && shown < 10; ++i) {
        const vue_solid s = doc.solid(i);
        if (s.kind != VUE_KIND_CYLINDER || s.node < 0) continue;        // node -1: not attached to a node
        std::printf("  %.3f  %.3f  %s\n", vuesdk::axisLength(s), s.r1 * 2, doc.node(s.node).id);
        ++shown;
    }
}
