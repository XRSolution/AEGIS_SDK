# fbx2xrd — FBX converter DLL

[Home](../../README.md) · [한국어](../ko/fbx2xrd.md)

Converts FBX to .xrd. Unlike the other converter DLLs, it has its own functions.

```c
typedef void (*Fbx2Xrd_ProgressFn)(double);   /* 0.0 - 1.0 */
```

`progress` may be NULL. `chunkTriBudget` is the triangle limit per chunk; 0 selects the default.

## Functions

### `Fbx2Xrd_Convert`

```c
int Fbx2Xrd_Convert(const char* fbxPath, const char* xrdPath, int yUp, double scaleMeters, unsigned int chunkTriBudget, Fbx2Xrd_ProgressFn progress);
```

Converts FBX to .xrd. Returns 1 on success, 0 on failure. `yUp` = 1 writes Y-up output. `scaleMeters` is the target unit in meters; 0 keeps the file unit. Geometry instancing is off.

### `Fbx2Xrd_ConvertEx`

```c
int Fbx2Xrd_ConvertEx(const char* fbxPath, const char* xrdPath, int yUp, double scaleMeters, unsigned int chunkTriBudget, int instancing, unsigned int instMinTris, Fbx2Xrd_ProgressFn progress);
```

Same as above, with control over geometry instancing (`instancing`) and the minimum triangle count for candidates (`instMinTris`; 0 selects the default).

### `Fbx2Xrd_LastError`

```c
const char* Fbx2Xrd_LastError();
```

Reason for the last failure on the current thread, or an empty string on success.

### `Fbx2Xrd_Stats`

```c
void Fbx2Xrd_Stats(long long* tris, int* nodes, int* meshes);
```

Triangle, node and mesh counts of the last conversion. Pass NULL for values you do not need.
