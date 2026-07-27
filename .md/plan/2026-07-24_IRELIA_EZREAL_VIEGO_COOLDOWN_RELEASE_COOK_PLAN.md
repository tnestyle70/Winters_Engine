Session - F4에서 저장한 이렐리아·이즈리얼·비에고 R 쿨다운을 Release 팩으로 cook
좌표: 없음 · 축: C7 권위와 정합성, C8 검증이 병목

## 1. 결정 기록

① 문제·제약: canonical JSON에는 이렐리아 R `[20,20,20]`, 이즈리얼 R `[10,10,10]`, 비에고 R `[20,20,20]`이 저장됐지만 현재 생성물은 저장 전 값이다.
② 순진한 해법의 실패: Release는 Debug hot-load JSON이 아니라 컴파일된 생성 팩을 사용하므로 일반 빌드만 하면 저장값이 반영되지 않는다.
③ 메커니즘: 두 생성기를 순서대로 실행해 Shared/Server 생성물을 갱신한 뒤 Server와 Client Release를 빌드한다.
④ 대조: Runtime overlay 복사는 Debug 전용이므로 Release 반영 경로로 사용하지 않는다.
⑤ 대가: 세 챔피언만 변경하며 다른 14명의 R 값은 기존값을 유지한다. 전 챔피언 통일이 다시 요구되면 이 범위는 불충분하다.

## 2. 반영해야 하는 코드

F4 저장으로 아래 canonical 값은 이미 반영됐으므로 수동으로 다시 편집하지 않는다.

### 2-1. C:/Users/user/Desktop/Winters/Data/Gameplay/ChampionGameData/champions.json

검증 대상:

```json
IRELIA R: [20.0, 20.0, 20.0]
EZREAL R: [10.0, 10.0, 10.0]
VIEGO R: [20.0, 20.0, 20.0]
```

생성 명령으로 아래 산출물을 canonical과 일치시킨다.

- `C:/Users/user/Desktop/Winters/Shared/GameSim/Generated/ChampionGameData.generated.cpp`
- `C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/Gameplay/SkillGameplayDefs.json`
- `C:/Users/user/Desktop/Winters/Server/Private/Data/Generated/LoLGameplayDefinitions.generated.cpp`
- build hash 정합성을 위해 `ChampionGameplayDefs.json`, `DefinitionManifest.json`, Client 생성 C++, parity JSON도 함께 갱신될 수 있다.

예상 생성 코드:

```cpp
skill4.cooldownSecByRank[0] = 20.f; // IRELIA / VIEGO
skill4.cooldownSecByRank[1] = 20.f;
skill4.cooldownSecByRank[2] = 20.f;

skill4.cooldownSecByRank[0] = 10.f; // EZREAL
skill4.cooldownSecByRank[1] = 10.f;
skill4.cooldownSecByRank[2] = 10.f;
```

## 3. 검증

예측:

- canonical, ServerPrivate JSON, Shared 생성 C++, Server 생성 C++에서 세 R 랭크 배열이 각각 `20/10/20`으로 일치한다.
- 두 생성기 `--check`와 F4 balance contract가 통과한다.
- Server/Client Release x64 빌드가 오류 0으로 끝난다.
- Bot AI는 GameCommand 생산자이며 게임플레이 진실을 직접 변경하지 않는다.
- 실제 쿨다운은 아이템 능력 가속/CDR이 있으면 20초 또는 10초보다 짧아질 수 있다.
- 이즈리얼은 Q 적중 시 Q~R의 남은 쿨다운을 감소시키므로 R 시작값은 10초지만 HUD 잔여 시간은 추가로 단축될 수 있다.

검증 명령:

```powershell
python Tools/ChampionData/build_champion_game_data.py
python Tools/LoLData/Build-LoLDefinitionPack.py
python Tools/ChampionData/build_champion_game_data.py --check
python Tools/LoLData/Build-LoLDefinitionPack.py --check
python Tools/LoLData/Test-F4BalanceContracts.py
```

- Server Release x64 빌드
- Client Release x64 빌드

미검증:

- 실제 인게임 HUD 카운트다운과 능력 가속 적용 결과는 Release 플레이 검증으로 남긴다.

## 서브 에이전트 비평

- 비평 주체: `integration_verification_critic` (read-only)
- 판정: PASS, P0=0, P1=0.
- P2 수용: 이즈리얼 Q 적중 쿨다운 환급이 R 잔여 시간도 줄이는 점을 검증 예측에 추가했다.
- P2 수용: LoL Definition Pack 생성기가 build hash 정합성을 위해 추가 생성물도 갱신할 수 있음을 §2에 명시했다.
- 근거: canonical 세 값, 두 생성기의 입력/출력, Release 프로젝트의 생성 C++ 소비, non-Debug hot reload 차단, 챔피언 훅의 base 쿨다운 비덮어쓰기를 실제 코드와 대조했다.
- 잔존 P0/P1: 없음.
