// 2. Read analytic geometry. A pipe is stored as two end points and a radius, not as triangles,
//    so its length and diameter can be read directly. No mesh is needed.
using System;
using System.Collections.Generic;
using System.Linq;
using Xrs.VueSdk;

namespace VueSample;

static class Solids
{
    public static void Run(string path)
    {
        using var doc = VueDocument.Open(path);

        var counts = doc.Solids().GroupBy(s => s.Kind).ToDictionary(g => g.Key, g => g.Count());
        foreach (var kind in Enum.GetValues<VueSolidKind>())
            Console.WriteLine($"{kind,-17} {counts.GetValueOrDefault(kind)}");

        Console.WriteLine("\nfirst 10 cylinders (length, diameter in m):");
        foreach (var s in doc.Solids().Where(s => s.Kind == VueSolidKind.Cylinder && s.NodeIndex >= 0).Take(10))
            Console.WriteLine($"  {s.AxisLength:F3}  {s.R1 * 2:F3}  {doc.GetNode(s.NodeIndex).Id}");
    }
}
