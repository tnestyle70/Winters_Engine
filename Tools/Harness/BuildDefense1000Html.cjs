#!/usr/bin/env node

const fs = require('fs');
const path = require('path');
const crypto = require('crypto');

function loadMarked() {
  const candidates = [
    'marked',
    path.join(
      process.env.USERPROFILE || '',
      '.cache',
      'codex-runtimes',
      'codex-primary-runtime',
      'dependencies',
      'node',
      'node_modules',
      'marked',
    ),
  ];

  for (const candidate of candidates) {
    try {
      return require(candidate);
    } catch (error) {
      if (error.code !== 'MODULE_NOT_FOUND') {
        throw error;
      }
    }
  }

  throw new Error(
    'marked를 찾을 수 없습니다. 저장소 또는 Codex bundled runtime의 node_modules를 확인하세요.',
  );
}

const { Marked } = loadMarked();

const ROOT = path.resolve(__dirname, '..', '..');
const OUTPUT_DIR = path.join(ROOT, '.md', '이력서', 'html');
const OUTPUT_FILE = path.join(
  OUTPUT_DIR,
  '2026-07-23_기본기_면접_완전방어_출력포털.html',
);
const REPORT_FILE = path.join(
  OUTPUT_DIR,
  '2026-07-23_기본기_면접_완전방어_HTML_BUILD_REPORT.json',
);

const documents = [
  {
    id: 'index',
    group: 'START · 운영',
    label: 'INDEX',
    title: '완전 방어 1000 인덱스',
    source: '.md/interview/defense-1000/00_INDEX.md',
    kind: 'markdown',
    note: '문서 지도 · 사용 순서 · 합격 판정',
  },
  {
    id: 'completion',
    group: 'START · 운영',
    label: 'FLOW',
    title: '기본기에서 면접 답변까지',
    source: '.md/interview/defense-1000/04_FOUNDATION_TO_INTERVIEW_COMPLETION.md',
    kind: 'markdown',
    note: '기본기 → 재구현 → 프로젝트 전이 → 구두 방어',
  },
  {
    id: 'first-200',
    group: 'DEFENSE · 질문',
    label: 'P0',
    title: '1차 방어 P0 200문항',
    source: '.md/interview/defense-1000/03_FIRST_200.md',
    kind: 'markdown',
    note: '지원·면접 전에 먼저 닫는 핵심 200문항',
  },
  {
    id: 'question-bank',
    group: 'DEFENSE · 질문',
    label: '1000',
    title: '완전 방어 1000문항',
    source: '.md/interview/defense-1000/01_QUESTION_BANK_1000.md',
    kind: 'markdown',
    note: '25개 도메인 · 250개 주제 · 4축 질문',
  },
  {
    id: 'defense-ledger',
    group: 'DEFENSE · 기록',
    label: '250',
    title: '250주제 방어 원장',
    source: '.md/interview/defense-1000/02_DEFENSE_LEDGER.csv',
    kind: 'defense-ledger',
    note: '구두·재구현·48시간 재시험 점수 기록',
  },
  {
    id: 'foundation-ledger',
    group: 'FOUNDATION · 기본기',
    label: '598',
    title: '기본기 598문항 원장',
    source: '.md/interview/defense-1000/05_FOUNDATION_598_LEDGER.csv',
    kind: 'foundation-ledger',
    note: 'C++·OS·네트워크·자료구조·그래픽스 기본기',
  },
  {
    id: 'labs',
    group: 'FOUNDATION · 실전',
    label: 'LAB',
    title: 'AI-OFF 재구현 40 Labs',
    source: '.md/interview/defense-1000/07_BUILD_FROM_SCRATCH_40_LABS.csv',
    kind: 'labs',
    note: '직접 구현 · 실패 케이스 · 테스트 · 대안 비교',
  },
  {
    id: 'review-log',
    group: 'REVIEW · 협업',
    label: 'REVIEW',
    title: '코드 리뷰·면접 신호 로그',
    source: '.md/interview/defense-1000/06_CODE_REVIEW_AND_INTERVIEW_SIGNAL_LOG.csv',
    kind: 'review-log',
    note: 'STAR · 트레이드오프 · 피드백 수용 · 팀 동료 신호',
  },
];

function sha256(value) {
  return crypto.createHash('sha256').update(value).digest('hex');
}

function escapeHtml(value) {
  return String(value ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#039;');
}

function normalizeNewlines(value) {
  return value.replace(/\r\n/g, '\n');
}

function parseCsv(text) {
  const rows = [];
  let row = [];
  let field = '';
  let quoted = false;

  for (let index = 0; index < text.length; index += 1) {
    const char = text[index];
    const next = text[index + 1];

    if (quoted) {
      if (char === '"' && next === '"') {
        field += '"';
        index += 1;
      } else if (char === '"') {
        quoted = false;
      } else {
        field += char;
      }
      continue;
    }

    if (char === '"') {
      quoted = true;
    } else if (char === ',') {
      row.push(field);
      field = '';
    } else if (char === '\n') {
      row.push(field);
      rows.push(row);
      row = [];
      field = '';
    } else if (char !== '\r') {
      field += char;
    }
  }

  if (field.length > 0 || row.length > 0) {
    row.push(field);
    rows.push(row);
  }

  const header = rows.shift() ?? [];
  return rows
    .filter((values) => values.some((value) => value.length > 0))
    .map((values) => Object.fromEntries(
      header.map((key, index) => [key, values[index] ?? '']),
    ));
}

function sourceLink(source) {
  const relative = path.relative(
    OUTPUT_DIR,
    path.join(ROOT, source),
  ).replaceAll(path.sep, '/');
  return encodeURI(relative);
}

function field(label, value, className = '') {
  if (!value) {
    return '';
  }
  return `<div class="field ${className}">
    <span>${escapeHtml(label)}</span>
    <strong>${escapeHtml(value)}</strong>
  </div>`;
}

function statusPill(status) {
  return `<span class="status">${escapeHtml(status || 'PENDING')}</span>`;
}

function blankScore(label) {
  return `<span class="score"><b>${escapeHtml(label)}</b><i> / 4</i></span>`;
}

function renderDefenseLedger(rows) {
  return `<div class="ledger-intro">
    <p><b>합격선:</b> 정의·동작·재구현·Winters 전이·한계·트레이드오프·대안·90초 답변을 각각 직접 검증합니다.</p>
    <p><b>기록법:</b> 빈 칸에는 0~4점을 적고, AI-OFF·48시간·7일 재시험을 통과한 뒤 MASTERED로 바꿉니다.</p>
  </div>
  <div class="card-grid defense-grid">
    ${rows.map((row) => `<section class="record-card search-unit">
      <header>
        <div>
          <span class="eyebrow">${escapeHtml(row.topic_id)} · ${escapeHtml(row.priority)}</span>
          <h3>${escapeHtml(row.topic)}</h3>
        </div>
        ${statusPill(row.status_PENDING_RETRY_PASSED_MASTERED)}
      </header>
      <div class="record-meta">
        ${field('DOMAIN', row.domain)}
        ${field('QUESTIONS', `${row.q_start}–${row.q_end}`)}
      </div>
      ${field('BOUNDARY', row.boundary, 'wide')}
      ${field('ANCHORS', row.anchors, 'wide mono')}
      <div class="score-grid">
        ${blankScore('정의')}
        ${blankScore('동작')}
        ${blankScore('화이트보드')}
        ${blankScore('재구현')}
        ${blankScore('Winters 전이')}
        ${blankScore('타 설계 흡수')}
        ${blankScore('한계')}
        ${blankScore('트레이드오프')}
        ${blankScore('대안 2개')}
        ${blankScore('90초 답변')}
        ${blankScore('꼬리질문 3개')}
        ${blankScore('경계 정확성')}
      </div>
      <div class="paper-lines">
        <span>AI-OFF / 코드 60초 탐색 / 48H / 7D</span>
      </div>
    </section>`).join('\n')}
  </div>`;
}

function renderFoundationLedger(rows) {
  return `<div class="ledger-intro">
    <p><b>목표:</b> 암기 여부가 아니라 설명·유도·최소 구현·프로젝트 연결·대안 비교가 가능한지 확인합니다.</p>
  </div>
  <div class="card-grid compact-grid">
    ${rows.map((row) => `<section class="record-card compact search-unit">
      <header>
        <div>
          <span class="eyebrow">${escapeHtml(row.foundation_id)} · ${escapeHtml(row.source_id)}</span>
          <h3>${escapeHtml(row.question)}</h3>
        </div>
        ${statusPill(row.status_PENDING_RETRY_PASSED_MASTERED)}
      </header>
      <div class="record-meta">
        ${field('DOMAIN', row.domain)}
        ${field('SOURCE LINE', row.source_line)}
      </div>
      ${field('SOURCE', row.source, 'wide mono')}
      <div class="check-grid">
        ${[
          '60초 정의', '노트 없이 동작', '화이트보드·유도', '최소 코드·문제',
          'Winters 연결', '타 설계 설명', '한계', '트레이드오프',
          '대안 2개', '90초 답변', '꼬리질문 3개', '불확실성 경계',
          '48H', '7D',
        ].map((label) => `<span>□ ${label}</span>`).join('')}
      </div>
    </section>`).join('\n')}
  </div>`;
}

function renderLabs(rows) {
  return `<div class="ledger-intro">
    <p><b>규칙:</b> AI 없이 빈 프로젝트에서 시작하고, 성공 경로뿐 아니라 실패 케이스·불변식·대안 두 개까지 설명합니다.</p>
  </div>
  <div class="card-grid lab-grid">
    ${rows.map((row) => `<section class="record-card search-unit">
      <header>
        <div>
          <span class="eyebrow">${escapeHtml(row.lab_id)} · ${escapeHtml(row.area)} · ${escapeHtml(row.timebox_min)} MIN</span>
          <h3>${escapeHtml(row.title)}</h3>
        </div>
        ${statusPill(row.status_PENDING_RETRY_PASSED_MASTERED)}
      </header>
      ${field('PROVE', row.principle_to_prove, 'wide')}
      ${field('LIMIT CASE', row.required_limit_case, 'wide')}
      ${field('TRADE-OFF', row.required_tradeoff, 'wide')}
      ${field('ALTERNATIVES', row.alternatives_two, 'wide')}
      ${field('OUTPUT', row.required_output, 'wide')}
      ${field('TESTS', row.required_tests, 'wide')}
      ${field('SOURCE', row.source_anchor, 'wide mono')}
      <div class="paper-lines"><span>FIRST / 48H / 7D / NOTES</span></div>
    </section>`).join('\n')}
  </div>`;
}

function renderReviewLog(rows) {
  const labels = [
    ['상황', 'STAR_situation'],
    ['과제', 'STAR_task'],
    ['행동', 'STAR_action'],
    ['결과', 'STAR_result'],
    ['트레이드오프·경계', 'tradeoff_and_boundary'],
    ['왜 질문에 답했는가', 'why_question_answered'],
    ['Owner·불변식', 'owner_and_invariant_explained'],
    ['실패 케이스', 'failure_case_explained'],
    ['대안 두 개', 'alternatives_two_explained'],
    ['수용한 피드백', 'accepted_feedback'],
    ['거절한 피드백·이유', 'rejected_feedback_and_reason'],
    ['적용한 변경', 'change_applied'],
    ['검증', 'test_or_verification'],
    ['커뮤니케이션 회고', 'communication_reflection'],
  ];

  return `<div class="ledger-intro">
    <p><b>면접의 본질:</b> 코드 자체와 함께 문제를 설명하고, 근거로 피드백을 판단하며, 함께 일할 신호를 남깁니다.</p>
  </div>
  <div class="review-stack">
    ${rows.map((row) => `<section class="review-sheet search-unit">
      <header>
        <div>
          <span class="eyebrow">${escapeHtml(row.review_id)}</span>
          <h3>코드 리뷰·모의면접 기록</h3>
        </div>
        ${statusPill(row.status_PENDING_RETRY_PASSED)}
      </header>
      <div class="review-topline">
        <span>DATE __________________</span>
        <span>KIND __________________</span>
        <span>REVIEWER __________________</span>
      </div>
      ${labels.map(([label, key]) => `<div class="write-row">
        <b>${escapeHtml(label)}</b>
        <span>${escapeHtml(row[key])}</span>
      </div>`).join('\n')}
      <div class="signal-score">TEAMMATE SIGNAL&nbsp;&nbsp; 0 · 1 · 2 · 3 · 4</div>
    </section>`).join('\n')}
  </div>`;
}

const marked = new Marked({
  gfm: true,
  breaks: false,
});

const loaded = documents.map((document) => {
  const absolute = path.join(ROOT, document.source);
  const raw = normalizeNewlines(fs.readFileSync(absolute, 'utf8'));
  const rows = document.kind === 'markdown' ? null : parseCsv(raw);
  let body;

  if (document.kind === 'markdown') {
    body = `<div class="markdown-body">${marked.parse(raw)}</div>`;
  } else if (document.kind === 'defense-ledger') {
    body = renderDefenseLedger(rows);
  } else if (document.kind === 'foundation-ledger') {
    body = renderFoundationLedger(rows);
  } else if (document.kind === 'labs') {
    body = renderLabs(rows);
  } else {
    body = renderReviewLog(rows);
  }

  return {
    ...document,
    absolute,
    raw,
    rows,
    body,
    sha256: sha256(raw),
    bytes: Buffer.byteLength(raw),
    lines: raw.split('\n').length,
  };
});

const groups = [...new Set(loaded.map((document) => document.group))];
const sourceBytes = loaded.reduce((sum, document) => sum + document.bytes, 0);
const sourceLines = loaded.reduce((sum, document) => sum + document.lines, 0);

function navHtml() {
  return groups.map((group) => {
    const entries = loaded.filter((document) => document.group === group);
    return `<section class="nav-group">
      <h2>${escapeHtml(group)} <span>${entries.length}</span></h2>
      ${entries.map((document) => `<button class="nav-item" data-open="${document.id}">
        <b>${escapeHtml(document.label)}</b>
        <span>${escapeHtml(document.title)}</span>
        <i aria-hidden="true"></i>
      </button>`).join('\n')}
    </section>`;
  }).join('\n');
}

function homeCardsHtml() {
  return loaded.map((document, index) => `<button class="document-card" data-open="${document.id}">
    <span>${String(index + 1).padStart(2, '0')} · ${escapeHtml(document.label)}</span>
    <strong>${escapeHtml(document.title)}</strong>
    <p>${escapeHtml(document.note)}</p>
    <small>${document.kind === 'markdown'
      ? `${document.lines.toLocaleString('ko-KR')} source lines`
      : `${document.rows.length.toLocaleString('ko-KR')} records`}</small>
  </button>`).join('\n');
}

function documentHtml(document) {
  return `<article class="document-view ${document.kind === 'markdown' ? 'markdown-document' : 'ledger-document'}" data-document="${document.id}" hidden>
    <header class="document-header">
      <div>
        <span class="eyebrow">${escapeHtml(document.group)} · ${escapeHtml(document.label)}</span>
        <h1>${escapeHtml(document.title)}</h1>
        <p>${escapeHtml(document.note)}</p>
      </div>
      <div class="document-actions">
        <a href="${sourceLink(document.source)}" target="_blank" rel="noreferrer">SOURCE</a>
        <button data-complete="${document.id}">COMPLETE</button>
        <button data-print="${document.id}">PRINT THIS</button>
      </div>
    </header>
    <div class="source-strip">
      <code>${escapeHtml(document.source)}</code>
      <span>SHA ${document.sha256.slice(0, 12)}</span>
    </div>
    <div class="document-body">${document.body}</div>
  </article>`;
}

const html = `<!doctype html>
<html lang="ko">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>기본기 · 면접 완전 방어 출력 포털</title>
  <style>
    :root {
      --ink: #121419;
      --muted: #697078;
      --line: #d5d8dc;
      --soft: #f0f1f2;
      --canvas: #9da3aa;
      --paper: #ffffff;
      --accent: #0b6f55;
      --accent-soft: #e6f3ef;
      --nav: 322px;
      --font-scale: 1;
      --kr: "Pretendard", "Noto Sans KR", "Malgun Gothic", sans-serif;
      --mono: "Cascadia Mono", "D2Coding", Consolas, monospace;
    }
    * { box-sizing: border-box; }
    html { scroll-behavior: smooth; }
    body {
      margin: 0;
      color: var(--ink);
      background: var(--canvas);
      font-family: var(--kr);
      font-size: calc(16px * var(--font-scale));
      line-height: 1.68;
      word-break: keep-all;
    }
    button, input { font: inherit; }
    button, a { color: inherit; }
    button { cursor: pointer; }
    .topbar {
      position: fixed;
      z-index: 20;
      inset: 0 0 auto 0;
      height: 64px;
      display: grid;
      grid-template-columns: var(--nav) 1fr auto;
      align-items: center;
      gap: 16px;
      padding: 0 18px;
      background: var(--paper);
      border-bottom: 1px solid var(--line);
    }
    .brand { display: flex; align-items: center; gap: 12px; min-width: 0; }
    .brand-mark {
      display: grid; place-items: center;
      width: 38px; height: 38px;
      color: white; background: var(--ink);
      font: 800 12px var(--mono);
    }
    .brand strong { display: block; font-size: 13px; line-height: 1.3; }
    .brand small {
      display: block; color: var(--muted);
      font: 9px var(--mono); letter-spacing: .12em;
    }
    .search-wrap {
      display: flex; align-items: center;
      min-width: 240px; max-width: 760px;
      height: 42px; padding: 0 14px;
      border: 1px solid #bfc4c9; background: #fafafa;
    }
    .search-wrap span { margin-right: 10px; font-family: var(--mono); }
    .search-wrap input {
      width: 100%; border: 0; outline: 0; background: transparent;
      color: var(--ink);
    }
    .top-actions { display: flex; gap: 8px; }
    .top-actions button, .document-actions button, .document-actions a {
      min-height: 38px; padding: 8px 12px;
      border: 1px solid #bfc4c9; background: var(--paper);
      font: 700 11px var(--mono); text-decoration: none;
    }
    .top-actions button:hover, .document-actions button:hover, .document-actions a:hover {
      color: white; background: var(--ink); border-color: var(--ink);
    }
    .sidebar {
      position: fixed;
      z-index: 10;
      top: 64px; bottom: 0; left: 0;
      width: var(--nav);
      overflow-y: auto;
      background: #fafafa;
      border-right: 1px solid var(--line);
      padding: 16px 14px 40px;
    }
    .home-button, .nav-item {
      width: 100%; border: 0; background: transparent; text-align: left;
    }
    .home-button {
      display: grid; grid-template-columns: 50px 1fr auto; align-items: center;
      min-height: 48px; padding: 0 12px; color: white; background: var(--ink);
    }
    .home-button b, .nav-item b { font: 800 10px var(--mono); }
    .home-button span, .nav-item span { font-weight: 700; font-size: 13px; }
    .progress-box {
      margin: 14px 0 20px; padding: 10px 2px 14px;
      border-bottom: 1px solid var(--line);
    }
    .progress-box div {
      display: flex; justify-content: space-between;
      color: var(--muted); font: 10px var(--mono); letter-spacing: .08em;
    }
    .progress-track { height: 4px; margin-top: 8px; background: #dfe2e5; }
    .progress-track i { display: block; width: 0; height: 100%; background: var(--accent); }
    .nav-group { padding: 0 0 14px; border-bottom: 1px solid var(--line); }
    .nav-group h2 {
      margin: 14px 2px 5px;
      font: 700 10px var(--mono); color: var(--muted); letter-spacing: .06em;
    }
    .nav-group h2 span { float: right; }
    .nav-item {
      display: grid; grid-template-columns: 50px 1fr 10px;
      gap: 0; align-items: center; min-height: 45px; padding: 6px;
    }
    .nav-item:hover, .nav-item.active { background: #e9ebed; }
    .nav-item.active { box-shadow: inset 3px 0 var(--accent); }
    .nav-item i { width: 8px; height: 8px; border: 1px solid #9ba1a7; border-radius: 50%; }
    .nav-item.complete i { background: var(--accent); border-color: var(--accent); }
    .workspace { min-height: 100vh; margin-left: var(--nav); padding: 88px 38px 60px; }
    .paper {
      width: min(100%, 1120px); min-height: calc(100vh - 130px);
      margin: 0 auto; padding: clamp(36px, 6vw, 76px);
      background: var(--paper); box-shadow: 0 1px 8px #4e545a55;
    }
    .home-view .kicker, .eyebrow {
      color: var(--muted);
      font: 700 11px var(--mono);
      letter-spacing: .08em; text-transform: uppercase;
    }
    .home-view h1 {
      margin: 20px 0 12px; max-width: 870px;
      font-size: clamp(48px, 7vw, 92px); line-height: .98; letter-spacing: -.055em;
    }
    .home-view > p { max-width: 800px; color: var(--muted); font-size: 20px; }
    .flow {
      margin: 34px 0; padding: 18px 0;
      border-block: 2px solid var(--ink);
      font: 700 12px var(--mono); letter-spacing: .02em;
    }
    .metric-grid {
      display: grid; grid-template-columns: repeat(5, 1fr); gap: 12px;
      margin: 22px 0 42px;
    }
    .metric {
      padding: 18px 14px; border: 1px solid var(--line); background: #fafafa;
    }
    .metric strong { display: block; font: 800 34px var(--mono); line-height: 1; }
    .metric span { font: 9px var(--mono); color: var(--muted); }
    .truth-box {
      margin: 24px 0 40px; padding: 18px 20px;
      border-left: 4px solid var(--accent); background: var(--accent-soft);
    }
    .truth-box strong { display: block; margin-bottom: 4px; }
    .home-view h2 { margin-top: 42px; font-size: 26px; }
    .document-list {
      display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 12px;
    }
    .document-card {
      min-height: 180px; padding: 20px; text-align: left;
      border: 1px solid var(--line); background: var(--paper);
    }
    .document-card:hover { border-color: var(--ink); transform: translateY(-2px); }
    .document-card span, .document-card small { display: block; font: 10px var(--mono); color: var(--muted); }
    .document-card strong { display: block; margin: 14px 0 8px; font-size: 20px; }
    .document-card p { min-height: 48px; margin: 0 0 10px; color: var(--muted); font-size: 13px; }
    .document-header {
      display: flex; justify-content: space-between; gap: 24px; align-items: flex-start;
      padding-bottom: 22px; border-bottom: 3px solid var(--ink);
    }
    .document-header h1 { margin: 10px 0 4px; font-size: clamp(34px, 5vw, 62px); line-height: 1.05; letter-spacing: -.04em; }
    .document-header p { margin: 0; color: var(--muted); }
    .document-actions { display: flex; flex-wrap: wrap; justify-content: flex-end; gap: 6px; min-width: 260px; }
    .document-actions .is-complete { color: white; background: var(--accent); border-color: var(--accent); }
    .source-strip {
      display: flex; justify-content: space-between; gap: 20px;
      margin: 18px 0 36px; color: var(--muted); font: 9px var(--mono);
    }
    .source-strip code { overflow-wrap: anywhere; }
    .markdown-body { font-size: 16px; }
    .markdown-body h1 { font-size: 40px; }
    .markdown-body h2 {
      margin: 56px 0 20px; padding-top: 18px;
      border-top: 2px solid var(--ink); font-size: 28px;
    }
    .markdown-body h3 { margin-top: 34px; font-size: 21px; }
    .markdown-body h4 { margin-top: 26px; font-size: 17px; }
    .markdown-body p, .markdown-body li { max-width: 88ch; }
    .markdown-body li { margin: 6px 0; }
    .markdown-body blockquote {
      margin: 24px 0; padding: 14px 18px;
      border-left: 4px solid var(--accent); background: var(--accent-soft);
    }
    .markdown-body code { font-family: var(--mono); font-size: .88em; }
    .markdown-body pre {
      overflow: auto; padding: 18px; color: #f4f4f4; background: #15191e;
    }
    .markdown-body table { width: 100%; border-collapse: collapse; font-size: 13px; }
    .markdown-body th, .markdown-body td { padding: 8px; border: 1px solid var(--line); text-align: left; }
    .ledger-intro { margin: 0 0 24px; padding: 16px 18px; background: var(--soft); border-left: 4px solid var(--accent); }
    .ledger-intro p { margin: 3px 0; }
    .card-grid { display: grid; grid-template-columns: 1fr; gap: 18px; }
    .record-card, .review-sheet {
      padding: 22px; border: 1px solid #bfc4c9; background: var(--paper);
      break-inside: avoid;
    }
    .record-card header, .review-sheet header {
      display: flex; justify-content: space-between; gap: 16px; align-items: flex-start;
      margin-bottom: 16px;
    }
    .record-card h3, .review-sheet h3 { margin: 5px 0 0; font-size: 20px; line-height: 1.35; }
    .status {
      flex: 0 0 auto; padding: 4px 8px; color: var(--accent); background: var(--accent-soft);
      font: 800 9px var(--mono);
    }
    .record-meta { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; }
    .field { margin: 8px 0; padding: 9px 11px; background: #f6f7f7; }
    .field span { display: block; color: var(--muted); font: 8px var(--mono); letter-spacing: .08em; }
    .field strong { display: block; margin-top: 2px; font-size: 13px; font-weight: 600; }
    .field.mono strong { font-family: var(--mono); font-size: 10px; overflow-wrap: anywhere; }
    .score-grid { display: grid; grid-template-columns: repeat(4, 1fr); gap: 6px; margin-top: 14px; }
    .score { padding: 7px; border: 1px solid var(--line); font-size: 10px; }
    .score b { font-weight: 700; }
    .score i { float: right; font-style: normal; color: var(--muted); }
    .paper-lines {
      height: 56px; margin-top: 14px; padding-top: 6px;
      color: var(--muted); border-bottom: 1px solid #aeb3b8;
      background: repeating-linear-gradient(to bottom, transparent 0, transparent 25px, #dfe2e5 26px);
      font: 8px var(--mono);
    }
    .compact-grid { grid-template-columns: repeat(2, minmax(0, 1fr)); }
    .record-card.compact { padding: 16px; }
    .record-card.compact h3 { font-size: 15px; }
    .check-grid { display: grid; grid-template-columns: repeat(2, 1fr); gap: 4px; margin-top: 12px; }
    .check-grid span { font-size: 10px; }
    .review-stack { display: grid; gap: 26px; }
    .review-sheet { min-height: 260mm; }
    .review-topline { display: flex; justify-content: space-between; gap: 12px; margin: 14px 0; font: 10px var(--mono); }
    .write-row {
      display: grid; grid-template-columns: 150px 1fr; min-height: 49px;
      border-top: 1px solid var(--line);
    }
    .write-row b { padding: 11px 10px 8px 0; font-size: 12px; }
    .write-row span { padding: 11px; border-left: 1px solid var(--line); }
    .signal-score { margin-top: 14px; padding: 12px; color: white; background: var(--ink); font: 700 11px var(--mono); }
    .search-unit.search-hidden { display: none !important; }
    .search-summary { color: var(--accent); }
    .empty-search { padding: 30px; text-align: center; color: var(--muted); }
    body.dark {
      --ink: #edf0f2; --muted: #aab0b6; --line: #41474e; --soft: #252a30;
      --canvas: #0d1014; --paper: #171b20; --accent: #56d6ad; --accent-soft: #183c32;
    }
    body.dark .sidebar, body.dark .search-wrap, body.dark .metric,
    body.dark .field { background: #1d2228; }
    body.dark .brand-mark, body.dark .home-button, body.dark .signal-score { color: #111; background: #f3f5f6; }
    body.dark .document-actions button:hover, body.dark .document-actions a:hover,
    body.dark .top-actions button:hover { color: #111; background: #f3f5f6; }
    @media (max-width: 980px) {
      :root { --nav: 260px; }
      .topbar { grid-template-columns: var(--nav) 1fr; }
      .top-actions { display: none; }
      .workspace { padding-inline: 20px; }
      .paper { padding: 38px; }
      .metric-grid { grid-template-columns: repeat(3, 1fr); }
      .compact-grid { grid-template-columns: 1fr; }
    }
    @media (max-width: 720px) {
      :root { --nav: 0px; }
      .topbar { grid-template-columns: 1fr; height: 112px; align-content: center; }
      .brand { justify-content: center; }
      .search-wrap { width: 100%; }
      .sidebar { display: none; }
      .workspace { margin-left: 0; padding: 128px 0 0; }
      .paper { width: 100%; padding: 28px 20px; box-shadow: none; }
      .home-view h1 { font-size: 50px; }
      .metric-grid { grid-template-columns: repeat(2, 1fr); }
      .document-list { grid-template-columns: 1fr; }
      .document-header { display: block; }
      .document-actions { justify-content: flex-start; min-width: 0; margin-top: 18px; }
      .source-strip { display: block; }
      .source-strip span { display: block; margin-top: 8px; }
      .score-grid { grid-template-columns: repeat(2, 1fr); }
      .review-topline { display: grid; }
      .write-row { grid-template-columns: 110px 1fr; }
    }
    @page { size: A4; margin: 12mm; }
    @media print {
      :root { --ink: #000; --muted: #555; --line: #bbb; --paper: #fff; --soft: #f1f1f1; --accent: #000; --accent-soft: #eee; }
      body { background: white !important; font-size: 10pt; }
      .topbar, .sidebar, .home-view, .document-actions, .source-strip { display: none !important; }
      .workspace { margin: 0; padding: 0; }
      .paper { width: auto; min-height: 0; padding: 0; box-shadow: none; }
      .document-view { display: none !important; }
      body[data-print-mode="one"] .document-view.print-target { display: block !important; }
      body[data-print-mode="all"] .document-view { display: block !important; page-break-before: always; }
      body[data-print-mode="all"] .document-view:first-of-type { page-break-before: auto; }
      .document-header { padding-bottom: 8mm; }
      .document-header h1 { font-size: 28pt; }
      .document-body { margin-top: 8mm; }
      .markdown-body h2 { page-break-after: avoid; }
      .record-card, .review-sheet { break-inside: avoid; box-shadow: none; }
      .record-card { padding: 4mm; }
      .compact-grid { grid-template-columns: 1fr 1fr; gap: 4mm; }
      .review-sheet { min-height: 268mm; page-break-after: always; }
      .review-sheet:last-child { page-break-after: auto; }
      a { text-decoration: none; }
      body.dark { background: white !important; color: black !important; }
    }
  </style>
</head>
<body>
  <header class="topbar">
    <div class="brand">
      <span class="brand-mark">W/I</span>
      <div>
        <strong>기본기 · 면접 완전 방어</strong>
        <small>UNDERSTAND · BUILD · DEFEND</small>
      </div>
    </div>
    <label class="search-wrap">
      <span>⌕</span>
      <input id="search" type="search" placeholder="전체 본문 검색 · 예: EntityHandle, IOCP, RHI, 트레이드오프">
    </label>
    <div class="top-actions">
      <button id="fontDown">A−</button>
      <button id="fontUp">A+</button>
      <button id="theme">DARK</button>
      <button id="printAll">PRINT ALL</button>
    </div>
  </header>
  <aside class="sidebar" aria-label="면접 방어 문서 탐색">
    <button class="home-button" data-home>
      <b>HOME</b><span>완전 방어 대시보드</span><i>○</i>
    </button>
    <div class="progress-box">
      <div><span>LOCAL PROGRESS</span><b id="progressText">0 / ${loaded.length}</b></div>
      <div class="progress-track"><i id="progressBar"></i></div>
    </div>
    ${navHtml()}
  </aside>
  <main class="workspace">
    <div class="paper">
      <section class="home-view">
        <span class="kicker">SOURCE-AUDITED EDITION · 2026-07-23 · PRINTABLE INTERVIEW PORTAL</span>
        <h1>기본기에서<br>면접 방어까지</h1>
        <p>“써봤다”를 “이해하고, 직접 만들고, 한계와 대안까지 설명할 수 있다”로 바꾸는 Winters 면접 완결 체계입니다.</p>
        <div class="flow">FOUNDATION → BUILD FROM SCRATCH → PROJECT TRANSFER → ORAL DEFENSE → REVIEW → INTERVIEW</div>
        <div class="metric-grid">
          <div class="metric"><strong>598</strong><span>FOUNDATION QUESTIONS</span></div>
          <div class="metric"><strong>40</strong><span>AI-OFF LABS</span></div>
          <div class="metric"><strong>250</strong><span>DEFENSE TOPICS</span></div>
          <div class="metric"><strong>1,000</strong><span>INTERVIEW QUESTIONS</span></div>
          <div class="metric"><strong>10</strong><span>REVIEW SESSIONS</span></div>
        </div>
        <div class="truth-box">
          <strong>사실 우선순위</strong>
          현재 코드·직접 실행한 테스트 → 현재 아키텍처 문서·CONQUEST → 날짜가 명시된 과거 실측 → 오래된 면접 문서 순으로 답합니다. 계획과 완료, 현재와 과거를 섞지 않습니다.
        </div>
        <h2>문서 목록</h2>
        <p class="search-summary" id="searchSummary">8개 문서를 한 파일에서 탐색하고 필요한 문서만 인쇄할 수 있습니다.</p>
        <div class="document-list">${homeCardsHtml()}</div>
        <div class="truth-box">
          <strong>운영 경계</strong>
          1,000문항 전체 완료를 지원의 선행 조건으로 만들지 않습니다. 학습 시간의 최소 30%는 지원·모의면접·코드 리뷰처럼 외부 평가 결과가 남는 행동에 씁니다.
        </div>
        <small>${sourceLines.toLocaleString('ko-KR')} source lines · ${(sourceBytes / 1024).toFixed(1)}KB embedded source</small>
      </section>
      ${loaded.map(documentHtml).join('\n')}
    </div>
  </main>
  <script>
    (() => {
      const storageKey = 'winters-defense-1000:${sha256(loaded.map((document) => document.sha256).join(':')).slice(0, 16)}';
      const state = JSON.parse(localStorage.getItem(storageKey) || '{"complete":[],"font":1,"dark":false}');
      const home = document.querySelector('.home-view');
      const views = [...document.querySelectorAll('[data-document]')];
      const navItems = [...document.querySelectorAll('[data-open]')];
      const search = document.getElementById('search');

      document.querySelectorAll('.markdown-body li, .markdown-body p').forEach((unit) => {
        unit.classList.add('search-unit');
      });

      function save() {
        localStorage.setItem(storageKey, JSON.stringify(state));
      }

      function updateProgress() {
        const done = new Set(state.complete);
        document.getElementById('progressText').textContent = done.size + ' / ${loaded.length}';
        document.getElementById('progressBar').style.width = ((done.size / ${loaded.length}) * 100) + '%';
        document.querySelectorAll('[data-complete]').forEach((button) => {
          button.classList.toggle('is-complete', done.has(button.dataset.complete));
          button.textContent = done.has(button.dataset.complete) ? 'COMPLETED' : 'COMPLETE';
        });
        document.querySelectorAll('.nav-item').forEach((button) => {
          button.classList.toggle('complete', done.has(button.dataset.open));
        });
      }

      function openDocument(id) {
        home.hidden = true;
        views.forEach((view) => { view.hidden = view.dataset.document !== id; });
        document.querySelectorAll('.nav-item').forEach((button) => {
          button.classList.toggle('active', button.dataset.open === id);
        });
        window.scrollTo({ top: 0 });
      }

      function openHome() {
        home.hidden = false;
        views.forEach((view) => { view.hidden = true; });
        document.querySelectorAll('.nav-item').forEach((button) => button.classList.remove('active'));
        window.scrollTo({ top: 0 });
      }

      function printDocument(id) {
        document.body.dataset.printMode = 'one';
        views.forEach((view) => view.classList.toggle('print-target', view.dataset.document === id));
        window.setTimeout(() => window.print(), 80);
      }

      function resetPrint() {
        delete document.body.dataset.printMode;
        views.forEach((view) => view.classList.remove('print-target'));
      }

      function applySearch() {
        const query = search.value.trim().toLocaleLowerCase('ko-KR');
        let matchingDocuments = 0;

        views.forEach((view) => {
          const units = [...view.querySelectorAll('.search-unit')];
          let hits = 0;
          units.forEach((unit) => {
            const match = !query || unit.textContent.toLocaleLowerCase('ko-KR').includes(query);
            unit.classList.toggle('search-hidden', !match);
            if (match) hits += 1;
          });
          const documentMatches = !query
            || view.textContent.toLocaleLowerCase('ko-KR').includes(query)
            || hits > 0;
          view.dataset.searchMatch = documentMatches ? 'true' : 'false';
          if (documentMatches) matchingDocuments += 1;
        });

        document.querySelectorAll('.document-card').forEach((card) => {
          const id = card.dataset.open;
          const view = document.querySelector('[data-document="' + id + '"]');
          card.hidden = query && view.dataset.searchMatch !== 'true';
        });
        document.querySelectorAll('.nav-item').forEach((button) => {
          const view = document.querySelector('[data-document="' + button.dataset.open + '"]');
          button.hidden = query && view.dataset.searchMatch !== 'true';
        });
        document.getElementById('searchSummary').textContent = query
          ? '"' + search.value.trim() + '" · ' + matchingDocuments + '개 문서에서 발견'
          : '8개 문서를 한 파일에서 탐색하고 필요한 문서만 인쇄할 수 있습니다.';
      }

      navItems.forEach((button) => button.addEventListener('click', () => openDocument(button.dataset.open)));
      document.querySelector('[data-home]').addEventListener('click', openHome);
      document.querySelectorAll('[data-complete]').forEach((button) => {
        button.addEventListener('click', () => {
          const id = button.dataset.complete;
          state.complete = state.complete.includes(id)
            ? state.complete.filter((value) => value !== id)
            : [...state.complete, id];
          save();
          updateProgress();
        });
      });
      document.querySelectorAll('[data-print]').forEach((button) => {
        button.addEventListener('click', () => printDocument(button.dataset.print));
      });
      document.getElementById('printAll').addEventListener('click', () => {
        document.body.dataset.printMode = 'all';
        window.setTimeout(() => window.print(), 80);
      });
      document.getElementById('theme').addEventListener('click', () => {
        state.dark = !state.dark;
        document.body.classList.toggle('dark', state.dark);
        document.getElementById('theme').textContent = state.dark ? 'LIGHT' : 'DARK';
        save();
      });
      document.getElementById('fontDown').addEventListener('click', () => {
        state.font = Math.max(.82, Number(state.font || 1) - .06);
        document.documentElement.style.setProperty('--font-scale', state.font);
        save();
      });
      document.getElementById('fontUp').addEventListener('click', () => {
        state.font = Math.min(1.3, Number(state.font || 1) + .06);
        document.documentElement.style.setProperty('--font-scale', state.font);
        save();
      });
      search.addEventListener('input', applySearch);
      search.addEventListener('keydown', (event) => {
        if (event.key === 'Enter') {
          const first = document.querySelector('.nav-item:not([hidden])');
          if (first) openDocument(first.dataset.open);
        }
        if (event.key === 'Escape') {
          search.value = '';
          applySearch();
          search.blur();
        }
      });
      document.addEventListener('keydown', (event) => {
        if (event.key === '/' && document.activeElement !== search) {
          event.preventDefault();
          search.focus();
        }
      });
      window.addEventListener('afterprint', resetPrint);

      document.body.classList.toggle('dark', Boolean(state.dark));
      document.getElementById('theme').textContent = state.dark ? 'LIGHT' : 'DARK';
      document.documentElement.style.setProperty('--font-scale', Number(state.font || 1));
      updateProgress();
      applySearch();
    })();
  </script>
</body>
</html>`;

fs.mkdirSync(OUTPUT_DIR, { recursive: true });
fs.writeFileSync(OUTPUT_FILE, html, 'utf8');

const report = {
  generatedAt: new Date().toISOString(),
  generator: path.relative(ROOT, __filename).replaceAll(path.sep, '/'),
  output: {
    path: path.relative(ROOT, OUTPUT_FILE).replaceAll(path.sep, '/'),
    bytes: Buffer.byteLength(html),
    sha256: sha256(html),
  },
  embeddedDocumentCount: loaded.length,
  sourceBytes,
  sourceLines,
  expectedCounts: {
    foundationQuestions: loaded.find((document) => document.id === 'foundation-ledger').rows.length,
    defenseTopics: loaded.find((document) => document.id === 'defense-ledger').rows.length,
    labs: loaded.find((document) => document.id === 'labs').rows.length,
    reviewRows: loaded.find((document) => document.id === 'review-log').rows.length,
  },
  sources: loaded.map((document) => ({
    id: document.id,
    title: document.title,
    source: document.source,
    kind: document.kind,
    bytes: document.bytes,
    lines: document.lines,
    records: document.rows?.length ?? null,
    sha256: document.sha256,
  })),
};

fs.writeFileSync(REPORT_FILE, `${JSON.stringify(report, null, 2)}\n`, 'utf8');

process.stdout.write(`${JSON.stringify(report, null, 2)}\n`);
