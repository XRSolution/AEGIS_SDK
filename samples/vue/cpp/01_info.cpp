// 1. Open a file and read its summary.
#include "samples.h"
#include <cstdio>

void info(const std::string& path)
{
    // Optional: ask about the license first. Opening a document performs the same check.
    if (!vuesdk::licenseOk()) {
        const std::string why = vuesdk::licenseMessage();
        std::printf("license: %s\n", why.c_str());
        return;
    }

    vuesdk::Document doc(path);                     // closed automatically at the end of the scope

    std::printf("sdk:      %s\n", vue_version_string());
    std::printf("product:  %s\n", doc.product().c_str());
    std::printf("version:  %s\n", doc.formatVersion().c_str());
    std::printf("nodes:    %d\n", doc.nodeCount());
    std::printf("solids:   %d\n", doc.solidCount());

    double lo[3], hi[3];
    if (doc.bounds(lo, hi))
        std::printf("size (m): %.3f x %.3f x %.3f\n", hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]);
}
