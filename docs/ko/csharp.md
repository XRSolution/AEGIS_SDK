# C# API

[처음으로](../../README.ko.md) · [English](../en/csharp.md)

네이티브 DLL을 .NET에서 부르는 래퍼입니다. .NET Standard 2.0과 .NET 8을 대상으로 합니다.

| 어셈블리 | 주요 클래스 | 필요한 것 |
|---|---|---|
| `Xrs.AegisX` | `AxDocument`, `AegisXSdk` | 실행 폴더에 `aegisx.dll`, `xrdlicense.dll` |
| `Xrs.AegisConv` | `AegisConverter`, `FbxConverter` | 변환기 DLL 경로를 넘김 |
| `Xrs.VueSdk` | `VueDocument` | 실행 폴더에 `vuesdk.dll`, `xrdlicense.dll` |

## 공통 규칙

- 문서는 `using`으로 닫습니다.
- 실패는 예외로 옵니다. `ConvertAsync`는 `ConvertResult`를 돌려주며, `EnsureSuccess()`를 부르면 예외로 바뀝니다.
- aegisx와 변환기 DLL은 `CancellationToken`으로 취소하며, 취소하면 `OperationCanceledException`이 납니다. FBX 변환은 취소할 수 없습니다.
- `GetMesh`는 배열로 복사하므로 문서를 닫아도 쓸 수 있습니다. 큰 모델은 복사하지 않는 `ReadMesh`가 빠릅니다.
- UI에서는 `Async` 함수를 쓰세요.

## 파일 읽기 — aegisx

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

## 파일 변환 — 변환기 DLL, fbx2xrd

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

변환기별 옵션은 [변환기 DLL](converters.md) 문서와 같습니다.

## `.vue` — vuesdk

자주 쓰는 멤버입니다. 실행할 수 있는 예제는 [C# 샘플](../../samples/vue/README.ko.md)을 보세요.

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
