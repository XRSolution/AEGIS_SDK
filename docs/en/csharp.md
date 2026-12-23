# C# API

[Home](../../README.md) · [한국어](../ko/csharp.md)

Wrappers for calling the native DLLs from .NET. They target .NET Standard 2.0 and .NET 8.

| Assembly | Main classes | Requires |
|---|---|---|
| `Xrs.AegisX` | `AxDocument`, `AegisXSdk` | `aegisx.dll` and `xrdlicense.dll` beside the application |
| `Xrs.AegisConv` | `AegisConverter`, `FbxConverter` | Pass the converter DLL path |
| `Xrs.VueSdk` | `VueDocument` | `vuesdk.dll` and `xrdlicense.dll` beside the application |

## Conventions

- Close documents with `using`.
- Failures are reported as exceptions. `AegisConverter.ConvertAsync` returns a `ConvertResult`; call `EnsureSuccess()` to turn a failure into an exception.
- aegisx and the converter DLLs are cancelled with a `CancellationToken`, which raises `OperationCanceledException`. FBX conversion cannot be cancelled.
- `GetMesh` copies into arrays that stay valid after the document is closed. For large models, `ReadMesh` avoids the copy.
- Use the `Async` methods from UI code.

## Reading files — aegisx

```csharp
using System;
using Xrs.AegisX;

using var doc = await AxDocument.OpenAsync("plant.jt", null, new Progress<double>(p => Console.WriteLine($"{p:P0}")));
foreach (AxNode node in doc.Nodes())
{
    if (node.Object < 0) continue;
    AxMesh mesh = doc.GetMesh(node.Object);
    Console.WriteLine($"{node.Name}: {mesh.TriangleCount} triangles");
}
doc.WriteXrd("plant.xrd");
```

| C | C# |
|---|---|
| `ax_api_version` | `AegisXSdk.ApiVersion` |
| `ax_version_string` | `AegisXSdk.Version` |
| `ax_last_error` | `AegisXSdk.LastError` |
| `ax_detect_format` | `AegisXSdk.DetectFormat(path)` |
| `ax_format_name` | `AegisXSdk.FormatName(format)` |
| `ax_open` | `AxDocument.Open`, `OpenAsync` |
| `ax_close` | `Dispose()` |
| `ax_doc_format` | `Format` |
| `ax_doc_stats` | `Stats` |
| `ax_doc_bounds` | `Bounds` |
| `ax_doc_warning_count`, `ax_doc_warning` | `Warnings` |
| `ax_doc_log` | `Log` |
| `ax_node_count` | `NodeCount` |
| `ax_node_get` | `GetNode(i)`, `Nodes()` |
| `ax_node_property` | `GetProperty(i, k)`, `GetProperties(i)` |
| `ax_node_find_property` | `FindProperty(i, key)` |
| `ax_object_count` | `ObjectCount` |
| `ax_object_node` | `GetObjectNode(object)` |
| `ax_object_mesh` | `GetMesh(object)`, `ReadMesh(object, reader)` |
| `ax_object_bounds` | `GetObjectBounds(object)` |
| `ax_segment_count`, `ax_segment_get` | `SegmentCount`, `GetSegment(i)`, `Segments()` |
| `ax_cylinder_count`, `ax_cylinder_get` | `CylinderCount`, `GetCylinder(i)`, `Cylinders()` |
| `ax_license_check` | `AegisXSdk.IsLicensed(format)` |
| `ax_license_message` | `AegisXSdk.LicenseMessage` |
| `ax_license_activate` | `AegisXSdk.ActivateLicense()` |
| `ax_write_xrd` | `WriteXrd`, `WriteXrdAsync` |

## Converting files — converter DLLs, fbx2xrd

```csharp
using System;
using Xrs.AegisConv;

var jt = new AegisConverter(@"bin\jt2xrd\jt2xrd.dll");
ConvertResult result = await jt.ConvertAsync("plant.jt", "plant.xrd", new[] { "--no-pmi" });
result.EnsureSuccess();

var fbx = new FbxConverter(@"bin\fbx2xrd.dll");
FbxResult stats = await fbx.ConvertAsync("crane.fbx", "crane.xrd");
Console.WriteLine($"{stats.Triangles} triangles");
```

| C | C# |
|---|---|
| `AegisConv_ApiVersion` | `ApiVersion` |
| `AegisConv_Name` | `Name` |
| `AegisConv_Run` | `ConvertAsync`, `Convert`, `RunAsync` |
| `AegisConv_Cancel` | `CancellationToken` |
| `Fbx2Xrd_Convert`, `Fbx2Xrd_ConvertEx` | `ConvertAsync`, `Convert` |
| `Fbx2Xrd_LastError` | `AegisConvException.Message` |
| `Fbx2Xrd_Stats` | `FbxResult` |

Converter options are the same as in [Converter DLLs](converters.md).

## `.vue` — vuesdk

Commonly used members. See the [C# samples](../../samples/vue/README.md) for runnable code.

| C | C# |
|---|---|
| `vue_open`, `vue_open_memory` | `VueDocument.Open`, `OpenBytes` |
| `vue_node_at` | `GetNode(i)`, `Nodes()` |
| `vue_solid_at`, `vue_solid_loop` | `GetSolid(i)`, `GetLoop(i, k)` |
| `vue_mesh_build` | `BuildMesh`, `BuildMeshAsync` |
| `vue_mesh_node`, `vue_mesh_by_id` | `GetMesh(i)`, `GetMesh(id, out mesh)` |
| `vue_segments` | `Segments` |
| `vue_load_properties` | `LoadProperties`, `LoadPropertiesAsync` |
| `vue_hnode_at` | `GetHierarchy()` |
| `vue_open_async` | `VueDocument.OpenAsync` |
| `vue_license_check` | `VueDocument.CheckLicense()` |
