# vuesdk — .vue reader SDK

[Home](../../README.md) · [한국어](../ko/vuesdk.md)

A C API that reads nodes, analytic geometry, meshes, hierarchy and properties from SmartPlant Review `.vue` files. A C++ wrapper (`vuesdk.hpp`) and a C# wrapper (`Xrs.VueSdk`) are also provided.

## Conventions

- Strings and paths are UTF-8.
- Returned strings and arrays are owned by the SDK. Do not free them.
- The parent-child hierarchy and properties are stored in the accompanying property file (`.xml` or `.mdb2`), not in the `.vue` file. Load them with `vue_load_properties`.
- Completion callbacks run on the worker thread. Asynchronous jobs cannot be cancelled.

## Version and errors

### `vue_abi_version`

```c
uint32_t vue_abi_version(void);
```

ABI version. Must match `VUESDK_ABI_VERSION`.

### `vue_version_string`

```c
const char* vue_version_string(void);
```

Human-readable version string.

### `vue_sizeof`

```c
size_t vue_sizeof(int32_t type_id);
```

Size of a structure, used to verify layouts declared in other languages. Returns 0 for an unknown type.

### `vue_last_error`

```c
const char* vue_last_error(void);
```

Reason for the last failure on the current thread. Read it immediately after a failure.

## License

### `vue_license_check`

```c
vue_status vue_license_check(void);
```

Checks the license. Returns `VUE_OK` or `VUE_E_LICENSE`.

### `vue_license_message`

```c
const char* vue_license_message(void);
```

Message from the last license check.

## Opening

### `vue_open_options_init`

```c
void vue_open_options_init(vue_open_options* opt);
```

Fills the open options with defaults. Always call this first.

### `vue_open`

```c
vue_status vue_open(const char* path_utf8, const vue_open_options* opt, vue_doc** out);
```

Opens a .vue file. Defaults are used when `opt` is NULL.

### `vue_open_memory`

```c
vue_status vue_open_memory(const void* data, size_t size, const vue_open_options* opt, vue_doc** out);
```

Opens .vue data held in memory. The SDK copies the data.

### `vue_close`

```c
void vue_close(vue_doc* doc);
```

Closes the document. Safe to call with NULL.

## Document information

### `vue_product`

```c
const char* vue_product(vue_doc* doc);
```

Name of the product that wrote the file, or an empty string.

### `vue_format_version`

```c
const char* vue_format_version(vue_doc* doc);
```

File version string.

### `vue_node_count`

```c
int32_t vue_node_count(vue_doc* doc);
```

Number of nodes.

### `vue_solid_count`

```c
int32_t vue_solid_count(vue_doc* doc);
```

Number of solids (geometry pieces).

### `vue_bounds`

```c
vue_status vue_bounds(vue_doc* doc, double out_min[3], double out_max[3]);
```

Bounding box of the whole model.

## Nodes and analytic geometry

### `vue_node_at`

```c
vue_status vue_node_at(vue_doc* doc, int32_t index, vue_node* out);
```

ID, discipline, color, box and solid count of a node.

### `vue_node_index_of`

```c
int32_t vue_node_index_of(vue_doc* doc, const char* id_utf8);
```

Finds a node index by ID, or returns -1.

### `vue_solid_at`

```c
vue_status vue_solid_at(vue_doc* doc, int32_t index, vue_solid* out);
```

Returns one solid as an analytic primitive (cylinder, cone, plate, elbow and so on).

### `vue_solid_loop`

```c
vue_status vue_solid_loop(vue_doc* doc, int32_t solid_index, int32_t loop_index, const double** pts, int32_t* count);
```

One boundary loop of a plate or trimmed face. Loop 0 is the outer boundary; the others are holes.

### `vue_node_solids`

```c
vue_status vue_node_solids(vue_doc* doc, int32_t node_index, const int32_t** idx, int32_t* count);
```

Indices of the solids attached to a node.

## Meshes and lines

### `vue_mesh_options_init`

```c
void vue_mesh_options_init(vue_mesh_options* opt);
```

Fills the mesh options with defaults.

### `vue_mesh_build`

```c
vue_status vue_mesh_build(vue_doc* doc, const vue_mesh_options* opt);
```

Builds triangle meshes. Calling it again discards the previous result.

### `vue_mesh_release`

```c
void vue_mesh_release(vue_doc* doc);
```

Frees mesh memory only. The document stays usable.

### `vue_mesh_node`

```c
vue_status vue_mesh_node(vue_doc* doc, int32_t node_index, vue_mesh_view* out);
```

Mesh of one node. Returns an empty mesh when the node has no geometry.

### `vue_mesh_by_id`

```c
vue_status vue_mesh_by_id(vue_doc* doc, const char* id_utf8, vue_mesh_view* out);
```

Gets a mesh by node ID.

### `vue_mesh_totals`

```c
vue_status vue_mesh_totals(vue_doc* doc, int64_t* vertex_count, int64_t* triangle_count);
```

Total vertex and triangle counts.

### `vue_segments`

```c
vue_status vue_segments(vue_doc* doc, const vue_segment** segs, int32_t* count);
```

Returns grid lines and center lines as segments. Use it after `vue_mesh_build`.

## Hierarchy and properties

### `vue_load_properties`

```c
vue_status vue_load_properties(vue_doc* doc, const char* sidecar_path_utf8);
```

Reads the property file (.xml or .mdb2) and builds the hierarchy and properties. With a NULL path it looks beside the .vue file. .mdb2 is supported on Windows only.

### `vue_property_source`

```c
const char* vue_property_source(vue_doc* doc);
```

Path of the property file that was read.

### `vue_hnode_count`

```c
int32_t vue_hnode_count(vue_doc* doc);
```

Number of hierarchy nodes; 0 before properties are loaded.

### `vue_hnode_at`

```c
vue_status vue_hnode_at(vue_doc* doc, int32_t index, vue_hnode* out);
```

ID, name, parent, child count, property count and geometry node index of a hierarchy node.

### `vue_hnode_index_of`

```c
int32_t vue_hnode_index_of(vue_doc* doc, const char* id_utf8);
```

Finds a hierarchy node index by ID, or returns -1.

### `vue_hnode_children`

```c
vue_status vue_hnode_children(vue_doc* doc, int32_t index, const int32_t** idx, int32_t* count);
```

Indices of the children.

### `vue_hnode_roots`

```c
vue_status vue_hnode_roots(vue_doc* doc, const int32_t** idx, int32_t* count);
```

Indices of the root nodes.

### `vue_hnode_prop`

```c
vue_status vue_hnode_prop(vue_doc* doc, int32_t index, int32_t prop, const char** key, const char** value);
```

Gets a property (key and value) by index.

### `vue_hnode_prop_value`

```c
const char* vue_hnode_prop_value(vue_doc* doc, int32_t index, const char* key_utf8);
```

Gets a property value by key, or NULL.

## Asynchronous jobs

### `vue_open_async`

```c
vue_status vue_open_async(const char* path_utf8, const vue_open_options* opt, vue_job_done_fn done, void* user, vue_job** out);
```

Opens a file on a worker thread.

### `vue_load_properties_async`

```c
vue_status vue_load_properties_async(vue_doc* doc, const char* sidecar_path_utf8, vue_job_done_fn done, void* user, vue_job** out);
```

Loads properties on a worker thread.

### `vue_mesh_build_async`

```c
vue_status vue_mesh_build_async(vue_doc* doc, const vue_mesh_options* opt, vue_job_done_fn done, void* user, vue_job** out);
```

Builds meshes on a worker thread.

### `vue_job_is_done`

```c
int32_t vue_job_is_done(vue_job* job);
```

Returns 1 when finished, whether it succeeded or failed.

### `vue_job_wait`

```c
vue_status vue_job_wait(vue_job* job, int32_t timeout_ms);
```

Waits for completion. A negative `timeout_ms` waits indefinitely.

### `vue_job_status`

```c
vue_status vue_job_status(vue_job* job);
```

Result code of a finished job, or `VUE_E_STATE` while it is running.

### `vue_job_error`

```c
const char* vue_job_error(vue_job* job);
```

Failure reason of the job. Use this instead of `vue_last_error` for asynchronous work.

### `vue_job_stage`

```c
const char* vue_job_stage(vue_job* job);
```

Name of the current stage.

### `vue_job_take_doc`

```c
vue_status vue_job_take_doc(vue_job* job, vue_doc** out);
```

Takes ownership of the document from `vue_open_async`. Works once; close the document with `vue_close`.

### `vue_job_release`

```c
void vue_job_release(vue_job* job);
```

Waits for the job to finish, then releases it. Safe to call with NULL. Do not call it from the completion callback.

## Result codes

| Value | Meaning |
|---|---|
| 0 `VUE_OK` | Success |
| 1 `VUE_E_ARG` | Invalid argument |
| 2 `VUE_E_FILE` | File cannot be read |
| 3 `VUE_E_FORMAT` | Not a .vue file, or an unsupported version |
| 4 `VUE_E_MEMORY` | Out of memory |
| 5 `VUE_E_STATE` | Called in the wrong order |
| 6 `VUE_E_UNSUPPORTED` | Not supported |
| 7 `VUE_E_LICENSE` | Not licensed |

## Samples

C++ and C# sample projects are in [samples/vue](../../samples/vue/README.md). They cover file information, analytic geometry, hierarchy and properties, OBJ export and asynchronous opening.

## Example

```c
#include <stdio.h>
#include "vuesdk/vuesdk.h"

int main(void)
{
    vue_open_options opt;
    vue_doc* doc = NULL;
    vue_open_options_init(&opt);
    if (vue_open("plant.vue", &opt, &doc) != VUE_OK) {
        printf("%s\n", vue_last_error());
        return 1;
    }
    if (vue_mesh_build(doc, NULL) == VUE_OK) {
        for (int32_t i = 0; i < vue_node_count(doc); ++i) {
            vue_mesh_view mesh;
            if (vue_mesh_node(doc, i, &mesh) == VUE_OK && mesh.triangle_count > 0)
                printf("node %d: %d triangles\n", (int)i, (int)mesh.triangle_count);
        }
    }
    vue_close(doc);
    return 0;
}
```
