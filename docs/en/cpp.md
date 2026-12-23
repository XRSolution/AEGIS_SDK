# C++ API

[Home](../../README.md) · [한국어](../ko/cpp.md)

Header-only C++17 wrappers around the C functions. Include the header and you are done.

| Header | Namespace | Requires |
|---|---|---|
| `aegisx/aegisx.hpp` | `aegisx` | Link `aegisx.lib` |
| `AegisConv.hpp` | `aegisconv` | No linking; pass the DLL path |
| `vuesdk/vuesdk.hpp` | `vuesdk` | Link `vuesdk.lib` |

## Conventions

- Documents close automatically when destroyed. They can be moved but not copied.
- Failures are reported as exceptions. `Converter::convert` returns a `Result`; call `throwIfFailed()` to turn a failure into an exception.
- Return `false` from the progress callback to cancel. FBX conversion cannot be cancelled.
- aegisx takes UTF-8 paths; use `aegisx::utf8(path)` to convert a `std::filesystem::path`. The converters take `std::filesystem::path`.

## Reading files — aegisx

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

## Converting files — converter DLLs, fbx2xrd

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

Converter options are the same as in [Converter DLLs](converters.md).

## `.vue` — vuesdk

Commonly used functions. See [vuesdk](vuesdk.md) for the full list and the [C++ samples](../../samples/vue/README.md) for runnable code.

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
