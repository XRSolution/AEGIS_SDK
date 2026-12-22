# aegisx — 통합 읽기 SDK

[처음으로](../../README.ko.md) · [English](../en/aegisx.md)

여러 3D 형식을 같은 구조(트리, 속성, 메시, 선분, 원기둥)로 읽고 .xrd로 저장하는 C API입니다. 이 문서는 1.3.0 기준입니다.

## 규약

- 문자열과 경로는 UTF-8, 좌표는 미터이며 Z가 위입니다.
- SDK가 돌려준 포인터는 SDK가 소유하므로 해제하지 않습니다.
- 서로 다른 문서는 다른 스레드에서 쓸 수 있지만, 한 문서를 여러 스레드에서 동시에 쓰면 안 됩니다.
- 문서 전체를 메모리에 올립니다. 매우 큰 모델은 [변환기 DLL](converters.md)로 .xrd를 만드는 편이 좋습니다.

## 읽을 수 있는 형식

| `ax_format` | 확장자 |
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

CATIA와 SolidWorks 조립품은 파일에 저장된 표시용 메시를 읽습니다.

## 버전 · 형식

### `ax_api_version`

```c
int ax_api_version(void);
```

API 버전. `AX_API_VERSION`과 같아야 한다.

### `ax_version_string`

```c
const char* ax_version_string(void);
```

사람이 읽는 제품 버전 문자열.

### `ax_last_error`

```c
const char* ax_last_error(void);
```

현재 스레드의 마지막 실패 이유. 없으면 빈 문자열.

### `ax_detect_format`

```c
ax_format ax_detect_format(const char* path_utf8);
```

확장자와 파일 머리 바이트로 형식을 판별한다.

### `ax_format_name`

```c
const char* ax_format_name(ax_format f);
```

형식의 표시 이름(예: `JT`).

## 문서

### `ax_open`

```c
ax_status ax_open(const char* path_utf8, const ax_open_options* options, ax_progress_fn progress, void* user, ax_doc** out);
```

파일을 연다. `options`와 `progress`는 NULL이어도 된다. 진행 콜백이 0이 아닌 값을 돌려주면 취소된다.

### `ax_close`

```c
void ax_close(ax_doc* doc);
```

문서를 닫고 메모리를 해제한다. NULL이어도 안전하다.

### `ax_doc_format`

```c
ax_format ax_doc_format(const ax_doc* doc);
```

연 문서의 형식.

### `ax_doc_stats`

```c
ax_status ax_doc_stats(const ax_doc* doc, ax_stats* out);
```

삼각형 · 원기둥 · 선분 · 노드 · 객체 수.

### `ax_doc_bounds`

```c
ax_status ax_doc_bounds(const ax_doc* doc, double box[6]);
```

형상 전체의 경계 상자.

### `ax_doc_warning_count`

```c
int32_t ax_doc_warning_count(const ax_doc* doc);
```

읽는 동안 생긴 경고 수.

### `ax_doc_warning`

```c
const char* ax_doc_warning(const ax_doc* doc, int32_t i);
```

i번째 경고 문장.

### `ax_doc_log`

```c
const char* ax_doc_log(const ax_doc* doc);
```

리더가 남긴 기록 전체.

## 트리 · 속성

### `ax_node_count`

```c
int32_t ax_node_count(const ax_doc* doc);
```

트리 노드 수.

### `ax_node_get`

```c
ax_status ax_node_get(const ax_doc* doc, int32_t node, ax_node* out);
```

노드의 ID, 이름, 부모, 객체 번호, 상자, 속성 수.

### `ax_node_property`

```c
ax_status ax_node_property(const ax_doc* doc, int32_t node, int32_t k, const char** key, const char** value);
```

노드의 k번째 속성(키와 값).

### `ax_node_find_property`

```c
const char* ax_node_find_property(const ax_doc* doc, int32_t node, const char* key);
```

키가 같은 첫 속성의 값. 없으면 NULL.

## 객체 · 메시

### `ax_object_count`

```c
int32_t ax_object_count(const ax_doc* doc);
```

객체 수. 번호는 0부터 시작한다.

### `ax_object_node`

```c
int32_t ax_object_node(const ax_doc* doc, int32_t object);
```

객체를 가리키는 첫 노드. 없으면 -1.

### `ax_object_mesh`

```c
ax_status ax_object_mesh(ax_doc* doc, int32_t object, ax_mesh* out);
```

객체의 삼각형 메시. 포인터는 같은 문서에서 이 함수를 다시 부르거나 문서를 닫을 때까지 유효하다. `object`가 -1이면 객체에 속하지 않은 삼각형을 준다.

### `ax_object_bounds`

```c
ax_status ax_object_bounds(const ax_doc* doc, int32_t object, double box[6]);
```

객체의 경계 상자.

## 선분 · 원기둥

### `ax_segment_count`

```c
int64_t ax_segment_count(const ax_doc* doc);
```

선분 수(그리드선, PMI 지시선 등).

### `ax_segment_get`

```c
ax_status ax_segment_get(const ax_doc* doc, int64_t i, ax_segment* out);
```

i번째 선분의 양 끝, 색, 객체 번호.

### `ax_cylinder_count`

```c
int64_t ax_cylinder_count(const ax_doc* doc);
```

파이프 원기둥 수.

### `ax_cylinder_get`

```c
ax_status ax_cylinder_get(const ax_doc* doc, int64_t i, ax_cylinder* out);
```

i번째 원기둥의 중심선, 반지름, 색, 객체 번호.

## 사용권

### `ax_license_check`

```c
ax_status ax_license_check(ax_format f);
```

해당 형식을 열 권리가 있는지 확인한다. `AX_OK` 또는 `AX_ERR_LICENSE`.

### `ax_license_message`

```c
const char* ax_license_message(void);
```

현재 스레드의 마지막 사용권 확인 결과 문장.

### `ax_license_activate`

```c
ax_status ax_license_activate(void);
```

온라인 검증을 한 번 수행한다. 네트워크가 필요하다.

## 쓰기

### `ax_write_xrd`

```c
ax_status ax_write_xrd(const ax_doc* doc, const char* out_path_utf8, int xrd_version, ax_progress_fn progress, void* user);
```

읽은 문서를 .xrd로 저장한다. `xrd_version`은 7~13이며 0이면 기본값(12).

## 열기 옵션

`ax_open_options.flags`에 OR로 넣습니다. `struct_size`에는 `sizeof(ax_open_options)`를 넣습니다.

| 값 | 뜻 |
|---|---|
| `AX_OPEN_NO_PROPERTIES` | 속성을 읽지 않음 |
| `AX_OPEN_NO_LINES` | 선분을 버림 |
| `AX_OPEN_NO_PMI` | JT PMI를 읽지 않음 |
| `AX_OPEN_KEEP_CYLINDERS` | 원기둥을 메시로 펼치지 않음 |

## 결과 코드

| 값 | 뜻 |
|---|---|
| 0 `AX_OK` | 성공 |
| 1 `AX_ERR_ARGUMENT` | 잘못된 인자 |
| 2 `AX_ERR_IO` | 파일을 열거나 쓸 수 없음 |
| 3 `AX_ERR_FORMAT` | 손상되었거나 지원하지 않는 버전 |
| 4 `AX_ERR_UNSUPPORTED` | 지원하지 않는 형식 |
| 5 `AX_ERR_CANCELLED` | 취소됨 |
| 6 `AX_ERR_MEMORY` | 메모리 부족 |
| 7 `AX_ERR_LICENSE` | 사용권 없음 |
| 8 `AX_ERR_INTERNAL` | 내부 오류 |

## 예제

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
