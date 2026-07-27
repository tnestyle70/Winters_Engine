Session - 챔피언 다중 기본 공격과 근접·원거리 미니언 attack1/2를 결정적 순환으로 재생
좌표: LoL Client presentation / ClientPublic visual data / generated definition pack
관련: 2026-07-24_BASIC_ATTACK_ALTERNATE_VARIANT_PRESENTATION_PLAN.md

## 1. 예측 vs 실측

- 예측: 기본 BA가 여러 개인 챔피언과 양 팀 근접·원거리 미니언에 한정하면, 새 상태 머신 없이 기존 authoritative action sequence를 표시 선택자로 재사용할 수 있다.
- 실측: 17개 챔피언에서 일반 기본 공격 44개를 독립 에셋 검사로 확정했고, 그중 다중 변형 챔피언은 16개였다. LeeSin은 1개가 아니라 4개이고 Kalista만 일반 기본 BA가 1개였다.
- 실측: 양 팀 근접·원거리 미니언은 모두 2개씩, 총 8개 클립이 존재했다. 공성·슈퍼 미니언과 방향성 dash/transition, passive/ultimate 전용 클립은 이번 범위에서 제외했다.
- 실측: `basicAttackAnimations`를 ClientPublic 정본과 generated/runtime overlay 양쪽에 연결했다. Event playback과 Scene duration lookup이 같은 해석 챔피언 및 같은 selector를 사용하며, stage2 기본 공격은 기존 우선순위를 유지한다.
- 실측: 근접·원거리 미니언은 network action sequence 홀짝으로 `attack`/`attack2`를 고르고, sequence가 없는 로컬 경로는 엔티티별 토글을 사용한다. 기존 Tibbers 교대는 보존했다.
- 실측: 독립 비평에서 Viego 변신 중 Event와 Scene의 시각 챔피언 해석 순서 불일치가 발견되어 구현 전에 계획을 수정했고, 동일 순서로 통일했다. 최종 비평은 P0 0건, P1 0건으로 통과했다.
- 검증:
  - `python -m py_compile ...` 통과.
  - `Test-BasicAttackTimingContract.py --variants-only` 통과: `championClips=44 multiChampions=16 minionClips=8`.
  - definition pack 생성 및 `--check` 통과: `0x32E7048C`, champion 17 / skill 85 / summoner spell 1.
  - Client/Server/manifest definition hash 일치: `0x32E7048C`.
  - Server Debug x64 `/m:1`: 오류 0, 기존 경고 136.
  - Client Debug x64 `/m:1`: 오류 0, 기존 경고 126.
  - 이번 범위 `git diff --check`: 통과. 전체 worktree 검사는 다른 세션의 기존 trailing whitespace 3건 때문에 실패하며 이번 변경에서는 손대지 않았다.
  - 전체 timing 계약은 17개 챔피언 timing 검사를 통과했지만, 기존 비범위 Dragon 매핑 검사 1건 때문에 종료 코드 1이다: `DRAGON ... sru_dragon_flying_attack1`.
- 미실측: 정상 F5 서버·클라이언트에서 실제 화면 캡처와 연속 공격 로그 대조는 이번 세션에서 다시 실행하지 않았다.

## 2. 판결

**수정 반영.** 요청 범위인 다중 일반 BA 챔피언과 양 팀 근접·원거리 미니언 attack1/2의 데이터·선택·재생 길이 경로를 연결했고, 자산 계약·코드젠·Client/Server 빌드까지 통과했다. 단, “눈으로 자연스럽다”는 최종 판정은 정상 F5 런타임 스모크가 남아 있다.

## 3. ⑤ 갱신

- 현재 selector는 `action.sequence - 1`이다. 이 sequence는 BA 전용 카운터가 아니라 전체 action sequence이므로, **기본 공격만 연속될 때** 1→2→…→N 순환이 보장된다. 중간에 스킬·상태 action이 끼면 다음 BA가 건너뛰거나 같은 자세를 다시 고를 수 있다.
- 이 제약을 없애려면 서버 GameSim이 BA 전용 ordinal/variant를 authoritative event에 싣는 별도 계약 변경이 필요하다. 이번 빠른 presentation 범위에서는 새 gameplay truth를 만들지 않았다.
- 최대 4개 고정 배열은 현재 일반 BA 전수 범위에는 충분하다. 이후 5개 이상 또는 폼·조건별 BA를 포함할 때는 데이터 계약을 다시 판단해야 한다.
- 여러 clip을 선택하는 것과 clip 사이 pose continuity/blend를 보장하는 것은 별개다. 이번 변경은 반대 방향·다른 자세의 원본 BA를 실제로 순환시키지만, FBX/animator blending 자체는 수정하지 않았다.
- 런타임 확인 시 `[BasicAttackVariant][Event]`, `[BasicAttackVariant][Scene]`, 미니언 attack trace에서 같은 sequence의 animation 이름과 duration이 일치하는지 먼저 본다. Yasuo/LeeSin 4연타, Irelia 3연타, 양 팀 근접·원거리 2연타를 최소 스모크 표본으로 삼는다.
