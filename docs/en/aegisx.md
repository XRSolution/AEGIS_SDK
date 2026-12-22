# aegisx — unified reader SDK

[Home](../../README.md) · [한국어](../ko/aegisx.md)

A C API that reads many 3D formats into one structure (tree, properties, meshes, segments and cylinders) and saves them as .xrd. This document describes version 1.3.0.

## Conventions

- Strings and paths are UTF-8. Coordinates are in meters with Z up.
- Pointers returned by the SDK are owned by the SDK. Do not free them.
- Different documents may be used on different threads. Do not use one document from several threads at the same time.
- The whole document is kept in memory. For very large models, create an .xrd file with a [converter DLL](converters.md) instead.

## Supported formats

| `ax_format` | Extensions |
|---|---|
| `AX_FORMAT_XRD` | `.xrd` |
| `AX_FORMAT_VUE` | `.vue` |
| `AX_FORMAT_JT` | `.jt` |
| `AX_FORMAT_IFC` | `.ifc` |
| `AX_FORMAT_DGN` | `.dgn` `.prp` |
| `AX_FORMAT_CATIA` | `.CATPart` `.CATProduct` `.cgr` |
| `AX_FORMAT_NX` | `.prt` |
| `AX_FORMAT_SOLIDWORKS` | `.SLDPRT` `.SLDASM` |
| `AX_FORMAT_CREO` | `.prt` `.asm` |
| `AX_FORMAT_NWD` | `.nwd` |
| `AX_FORMAT_RVT` | `.rvt` |
| `AX_FORMAT_PRC` | `.prc` `.pdf` |
| `AX_FORMAT_VRML` | `.wrl` `.vrml` `.wrz` `.x3dv` |
| `AX_FORMAT_GLB` | `.glb` |
| `AX_FORMAT_ACIS` | `.sat` `.sab` |

For CATIA files and SolidWorks assemblies, aegisx reads the display meshes stored in the file.

## Version and format

### `ax_api_version`

```c
int ax_api_version(void);
```

API version. Must match `AX_API_VERSION`.

### `ax_version_string`

```c
const char* ax_version_string(void);
```

Human-readable product version string.

### `ax_last_error`

```c
const char* ax_last_error(void);
```

Reason for the last failure on the current thread, or an empty string.

### `ax_detect_format`

```c
ax_format ax_detect_format(const char* path_utf8);
```

Detects the format from the extension and the leading bytes of the file.

### `ax_format_name`

```c
const char* ax_format_name(ax_format f);
```

Display name of a format (for example `JT`).

## Document

### `ax_open`

```c
ax_status ax_open(const char* path_utf8, const ax_open_options* options, ax_progress_fn progress, void* user, ax_doc** out);
```

Opens a file. `options` and `progress` may be NULL. A non-zero return from the progress callback cancels the operation.

### `ax_close`

```c
void ax_close(ax_doc* doc);
```

Closes the document and frees its memory. Safe to call with NULL.

### `ax_doc_format`

```c
ax_format ax_doc_format(const ax_doc* doc);
```

Format of the opened document.

### `ax_doc_stats`

```c
ax_status ax_doc_stats(const ax_doc* doc, ax_stats* out);
```

Counts of triangles, cylinders, segments, nodes and objects.

### `ax_doc_bounds`

```c
ax_status ax_doc_bounds(const ax_doc* doc, double box[6]);
```

Bounding box of all geometry.

### `ax_doc_warning_count`

```c
int32_t ax_doc_warning_count(const ax_doc* doc);
```

Number of warnings raised while reading.

### `ax_doc_warning`

```c
const char* ax_doc_warning(const ax_doc* doc, int32_t i);
```

Text of the i-th warning.

### `ax_doc_log`

```c
const char* ax_doc_log(const ax_doc* doc);
```

Complete log written by the reader.

## Tree and properties

### `ax_node_count`

```c
int32_t ax_node_count(const ax_doc* doc);
```

Number of tree nodes.

### `ax_node_get`

```c
ax_status ax_node_get(const ax_doc* doc, int32_t node, ax_node* out);
```

ID, name, parent, object number, box and property count of a node.

### `ax_node_property`

```c
ax_status ax_node_property(const ax_doc* doc, int32_t node, int32_t k, const char** key, const char** value);
```

The k-th property (key and value) of a node.

### `ax_node_find_property`

```c
const char* ax_node_find_property(const ax_doc* doc, int32_t node, const char* key);
```

Value of the first property with the given key, or NULL.

## Objects and meshes

### `ax_object_count`

```c
int32_t ax_object_count(const ax_doc* doc);
```

Number of objects, numbered from 0.

### `ax_object_node`

```c
int32_t ax_object_node(const ax_doc* doc, int32_t object);
```

First node that refers to the object, or -1.

### `ax_object_mesh`

```c
ax_status ax_object_mesh(ax_doc* doc, int32_t object, ax_mesh* out);
```

Triangle mesh of an object. Pointers stay valid until the next call on the same document or until it is closed. Pass -1 as `object` for triangles that belong to no object.

### `ax_object_bounds`

```c
ax_status ax_object_bounds(const ax_doc* doc, int32_t object, double box[6]);
```

Bounding box of an object.

## Segments and cylinders

### `ax_segment_count`

```c
int64_t ax_segment_count(const ax_doc* doc);
```

Number of line segments (grid lines, PMI leaders and so on).

### `ax_segment_get`

```c
ax_status ax_segment_get(const ax_doc* doc, int64_t i, ax_segment* out);
```

End points, color and object number of the i-th segment.

### `ax_cylinder_count`

```c
int64_t ax_cylinder_count(const ax_doc* doc);
```

Number of pipe cylinders.

### `ax_cylinder_get`

```c
ax_status ax_cylinder_get(const ax_doc* doc, int64_t i, ax_cylinder* out);
```

Center line, radius, color and object number of the i-th cylinder.

## License

### `ax_license_check`

```c
ax_status ax_license_check(ax_format f);
```

Checks whether the format is licensed. Returns `AX_OK` or `AX_ERR_LICENSE`.

### `ax_license_message`

```c
const char* ax_license_message(void);
```

Message from the last license check on the current thread.

### `ax_license_activate`

```c
ax_status ax_license_activate(void);
```

Performs online validation once. Requires a network connection.

## Writing

### `ax_write_xrd`

```c
ax_status ax_write_xrd(const ax_doc* doc, const char* out_path_utf8, int xrd_version, ax_progress_fn progress, void* user);
```

Saves the document as .xrd. `xrd_version` is 7 to 13; 0 selects the default (12).

## Open options

Combine these with OR in `ax_open_options.flags`. Set `struct_size` to `sizeof(ax_open_options)`.

| Value | Meaning |
|---|---|
| `AX_OPEN_NO_PROPERTIES` | Skip properties |
| `AX_OPEN_NO_LINES` | Drop line segments |
| `AX_OPEN_NO_PMI` | Skip JT PMI |
| `AX_OPEN_KEEP_CYLINDERS` | Do not expand cylinders into meshes |

## Result codes

| Value | Meaning |
|---|---|
| 0 `AX_OK` | Success |
| 1 `AX_ERR_ARGUMENT` | Invalid argument |
| 2 `AX_ERR_IO` | File cannot be opened or written |
| 3 `AX_ERR_FORMAT` | Damaged file or unsupported version |
| 4 `AX_ERR_UNSUPPORTED` | Unsupported format |
| 5 `AX_ERR_CANCELLED` | Cancelled |
| 6 `AX_ERR_MEMORY` | Out of memory |
| 7 `AX_ERR_LICENSE` | Not licensed |
| 8 `AX_ERR_INTERNAL` | Internal error |

## Example

```c
#include <stdio.h>
#include "aegisx/aegisx.h"

int main(void)
{
    ax_doc* doc = NULL;
    if (ax_open("plant.jt", NULL, NULL, NULL, &doc) != AX_OK) {
        printf("%s\n", ax_last_error());
        return 1;
    }
    for (int32_t i = 0; i < ax_node_count(doc); ++i) {
        ax_node node;
        ax_mesh mesh;
        if (ax_node_get(doc, i, &node) != AX_OK || node.object < 0) continue;
        if (ax_object_mesh(doc, node.object, &mesh) == AX_OK)
            printf("%s: %u triangles\n", node.name, (unsigned)mesh.triangle_count);
    }
    if (ax_write_xrd(doc, "plant.xrd", 0, NULL, NULL) != AX_OK)
        printf("%s\n", ax_last_error());
    ax_close(doc);
    return 0;
}
```
