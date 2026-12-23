# vuesdk — .vue 읽기 SDK

[처음으로](../../README.ko.md) · [English](../en/vuesdk.md)

SmartPlant Review `.vue` 파일의 노드, 해석 형상, 메시, 계층, 속성을 읽는 C API입니다. C++ 래퍼(`vuesdk.hpp`)와 C# 래퍼(`Xrs.VueSdk`)도 제공합니다.

## 규약

- 문자열과 경로는 UTF-8입니다.
- 돌려받은 문자열과 배열은 SDK가 소유하므로 해제하지 않습니다.
- 부모-자식 계층과 속성은 `.vue`가 아니라 함께 나오는 속성 파일(`.xml` 또는 `.mdb2`)에 있습니다. `vue_load_properties`로 읽습니다.
- 비동기 작업의 완료 콜백은 작업 스레드에서 불립니다. 비동기 작업은 취소할 수 없습니다.

## 버전 · 오류

### `vue_abi_version`

```c
uint32_t vue_abi_version(void);
```

ABI 버전. `VUESDK_ABI_VERSION`과 같아야 한다.

### `vue_version_string`

```c
const char* vue_version_string(void);
```

사람이 읽는 버전 문자열.

### `vue_sizeof`

```c
size_t vue_sizeof(int32_t type_id);
```

구조체 크기. 다른 언어에서 선언한 구조체의 배치를 확인할 때 쓴다. 모르는 종류면 0.

### `vue_last_error`

```c
const char* vue_last_error(void);
```

현재 스레드의 마지막 실패 이유. 실패 직후에만 읽는다.

## 사용권

### `vue_license_check`

```c
vue_status vue_license_check(void);
```

사용권을 확인한다. `VUE_OK` 또는 `VUE_E_LICENSE`.

### `vue_license_message`

```c
const char* vue_license_message(void);
```

마지막 사용권 확인 결과 문장.

## 열기

### `vue_open_options_init`

```c
void vue_open_options_init(vue_open_options* opt);
```

열기 옵션을 기본값으로 채운다. 항상 먼저 부른다.

### `vue_open`

```c
vue_status vue_open(const char* path_utf8, const vue_open_options* opt, vue_doc** out);
```

.vue 파일을 연다. `opt`가 NULL이면 기본값을 쓴다.

### `vue_open_memory`

```c
vue_status vue_open_memory(const void* data, size_t size, const vue_open_options* opt, vue_doc** out);
```

메모리에 있는 .vue 데이터를 연다. 데이터는 SDK가 복사한다.

### `vue_close`

```c
void vue_close(vue_doc* doc);
```

문서를 닫는다. NULL이어도 안전하다.

## 문서 정보

### `vue_product`

```c
const char* vue_product(vue_doc* doc);
```

파일을 만든 제품명. 모르면 빈 문자열.

### `vue_format_version`

```c
const char* vue_format_version(vue_doc* doc);
```

파일 버전 문자열.

### `vue_node_count`

```c
int32_t vue_node_count(vue_doc* doc);
```

노드 수.

### `vue_solid_count`

```c
int32_t vue_solid_count(vue_doc* doc);
```

형상 조각 수.

### `vue_bounds`

```c
vue_status vue_bounds(vue_doc* doc, double out_min[3], double out_max[3]);
```

모델 전체의 경계 상자.

## 노드 · 해석 형상

### `vue_node_at`

```c
vue_status vue_node_at(vue_doc* doc, int32_t index, vue_node* out);
```

노드의 ID, 디사이플린, 색, 상자, 형상 조각 수.

### `vue_node_index_of`

```c
int32_t vue_node_index_of(vue_doc* doc, const char* id_utf8);
```

ID로 노드 번호를 찾는다. 없으면 -1.

### `vue_solid_at`

```c
vue_status vue_solid_at(vue_doc* doc, int32_t index, vue_solid* out);
```

형상 조각 하나를 해석 형상(원기둥, 원뿔, 판, 엘보 등)으로 돌려준다.

### `vue_solid_loop`

```c
vue_status vue_solid_loop(vue_doc* doc, int32_t solid_index, int32_t loop_index, const double** pts, int32_t* count);
```

판 · 트림면의 윤곽 하나. 0번이 바깥, 나머지는 구멍이다.

### `vue_node_solids`

```c
vue_status vue_node_solids(vue_doc* doc, int32_t node_index, const int32_t** idx, int32_t* count);
```

노드에 붙은 형상 조각 번호 목록.

## 메시 · 선

### `vue_mesh_options_init`

```c
void vue_mesh_options_init(vue_mesh_options* opt);
```

메시 옵션을 기본값으로 채운다.

### `vue_mesh_build`

```c
vue_status vue_mesh_build(vue_doc* doc, const vue_mesh_options* opt);
```

삼각형 메시를 만든다. 다시 부르면 이전 결과를 버린다.

### `vue_mesh_release`

```c
void vue_mesh_release(vue_doc* doc);
```

메시 메모리만 해제한다. 문서는 계속 쓸 수 있다.

### `vue_mesh_node`

```c
vue_status vue_mesh_node(vue_doc* doc, int32_t node_index, vue_mesh_view* out);
```

노드 하나의 메시. 형상이 없으면 빈 메시를 준다.

### `vue_mesh_by_id`

```c
vue_status vue_mesh_by_id(vue_doc* doc, const char* id_utf8, vue_mesh_view* out);
```

노드 ID로 메시를 얻는다.

### `vue_mesh_totals`

```c
vue_status vue_mesh_totals(vue_doc* doc, int64_t* vertex_count, int64_t* triangle_count);
```

전체 정점 수와 삼각형 수.

### `vue_segments`

```c
vue_status vue_segments(vue_doc* doc, const vue_segment** segs, int32_t* count);
```

그리드선 · 중심선을 선분으로 돌려준다. `vue_mesh_build` 뒤에 쓴다.

## 계층 · 속성

### `vue_load_properties`

```c
vue_status vue_load_properties(vue_doc* doc, const char* sidecar_path_utf8);
```

속성 파일(.xml 또는 .mdb2)을 읽어 계층과 속성을 만든다. 경로가 NULL이면 .vue 옆에서 찾는다. .mdb2는 Windows에서만 읽는다.

### `vue_property_source`

```c
const char* vue_property_source(vue_doc* doc);
```

실제로 읽은 속성 파일 경로.

### `vue_hnode_count`

```c
int32_t vue_hnode_count(vue_doc* doc);
```

계층 노드 수. 속성을 읽기 전에는 0.

### `vue_hnode_at`

```c
vue_status vue_hnode_at(vue_doc* doc, int32_t index, vue_hnode* out);
```

계층 노드의 ID, 이름, 부모, 자식 수, 속성 수, 형상 노드 번호.

### `vue_hnode_index_of`

```c
int32_t vue_hnode_index_of(vue_doc* doc, const char* id_utf8);
```

ID로 계층 노드 번호를 찾는다. 없으면 -1.

### `vue_hnode_children`

```c
vue_status vue_hnode_children(vue_doc* doc, int32_t index, const int32_t** idx, int32_t* count);
```

자식 번호 목록.

### `vue_hnode_roots`

```c
vue_status vue_hnode_roots(vue_doc* doc, const int32_t** idx, int32_t* count);
```

루트 번호 목록.

### `vue_hnode_prop`

```c
vue_status vue_hnode_prop(vue_doc* doc, int32_t index, int32_t prop, const char** key, const char** value);
```

속성을 번호로 조회한다(키와 값).

### `vue_hnode_prop_value`

```c
const char* vue_hnode_prop_value(vue_doc* doc, int32_t index, const char* key_utf8);
```

속성 값을 키로 조회한다. 없으면 NULL.

## 비동기 작업

### `vue_open_async`

```c
vue_status vue_open_async(const char* path_utf8, const vue_open_options* opt, vue_job_done_fn done, void* user, vue_job** out);
```

파일 열기를 작업 스레드에서 실행한다.

### `vue_load_properties_async`

```c
vue_status vue_load_properties_async(vue_doc* doc, const char* sidecar_path_utf8, vue_job_done_fn done, void* user, vue_job** out);
```

속성 읽기를 작업 스레드에서 실행한다.

### `vue_mesh_build_async`

```c
vue_status vue_mesh_build_async(vue_doc* doc, const vue_mesh_options* opt, vue_job_done_fn done, void* user, vue_job** out);
```

메시 만들기를 작업 스레드에서 실행한다.

### `vue_job_is_done`

```c
int32_t vue_job_is_done(vue_job* job);
```

끝났으면 1(성공 · 실패 모두).

### `vue_job_wait`

```c
vue_status vue_job_wait(vue_job* job, int32_t timeout_ms);
```

끝날 때까지 기다린다. `timeout_ms`가 음수면 무한히 기다린다.

### `vue_job_status`

```c
vue_status vue_job_status(vue_job* job);
```

끝난 작업의 결과 코드. 아직이면 `VUE_E_STATE`.

### `vue_job_error`

```c
const char* vue_job_error(vue_job* job);
```

작업의 실패 이유. 비동기에서는 `vue_last_error` 대신 이것을 쓴다.

### `vue_job_stage`

```c
const char* vue_job_stage(vue_job* job);
```

현재 진행 단계 이름.

### `vue_job_take_doc`

```c
vue_status vue_job_take_doc(vue_job* job, vue_doc** out);
```

`vue_open_async`의 결과 문서를 넘겨받는다. 한 번만 가능하며 `vue_close`로 닫아야 한다.

### `vue_job_release`

```c
void vue_job_release(vue_job* job);
```

작업이 끝나기를 기다린 뒤 해제한다. NULL이어도 안전하다. 완료 콜백 안에서는 부르지 않는다.

## 결과 코드

| 값 | 뜻 |
|---|---|
| 0 `VUE_OK` | 성공 |
| 1 `VUE_E_ARG` | 잘못된 인자 |
| 2 `VUE_E_FILE` | 파일을 읽을 수 없음 |
| 3 `VUE_E_FORMAT` | .vue가 아니거나 지원하지 않는 버전 |
| 4 `VUE_E_MEMORY` | 메모리 부족 |
| 5 `VUE_E_STATE` | 호출 순서가 맞지 않음 |
| 6 `VUE_E_UNSUPPORTED` | 지원하지 않음 |
| 7 `VUE_E_LICENSE` | 사용권 없음 |

## 샘플

C++와 C# 샘플 프로젝트가 [samples/vue](../../samples/vue/README.ko.md)에 있습니다. 파일 정보, 해석 형상, 계층과 속성, OBJ 내보내기, 비동기 열기를 다룹니다.

## 예제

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
