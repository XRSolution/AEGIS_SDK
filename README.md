# AEGIS Converter SDK

English | [한국어](README.ko.md)

Function reference for the AEGIS Converter SDK by XR Solution. Use the SDK to convert 3D CAD, BIM and plant formats, or to read them directly in your own program.

## Components

| Component | Purpose | Functions |
|---|---|---|
| [Converter DLLs](docs/en/converters.md) | File-to-file conversion (25 converters sharing one API) | 4 |
| [aegisx](docs/en/aegisx.md) | Read 15 formats as trees and meshes, and save as .xrd | 29 |
| [vuesdk](docs/en/vuesdk.md) | `.vue` only: analytic geometry, hierarchy, properties, async | 46 |
| [fbx2xrd](docs/en/fbx2xrd.md) | Convert FBX to .xrd | 4 |

## C++ and C#

The functions above are plain C. Ready-made wrappers are available for both languages.

- [C++ API](docs/en/cpp.md): header-only, C++17
- [C# API](docs/en/csharp.md): .NET Standard 2.0 and .NET 8

## Samples

- [vuesdk samples in C++ and C#](samples/vue/README.md): file information, analytic geometry, hierarchy and properties, OBJ export, asynchronous opening

## Which one to use

- To convert files only: a converter DLL or its CLI
- To work with geometry and properties in your own program: aegisx
- To get analytic shapes such as cylinders and elbows from `.vue`: vuesdk

## License and contact

This repository contains documentation and sample code. Contact XR Solution for SDK files and licenses.

- Website: https://www.xrsolution.net

Product names and trademarks belong to their respective owners and do not imply affiliation with XR Solution.
