// 1. Open a file and read its summary.
using System;
using Xrs.VueSdk;

namespace VueSample;

static class Info
{
    public static void Run(string path)
    {
        // Optional: ask about the license first. Open performs the same check.
        if (VueDocument.CheckLicense() != VueStatus.Ok)
        {
            Console.WriteLine($"license: {VueDocument.LicenseMessage}");
            return;
        }

        using var doc = VueDocument.Open(path);

        Console.WriteLine($"sdk:      {VueDocument.SdkVersion}");
        Console.WriteLine($"product:  {doc.Product}");
        Console.WriteLine($"version:  {doc.FormatVersion}");
        Console.WriteLine($"nodes:    {doc.NodeCount}");
        Console.WriteLine($"solids:   {doc.SolidCount}");
        if (doc.Bounds is VueBox box)
            Console.WriteLine($"size (m): {box.Size.X:F3} x {box.Size.Y:F3} x {box.Size.Z:F3}");
    }
}
