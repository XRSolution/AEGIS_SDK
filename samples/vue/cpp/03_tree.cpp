// 3. Read the hierarchy and properties. They are stored in the property file beside the model
//    (.xml, or .mdb2 on Windows), so loadProperties() must be called first.
#include "samples.h"
#include <cstdio>

static void printNode(const vuesdk::Document& doc, int index, int depth)
{
    const vue_hnode node = doc.hnode(index);
    std::printf("%*s%s (%d children)\n", depth * 2, "", node.name, node.child_count);
    if (depth == 2) return;                                             // keep the output short
    int shown = 0;
    for (const int32_t child : doc.hnodeChildren(index)) {
        if (shown++ == 5) { std::printf("%*s...\n", (depth + 1) * 2, ""); break; }
        printNode(doc, child, depth + 1);
    }
}

void tree(const std::string& path)
{
    vuesdk::Document doc(path);
    doc.loadProperties();                                               // or loadProperties("other.xml")

    std::printf("hierarchy nodes: %d\n", doc.hnodeCount());
    for (const int32_t root : doc.hnodeRoots()) printNode(doc, root, 0);

    // geom_node links a hierarchy node to the geometry node with the same ID.
    for (int i = 0; i < doc.hnodeCount(); ++i) {
        const vue_hnode node = doc.hnode(i);
        if (node.geom_node < 0 || node.prop_count == 0) continue;
        std::printf("\nproperties of %s (%d solids):\n", node.name, doc.node(node.geom_node).solid_count);
        for (int k = 0; k < node.prop_count; ++k) {
            const char *key = nullptr, *value = nullptr;
            doc.hnodeProp(i, k, key, value);
            std::printf("  %s = %s\n", key, value);
        }
        break;
    }
}
