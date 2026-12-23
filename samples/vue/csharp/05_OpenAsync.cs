// 5. Open a file without blocking the calling thread.
//    Progress reports the current stage, not a percentage. A CancellationToken stops the waiting only;
//    the native work continues until it finishes.
using System;
using System.Threading.Tasks;
using Xrs.VueSdk;

namespace VueSample;

static class OpenAsync
{
    public static async Task Run(string path)
    {
        using var doc = await VueDocument.OpenAsync(path, progress: new Progress<string>(Console.WriteLine));
        await doc.BuildMeshAsync();
        doc.MeshTotals(out long vertices, out long triangles);
        Console.WriteLine($"{triangles} triangles, {vertices} vertices");
    }
}
