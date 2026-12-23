// 3. Read the hierarchy and properties. They are stored in the property file beside the model
//    (.xml, or .mdb2 on Windows), so LoadProperties must be called first.
using System;
using System.Linq;
using Xrs.VueSdk;

namespace VueSample;

static class Tree
{
    public static void Run(string path)
    {
        using var doc = VueDocument.Open(path);
        doc.LoadProperties();                               // or LoadProperties("other.xml")
        VueHierarchy tree = doc.GetHierarchy();             // a snapshot: keep it instead of calling again

        Console.WriteLine($"hierarchy nodes: {tree.Count}");
        foreach (var root in tree.Roots) Print(root, 0);

        // GeometryNodeIndex links a hierarchy node to the geometry node with the same ID.
        var item = tree.FirstOrDefault(n => n.HasGeometry && n.Properties.Count > 0);
        if (item == null) return;
        Console.WriteLine($"\nproperties of {item.Name} ({doc.GetNode(item.GeometryNodeIndex).SolidCount} solids):");
        foreach (var (key, value) in item.Properties) Console.WriteLine($"  {key} = {value}");
    }

    static void Print(VueHierarchyNode node, int depth)
    {
        Console.WriteLine($"{new string(' ', depth * 2)}{node.Name} ({node.Children.Count} children)");
        if (depth == 2) return;                             // keep the output short
        foreach (var child in node.Children.Take(5)) Print(child, depth + 1);
        if (node.Children.Count > 5) Console.WriteLine($"{new string(' ', depth * 2 + 2)}...");
    }
}
