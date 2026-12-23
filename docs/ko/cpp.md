# C++ API

[처음으로](../../README.ko.md) · [English](../en/cpp.md)

C 함수를 C++17에서 쓰기 쉽게 감싼 헤더입니다. 헤더만 포함하면 됩니다.

| 헤더 | 이름공간 | 필요한 것 |
|---|---|---|
| `aegisx/aegisx.hpp` | `aegisx` | `aegisx.lib` 링크 |
| `AegisConv.hpp` | `aegisconv` | 링크 없음. DLL 경로를 넘김 |
| `vuesdk/vuesdk.hpp` | `vuesdk` | `vuesdk.lib` 링크 |

## 공통 규칙

- 문서는 소멸될 때 자동으로 닫히며, 복사는 안 되고 이동만 됩니다.
- 실패는 예외로 옵니다. 변환기의 `convert`는 `Result`를 돌려주며, `throwIfFailed()`를 부르면 예외로 바뀝니다.
- 진행 콜백에서 `false`를 돌려주면 취소됩니다. FBX 변환은 취소할 수 없습니다.
- aegisx의 경로는 UTF-8 문자열이며, `aegisx::utf8(path)`로 `std::filesystem::path`를 바꿀 수 있습니다. 변환기는 `std::filesystem::path`를 받습니다.

## 파일 읽기 — aegisx

```cpp
#include "aegisx/aegisx.hpp"
#include <cstdio>

int main()
{
    try {
        aegisx::Document doc("plant.jt", {}, [](double progress) {
            std::printf("%.0f%%\n", progress * 100);
            return true;                                  // false = cancel
        });
        for (int32_t i = 0; i < doc.nodeCount(); ++i) {
            const auto node = doc.node(i);
            if (node.object < 0) continue;
            const auto mesh = doc.mesh(node.object);      // valid until the next mesh() call
            std::printf("%s: %u triangles\n", node.name, (unsigned)mesh.triangle_count);
        }
        doc.writeXrd("plant.xrd");
    } catch (const aegisx::Error& e) {
        std::printf("error %d: %s\n", (int)e.status(), e.what());
    }
}
```

| C | C++ |
|---|---|
| `ax_api_version` | `apiVersion()` |
| `ax_version_string` | `versionString()` |
| `ax_last_error` | `lastError()` |
| `ax_detect_format` | `detectFormat(path)` |
| `ax_format_name` | `formatName(format)` |
| `ax_open` | `Document(…)` |
| `ax_close` | `~Document()`, `close()` |
| `ax_doc_format` | `format()` |
| `ax_doc_stats` | `stats()` |
| `ax_doc_bounds` | `bounds()` |
| `ax_doc_warning_count`, `ax_doc_warning` | `warnings()` |
| `ax_doc_log` | `log()` |
| `ax_node_count` | `nodeCount()` |
| `ax_node_get` | `node(i)` |
| `ax_node_property` | `property(i, k)`, `properties(i)` |
| `ax_node_find_property` | `findProperty(i, key)` |
| `ax_object_count` | `objectCount()` |
| `ax_object_node` | `objectNode(object)` |
| `ax_object_mesh` | `mesh(object)` |
| `ax_object_bounds` | `objectBounds(object)` |
| `ax_segment_count`, `ax_segment_get` | `segmentCount()`, `segment(i)` |
| `ax_cylinder_count`, `ax_cylinder_get` | `cylinderCount()`, `cylinder(i)` |
| `ax_license_check` | `isLicensed(format)` |
| `ax_license_message` | `licenseMessage()` |
| `ax_license_activate` | `activateLicense()` |
| `ax_write_xrd` | `writeXrd(…)` |

## 파일 변환 — 변환기 DLL, fbx2xrd

```cpp
#include "AegisConv.hpp"
#include <cstdio>

int main()
{
    try {
        aegisconv::Converter jt("bin/jt2xrd/jt2xrd.dll");
        auto result = jt.convert("plant.jt", "plant.xrd", { "--no-pmi" });
        result.throwIfFailed();

        aegisconv::FbxConverter fbx("bin/fbx2xrd.dll");
        auto stats = fbx.convert("crane.fbx", "crane.xrd");
        std::printf("%lld triangles\n", stats.triangles);
    } catch (const aegisconv::Error& e) {
        std::printf("error %d: %s\n", e.code(), e.what());
    }
}
```

| C | C++ |
|---|---|
| `AegisConv_ApiVersion` | `apiVersion()` |
| `AegisConv_Name` | `name()` |
| `AegisConv_Run` | `convert(…)`, `run(args)` |
| `AegisConv_Cancel` | `cancel()` |
| `Fbx2Xrd_Convert`, `Fbx2Xrd_ConvertEx` | `convert(…)` |
| `Fbx2Xrd_LastError` | `Error::what()` |
| `Fbx2Xrd_Stats` | `FbxResult` |

변환기별 옵션은 [변환기 DLL](converters.md) 문서와 같습니다.

## `.vue` — vuesdk

자주 쓰는 함수입니다. 전체 함수는 [vuesdk](vuesdk.md) 문서를, 실행할 수 있는 예제는 [C++ 샘플](../../samples/vue/README.ko.md)을 보세요.

| C | C++ |
|---|---|
| `vue_open`, `vue_open_memory` | `Document(path)`, `openMemory()` |
| `vue_node_at` | `node(i)` |
| `vue_solid_at`, `vue_solid_loop` | `solid(i)`, `loop(i, k)` |
| `vue_mesh_build` | `buildMesh()` |
| `vue_mesh_node`, `vue_mesh_by_id` | `mesh(i)`, `meshById(id)` |
| `vue_segments` | `segments()` |
| `vue_load_properties` | `loadProperties()` |
| `vue_hnode_at` | `hnode(i)` |
| `vue_open_async` | `Job::open()` |
| `vue_license_check` | `licenseOk()` |
