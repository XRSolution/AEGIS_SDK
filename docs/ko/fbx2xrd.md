# fbx2xrd — FBX 변환 DLL

[처음으로](../../README.ko.md) · [English](../en/fbx2xrd.md)

FBX를 .xrd로 변환합니다. 다른 변환기 DLL과 달리 전용 함수를 씁니다.

```c
typedef void (*Fbx2Xrd_ProgressFn)(double);   /* 0.0 - 1.0 */
```

`progress`는 NULL이어도 됩니다. `chunkTriBudget`은 청크당 삼각형 상한이며 0이면 기본값을 씁니다.

## 함수

### `Fbx2Xrd_Convert`

```c
int Fbx2Xrd_Convert(const char* fbxPath, const char* xrdPath, int yUp, double scaleMeters, unsigned int chunkTriBudget, Fbx2Xrd_ProgressFn progress);
```

FBX를 .xrd로 변환한다. 성공 1, 실패 0. `yUp`이 1이면 Y-up으로 출력한다. `scaleMeters`는 목표 단위(미터)이며 0이면 파일 단위 그대로다. 형상 인스턴싱은 쓰지 않는다.

### `Fbx2Xrd_ConvertEx`

```c
int Fbx2Xrd_ConvertEx(const char* fbxPath, const char* xrdPath, int yUp, double scaleMeters, unsigned int chunkTriBudget, int instancing, unsigned int instMinTris, Fbx2Xrd_ProgressFn progress);
```

위와 같되 형상 인스턴싱(`instancing`)과 후보 최소 삼각형 수(`instMinTris`, 0이면 기본값)를 지정한다.

### `Fbx2Xrd_LastError`

```c
const char* Fbx2Xrd_LastError();
```

현재 스레드의 마지막 실패 이유. 성공이면 빈 문자열.

### `Fbx2Xrd_Stats`

```c
void Fbx2Xrd_Stats(long long* tris, int* nodes, int* meshes);
```

직전 변환의 삼각형 · 노드 · 메시 수. 필요 없는 인자는 NULL로 둔다.
