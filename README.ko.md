# AEGIS Converter SDK

[English](README.md) | 한국어

XR Solution의 AEGIS 변환기 SDK 함수 문서입니다. 여러 3D CAD · BIM · 플랜트 형식을 변환하거나 프로그램에서 직접 읽을 수 있습니다.

## 구성

| 구성 | 용도 | 함수 |
|---|---|---|
| [변환기 DLL](docs/ko/converters.md) | 파일을 파일로 변환(변환기 25개, 함수는 공통) | 4 |
| [aegisx](docs/ko/aegisx.md) | 15개 형식을 트리와 메시로 읽고 .xrd로 저장 | 29 |
| [vuesdk](docs/ko/vuesdk.md) | `.vue` 전용: 해석 형상, 계층, 속성, 비동기 | 46 |
| [fbx2xrd](docs/ko/fbx2xrd.md) | FBX를 .xrd로 변환 | 4 |

## C++와 C#

위 함수는 모두 C 함수입니다. 두 언어에서 바로 쓸 수 있는 래퍼를 제공합니다.

- [C++ API](docs/ko/cpp.md): 헤더만 포함, C++17
- [C# API](docs/ko/csharp.md): .NET Standard 2.0, .NET 8

## 샘플

- [vuesdk C++ · C# 샘플](samples/vue/README.ko.md): 파일 정보, 해석 형상, 계층과 속성, OBJ 내보내기, 비동기 열기

## 무엇을 쓸까

- 파일을 다른 형식으로 바꾸기만 하면: 변환기 DLL 또는 CLI
- 내 프로그램에서 형상과 속성을 직접 다루려면: aegisx
- `.vue`의 원기둥 · 엘보 같은 해석 형상이 필요하면: vuesdk

## 사용권과 문의

이 저장소에는 문서와 샘플 코드가 있습니다. SDK 파일과 사용권은 XR Solution에 문의하세요.

- 웹사이트: https://www.xrsolution.net

문서에 나오는 제품명과 상표는 각 소유자의 것이며, XR Solution과의 제휴를 뜻하지 않습니다.
