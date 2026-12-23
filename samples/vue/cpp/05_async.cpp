// 5. Open a file on a worker thread so that the calling thread stays responsive.
//    A job reports its current stage, not a percentage, and cannot be cancelled.
#include "samples.h"
#include <cstdio>

void openAsync(const std::string& path)
{
    vuesdk::Job job = vuesdk::Job::open(path);
    std::string last;
    while (!job.wait(100)) {                        // false = still running after 100 ms
        const std::string stage = job.stage();      // a user interface would update here
        if (stage != last) std::printf("%s\n", stage.c_str());
        last = stage;
    }
    vuesdk::Document doc = job.takeDocument();      // throws if opening failed

    vuesdk::Job mesh = vuesdk::Job::buildMesh(doc);
    mesh.check();                                   // waits, then throws on failure

    long long vertices = 0, triangles = 0;
    doc.meshTotals(vertices, triangles);
    std::printf("%lld triangles, %lld vertices\n", triangles, vertices);
}
