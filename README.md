# WinAPI 2D 게임 엔진 + Katana Zero 모작 (C++)

상용 엔진 없이 **C++과 WinAPI만으로 만든 2D 게임 엔진**과, 그 엔진 위에 만든 *Katana Zero* 모작 클라이언트입니다.

![플레이 화면](media/play.gif)

## 진행 과정

| 단계 | 기간 | 내용 |
|---|---|---|
| 1. 강의 | 2026.02 – 03 | 어소트락의 Win32 API 무료 강의(YouTube)를 따라 게임 루프, 씬, 충돌, 애니메이션, FSM 등 기본 프레임워크 구현 ([`course-end`](../../tree/course-end) 태그 시점) |
| 2. 직접 확장 | 2026.04 – 05 | 강의 프레임워크를 엔진과 게임으로 분리하고, 타일맵 에디터와 씬 저장 시스템을 새로 설계해 그 위에 Katana Zero 모작 |

## 직접 설계·구현한 것 (2단계)

- **엔진 / 클라이언트 분리:** `Engine` 모듈은 `KatanaZeroCopy`(클라이언트)의 존재를 모르는 단방향 의존 구조. 클라이언트는 엔진의 컴포넌트와 API만으로 게임을 조립
- **컴포넌트 기반 구조(CBA)로 전면 리팩토링:** 깊은 상속 구조를 컴포넌트 조립형으로 바꾸고, UI를 게임 오브젝트에서 분리
- **타일맵 에디터 (Tool 씬):** 외부 타일셋 이미지를 불러와 화면 한쪽에 팔레트로 띄우고, 격자 위에 타일을 직접 칠해 맵으로 저장. 그리기·지우기·스포이드·충돌 속성(IsSolid) 지정, 기존 타일맵을 유지한 채 크기 늘리기
- **씬 저장 시스템:** 타일맵과 배치한 오브젝트를 프리팹 기반으로 `.scene` 파일에 직렬화. 불러올 때는 팩토리 패턴으로 컴포넌트와 스크립트를 타입별로 생성해 조립
- **Katana Zero 모작:** 에디터로 만든 Stage 1 맵, 플레이어 7개 상태 FSM(대기·대기→달리기·달리기·달리기→대기·점프·착지·구르기)과 애니메이션, 타일 충돌

## 구조

```
Engine/          엔진 (게임 루프, 씬, 컴포넌트, 충돌·물리, 렌더, 리소스, 프리팹, 타일맵, 에디터)
  CCore                  게임 루프
  CComponent, CScript    컴포넌트와 사용자 스크립트
  CPrefab, CPrefabMgr    프리팹
  CEngineFactory         저장된 데이터로부터 컴포넌트 생성
  CTileMap, CPalleteUI   타일맵, 타일셋 팔레트
KatanaZeroCopy/  게임 (씬, 플레이어 상태, 몬스터)
  CScene_Tool            타일맵 에디터 (그리기·지우기·스포이드, .scene 저장)
  CClientFactory         게임 쪽 스크립트 생성
  CPlayer*State          플레이어 FSM
  CScene_Stage1          스테이지
```

## 실행

Visual Studio에서 `AKWin32API.sln`을 열고 `KatanaZeroCopy`를 시작 프로젝트로 빌드합니다. (Windows 전용)
