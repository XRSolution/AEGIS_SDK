// 4. Build triangle meshes and write them as OBJ + MTL, one group per node, with colors.
//    Coordinates are written as stored in the model: meters, Z up.
using System;
using System.Collections.Generic;
using System.IO;
using Xrs.VueSdk;
using static System.FormattableString;                      // always "." as the decimal separator

namespace VueSample;

static class ExportObj
{
    public static void Run(string path, string output)
    {
        string mtlPath = Path.ChangeExtension(output, ".mtl");

        using var doc = VueDocument.Open(path);
        doc.BuildMesh(new VueMeshOptions
        {
            Quality = 1.0,                                  // 2.0 = twice as many segments on round parts
            Include = VueSubKind.Geometry                   // add VueSubKind.Insulation to include insulation
        });

        var colors = new SortedSet<int>();
        long firstVertex = 1, triangles = 0;                // OBJ indices start at 1 and count through the file
        using (var obj = new StreamWriter(output) { NewLine = "\n" })
        {
            obj.WriteLine($"mtllib {Path.GetFileName(mtlPath)}");
            for (int n = -1; n < doc.NodeCount; n++)        // -1 = triangles that belong to no node
            {
                VueMesh mesh = doc.GetMesh(n);              // points at SDK memory until the next BuildMesh
                if (mesh.IsEmpty) continue;

                obj.WriteLine($"g {(n < 0 ? "unassigned" : doc.GetNode(n).Id)}");
                var p = mesh.Positions;
                for (int v = 0; v < p.Length; v += 3)
                    obj.WriteLine(Invariant($"v {p[v]:F6} {p[v + 1]:F6} {p[v + 2]:F6}"));

                var index = mesh.Indices;
                var triangleColors = mesh.TriangleColors;
                int? current = null;
                for (int t = 0; t < mesh.TriangleCount; t++)
                {
                    int color = triangleColors[t] < 0 ? 0xB0B0B0 : triangleColors[t];   // negative = no color
                    if (color != current)
                    {
                        obj.WriteLine($"usemtl {MaterialName(color)}");
                        colors.Add(color);
                        current = color;
                    }
                    obj.WriteLine($"f {firstVertex + index[t * 3]} {firstVertex + index[t * 3 + 1]} {firstVertex + index[t * 3 + 2]}");
                }
                firstVertex += mesh.VertexCount;
                triangles += mesh.TriangleCount;
            }
        }

        using (var mtl = new StreamWriter(mtlPath) { NewLine = "\n" })
            foreach (int c in colors)
            {
                mtl.WriteLine($"newmtl {MaterialName(c)}");
                mtl.WriteLine(Invariant($"Kd {VueColor.R(c) / 255.0:F4} {VueColor.G(c) / 255.0:F4} {VueColor.B(c) / 255.0:F4}"));
                mtl.WriteLine(Invariant($"d {VueColor.Alpha(c):F4}"));
            }

        Console.WriteLine($"{triangles} triangles, {firstVertex - 1} vertices, {colors.Count} materials");
    }

    static string MaterialName(int color) => $"m{color:X8}";    // packed color: 0x0TRRGGBB, T = transparency
}
