# 홍건보 - CROSSFIRE 프로젝트 기반 경력기술서

- 지원 직무: `[CROSSFIRE] 라이브 개발 클라이언트 담당 (시스템)`
- 포지션 방향: C++ / Windows Client Systems Programmer
- 이메일: `tnestyle702@naver.com`
- GitHub: https://github.com/tnestyle70/Winters_Engine
- 포트폴리오: https://shy-scorpio-3d0.notion.site/39cb8c3c75e280b597c0fd2f7aaacc43

## 요약

C++/Windows 기반의 클라이언트, 네트워크, 게임플레이 흐름을 연결해 온 신입 시스템 프로그래머입니다. 자체 엔진과 4인 멀티플레이 프로젝트에서 서버 권위 구조, 리플레이, 데이터 파이프라인과 개발 도구를 구현했으며, 재현 가능한 계측과 회귀 검증으로 변경의 안전성을 확인하는 개발 방식을 지향합니다.

## CROSSFIRE 직무 연관 역량

- C++ / Windows: C++20 자체 엔진, WinAPI RTS 코어, 세대 핸들 기반 ECS
- DirectX / Client: DirectX 9 팀 엔진, DirectX 11 자체 엔진, HLSL, RHI 경계, ImGui 도구
- TCP / UDP: select 기반 TCP 전용 서버, 20TPS 동기화, UDP IOCP 검증 경로, FlatBuffers 계약
- 라이브 안정성: 리플레이 재현, 계측 프로파일링, 데이터 검증, 빌드 및 스모크 회귀 게이트
- 개발 생산성: JSON 코드 생성과 핫리로드, 밸런스 및 이펙트 튜너, AI 하네스 운영

## Winters Engine | 2026.04 - 진행 중 | 1인 개발

- C++20/DX11 자체 엔진과 서버 권위 MOBA를 개발하며 엔진, 클라이언트, 서버, 로컬 백엔드 전반을 담당했습니다.
- ECS 기반 30Hz GameSim이 이동, 스킬, 전투와 구조물 판정을 확정하고, 클라이언트는 입력, 스냅샷 보간, 애니메이션, FX와 UI를 담당하도록 분리했습니다.
- FlatBuffers 패킷 계약, 17개 챔피언 JSON 검증과 코드 생성, 경기 리플레이, Go/PostgreSQL/Redis 기반 계정, 상점과 MMR 흐름, ImGui 튜너를 구현했습니다.
- 동일한 Release 리플레이를 반복 계측해 중복 애니메이션 Pose 평가를 제거하고 Update median을 0.723ms에서 0.177ms로 75.5% 줄였습니다. DX12는 실험 백엔드로 분리해 제한된 스모크를 검증했습니다.

## Minecraft Dungeons 팀 프로젝트 | 2026.03 - 2026.04 | 4인 팀

- 팀장 겸 서버 담당으로 Git과 브랜치 규칙, 역할과 일정, 통합을 관리하고 에디터, UI, 엔더드래곤 보스 스테이지를 구현했습니다.
- 자체 DX9 엔진 위에 select 기반 비차단 TCP 전용 서버와 20TPS 상태 동기화를 구현하고 공유 패킷 계약으로 클라이언트와 서버의 책임을 고정했습니다.
- ImGui 맵 에디터와 엔더드래곤 레이드를 완성했습니다. 이 경험의 패킷 동기화와 이중 권위 문제를 Winters의 GameCommand, Snapshot/Event 서버 권위 구조로 발전시켰습니다.

<!-- PDF_PAGE_BREAK -->

### StarCraft 모작 | 2025.12 - 2026.01 | 개인

WinAPI/GDI만으로 RTS 게임 루프, 객체 명령, 자원과 생산, UI를 구현했습니다. 128x128 타일의 Octile A*와 corner-cut 방지, UNKNOWN/EXPLORED/VISIBLE 3상태 전장의 안개, command card 분리를 구현하며 Windows 로우레벨 프로그래밍과 객체 수명 관리의 원리를 익혔습니다.

### Liberation | 2022.06 - 2023.06 | 1인 개발

Unreal Engine 5 Blueprint 공포 게임을 1인 기획 및 개발해 Steam에 유료 출시했습니다. 스토어 심사, 빌드 패키징, 가격 설정과 출시 운영까지 제품 생명주기 전체를 완주하며 완성 능력과 사용자 관점 검증의 중요성을 배웠습니다.

### NYPC 게임 봇 설계 | 2026.06 - 2026.07 | 개인

정답이 없는 게임 봇 문제를 반복 가능한 대전 결과로 평가하기 위해 규칙 재현, decision trace, replay와 self-play 평가 파이프라인을 구성했습니다. 특정 패배를 해결한 수정도 다른 국면에서 회귀가 발생하면 승급하지 않는 기준을 운영했고, 공식 대회 성적과 로컬 평가는 구분해 관리했습니다.

## 보유기술

- 언어 및 시스템: C++20, C++14, WinAPI, Windows 시스템 프로그래밍, Python, Go
- 그래픽 및 엔진: DirectX 11/9, HLSL, ECS, RHI, 멀티스레딩, Job System, ImGui, Unreal Engine Blueprint
- 네트워크 및 데이터: TCP/IP, UDP, IOCP, FlatBuffers, JSON, PostgreSQL, Redis, Docker
- 협업 및 검증: Git/GitHub, 브랜치 및 PR 통합, 리플레이 회귀, 계측 프로파일링, 빌드 및 스모크 테스트

## AI 개발 하네스 설계 및 운영

CLAUDE.md와 AGENTS.md에 프로젝트 맥락과 금지 규칙을 기록하고, 계획, 독립 비평, 구현, 빌드, 스모크, 리플레이 검증 순서로 AI 에이전트를 운영합니다. AI는 요구사항 정리와 초안 생성에 활용하되, 결과는 직접 리뷰하고 결정론적 검증 게이트를 통과한 변경만 반영합니다.

## CROSSFIRE에서의 기여 방향

장기간 서비스되는 온라인 게임에서는 기능 추가와 함께 기존 동작을 보존하고 문제를 빠르게 재현하는 능력이 중요하다고 생각합니다. C++/Windows/DX/네트워크 기반, 서버 권위 구조, 리플레이와 개발 도구 경험을 바탕으로 클라이언트 시스템의 안정성, 호환성과 검증 속도를 높이는 개발자로 기여하겠습니다.

## 링크

- Portfolio: https://shy-scorpio-3d0.notion.site/39cb8c3c75e280b597c0fd2f7aaacc43
- GitHub: https://github.com/tnestyle70/Winters_Engine
- Steam: https://store.steampowered.com/app/2014540/Liberation/
