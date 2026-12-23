# vuesdk samples

[Home](../../README.md) · [한국어](README.ko.md)

The same five samples in C++ and C#. Both print the same results and write identical OBJ files.

| Command | Shows how to | C++ | C# |
|---|---|---|---|
| `info` | Check the license, open a file and read its summary | [01_info.cpp](cpp/01_info.cpp) | [01_Info.cs](csharp/01_Info.cs) |
| `solids` | Read pipe lengths and diameters without a mesh | [02_solids.cpp](cpp/02_solids.cpp) | [02_Solids.cs](csharp/02_Solids.cs) |
| `tree` | Read the hierarchy and properties | [03_tree.cpp](cpp/03_tree.cpp) | [03_Tree.cs](csharp/03_Tree.cs) |
| `obj` | Build meshes and export OBJ with colors | [04_export_obj.cpp](cpp/04_export_obj.cpp) | [04_ExportObj.cs](csharp/04_ExportObj.cs) |
| `async` | Open a file on a worker thread | [05_async.cpp](cpp/05_async.cpp) | [05_OpenAsync.cs](csharp/05_OpenAsync.cs) |

## Prepare the SDK folder

The SDK and a license are not in this repository. Arrange the files you received like this:

```
C:\AEGIS\vuesdk\
  include\vuesdk\vuesdk.h, vuesdk.hpp
  lib\vuesdk.lib
  bin\vuesdk.dll, xrdlicense.dll, aegis.lic, Xrs.VueSdk.dll
```

## C++

Requires CMake 3.16 and a C++17 compiler.

```
cd samples/vue/cpp
cmake -B build -DVUESDK_DIR=C:/AEGIS/vuesdk
cmake --build build --config Release
build\Release\vuesample.exe info plant.vue
```

## C#

Requires the .NET 8 SDK.

```
cd samples/vue/csharp
dotnet build -c Release -p:VueSdkDir=C:\AEGIS\vuesdk
bin\Release\net8.0\VueSample.exe info plant.vue
```

## Notes

- `tree` needs the property file (`plant.xml` or `plant.mdb2`) beside `plant.vue`. `.mdb2` is read on Windows only.
- `obj` writes `<output>.obj` and `<output>.mtl` in meters with Z up. Large models produce large files.
- The whole model is loaded into memory, so large models need a lot of it.
