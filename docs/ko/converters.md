# 변환기 DLL

[처음으로](../../README.ko.md) · [English](../en/converters.md)

변환기는 형식마다 DLL 하나입니다. 모든 DLL이 `AegisConv.h`의 같은 함수 4개를 내보내며, 같은 이름의 CLI 실행 파일도 있습니다.

## 공통 함수

### `AegisConv_ApiVersion`

```c
int32_t AegisConv_ApiVersion(void);
```

API 버전을 돌려준다. 현재 1이며 `AEGISCONV_API_VERSION`과 같아야 한다.

### `AegisConv_Name`

```c
const char* AegisConv_Name(void);
```

변환기 이름(DLL 파일 이름, 예: `jt2xrd`)을 돌려준다.

### `AegisConv_Run`

```c
int32_t AegisConv_Run(int32_t argc, const char* const* argv_utf8, aegisconv_sink sink, void* user);
```

변환을 한 번 실행하고 끝날 때까지 돌아오지 않는다. 인자는 CLI와 같고 출력은 `sink`로 한 줄씩 온다. 반환값은 아래 결과 코드다.

### `AegisConv_Cancel`

```c
void AegisConv_Cancel(void);
```

진행 중인 변환을 멈춘다. 다른 스레드에서 부르며, 변환기가 다음 줄을 출력할 때 멈춘다.

## 출력 콜백

```c
typedef int (*aegisconv_sink)(void* user, int stream, const char* utf8, int32_t len);
```

`stream`은 1이 표준 출력, 2가 오류입니다. 0이 아닌 값을 돌려주면 변환이 취소됩니다. 어느 스레드에서든 불릴 수 있습니다.

`--machine`을 주면 프로그램이 읽기 쉬운 줄이 옵니다.

| 줄 | 뜻 |
|---|---|
| `@P 0.420` | 진행률(0~1) |
| `@R key=value` | 결과 값 |
| `@R end` | 출력 끝 |

다음 변환기는 `--machine`을 지원하지 않으며, 주면 결과 코드 2를 돌려줍니다: `glb2xrd` `xrd2glb` `xrd2jt` `xrd2nwd` `xrd2u3d`

## 결과 코드

| 값 | 뜻 |
|---|---|
| 0 `AEGISCONV_OK` | 성공 |
| 1 `AEGISCONV_FAILED` | 변환 실패 |
| 2 `AEGISCONV_USAGE` | 인자 오류 또는 입력 없음 |
| 3 `AEGISCONV_BAD_BUILD` | 빌드 구성 오류 |
| 4 `AEGISCONV_LICENSE` | 사용권 거부 또는 평가판 한도 |
| 6 `AEGISCONV_CANCELLED` | 취소됨 |
| 7 `AEGISCONV_CRASHED` | 내부 오류. 호출한 프로세스를 다시 시작하는 것이 좋다 |

## 사용할 때 주의할 점

- 모든 문자열과 경로는 UTF-8입니다.
- DLL 하나는 한 번에 변환 하나만 실행합니다. 서로 다른 DLL은 동시에 실행할 수 있습니다.
- UI 스레드에서 부르지 말고, 스택이 16 MB 이상인 작업 스레드에서 부르는 것이 좋습니다.
- 함수 이름이 모두 같으므로, 한 프로그램에서 여러 형식을 쓰려면 `LoadLibraryExW`와 `GetProcAddress`로 DLL마다 따로 불러옵니다.
- Windows 10 1803 이상이 필요합니다.

## 예제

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

## 지원 변환기

| 변환기 | 입력 | 출력 |
|---|---|---|
| [`3dm2xrd`](#3dm2xrd) | Rhino `.3dm` | `.xrd` |
| [`acis2xrd`](#acis2xrd) | ACIS `.sat` `.sab` | `.xrd`, `.sat` |
| [`catia2xrd`](#catia2xrd) | CATIA V5 `.CATPart` `.CATProduct` `.cgr`, `.3dxml` | `.xrd` |
| [`creo2xrd`](#creo2xrd) | PTC Creo · Pro/ENGINEER `.prt` `.asm` | `.xrd` |
| [`dgn2xrd`](#dgn2xrd) | MicroStation `.dgn`, PDS FrameWorks `.prp` | `.xrd` |
| [`glb2xrd`](#glb2xrd) | glTF 2.0 `.glb` | `.xrd` |
| [`dwg2xrd`](#dwg2xrd) | AutoCAD `.dwg` | `.xrd`, `.xrddrawing` |
| [`igs2xrd`](#igs2xrd) | IGES `.igs` `.iges` | `.xrd` |
| [`jt2xrd`](#jt2xrd) | Siemens JT 8.x · 9.x · 10.x `.jt` | `.xrd` |
| [`max2xrd`](#max2xrd) | 3ds Max `.max` | `.xrd` |
| [`nwd2xrd`](#nwd2xrd) | Navisworks `.nwd` `.nwc` | `.xrd` |
| [`nx2xrd`](#nx2xrd) | Siemens NX `.prt` | `.xrd` |
| [`parasolid2xrd`](#parasolid2xrd) | Parasolid `.x_t` `.x_b` `.xmt_txt` `.xmt_bin` | `.xrd` |
| [`prc2xrd`](#prc2xrd) | PRC `.prc`, 3D PDF `.pdf` (PRC) | `.xrd` |
| [`rvt2xrd`](#rvt2xrd) | Autodesk Revit `.rvt` | `.xrd` |
| [`solidworks2xrd`](#solidworks2xrd) | SolidWorks `.SLDPRT` `.SLDASM` | `.xrd` |
| [`stp2xrd`](#stp2xrd) | STEP `.stp` `.step` `.stpz` | `.xrd` |
| [`u3d2xrd`](#u3d2xrd) | U3D `.u3d`, 3D PDF `.pdf` (U3D) | `.xrd` |
| [`vrml2xrd`](#vrml2xrd) | VRML · X3D `.wrl` `.vrml` `.wrz` `.x3dv` `.x3d` `.x3dz` | `.xrd` |
| [`xrd2glb`](#xrd2glb) | XRD `.xrd` | `.glb` |
| [`xrd2jt`](#xrd2jt) | XRD `.xrd` | `.jt` |
| [`xrd2nwd`](#xrd2nwd) | XRD `.xrd` | `.nwd` |
| [`xrd2sat`](#xrd2sat) | XRD `.xrd` | `.sat` |
| [`xrd2u3d`](#xrd2u3d) | XRD `.xrd` | `.u3d` |
| [`catia2step`](#catia2step) | CATIA V5 `.CATPart` | .stp (AP214) |

## 공통 옵션

변환기에 따라 지원하지 않는 옵션이 있습니다. 전체 옵션은 `<변환기> --help`로 확인하세요.

| 옵션 | 설명 |
|---|---|
| `--format <7..13>` | 출력 .xrd 버전(기본 12, `acis2xrd`는 7~12) |
| `--lod <off\|light\|balanced\|quality>` | LOD 프리셋 |
| `--no-inst` | 형상 인스턴싱 끄기 |
| `--no-props` | 속성을 넣지 않음 |
| `--no-color` | 색을 넣지 않음 |
| `--yup` | Y-up으로 출력 |
| `--machine` | 프로그램용 출력 |
| `--licinfo` | 사용권 진단 |

## 변환기별 주요 옵션

### 3dm2xrd

| 옵션 | 설명 |
|---|---|
| `--tol <mm>` | 선형 공차 |
| `--ang <deg>` | 각도 공차(기본 20) |
| `--unit <mm\|cm\|m\|in\|ft>` | 파일 숫자의 실제 단위 |
| `--all` | 숨긴 객체와 꺼진 레이어도 포함 |
| `--curves` | 곡선 객체를 선분으로 포함 |
| `--no-blocks` | 블록 인스턴스를 펼치지 않음 |

### acis2xrd

| 옵션 | 설명 |
|---|---|
| `--chord <mm>` | 곡선 현 오차(기본 2) |
| `--unit-mm <auto\|n>` | 모형 1 단위의 mm 값 |
| `--backfaces <auto\|on\|off>` | 양면 면의 뒷면 삼각형 |
| `--to sat` | .xrd 대신 SAT 7.0으로 출력 |
| `--no-xbrp` | 정밀 형상 데이터를 넣지 않음 |
| `--no-edges` | 면 경계선을 넣지 않음 |
| `--dry-run` | 쓰지 않고 개수만 확인 |

### catia2xrd

| 옵션 | 설명 |
|---|---|
| `--geom <auto\|brep\|cgr>` | 형상 원천(기본 auto) |
| `--refine <off\|low\|mid\|high>` | 삼각화 정밀도(기본 mid) |
| `--search <폴더>` | 참조 파일을 찾을 폴더(여러 번 가능) |
| `--no-spec` | 사양 트리를 넣지 않음 |
| `--no-edges` | 면 경계선을 넣지 않음 |
| `--no-pmi` | 3D 주석 표시를 넣지 않음 |

### creo2xrd

| 옵션 | 설명 |
|---|---|
| `--chord <mm>` | 현 오차(기본 0.05) |
| `--ref-surfaces` | 솔리드가 아닌 곡면도 포함 |
| `--no-edges` | 모서리 선을 넣지 않음 |
| `--no-pmi` | PMI를 넣지 않음 |

### dgn2xrd

| 옵션 | 설명 |
|---|---|
| `--drv <파일>` | PDS 라벨 파일(기본: 같은 이름 .drv) |
| `--mat <파일>` | 재질 지정 파일(기본: 같은 이름 .mat) |
| `--tol <mm>` | 원 · 호 현 오차(기본 0.5) |
| `--lines` | 선 · 열린 호를 선분으로 포함 |
| `--uor-per-m <n>` | 미터당 UOR을 직접 지정 |
| `--keep-colors` | DGN 원래 색 유지 |

### glb2xrd

| 옵션 | 설명 |
|---|---|
| `--assume-yup` | 표시가 없는 파일을 Y-up으로 간주 |
| `--format <7..13>` | 출력 .xrd 버전 |
| `--tree [N]` | 노드 트리만 출력(검사용) |

### dwg2xrd

출력 형식은 내용에 따라 정해집니다. 평면 도면은 2D 도면 형식인 `.xrddrawing`, 입체가 있으면 `.xrd`로 저장하며 출력 파일의 확장자도 그에 맞게 바뀝니다. `--machine`을 쓰면 `@R kind`(2D 또는 3D)와 `@R out`(실제 출력 경로)으로 알려 줍니다.

| 옵션 | 설명 |
|---|---|
| `--mode <auto\|2d\|3d>` | 2D · 3D 판정을 직접 지정(기본 auto) |
| `--unit <mm>` | 3D: 도면 1 단위의 mm 값 |
| `--tol <mm>` | 3D: 솔리드 곡면의 현 오차 |
| `--no-lines` | 3D: 선을 빼고 면만 출력 |

### igs2xrd

| 옵션 | 설명 |
|---|---|
| `--unit <mm\|cm\|m\|in\|ft>` | 파일 숫자의 실제 단위 |
| `--tol <mm>` | 선형 공차 |
| `--ang <deg>` | 각도 공차(기본 20) |
| `--mirror-y [y0]` | XZ 평면 대칭 복제(반폭 선도용) |
| `--tree-by-level` | 레벨별로 트리 구성 |
| `--no-curves` | 독립 곡선을 넣지 않음 |

### jt2xrd

| 옵션 | 설명 |
|---|---|
| `--jtlod <n>` | JT LOD 단계(0 = 가장 자세함) |
| `--no-pmi` | PMI를 넣지 않음 |

### max2xrd

| 옵션 | 설명 |
|---|---|
| `--unit <mm\|cm\|m\|in\|ft\|n>` | 장면 단위(기본 cm) |
| `--tex-dir <폴더>` | 텍스처를 찾을 폴더(여러 번 가능) |
| `--tex-max <px>` | 텍스처 한 변 상한(기본 4096) |
| `--no-tex` | 텍스처를 넣지 않음 |
| `--no-ts` | TurboSmooth 세분을 하지 않음 |

### nwd2xrd

| 옵션 | 설명 |
|---|---|
| `--map-mb <N>` | N MB가 넘는 스트림은 임시 파일 사용(기본 512) |
| `--temp-dir <폴더>` | 임시 파일 위치 |
| `--tiny-tri <mm2>` | 이보다 작은 삼각형 제거(기본 1) |
| `--no-pipe-inst` | 배관 원통을 삼각형으로 출력 |
| `--no-lines` | 선을 넣지 않음 |

### nx2xrd

| 옵션 | 설명 |
|---|---|
| `--brep` | B-rep 면을 삼각화해 사용 |
| `--brep-tol <mm>` | B-rep 현 오차(기본 0.05) |
| `--lightweight` | 경량 형상을 우선 사용 |
| `--no-pmi` | PMI를 넣지 않음 |

### parasolid2xrd

| 옵션 | 설명 |
|---|---|
| `--tol <mm>` | 현 오차(기본: 모델 크기 비례) |
| `--angle <deg>` | 원호 한 마디의 최대 각(기본 20) |
| `--no-wires` | 와이어를 넣지 않음 |
| `--no-normals` | 노멀을 넣지 않음 |

### prc2xrd

| 옵션 | 설명 |
|---|---|
| `--extract <폴더>` | PDF 안의 PRC만 꺼내 저장 |
| `--no-edges` | 모서리 선을 넣지 않음 |
| `--no-wires` | 와이어를 넣지 않음 |
| `--no-pmi` | PMI를 넣지 않음 |

### rvt2xrd

| 옵션 | 설명 |
|---|---|
| `--detail <1\|2\|3>` | 상세 수준(기본 3 = 정밀) |
| `--chord <mm>` | 곡면 현 오차 하한(기본 3) |
| `--max-angle <deg>` | 곡면 최대 분할각(기본 22.5) |
| `--lang <en\|ko>` | 카테고리 이름 언어(기본 ko) |
| `--imports` | 가져온 CAD도 포함 |
| `--no-datums` | 레벨 · 그리드 선을 넣지 않음 |

### solidworks2xrd

| 옵션 | 설명 |
|---|---|
| `--brep` | B-rep 면을 삼각화해 사용 |
| `--brep-tol <mm>` | B-rep 현 오차(기본 0.05) |
| `--no-edges` | 모서리 선을 넣지 않음 |
| `--no-pmi` | PMI를 넣지 않음 |

### stp2xrd

| 옵션 | 설명 |
|---|---|
| `--tol <mm>` | 선형 공차(기본: 모델 크기 비례) |
| `--ang <deg>` | 각도 공차(기본 20) |
| `--tree-from-name` | 부재 이름을 쪼개 계층 생성 |
| `--threads <n>` | 스레드 수(기본 = 코어 수) |
| `--no-pmi` | PMI를 넣지 않음 |
| `--no-props` | 검증 속성을 읽지 않음 |

### u3d2xrd

| 옵션 | 설명 |
|---|---|
| `--unit <m\|cm\|mm\|in\|ft\|n>` | 파일 단위 |
| `--y-up` | Y-up 파일을 Z-up으로 회전 |
| `--hidden` | 숨긴 모델도 포함 |
| `--no-lines` | 선을 넣지 않음 |

### vrml2xrd

| 옵션 | 설명 |
|---|---|
| `--unit <m\|cm\|mm\|in\|ft\|n>` | 파일 단위(기본 m) |
| `--keep-axes` | 축을 바꾸지 않음(이미 Z-up인 파일) |
| `--segments <n>` | 구 · 원기둥 · 원뿔 둘레 분할(기본 24) |
| `--no-inline` | Inline 파일을 읽지 않음 |

### xrd2glb

| 옵션 | 설명 |
|---|---|
| `--yup` | Y-up으로 출력 |
| `--no-normals` | 노멀을 넣지 않음 |
| `--no-lines` | 선을 넣지 않음 |
| `--no-extras` | ID · 속성을 넣지 않음 |
| `--root <이름>` | 루트 노드 이름 |

### xrd2jt

| 옵션 | 설명 |
|---|---|
| `--crease <deg>` | 노멀을 평균할 최대 각(기본 40) |
| `--no-pmi` | PMI를 넣지 않음 |
| `--no-props` | 속성을 넣지 않음 |
| `--root <이름>` | 루트 노드 이름 |
| `--verify` | 쓴 파일을 다시 읽어 대조 |

### xrd2nwd

| 옵션 | 설명 |
|---|---|
| `--crease <deg>` | 노멀 꺾임각(기본 47) |
| `--no-props` | 속성을 넣지 않음 |
| `--verify` | 쓴 파일을 다시 읽어 대조 |

### xrd2sat

| 옵션 | 설명 |
|---|---|
| `--weld <mm>` | 꼭짓점 용접 간격(기본 0.001) |
| `--names` | 바디 이름 포함 |
| `--no-merge` | 같은 평면 삼각형을 합치지 않음 |

### xrd2u3d

| 옵션 | 설명 |
|---|---|
| `--no-lines` | 선을 넣지 않음 |
| `--no-props` | 속성을 넣지 않음 |
| `--root <이름>` | 루트 노드 이름 |
| `--verify` | 쓴 파일을 다시 읽어 대조 |

### catia2step

| 옵션 | 설명 |
|---|---|
| `--props` | 넓이와 부피 출력 |
| `--no-params` | 매개변수를 STEP 속성으로 넣지 않음 |
