# vuesdk 샘플

[처음으로](../../README.ko.md) · [English](README.md)

같은 샘플 다섯 개를 C++와 C#으로 만들었습니다. 두 언어의 출력 결과가 같고, OBJ 파일도 똑같이 나옵니다.

| 명령 | 내용 | C++ | C# |
|---|---|---|---|
| `info` | 사용권 확인, 파일 열기, 요약 정보 읽기 | [01_info.cpp](cpp/01_info.cpp) | [01_Info.cs](csharp/01_Info.cs) |
| `solids` | 메시 없이 배관 길이와 지름 읽기 | [02_solids.cpp](cpp/02_solids.cpp) | [02_Solids.cs](csharp/02_Solids.cs) |
| `tree` | 계층과 속성 읽기 | [03_tree.cpp](cpp/03_tree.cpp) | [03_Tree.cs](csharp/03_Tree.cs) |
| `obj` | 메시를 만들어 색과 함께 OBJ로 내보내기 | [04_export_obj.cpp](cpp/04_export_obj.cpp) | [04_ExportObj.cs](csharp/04_ExportObj.cs) |
| `async` | 작업 스레드에서 파일 열기 | [05_async.cpp](cpp/05_async.cpp) | [05_OpenAsync.cs](csharp/05_OpenAsync.cs) |

## SDK 폴더 준비

SDK와 라이선스 파일은 이 저장소에 없습니다. 받은 파일을 아래처럼 놓으세요.

```
C:\AEGIS\vuesdk\
  include\vuesdk\vuesdk.h, vuesdk.hpp
  lib\vuesdk.lib
  bin\vuesdk.dll, xrdlicense.dll, aegis.lic, Xrs.VueSdk.dll
```

## C++

CMake 3.16 이상과 C++17 컴파일러가 필요합니다.

```
cd samples/vue/cpp
cmake -B build -DVUESDK_DIR=C:/AEGIS/vuesdk
cmake --build build --config Release
build\Release\vuesample.exe info plant.vue
```

## C#

.NET 8 SDK가 필요합니다.

```
cd samples/vue/csharp
dotnet build -c Release -p:VueSdkDir=C:\AEGIS\vuesdk
bin\Release\net8.0\VueSample.exe info plant.vue
```

## 참고

- `tree`는 `plant.vue` 옆에 속성 파일(`plant.xml` 또는 `plant.mdb2`)이 있어야 합니다. `.mdb2`는 Windows에서만 읽습니다.
- `obj`는 `<출력>.obj`와 `<출력>.mtl`을 미터 단위, Z-up으로 씁니다. 모델이 크면 파일도 큽니다.
- 모델 전체를 메모리에 올리므로 큰 모델은 메모리가 많이 필요합니다.
