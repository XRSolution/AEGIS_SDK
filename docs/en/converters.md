# Converter DLLs

[Home](../../README.md) · [한국어](../ko/converters.md)

Each format has its own converter DLL. Every DLL exports the same four functions from `AegisConv.h`, and a CLI executable with the same name is available.

## Common functions

### `AegisConv_ApiVersion`

```c
int32_t AegisConv_ApiVersion(void);
```

Returns the API version. Currently 1; it must match `AEGISCONV_API_VERSION`.

### `AegisConv_Name`

```c
const char* AegisConv_Name(void);
```

Returns the converter name, which is the DLL file name (for example `jt2xrd`).

### `AegisConv_Run`

```c
int32_t AegisConv_Run(int32_t argc, const char* const* argv_utf8, aegisconv_sink sink, void* user);
```

Runs one conversion and blocks until it finishes. Arguments are the same as for the CLI, and output arrives line by line through `sink`. Returns one of the result codes below.

### `AegisConv_Cancel`

```c
void AegisConv_Cancel(void);
```

Stops the running conversion. Call it from another thread; the converter stops when it emits its next line.

## Output callback

```c
typedef int (*aegisconv_sink)(void* user, int stream, const char* utf8, int32_t len);
```

`stream` is 1 for standard output and 2 for errors. A non-zero return value cancels the conversion. The callback may be invoked from any thread.

With `--machine`, the converter emits lines meant for programs.

| Line | Meaning |
|---|---|
| `@P 0.420` | Progress (0 to 1) |
| `@R key=value` | Result value |
| `@R end` | End of output |

These converters do not support `--machine` and return result code 2 when it is given: `glb2xrd` `xrd2glb` `xrd2jt` `xrd2nwd` `xrd2u3d`

## Result codes

| Value | Meaning |
|---|---|
| 0 `AEGISCONV_OK` | Success |
| 1 `AEGISCONV_FAILED` | Conversion failed |
| 2 `AEGISCONV_USAGE` | Invalid arguments or missing input |
| 3 `AEGISCONV_BAD_BUILD` | Invalid build |
| 4 `AEGISCONV_LICENSE` | License denied or evaluation limit reached |
| 6 `AEGISCONV_CANCELLED` | Cancelled |
| 7 `AEGISCONV_CRASHED` | Internal error. Restarting the calling process is recommended |

## Usage notes

- All strings and paths are UTF-8.
- One DLL runs one conversion at a time. Different DLLs can run at the same time.
- Do not call from a UI thread. A worker thread with a stack of at least 16 MB is recommended.
- All DLLs export the same names. To use several formats in one program, load each DLL separately with `LoadLibraryExW` and `GetProcAddress`.
- Windows 10 version 1803 or later is required.

## Example

```c
#include <stdio.h>
#include "AegisConv.h"

static int AEGISCONV_CALL on_line(void* user, int stream, const char* utf8, int32_t len)
{
    (void)user;
    fwrite(utf8, 1, (size_t)len, stream == AEGISCONV_STREAM_ERR ? stderr : stdout);
    return 0;   /* non-zero = cancel */
}

int main(void)
{
    const char* args[] = { "jt2xrd", "input.jt", "output.xrd", "--machine" };
    int32_t rc = AegisConv_Run(4, args, on_line, NULL);
    printf("result: %d\n", (int)rc);
    return rc;
}
```

## Available converters

| Converter | Input | Output |
|---|---|---|
| [`3dm2xrd`](#3dm2xrd) | Rhino `.3dm` | `.xrd` |
| [`acis2xrd`](#acis2xrd) | ACIS `.sat` `.sab` | `.xrd`, `.sat` |
| [`catia2xrd`](#catia2xrd) | CATIA V5 `.CATPart` `.CATProduct` `.cgr`, `.3dxml` | `.xrd` |
| [`creo2xrd`](#creo2xrd) | PTC Creo and Pro/ENGINEER `.prt` `.asm` | `.xrd` |
| [`dgn2xrd`](#dgn2xrd) | MicroStation `.dgn`, PDS FrameWorks `.prp` | `.xrd` |
| [`glb2xrd`](#glb2xrd) | glTF 2.0 `.glb` | `.xrd` |
| [`dwg2xrd`](#dwg2xrd) | AutoCAD `.dwg` | `.xrd`, `.xrddrawing` |
| [`igs2xrd`](#igs2xrd) | IGES `.igs` `.iges` | `.xrd` |
| [`jt2xrd`](#jt2xrd) | Siemens JT 8.x, 9.x and 10.x `.jt` | `.xrd` |
| [`max2xrd`](#max2xrd) | 3ds Max `.max` | `.xrd` |
| [`nwd2xrd`](#nwd2xrd) | Navisworks `.nwd` `.nwc` | `.xrd` |
| [`nx2xrd`](#nx2xrd) | Siemens NX `.prt` | `.xrd` |
| [`parasolid2xrd`](#parasolid2xrd) | Parasolid `.x_t` `.x_b` `.xmt_txt` `.xmt_bin` | `.xrd` |
| [`prc2xrd`](#prc2xrd) | PRC `.prc`, 3D PDF `.pdf` (PRC) | `.xrd` |
| [`rvt2xrd`](#rvt2xrd) | Autodesk Revit `.rvt` | `.xrd` |
| [`solidworks2xrd`](#solidworks2xrd) | SolidWorks `.SLDPRT` `.SLDASM` | `.xrd` |
| [`stp2xrd`](#stp2xrd) | STEP `.stp` `.step` `.stpz` | `.xrd` |
| [`u3d2xrd`](#u3d2xrd) | U3D `.u3d`, 3D PDF `.pdf` (U3D) | `.xrd` |
| [`vrml2xrd`](#vrml2xrd) | VRML and X3D `.wrl` `.vrml` `.wrz` `.x3dv` `.x3d` `.x3dz` | `.xrd` |
| [`xrd2glb`](#xrd2glb) | XRD `.xrd` | `.glb` |
| [`xrd2jt`](#xrd2jt) | XRD `.xrd` | `.jt` |
| [`xrd2nwd`](#xrd2nwd) | XRD `.xrd` | `.nwd` |
| [`xrd2sat`](#xrd2sat) | XRD `.xrd` | `.sat` |
| [`xrd2u3d`](#xrd2u3d) | XRD `.xrd` | `.u3d` |
| [`catia2step`](#catia2step) | CATIA V5 `.CATPart` | .stp (AP214) |

## Common options

Not every converter supports every option. Run `<converter> --help` for the complete list.

| Option | Description |
|---|---|
| `--format <7..13>` | Output .xrd version (default 12; 7 to 12 for `acis2xrd`) |
| `--lod <off\|light\|balanced\|quality>` | LOD preset |
| `--no-inst` | Turn off geometry instancing |
| `--no-props` | Omit properties |
| `--no-color` | Omit colors |
| `--yup` | Write Y-up output |
| `--machine` | Program-readable output |
| `--licinfo` | License diagnostics |

## Main options by converter

### 3dm2xrd

| Option | Description |
|---|---|
| `--tol <mm>` | Linear tolerance |
| `--ang <deg>` | Angular tolerance (default 20) |
| `--unit <mm\|cm\|m\|in\|ft>` | Actual unit of the values in the file |
| `--all` | Include hidden objects and layers |
| `--curves` | Include curve objects as segments |
| `--no-blocks` | Do not expand block instances |

### acis2xrd

| Option | Description |
|---|---|
| `--chord <mm>` | Chord tolerance for curves (default 2) |
| `--unit-mm <auto\|n>` | Millimeters per model unit |
| `--backfaces <auto\|on\|off>` | Back-face triangles for double-sided faces |
| `--to sat` | Write SAT 7.0 instead of .xrd |
| `--no-xbrp` | Omit exact-geometry data |
| `--no-edges` | Omit face boundary lines |
| `--dry-run` | Count only; write nothing |

### catia2xrd

| Option | Description |
|---|---|
| `--geom <auto\|brep\|cgr>` | Geometry source (default auto) |
| `--refine <off\|low\|mid\|high>` | Tessellation quality (default mid) |
| `--search <folder>` | Folder to search for referenced files (repeatable) |
| `--no-spec` | Omit the specification tree |
| `--no-edges` | Omit face boundary lines |
| `--no-pmi` | Omit 3D annotation graphics |

### creo2xrd

| Option | Description |
|---|---|
| `--chord <mm>` | Chord tolerance (default 0.05) |
| `--ref-surfaces` | Include non-solid surfaces |
| `--no-edges` | Omit edge lines |
| `--no-pmi` | Omit PMI |

### dgn2xrd

| Option | Description |
|---|---|
| `--drv <file>` | PDS label file (default: .drv with the same name) |
| `--mat <file>` | Material file (default: .mat with the same name) |
| `--tol <mm>` | Chord tolerance for arcs (default 0.5) |
| `--lines` | Include lines and open arcs as segments |
| `--uor-per-m <n>` | Force the number of UORs per meter |
| `--keep-colors` | Keep the original DGN colors |

### glb2xrd

| Option | Description |
|---|---|
| `--assume-yup` | Treat unmarked files as Y-up |
| `--format <7..13>` | Output .xrd version |
| `--tree [N]` | Print the node tree only (inspection) |

### dwg2xrd

The output format depends on the content. Flat drawings are saved as `.xrddrawing`, a 2D drawing format, and models with solids as `.xrd`; the extension of the output file is changed to match. With `--machine`, `@R kind` (2D or 3D) and `@R out` (the actual output path) report the result.

| Option | Description |
|---|---|
| `--mode <auto\|2d\|3d>` | Choose 2D or 3D output (default auto) |
| `--unit <mm>` | 3D: millimeters per drawing unit |
| `--tol <mm>` | 3D: chord tolerance for curved solids |
| `--no-lines` | 3D: write faces only, without lines |

### igs2xrd

| Option | Description |
|---|---|
| `--unit <mm\|cm\|m\|in\|ft>` | Actual unit of the values in the file |
| `--tol <mm>` | Linear tolerance |
| `--ang <deg>` | Angular tolerance (default 20) |
| `--mirror-y [y0]` | Mirror across the XZ plane (half-breadth hulls) |
| `--tree-by-level` | Group the tree by level |
| `--no-curves` | Omit standalone curves |

### jt2xrd

| Option | Description |
|---|---|
| `--jtlod <n>` | JT LOD level (0 = most detailed) |
| `--no-pmi` | Omit PMI |

### max2xrd

| Option | Description |
|---|---|
| `--unit <mm\|cm\|m\|in\|ft\|n>` | Scene unit (default cm) |
| `--tex-dir <folder>` | Folder to search for textures (repeatable) |
| `--tex-max <px>` | Maximum texture side (default 4096) |
| `--no-tex` | Omit textures |
| `--no-ts` | Skip TurboSmooth subdivision |

### nwd2xrd

| Option | Description |
|---|---|
| `--map-mb <N>` | Use temporary files for streams above N MB (default 512) |
| `--temp-dir <folder>` | Location of temporary files |
| `--tiny-tri <mm2>` | Drop triangles below this area (default 1) |
| `--no-pipe-inst` | Write pipe cylinders as triangles |
| `--no-lines` | Omit lines |

### nx2xrd

| Option | Description |
|---|---|
| `--brep` | Tessellate B-rep faces |
| `--brep-tol <mm>` | B-rep chord tolerance (default 0.05) |
| `--lightweight` | Prefer the lightweight representation |
| `--no-pmi` | Omit PMI |

### parasolid2xrd

| Option | Description |
|---|---|
| `--tol <mm>` | Chord tolerance (default: relative to model size) |
| `--angle <deg>` | Maximum angle per arc segment (default 20) |
| `--no-wires` | Omit wires |
| `--no-normals` | Omit normals |

### prc2xrd

| Option | Description |
|---|---|
| `--extract <folder>` | Only extract PRC streams from the PDF |
| `--no-edges` | Omit edge lines |
| `--no-wires` | Omit wires |
| `--no-pmi` | Omit PMI |

### rvt2xrd

| Option | Description |
|---|---|
| `--detail <1\|2\|3>` | Detail level (default 3 = fine) |
| `--chord <mm>` | Minimum chord tolerance (default 3) |
| `--max-angle <deg>` | Maximum facet angle (default 22.5) |
| `--lang <en\|ko>` | Language of category names (default ko) |
| `--imports` | Include imported CAD |
| `--no-datums` | Omit level and grid lines |

### solidworks2xrd

| Option | Description |
|---|---|
| `--brep` | Tessellate B-rep faces |
| `--brep-tol <mm>` | B-rep chord tolerance (default 0.05) |
| `--no-edges` | Omit edge lines |
| `--no-pmi` | Omit PMI |

### stp2xrd

| Option | Description |
|---|---|
| `--tol <mm>` | Linear tolerance (default: relative to model size) |
| `--ang <deg>` | Angular tolerance (default 20) |
| `--tree-from-name` | Build a hierarchy by splitting part names |
| `--threads <n>` | Thread count (default = number of cores) |
| `--no-pmi` | Omit PMI |
| `--no-props` | Skip validation properties |

### u3d2xrd

| Option | Description |
|---|---|
| `--unit <m\|cm\|mm\|in\|ft\|n>` | File unit |
| `--y-up` | Rotate a Y-up file to Z-up |
| `--hidden` | Include hidden models |
| `--no-lines` | Omit lines |

### vrml2xrd

| Option | Description |
|---|---|
| `--unit <m\|cm\|mm\|in\|ft\|n>` | File unit (default m) |
| `--keep-axes` | Keep the axes (file is already Z-up) |
| `--segments <n>` | Segments around spheres, cylinders and cones (default 24) |
| `--no-inline` | Do not load Inline files |

### xrd2glb

| Option | Description |
|---|---|
| `--yup` | Write Y-up output |
| `--no-normals` | Omit normals |
| `--no-lines` | Omit lines |
| `--no-extras` | Omit IDs and properties |
| `--root <name>` | Root node name |

### xrd2jt

| Option | Description |
|---|---|
| `--crease <deg>` | Maximum angle for averaging normals (default 40) |
| `--no-pmi` | Omit PMI |
| `--no-props` | Omit properties |
| `--root <name>` | Root node name |
| `--verify` | Read the output back and compare |

### xrd2nwd

| Option | Description |
|---|---|
| `--crease <deg>` | Crease angle for normals (default 47) |
| `--no-props` | Omit properties |
| `--verify` | Read the output back and compare |

### xrd2sat

| Option | Description |
|---|---|
| `--weld <mm>` | Vertex weld distance (default 0.001) |
| `--names` | Include body names |
| `--no-merge` | Do not merge coplanar triangles |

### xrd2u3d

| Option | Description |
|---|---|
| `--no-lines` | Omit lines |
| `--no-props` | Omit properties |
| `--root <name>` | Root node name |
| `--verify` | Read the output back and compare |

### catia2step

| Option | Description |
|---|---|
| `--props` | Report area and volume |
| `--no-params` | Do not write parameters as STEP properties |
