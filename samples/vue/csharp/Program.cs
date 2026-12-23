// Program.cs - entry point.
using System;
using System.Text;
using VueSample;
using Xrs.VueSdk;

Console.OutputEncoding = new UTF8Encoding(false);
try
{
    switch (args)
    {
        case ["info", var path]: Info.Run(path); return 0;
        case ["solids", var path]: Solids.Run(path); return 0;
        case ["tree", var path]: Tree.Run(path); return 0;
        case ["obj", var path, var output]: ExportObj.Run(path, output); return 0;
        case ["async", var path]: await OpenAsync.Run(path); return 0;
    }
}
catch (VueSdkException e)               // every SDK failure arrives here
{
    Console.Error.WriteLine($"vuesdk error {(int)e.Status}: {e.Message}");
    return 1;
}
catch (TypeInitializationException e)   // vuesdk.dll is missing or does not match Xrs.VueSdk.dll
{
    Console.Error.WriteLine(e.InnerException?.Message ?? e.Message);
    return 1;
}
Console.WriteLine("""
    usage:
      VueSample info   <model.vue>
      VueSample solids <model.vue>
      VueSample tree   <model.vue>
      VueSample obj    <model.vue> <output.obj>
      VueSample async  <model.vue>
    """);
return 2;
