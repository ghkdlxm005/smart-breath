// =====================================================================
//  page.h — 휴대폰용 웹 앱 화면 v1.2 (외부 CDN 없음, ESP32 메모리에 내장)
//  원본: tools/app.html  →  tools/gen_page.py 로 이 파일 생성 (직접 수정 금지)
//  탭: 훈련 / 기록 / 설정 · 하단 탭바 · 결과지 시트 · 홈 화면 추가 지원
// =====================================================================
#pragma once

static const char PAGE_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="ko"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0E3B3A">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="호흡훈련">
<link rel="manifest" href="/manifest.json">
<link rel="apple-touch-icon" href="/icon.png">
<title>스마트 호흡 훈련기</title>
<style>
:root{--bg:#F2F5F4;--card:#FFFFFF;--ink:#15211E;--mute:#6B7A76;--line:#E1E8E6;--acc:#0B8A86;--acc2:#E07A2E;--deep:#0E3B3A;--soft:#E7F1EF;--ok:#1F8A4C;--bad:#C43C3C;--warn:#B7791F;--band:rgba(11,138,134,.14);--shadow:0 1px 2px rgba(14,59,58,.06),0 4px 14px rgba(14,59,58,.06)}
@media(prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#0D1413;--card:#16201E;--ink:#E4ECEA;--mute:#93A4A0;--line:#26332F;--acc:#3FC4BD;--acc2:#F0954A;--deep:#0B2423;--soft:#1B2B29;--ok:#4CC27E;--bad:#EF6B6B;--warn:#E2A948;--band:rgba(63,196,189,.16);--shadow:none;color-scheme:dark}}
:root[data-theme="dark"]{--bg:#0D1413;--card:#16201E;--ink:#E4ECEA;--mute:#93A4A0;--line:#26332F;--acc:#3FC4BD;--acc2:#F0954A;--deep:#0B2423;--soft:#1B2B29;--ok:#4CC27E;--bad:#EF6B6B;--warn:#E2A948;--band:rgba(63,196,189,.16);--shadow:none;color-scheme:dark}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{height:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:15px/1.45 -apple-system,BlinkMacSystemFont,"Apple SD Gothic Neo","Noto Sans KR","Malgun Gothic",sans-serif;-webkit-font-smoothing:antialiased;word-break:keep-all;overflow-wrap:anywhere}
.app{max-width:480px;margin:0 auto;min-height:100%;display:flex;flex-direction:column}
header{position:sticky;top:0;z-index:5;background:var(--bg);padding:calc(env(safe-area-inset-top,0px) + 10px) max(18px,env(safe-area-inset-right,0px)) 8px max(18px,env(safe-area-inset-left,0px));display:flex;align-items:center;gap:10px}
header h1{font-size:20px;font-weight:800;margin:0;flex:1;letter-spacing:-.3px}
.conn{display:flex;align-items:center;gap:6px;font-size:12px;color:var(--mute)}
.dot{width:8px;height:8px;border-radius:50%;background:var(--bad)}.dot.on{background:var(--ok)}
main{flex:1;padding:0 max(16px,env(safe-area-inset-right,0px)) calc(env(safe-area-inset-bottom,0px) + 92px) max(16px,env(safe-area-inset-left,0px))}
section{display:none}section.on{display:block;animation:fade .18s ease}
@keyframes fade{from{opacity:.4;transform:translateY(4px)}to{opacity:1;transform:none}}
.card{background:var(--card);border-radius:18px;padding:16px;margin:0 0 12px;box-shadow:var(--shadow)}
.muted{color:var(--mute);font-size:13px}
.row{display:flex;align-items:center;gap:10px}
.sp{flex:1}
button{font:inherit;color:inherit;background:none;border:0;cursor:pointer}
button:disabled{opacity:.38;cursor:default}
.btn{border-radius:12px;padding:11px 14px;background:var(--soft);font-weight:700;color:var(--ink)}
.btn.line{background:transparent;border:1px solid var(--line)}
.btn.danger{color:var(--bad)}
.pill{display:inline-flex;align-items:center;gap:8px;padding:6px 12px 6px 6px;border-radius:99px;background:var(--card);box-shadow:var(--shadow);font-weight:700}
.av{width:28px;height:28px;border-radius:50%;background:var(--acc);color:#fff;display:grid;place-items:center;font-size:13px;font-weight:800}
.av.g{background:var(--mute)}
.chev{opacity:.5;font-size:12px}
.banner{display:none;border-radius:14px;padding:11px 14px;margin:0 0 12px;background:#FFF4E5;color:#7A4A06;font-size:13px;font-weight:600}
@media(prefers-color-scheme:dark){:root:not([data-theme="light"]) .banner{background:#3A2A12;color:#FFD8A8}}
:root[data-theme="dark"] .banner{background:#3A2A12;color:#FFD8A8}
/* 실시간 */
.live .top{display:flex;align-items:center;gap:8px}
.num{font-size:52px;font-weight:800;letter-spacing:-2px;font-variant-numeric:tabular-nums;line-height:1}
.unit{font-size:15px;color:var(--mute);font-weight:700;margin-left:2px}
.ph{margin-left:auto;padding:6px 12px;border-radius:99px;font-weight:800;font-size:13px;background:var(--soft);color:var(--mute)}
.ph.exh{background:var(--acc);color:#fff}.ph.inh{background:var(--acc2);color:#fff}
canvas{display:block;width:100%}
#cv{height:170px;margin-top:10px}
.legend{display:flex;gap:12px;font-size:12px;color:var(--mute);margin-top:6px}
.legend i{display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:4px;vertical-align:-1px}
/* 시작 버튼 + 링 */
.go{display:flex;align-items:center;gap:18px}
.ring{position:relative;width:112px;height:112px;flex:none}
.ring svg{position:absolute;inset:0;transform:rotate(-90deg)}
.ring button{position:absolute;inset:12px;border-radius:50%;background:var(--acc);color:#fff;font-size:18px;font-weight:800;box-shadow:0 6px 18px rgba(11,138,134,.35)}
.ring button.stop{background:var(--bad);box-shadow:0 6px 18px rgba(196,60,60,.3)}
.cyc b{font-size:30px;font-weight:800;font-variant-numeric:tabular-nums}
/* 단계 */
.lv{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-top:10px}
.lv button{border-radius:14px;padding:10px 0 8px;background:var(--soft);display:flex;flex-direction:column;align-items:center;gap:5px;font-weight:800;border:2px solid transparent}
.lv button.on{border-color:var(--acc);background:var(--card)}
.lv .hole{border-radius:50%;background:var(--acc2);opacity:.85}
.lv small{font-size:11px;color:var(--mute);font-weight:600}
/* 기록 */
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.stats div{background:var(--card);border-radius:16px;padding:12px;box-shadow:var(--shadow)}
.stats b{display:block;font-size:24px;font-weight:800;font-variant-numeric:tabular-nums}
#trend{height:150px;margin-top:8px}
.day{font-size:12px;font-weight:800;color:var(--mute);margin:14px 4px 6px}
.item{display:flex;align-items:center;gap:12px;background:var(--card);border-radius:16px;padding:12px 14px;margin-bottom:8px;box-shadow:var(--shadow);width:100%;text-align:left}
.badge{width:40px;height:40px;border-radius:12px;display:grid;place-items:center;font-weight:800;color:#fff;font-size:14px;flex:none}
.item .sc{font-size:22px;font-weight:800;font-variant-numeric:tabular-nums}
/* 설정 */
.group{background:var(--card);border-radius:18px;margin:0 0 12px;box-shadow:var(--shadow);overflow:hidden}
.group h3{margin:0;padding:14px 16px 4px;font-size:13px;color:var(--mute)}
.li{display:flex;align-items:center;gap:10px;padding:11px 16px;border-top:1px solid var(--line);min-height:48px}
.group h3+.li{border-top:0}
.li label{flex:1}
.li input,.li select{font:inherit;width:96px;padding:8px 10px;border-radius:10px;border:1px solid var(--line);background:var(--bg);color:var(--ink);text-align:right}
.li select{width:auto;text-align:left}
.pair{display:flex;gap:6px}.pair input{width:72px}
.jog{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;padding:6px 16px 14px}
/* 탭바 */
.tabbar{position:fixed;left:0;right:0;bottom:0;z-index:6;background:color-mix(in srgb,var(--card) 92%,transparent);backdrop-filter:blur(12px);-webkit-backdrop-filter:blur(12px);border-top:1px solid var(--line);padding-bottom:env(safe-area-inset-bottom,0px)}
.tabbar .in{max-width:480px;margin:0 auto;display:grid;grid-template-columns:repeat(3,1fr)}
.tabbar button{padding:9px 0 8px;display:flex;flex-direction:column;align-items:center;gap:3px;font-size:11px;font-weight:700;color:var(--mute)}
.tabbar button.on{color:var(--acc)}
.tabbar svg{width:24px;height:24px}
/* 시트 */
.scrim{position:fixed;inset:0;background:rgba(5,15,14,.45);z-index:9;display:none}
.sheet{position:fixed;left:0;right:0;bottom:0;z-index:10;max-width:480px;margin:0 auto;background:var(--bg);border-radius:22px 22px 0 0;max-height:92vh;overflow:auto;transform:translateY(100%);transition:transform .25s ease;padding:8px 16px calc(env(safe-area-inset-bottom,0px) + 18px)}
.sheet.on{transform:none}
.grab{width:40px;height:5px;border-radius:9px;background:var(--line);margin:4px auto 12px}
.score{display:flex;align-items:center;gap:16px}
.score .big{position:relative;width:104px;height:104px;flex:none}
.score .big svg{position:absolute;inset:0;transform:rotate(-90deg)}
.score .big b{position:absolute;inset:0;display:grid;place-items:center;font-size:34px;font-weight:800}
.sub{display:grid;grid-template-columns:62px 1fr 44px;gap:8px;align-items:center;font-size:13px;margin-top:6px}
.bar{height:8px;border-radius:9px;background:var(--line);overflow:hidden}.bar i{display:block;height:100%;border-radius:9px;background:var(--acc)}
table{width:100%;border-collapse:collapse;font-size:13px;font-variant-numeric:tabular-nums}
td,th{padding:8px 4px;border-bottom:1px solid var(--line);text-align:right}td:first-child,th:first-child{text-align:left}
th{color:var(--mute);font-weight:700;font-size:12px}
.up{color:var(--ok)}.dn{color:var(--bad)}.nt{color:var(--mute)}
.rec{margin-top:12px;padding:12px 14px;border-radius:14px;background:var(--soft);font-weight:700;font-size:14px}
#mWave{height:180px}
.ulist button.u{display:flex;align-items:center;gap:12px;width:100%;padding:12px 4px;border-bottom:1px solid var(--line);font-weight:700;text-align:left}
.ulist button.u.on::after{content:"✓";margin-left:auto;color:var(--acc);font-weight:900}
input.txt{font:inherit;flex:1;padding:12px;border-radius:12px;border:1px solid var(--line);background:var(--card);color:var(--ink);min-width:0}
#toast{position:fixed;left:50%;bottom:calc(env(safe-area-inset-bottom,0px) + 86px);transform:translateX(-50%);background:var(--deep);color:#fff;padding:10px 16px;border-radius:12px;display:none;z-index:12;max-width:90%;font-weight:600;font-size:14px}
#ask .msg{font-weight:700;font-size:16px;margin:4px 2px 16px}
a.btn{text-decoration:none;display:inline-block}
.met{display:grid;grid-template-columns:104px 1fr 62px;gap:10px;align-items:center;margin:12px 0}
.met .k b{display:block;font-size:15px}.met .k span{font-size:11px;color:var(--mute);white-space:nowrap}
.mbar{position:relative;height:12px;border-radius:9px;background:var(--line)}.mbar i{position:absolute;left:0;top:0;bottom:0;border-radius:9px;background:var(--acc)}
.mbar u{position:absolute;left:50%;top:-5px;bottom:-5px;border-left:2px dashed var(--ink);opacity:.5}
.met .v{text-align:right;font-weight:800;font-variant-numeric:tabular-nums}.met .v small{display:block;font-size:11px;font-weight:600;color:var(--mute)}
.badge.ev{background:var(--deep);font-size:12px}
.kpi{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin:10px 0}.kpi div{background:var(--soft);border-radius:12px;padding:10px 8px;text-align:center}.kpi b{display:block;font-size:20px;font-weight:800;font-variant-numeric:tabular-nums}.kpi span{font-size:11px;color:var(--mute)}
#mCyc{height:120px}#aTrend{height:150px}#aEval{height:150px}
.ins{margin-top:10px;padding:10px 12px;border-radius:12px;background:var(--soft);font-size:13.5px;line-height:1.5}.ins b{color:var(--acc)}.ins.w b{color:var(--acc2)}
.tl{display:flex;gap:6px;flex-wrap:wrap;margin-top:8px}.tl span{padding:4px 9px;border-radius:99px;font-size:12px;font-weight:700;color:#fff}
</style></head><body>
<div class="app">
<header><h1 id="ttl">호흡 훈련</h1><span class="conn"><span class="dot" id="conn"></span><span id="connT">연결 중</span></span></header>
<main>
<div class="banner" id="warn"></div>

<!-- =============== 훈련 =============== -->
<section id="t-meas" class="on">
  <div class="row" style="margin:2px 0 12px"><button class="pill" id="uBtn"><span class="av" id="uAv">G</span><span id="uName">게스트</span><span class="chev">▼</span></button><span class="sp"></span><span class="muted" id="lvTxt"></span></div>
  <div class="card live">
    <div class="top"><span class="num" id="pv">0.0</span><span class="unit">Pa</span><span class="ph" id="ph">휴식</span></div>
    <canvas id="cv"></canvas>
    <div class="legend"><span><i style="background:var(--band)"></i>목표 <b id="band">—</b> Pa</span><span><i style="background:var(--acc)"></i>호기</span><span><i style="background:var(--acc2)"></i>흡기</span><span class="sp"></span><span id="el"></span></div>
  </div>
  <div class="card">
    <div class="go">
      <div class="ring"><svg viewBox="0 0 112 112"><circle cx="56" cy="56" r="52" fill="none" stroke="var(--line)" stroke-width="7"/><circle id="ringP" cx="56" cy="56" r="52" fill="none" stroke="var(--acc)" stroke-width="7" stroke-linecap="round" stroke-dasharray="326.7" stroke-dashoffset="326.7"/></svg><button id="go">시작</button></div>
      <div class="sp"><div class="cyc"><b id="cyc">0</b><span class="muted"> / <span id="tc">10</span> 회</span></div><div class="muted" id="hint" style="margin-top:4px"></div><button class="btn line" id="tare" style="margin-top:10px;padding:8px 12px;font-size:13px">영점 다시 잡기</button></div>
    </div>
  </div>
  <div class="card">
    <div class="row"><b>저항 단계</b><span class="sp"></span><span class="muted" id="mv"></span></div>
    <div class="lv" id="lv">
      <button data-l="1"><span class="hole" style="width:20px;height:20px"></span>L1<small>Ø8 · 쉬움</small></button>
      <button data-l="2"><span class="hole" style="width:17px;height:17px"></span>L2<small>Ø7</small></button>
      <button data-l="3"><span class="hole" style="width:14px;height:14px"></span>L3<small>Ø6</small></button>
      <button data-l="4"><span class="hole" style="width:11px;height:11px"></span>L4<small>Ø5 · 어려움</small></button>
    </div>
  </div>
  <div class="card" id="evCard"><div class="row"><b>호흡근 평가</b><span class="sp"></span><span class="muted" id="evLast">기록 없음</span></div>
    <div class="muted" style="margin:6px 0 12px">주 1회 · L2 고정 · 최대한 세게, 길게 3회 내쉬기 → 근력 · 지속 · 날숨량 리포트</div>
    <div class="row"><button class="btn" id="evGo" style="flex:1;background:var(--deep);color:#fff;padding:13px">평가 시작</button><button class="btn line" id="evRep" style="padding:13px 16px">리포트</button></div></div>
  <button class="item" id="lastBtn" style="display:none"></button>
</section>

<!-- =============== 기록 =============== -->
<section id="t-hist">
  <div class="row" style="margin:2px 0 12px"><button class="pill" id="uBtn2"><span class="av" id="uAv2">G</span><span id="uName2">게스트</span><span class="chev">▼</span></button></div>
  <div class="stats" style="margin-bottom:12px"><div><span class="muted">총 훈련</span><b id="sN">0</b></div><div><span class="muted">최근 점수</span><b id="sLast">—</b></div><div><span class="muted">최고 점수</span><b id="sBest">—</b></div></div>
  <button class="item" id="evSum" style="display:none"></button>
  <div class="card"><div class="row"><b>점수 추이</b><span class="sp"></span><span class="muted">최근 30회 · 점 색 = 단계</span></div><canvas id="trend"></canvas></div>
  <div class="card" id="pCard" style="margin-top:12px"><div class="row"><b>기간 분석</b><span class="sp"></span><span class="muted">최근 14일 vs 이전 14일</span></div>
    <div class="kpi" id="pKpi"></div><div id="pTl"></div><div id="pIns"></div></div>
  <div class="card" id="eCard" style="margin-top:12px;display:none"><div class="row"><b>평가 지표 추이</b><span class="sp"></span><span class="muted">첫 평가 = 100%</span></div><canvas id="aEval"></canvas><div class="legend" id="eLeg"></div></div>
  <div id="hlist"></div>
  <div class="card row" style="margin-top:12px"><span class="muted sp">전체 기록 백업 · 보고서용</span><a class="btn" href="/sessions.csv" download>CSV 받기</a></div>
</section>

<!-- =============== 설정 =============== -->
<section id="t-set">
  <div class="group"><h3>사용자</h3><div id="ulist2"></div>
    <div class="li"><input class="txt" id="uNew2" placeholder="새 사용자 이름 (7자)" maxlength="7"><button class="btn" id="uAdd2">등록</button></div>
    <div class="li muted">삭제해도 그 사람의 기록은 남음</div></div>
  <div class="group"><h3>단계별 목표 호기 차압 (Pa) · 하한 / 상한</h3><div id="rng"></div></div>
  <div class="group"><h3>측정</h3>
    <div class="li"><label>호흡 판정 임계 (Pa)</label><input id="thr" type="number" step="0.1" inputmode="decimal"></div>
    <div class="li"><label>목표 횟수</label><input id="tcIn" type="number" step="1" inputmode="numeric"></div>
    <div class="li"><label>부호 반전</label><select id="inv"><option value="0">아니오</option><option value="1">예</option></select></div></div>
  <div class="group"><h3>모터</h3>
    <div class="li"><label>스텝 / 회전</label><input id="spr" type="number" step="0.01" inputmode="decimal"></div>
    <div class="li"><label>스텝 간격 (ms)</label><input id="sms" type="number" step="1" inputmode="numeric"></div>
    <div class="li"><label>회전 방향 반전</label><select id="mdir"><option value="0">아니오</option><option value="1">예</option></select></div></div>
  <button class="btn" id="save" style="width:100%;margin:0 0 12px;background:var(--acc);color:#fff;padding:14px">설정 저장</button>
  <div class="group"><h3>디스크 원점 — Ø8 구멍을 차폐판 구멍에 맞춘 뒤 저장</h3>
    <div class="jog"><button class="btn" data-j="-64">◀◀</button><button class="btn" data-j="-8">◀</button><button class="btn" data-j="8">▶</button><button class="btn" data-j="64">▶▶</button></div>
    <div class="li"><button class="btn" id="home" style="flex:1">현재 위치 = L1</button></div></div>
  <div class="group"><h3>시스템</h3><div class="li muted" id="sys"></div>
    <div class="li"><button class="btn danger" id="del" style="flex:1;background:transparent;border:1px solid var(--line)">기록 전체 삭제</button></div></div>
</section>
</main>

<nav class="tabbar"><div class="in">
  <button data-t="meas" class="on"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M3 12h3l2-6 4 12 3-8 2 2h4"/></svg>훈련</button>
  <button data-t="hist"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M4 20V10M10 20V4M16 20v-7M22 20H2"/></svg>기록</button>
  <button data-t="set"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.7 1.7 0 0 0 .3 1.8l.1.1a2 2 0 1 1-2.8 2.8l-.1-.1a1.7 1.7 0 0 0-1.8-.3 1.7 1.7 0 0 0-1 1.5V21a2 2 0 1 1-4 0v-.1a1.7 1.7 0 0 0-1.1-1.5 1.7 1.7 0 0 0-1.8.3l-.1.1a2 2 0 1 1-2.8-2.8l.1-.1a1.7 1.7 0 0 0 .3-1.8 1.7 1.7 0 0 0-1.5-1H3a2 2 0 1 1 0-4h.1a1.7 1.7 0 0 0 1.5-1.1 1.7 1.7 0 0 0-.3-1.8l-.1-.1a2 2 0 1 1 2.8-2.8l.1.1a1.7 1.7 0 0 0 1.8.3H9a1.7 1.7 0 0 0 1-1.5V3a2 2 0 1 1 4 0v.1a1.7 1.7 0 0 0 1 1.5 1.7 1.7 0 0 0 1.8-.3l.1-.1a2 2 0 1 1 2.8 2.8l-.1.1a1.7 1.7 0 0 0-.3 1.8V9a1.7 1.7 0 0 0 1.5 1H21a2 2 0 1 1 0 4h-.1a1.7 1.7 0 0 0-1.5 1z"/></svg>설정</button>
</div></nav>
</div>

<div class="scrim" id="scrim"></div>
<div class="sheet" id="uSheet"><div class="grab"></div><div class="row" style="margin-bottom:6px"><b style="font-size:18px">사용자 선택</b></div>
  <div class="ulist" id="ulist"></div>
  <div class="row" style="margin-top:12px"><input class="txt" id="uNew" placeholder="새 사용자 이름 (7자)" maxlength="7"><button class="btn" id="uAdd" style="background:var(--acc);color:#fff">등록</button></div></div>
<div class="sheet" id="rSheet"><div class="grab"></div><div id="rBody"></div>
  <div class="card" id="aCard" style="margin-top:12px;display:none"><div class="row"><b>세션 분석</b><span class="muted" id="aInfo"></span></div><canvas id="mCyc"></canvas><div class="kpi" id="aKpi"></div><div id="aIns"></div></div>
  <div class="card" style="margin-top:12px"><div class="row"><b>파형</b><span class="muted" id="mWaveInfo"></span></div><canvas id="mWave"></canvas></div>
  <div class="row"><a class="btn line" id="mCsv" href="#" download>파형 CSV</a><span class="sp"></span><button class="btn" id="rClose">닫기</button></div></div>
<div class="sheet" id="ask"><div class="grab"></div><div class="msg" id="askMsg"></div><div class="row"><button class="btn line sp" id="askNo">취소</button><button class="btn sp" id="askYes" style="background:var(--bad);color:#fff">확인</button></div></div>
<div id="toast"></div>

<script>
const $=id=>document.getElementById(id);
const HZ=20,WIN=10*HZ,LVC=['#1F8A4C','#0B8A86','#E07A2E','#C43C3C'];
let seq=0,buf=[],st={},lastId=-1,polling=false,failN=0,users=[],rows=[],cfg=null,curUser='guest';
const css=v=>getComputedStyle(document.documentElement).getPropertyValue(v).trim();
function toast(m){const t=$('toast');t.textContent=m;t.style.display='block';clearTimeout(t._h);t._h=setTimeout(()=>t.style.display='none',2200)}
async function post(u,d){try{const r=await fetch(u,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(d||{})});const j=await r.json();if(!j.ok)toast(j.msg||'실패');return j}catch(e){toast('통신 오류');return{ok:false}}}
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
function sstore(k,v){try{localStorage.setItem(k,v)}catch(e){}}function lstore(k){try{return localStorage.getItem(k)}catch(e){return null}}
const nm=u=>u==='guest'?'게스트':u;

/* ---------- 시트 ---------- */
let openSheet=null;
function sheet(id,on){const s=$(id);if(on){if(openSheet&&openSheet!==id)sheet(openSheet,false);openSheet=id;$('scrim').style.display='block';requestAnimationFrame(()=>s.classList.add('on'))}else{s.classList.remove('on');if(openSheet===id){openSheet=null;$('scrim').style.display='none'}}}
$('scrim').onclick=()=>openSheet&&sheet(openSheet,false);
function ask(msg){return new Promise(res=>{$('askMsg').textContent=msg;sheet('ask',true);$('askYes').onclick=()=>{sheet('ask',false);res(true)};$('askNo').onclick=()=>{sheet('ask',false);res(false)}})}

/* ---------- 탭 ---------- */
const TT={meas:'호흡 훈련',hist:'훈련 기록',set:'설정'};
document.querySelectorAll('.tabbar button').forEach(b=>b.onclick=()=>{
  document.querySelectorAll('.tabbar button').forEach(x=>x.classList.toggle('on',x===b));
  document.querySelectorAll('section').forEach(s=>s.classList.toggle('on',s.id==='t-'+b.dataset.t));
  $('ttl').textContent=TT[b.dataset.t];window.scrollTo(0,0);
  if(b.dataset.t==='hist')renderHist();if(b.dataset.t==='meas')draw();
});

/* ---------- 사용자 ---------- */
async function loadUsers(){
  try{users=(await (await fetch('/api/users',{cache:'no-store'})).text()).split('\n').map(s=>s.trim()).filter(Boolean)}catch(e){}
  if(curUser!=='guest'&&!users.includes(curUser))curUser=users[0]||'guest';
  const L=[...users,'guest'];
  $('ulist').innerHTML=L.map(u=>'<button class="u'+(u===curUser?' on':'')+'" data-u="'+esc(u)+'"><span class="av'+(u==='guest'?' g':'')+'">'+esc(nm(u)[0])+'</span>'+esc(nm(u))+(u==='guest'?' <span class="muted">(기록 구분 안 함)</span>':'')+'</button>').join('');
  document.querySelectorAll('#ulist [data-u]').forEach(b=>b.onclick=()=>{setUser(b.dataset.u);sheet('uSheet',false)});
  $('ulist2').innerHTML=users.map(u=>'<div class="li"><span class="av">'+esc(u[0])+'</span><label>'+esc(u)+'</label><button class="btn danger" data-del="'+esc(u)+'" style="padding:7px 12px;font-size:13px">삭제</button></div>').join('')||'<div class="li muted">등록된 사용자 없음</div>';
  document.querySelectorAll('[data-del]').forEach(b=>b.onclick=async()=>{if(await ask(b.dataset.del+' 님을 목록에서 삭제할까요? 기록은 남습니다.'))post('/api/users/del',{name:b.dataset.del}).then(loadUsers)});
  paintUser();
}
function paintUser(){['','2'].forEach(k=>{$('uAv'+k).textContent=nm(curUser)[0];$('uAv'+k).classList.toggle('g',curUser==='guest');$('uName'+k).textContent=nm(curUser)})}
function setUser(u){curUser=u;sstore('sbuser',u);paintUser();loadUsers();renderHist();paintLast();paintEval()}
$('uBtn').onclick=$('uBtn2').onclick=()=>{if(st.st&&st.st!=='idle')return toast('훈련 중에는 바꿀 수 없음');sheet('uSheet',true)};
async function addUser(inp){const n=inp.value.trim();if(!n)return toast('이름을 입력하세요');
  const j=await post('/api/users/add',{name:n});if(j.ok){inp.value='';await loadUsers();setUser(n);sheet('uSheet',false);toast(n+' 님 등록됨')}}
$('uAdd').onclick=()=>addUser($('uNew'));$('uAdd2').onclick=()=>addUser($('uNew2'));

/* ---------- 기록 데이터 ---------- */
function parseRows(t){return t.replace(/^﻿/,'').trim().split('\n').slice(1).filter(Boolean).map(l=>{const c=l.split(',');
  return{id:+c[0],dt:c[1],user:c[2],lv:+String(c[3]).replace('L',''),cyc:+c[4],dur:+c[5],pk:+c[6],mean:+c[7],inh:+c[8],inr:+c[9],cv:+c[10],score:+c[11],sP:+c[12],sR:+c[13],sC:+c[14],md:c[15]==='eval'?1:0,xmax:+c[16]||0,vol:+c[17]||0}})}
async function loadRows(){try{rows=parseRows(await (await fetch('/api/sessions',{cache:'no-store'})).text())}catch(e){}}
const userRows=u=>rows.filter(r=>r.user===u&&!r.md).sort((a,b)=>a.id-b.id);   // 훈련만
const evalRows=u=>rows.filter(r=>r.user===u&&r.md&&r.cyc>0).sort((a,b)=>a.id-b.id);    // 평가만 (날숨 0회 = 중단, 기준·비교 제외)
const EVAL_LV=2;
const dateOf=r=>r.dt.startsWith('uptime')?'날짜 미설정':r.dt.slice(0,10);
const timeOf=r=>r.dt.startsWith('uptime')?'—':r.dt.slice(11,16);
function dayLabel(d){if(d==='날짜 미설정')return d;const t=new Date(),p=n=>String(n).padStart(2,'0'),f=x=>x.getFullYear()+'-'+p(x.getMonth()+1)+'-'+p(x.getDate());
  if(d===f(t))return '오늘';const y=new Date(t);y.setDate(t.getDate()-1);if(d===f(y))return '어제';const w='일월화수목금토'[new Date(d+'T00:00').getDay()];return +d.slice(5,7)+'월 '+(+d.slice(8))+'일 ('+w+')'}

/* ---------- 결과지 ---------- */
function delta(cur,prev,better,dg){if(prev===undefined||prev===null||isNaN(prev))return '<span class="nt">—</span>';
  const d=cur-prev;if(Math.abs(d)<Math.pow(10,-dg)/2)return '<span class="nt">0</span>';
  const good=better===0?null:(better>0?d>0:d<0);return '<span class="'+(good===null?'nt':(good?'up':'dn'))+'">'+(d>0?'▲':'▼')+Math.abs(d).toFixed(dg)+'</span>'}
const avg=(a,k)=>a.length?a.reduce((s,r)=>s+r[k],0)/a.length:undefined;
function recommend(r){
  if(r.user==='guest')return '게스트 기록은 단계 추천 없음';
  const same=userRows(r.user).filter(x=>x.id<=r.id&&x.lv===r.lv),l3=same.slice(-3),l2=same.slice(-2);
  if(l3.length===3&&l3.every(x=>x.score>=85)&&r.lv<4)return '▲ L'+r.lv+' 3회 연속 85점 이상 — L'+(r.lv+1)+' 도전 추천';
  if(l2.length===2&&l2.every(x=>x.score<50)&&r.lv>1)return '▼ L'+r.lv+' 2회 연속 50점 미만 — L'+(r.lv-1)+' 추천';
  return '● L'+r.lv+' 유지 (같은 단계 3회 연속 85점 이상이면 상향)';
}
function ringSvg(v,max,col,size,w){const r=size/2-w/2-1,c=2*Math.PI*r;return '<svg viewBox="0 0 '+size+' '+size+'"><circle cx="'+size/2+'" cy="'+size/2+'" r="'+r+'" fill="none" stroke="var(--line)" stroke-width="'+w+'"/><circle cx="'+size/2+'" cy="'+size/2+'" r="'+r+'" fill="none" stroke="'+col+'" stroke-width="'+w+'" stroke-linecap="round" stroke-dasharray="'+c.toFixed(1)+'" stroke-dashoffset="'+(c*(1-Math.min(1,v/max))).toFixed(1)+'"/></svg>'}
function reportHTML(r){
  const all=userRows(r.user).filter(x=>x.id<r.id),hist=all.filter(x=>x.lv===r.lv),prev=hist[hist.length-1];
  const A=k=>avg(hist,k),f=(v,d)=>v===undefined||isNaN(v)?'—':v.toFixed(d);
  const L=[['압력 유지 %',r.inr,'inr',1,0],['호기 평균',r.mean,'mean',0,1],['호기 최대',r.pk,'pk',0,1],['흡기 최대',r.inh,'inh',0,1],['리듬 CV',r.cv,'cv',-1,2],['호흡 횟수',r.cyc,'cyc',1,0],['시간 s',r.dur,'dur',0,0]];
  const sc=r.score>=85?'var(--ok)':r.score>=50?'var(--acc)':'var(--acc2)';
  return '<div class="row"><span class="av'+(r.user==='guest'?' g':'')+'">'+esc(nm(r.user)[0])+'</span><b style="font-size:18px">'+esc(nm(r.user))+' 님 결과지</b><span class="sp"></span><span class="muted">#'+r.id+'</span></div>'+
  '<div class="muted" style="margin:4px 0 12px">'+esc(r.dt.startsWith('uptime')?'시각 미설정':r.dt.slice(0,16))+' · L'+r.lv+' · 통산 '+(all.length+1)+'회차</div>'+
  '<div class="card"><div class="score"><div class="big">'+ringSvg(r.score,100,sc,104,10)+'<b>'+r.score+'</b></div><div class="sp">'+
  '<div class="muted">L'+r.lv+' 지난번 대비 <b>'+delta(r.score,prev&&prev.score,1,0)+'</b></div>'+
  '<div class="sub"><span>압력 유지</span><div class="bar"><i style="width:'+r.sP*2+'%"></i></div><span>'+r.sP+'/50</span></div>'+
  '<div class="sub"><span>리듬</span><div class="bar"><i style="width:'+(r.sR/30*100)+'%;background:var(--acc2)"></i></div><span>'+r.sR+'/30</span></div>'+
  '<div class="sub"><span>횟수</span><div class="bar"><i style="width:'+r.sC*5+'%;background:var(--mute)"></i></div><span>'+r.sC+'/20</span></div></div></div>'+
  '<div class="rec">'+recommend(r)+'</div></div>'+
  '<div class="card"><table><thead><tr><th>항목</th><th>이번</th><th>지난번</th><th>변화</th><th>평균</th></tr></thead><tbody>'+
  L.map(([n,v,k,b,d])=>'<tr><td>'+n+'</td><td><b>'+f(v,d)+'</b></td><td>'+f(prev&&prev[k],d)+'</td><td>'+delta(v,prev&&prev[k],b,d)+'</td><td>'+f(A(k),d)+'</td></tr>').join('')+
  '</tbody></table><div class="muted" style="margin-top:6px">지난번 · 평균 = 같은 단계(L'+r.lv+') 이전 '+hist.length+'회 · 압력 Pa · 초록 = 개선</div></div>';
}
const EM=[['근력','최대 날숨 차압','pk','Pa',1],['지속','최대 날숨 시간','xmax','s',1],['날숨량','날숨량 지수','vol','',1]];
function evalBase(r){const E=evalRows(r.user).filter(x=>x.lv===r.lv&&x.id<=r.id);return{E,base:E[0],prev:E.length>1?E[E.length-2]:null}}
function ctrlNow(u,id){const T=userRows(u).filter(x=>x.id<id).slice(-5);return T.length?avg(T,'inr'):undefined}
function evalHTML(r){
  const {E,base,prev}=evalBase(r),first=base.id===r.id,ctl=ctrlNow(r.user,r.id),f=(v,d)=>v===undefined||isNaN(v)?'—':v.toFixed(d);
  const pct=k=>base[k]>0?r[k]/base[k]*100:100,bar=p=>Math.max(2,Math.min(100,p/2));
  const nx=r.dt.startsWith('uptime')?null:new Date(r.dt.slice(0,10)+'T00:00');if(nx)nx.setDate(nx.getDate()+7);
  return '<div class="row"><span class="av'+(r.user==='guest'?' g':'')+'">'+esc(nm(r.user)[0])+'</span><b style="font-size:18px">'+esc(nm(r.user))+' 님 호흡근 평가</b><span class="sp"></span><span class="muted">#'+r.id+'</span></div>'+
  '<div class="muted" style="margin:4px 0 12px">'+esc(r.dt.startsWith('uptime')?'시각 미설정':r.dt.slice(0,16))+' · L'+r.lv+' 고정 · '+E.length+'번째 평가</div>'+
  '<div class="card"><div class="row"><b>기준 대비</b><span class="sp"></span><span class="muted">'+(first?'이번 평가 = 기준 100%':'기준 '+esc(dateOf(base).slice(5))+' = 100%')+'</span></div>'+
  EM.map(([n,s,k,u,dg])=>{const p=pct(k);return '<div class="met"><div class="k"><b>'+n+'</b><span>'+s+'</span></div><div class="mbar"><i style="width:'+bar(p)+'%;'+(p>=100?'':'background:var(--acc2)')+'"></i><u></u></div><div class="v">'+p.toFixed(0)+'%<small>'+f(r[k],dg)+(u?' '+u:'')+'</small></div></div>'}).join('')+
  '<div class="met"><div class="k"><b>조절력</b><span>최근 훈련 5회 유지율</span></div><div class="mbar"><i style="width:'+(ctl===undefined?0:Math.min(100,ctl))+'%;background:var(--mute)"></i></div><div class="v">'+(ctl===undefined?'—':ctl.toFixed(0)+'%')+'<small>훈련 기록</small></div></div>'+
  '<div class="muted" style="font-size:12px">점선 = 기준(첫 평가) · 막대 끝 = 기준의 200%</div>'+
  '<div class="rec">'+(first?'● 첫 평가 완료 — 이 결과가 앞으로의 비교 기준':'근력 '+delta(r.pk,prev&&prev.pk,1,1)+' Pa · 지속 '+delta(r.xmax,prev&&prev.xmax,1,1)+' s — 지난 평가 대비')+(nx?'<div class="muted" style="margin-top:6px;font-weight:600">다음 평가 권장일: '+(nx.getMonth()+1)+'월 '+nx.getDate()+'일</div>':'')+'</div></div>'+
  '<div class="card"><table><thead><tr><th>평가일</th><th>근력 Pa</th><th>지속 s</th><th>날숨량</th></tr></thead><tbody>'+
  E.slice(-6).reverse().map(x=>'<tr><td>'+(x.id===r.id?'<b>':'')+esc(dateOf(x)==='날짜 미설정'?'#'+x.id:dateOf(x).slice(5))+(x.id===r.id?'</b>':'')+'</td><td>'+x.pk.toFixed(1)+'</td><td>'+x.xmax.toFixed(1)+'</td><td>'+x.vol.toFixed(1)+'</td></tr>').join('')+
  '</tbody></table><div class="muted" style="margin-top:6px">같은 사용자 · L'+r.lv+' 평가끼리 비교 · 진단값이 아닌 개인 변화 추적용 상대 지표</div></div>';
}
async function openDetail(id){
  const r=rows.find(x=>x.id===id);if(!r||(r.md&&!r.cyc))return;
  $('rBody').innerHTML=r.md?evalHTML(r):reportHTML(r);$('mCsv').href='/raw.csv?id='+id;sheet('rSheet',true);$('mWaveInfo').textContent=' 불러오는 중…';
  const c=$('mWave');c.getContext('2d').clearRect(0,0,c.width,c.height);
  try{const res=await fetch('/raw.csv?id='+id,{cache:'no-store'});if(!res.ok)throw 0;
    const pts=(await res.text()).trim().split('\n').slice(1).map(l=>l.split(',').map(Number));
    const lo=cfg&&!r.md?cfg.lo[r.lv-1]:0,hi=cfg&&!r.md?cfg.hi[r.lv-1]:0;
    $('mWaveInfo').textContent=' · '+(pts.length/HZ).toFixed(0)+' s'+(r.md?' · 최대 노력 날숨':' · 목표 '+lo+'~'+hi+' Pa');setTimeout(()=>drawWave(c,pts,lo,hi),260);showAnalysis(r,pts,lo,hi);
  }catch(e){$('mWaveInfo').textContent=' · 파형 파일 없음 (저장공간 확보로 삭제됨)';$('aCard').style.display='none'}
}
$('rClose').onclick=()=>sheet('rSheet',false);
/* ---------- 세션 분석 (파형 → 1회별 지표) ---------- */
function segCycles(pts,thr){ // 펌웨어와 같은 히스테리시스(thr / thr*0.5)
  thr=thr||(cfg?cfg.thr:1);const rel=thr*0.5,C=[];let ph='rest',st=0,pk=0,sum=0,n=0,inh=0,inhSt=0,lastEnd=null;
  for(let i=0;i<pts.length;i++){const t=pts[i][0],v=pts[i][1];
    if(ph!=='exh'&&v>thr){if(ph==='inh')inh=t-inhSt;ph='exh';st=t;pk=0;sum=0;n=0}
    else if(ph!=='inh'&&v<-thr){ph='inh';inhSt=t;inh=0}
    if(ph==='exh'){sum+=v;n++;if(v>pk)pk=v;if(v<rel){const d=t-st;if(d>=0.3)C.push({t:st,dur:d,pk,mean:sum/n,gap:lastEnd===null?null:st-lastEnd,inh});lastEnd=t;inh=0;ph=v<-thr?'inh':'rest';if(ph==='inh')inhSt=t}}
    else if(ph==='inh'&&v>-rel){inh=t-inhSt;ph='rest'}
  }
  return C;
}
function riseTime(pts,c,lo){ // 호기 시작 → 목표 하한 도달 시간
  for(const p of pts){if(p[0]<c.t)continue;if(p[0]>c.t+c.dur)return null;if(p[1]>=lo)return p[0]-c.t}return null;
}
function sessionAnalysis(r,pts,lo,hi){
  const C=segCycles(pts);if(C.length<2)return null;
  const avg=a=>a.reduce((s,x)=>s+x,0)/a.length,k=Math.min(3,Math.floor(C.length/2));
  const head=avg(C.slice(0,k).map(c=>c.pk)),tail=avg(C.slice(-k).map(c=>c.pk)),fatigue=head>0?tail/head:1;
  const exh=avg(C.map(c=>c.dur)),inhs=C.map(c=>c.inh).filter(x=>x>0.2),inh=inhs.length?avg(inhs):null;
  const rises=C.map(c=>riseTime(pts,c,lo)).filter(x=>x!==null),rise=rises.length?avg(rises):null;
  const pks=C.map(c=>c.pk),mu=avg(pks),sd=Math.sqrt(avg(pks.map(x=>(x-mu)*(x-mu)))),pkcv=mu>0?sd/mu:0;
  const over=C.filter(c=>c.pk>hi*1.15).length,under=C.filter(c=>c.pk<lo).length;
  return{C,fatigue,exh,inh,rise,pkcv,over,under,k};
}
function sessionInsight(a,r,lo,hi){
  const o=[];
  if(a.fatigue<0.8)o.push(['w','후반 '+a.k+'회 압력이 전반보다 <b>'+((1-a.fatigue)*100).toFixed(0)+'%</b> 낮음 → 지구력 부족, 단계 유지 · 횟수 유지하며 반복']);
  else if(a.fatigue<0.9)o.push(['','후반 압력 <b>'+((1-a.fatigue)*100).toFixed(0)+'%</b> 낮음 — 가벼운 피로, 정상 범위']);
  else if(a.fatigue>1.15)o.push(['','후반으로 갈수록 압력 상승 (<b>+'+((a.fatigue-1)*100).toFixed(0)+'%</b>) → 초반 준비 호흡 1~2회 추가']);
  else o.push(['','전반 · 후반 압력 차 <b>'+(Math.abs(1-a.fatigue)*100).toFixed(0)+'%</b> — 세션 내내 일정']);
  if(r.md)return o;
  if(a.under>=Math.ceil(a.C.length*0.4))o.push(['w',a.under+'회가 목표 하한 미달 → 단계가 높음, 하향 검토']);
  else if(a.over>=Math.ceil(a.C.length*0.4))o.push(['w',a.over+'회가 목표 상한 15% 초과 → 단계가 낮음, 다음 단계 가능']);
  if(a.pkcv>0.2)o.push(['w','호기마다 세기 편차 큼 (CV '+(a.pkcv*100).toFixed(0)+'%) → 같은 힘으로 일정하게']);
  if(a.rise!==null&&a.rise>0.8)o.push(['','목표 도달까지 평균 <b>'+a.rise.toFixed(1)+' s</b> → 시작을 더 빠르게']);
  if(a.inh!==null&&a.exh/a.inh<1.5)o.push(['','날숨:들숨 = '+(a.exh/a.inh).toFixed(1)+':1 → 날숨을 더 길게 (목표 2:1 이상)']);
  return o;
}
function drawCycles(c,C,lo,hi){
  const dpr=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;if(!W)return;c.width=W*dpr;c.height=H*dpr;
  const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);
  const P={l:28,b:16,t:6},w=W-P.l-6,h=H-P.b-P.t,m=Math.max(hi*1.3,...C.map(x=>x.pk))*1.05,y=v=>P.t+h-v/m*h;
  g.fillStyle=css('--band');g.fillRect(P.l,y(hi),w,y(lo)-y(hi));
  const bw=w/C.length*0.62;
  C.forEach((x,i)=>{const cx=P.l+(i+0.5)*w/C.length;g.fillStyle=x.pk<lo?css('--acc2'):x.pk>hi*1.15?css('--bad'):css('--acc');g.fillRect(cx-bw/2,y(x.pk),bw,y(0)-y(x.pk));
    g.fillStyle=css('--mute');g.font='10px sans-serif';g.textAlign='center';g.fillText(i+1,cx,H-3)});
  g.textAlign='left';g.fillText(m.toFixed(0),2,P.t+8);g.fillText('0',2,y(0));
  g.strokeStyle=css('--line');g.beginPath();g.moveTo(P.l,y(0));g.lineTo(W,y(0));g.stroke();
}
function showAnalysis(r,pts,lo,hi){
  const card=$('aCard'),a=sessionAnalysis(r,pts,lo,hi);
  if(!a){card.style.display='none';return}
  card.style.display='block';$('aInfo').textContent=' · 호기 '+a.C.length+'회 · 1회별 최대 압력';
  const f=(v,d,u)=>v===null||v===undefined?'—':v.toFixed(d)+(u||'');
  $('aKpi').innerHTML='<div><b>'+(a.fatigue*100).toFixed(0)+'%</b><span>후반/전반 압력<br>(피로 지수)</span></div><div><b>'+f(a.exh,1,' s')+'</b><span>평균 날숨 시간</span></div><div><b>'+(a.inh?(a.exh/a.inh).toFixed(1)+':1':'—')+'</b><span>날숨:들숨</span></div>'
    +(r.md?'':'<div><b>'+f(a.rise,1,' s')+'</b><span>목표 도달 시간</span></div><div><b>'+(a.pkcv*100).toFixed(0)+'%</b><span>세기 편차 (CV)</span></div><div><b>'+a.under+' / '+a.over+'</b><span>미달 / 초과 횟수</span></div>');
  $('aIns').innerHTML=sessionInsight(a,r,lo,hi).map(([k,t])=>'<div class="ins '+k+'">'+t+'</div>').join('');
  setTimeout(()=>drawCycles($('mCyc'),a.C,r.md?0:lo,r.md?0:hi),280);
}
function drawWave(c,pts,lo,hi){
  const dpr=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;if(!W)return;c.width=W*dpr;c.height=H*dpr;
  const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);
  const T=pts.length?pts[pts.length-1][0]:1;let m=Math.max(5,hi*1.3);pts.forEach(p=>m=Math.max(m,Math.abs(p[1])*1.1));
  const P={l:30,b:16},w=W-P.l-4,h=H-P.b,x=t=>P.l+t/T*w,y=v=>h/2-v/m*(h/2-4);
  g.fillStyle=css('--band');g.fillRect(P.l,y(hi),w,y(lo)-y(hi));
  g.strokeStyle=css('--line');g.lineWidth=1;g.beginPath();g.moveTo(P.l,h/2);g.lineTo(W,h/2);g.stroke();
  g.fillStyle=css('--mute');g.font='11px sans-serif';g.fillText('+'+m.toFixed(0),2,10);g.fillText('-'+m.toFixed(0),2,h-2);
  for(let t=0;t<=T;t+=10)g.fillText(t+'s',x(t)-6,H-2);
  seg(g,pts.map(p=>[x(p[0]),y(p[1]),p[1]]),1.6);
}
function seg(g,P,lw){ // 부호별 색 (호기 청록 · 흡기 주황)
  const a=css('--acc'),b=css('--acc2');g.lineWidth=lw;g.lineJoin='round';
  for(let i=1;i<P.length;i++){g.strokeStyle=(P[i][2]+P[i-1][2])>=0?a:b;g.beginPath();g.moveTo(P[i-1][0],P[i-1][1]);g.lineTo(P[i][0],P[i][1]);g.stroke()}
}
function paintLast(){
  const R=userRows(curUser),r=R[R.length-1],b=$('lastBtn');
  if(!r){b.style.display='none';return}
  b.style.display='flex';b.innerHTML='<span class="badge" style="background:'+(LVC[r.lv-1]||'#888')+'">L'+r.lv+'</span><span class="sp"><b>최근 결과지</b><div class="muted">'+dayLabel(dateOf(r))+' '+timeOf(r)+' · '+r.cyc+'회 · 유지 '+r.inr.toFixed(0)+'%</div></span><span class="sc">'+r.score+'</span>';
  b.onclick=()=>openDetail(r.id);
}
function evPct(r){const b=evalRows(r.user).filter(x=>x.lv===r.lv)[0];return b&&b.pk>0?r.pk/b.pk*100:100}
function paintEval(){
  const E=evalRows(curUser),r=E[E.length-1],s=$('evSum');
  $('evLast').textContent=r?'최근 '+dayLabel(dateOf(r))+' · 근력 '+evPct(r).toFixed(0)+'%':(curUser==='guest'?'사용자 선택 필요':'기록 없음');
  if(!r){s.style.display='none';return}
  s.style.display='flex';s.innerHTML='<span class="badge ev">평가</span><span class="sp"><b>호흡근 평가 리포트</b><div class="muted">'+E.length+'회 · 최근 '+dayLabel(dateOf(r))+' · 근력 '+r.pk.toFixed(1)+' Pa · 지속 '+r.xmax.toFixed(1)+' s</div></span><span class="sc">'+evPct(r).toFixed(0)+'<small style="font-size:13px">%</small></span>';
  s.onclick=()=>openDetail(r.id);
}
async function showLatest(){await loadRows();renderHist();paintLast();paintEval();const r=rows.find(x=>x.id===st.lastId);if(r)openDetail(r.id)}

/* ---------- 기록 탭 ---------- */
function renderHist(){
  const R=userRows(curUser);
  $('sN').textContent=R.length;$('sLast').textContent=R.length?R[R.length-1].score:'—';$('sBest').textContent=R.length?Math.max(...R.map(r=>r.score)):'—';
  let html='',day='';
  rows.filter(r=>r.user===curUser).sort((a,b)=>b.id-a.id).forEach(r=>{const d=dateOf(r);if(d!==day){day=d;html+='<div class="day">'+dayLabel(d)+'</div>'}
    if(r.md&&!r.cyc){html+='<div class="item" style="opacity:.6"><span class="badge ev">평가</span><span class="sp"><b>'+timeOf(r)+' · 평가 중단</b><div class="muted">날숨 감지 없음 — 기준 · 비교에서 제외</div></span></div>';return}
    if(r.md){html+='<button class="item" data-id="'+r.id+'"><span class="badge ev">평가</span><span class="sp"><b>'+timeOf(r)+' · 호흡근 평가</b><div class="muted">L'+r.lv+' · 근력 '+r.pk.toFixed(1)+' Pa · 지속 '+r.xmax.toFixed(1)+' s · 날숨량 '+r.vol.toFixed(1)+'</div></span><span class="sc">'+evPct(r).toFixed(0)+'<small style="font-size:13px">%</small></span></button>';return}
    html+='<button class="item" data-id="'+r.id+'"><span class="badge" style="background:'+(LVC[r.lv-1]||'#888')+'">L'+r.lv+'</span><span class="sp"><b>'+timeOf(r)+'</b><div class="muted">'+r.cyc+'회 · 호기 평균 '+r.mean.toFixed(1)+' Pa · 유지 '+r.inr.toFixed(0)+'%</div></span><span class="sc">'+r.score+'</span></button>'});
  $('hlist').innerHTML=html||'<div class="card muted" style="text-align:center">아직 기록 없음 — 훈련 탭에서 시작</div>';
  document.querySelectorAll('#hlist .item').forEach(t=>t.onclick=()=>openDetail(+t.dataset.id));
  drawTrend(R);paintEval();periodAnalysis(R);
}

/* ---------- 기간 분석 ---------- */
const dayMs=86400000,dateOnly=r=>r.dt.startsWith('uptime')?null:new Date(r.dt.slice(0,10)+'T00:00');
function slope(arr){ // 1차 회귀 기울기 (x = 회차)
  const n=arr.length;if(n<3)return null;const mx=(n-1)/2,my=arr.reduce((a,b)=>a+b,0)/n;let num=0,den=0;
  arr.forEach((y,i)=>{num+=(i-mx)*(y-my);den+=(i-mx)*(i-mx)});return den?num/den:0;
}
function periodAnalysis(R){
  const card=$('pCard'),dated=R.filter(r=>dateOnly(r));
  if(R.length<2){$('pKpi').innerHTML='';$('pTl').innerHTML='';$('pIns').innerHTML='<div class="ins">훈련 2회 이상 쌓이면 추세 · 빈도 · 단계 이력을 분석</div>';$('eCard').style.display='none';return}
  const now=new Date();now.setHours(0,0,0,0);
  const inWin=(r,a,b)=>{const d=dateOnly(r);if(!d)return false;const k=(now-d)/dayMs;return k>=a&&k<b};
  const cur=R.filter(r=>inWin(r,0,14)),prev=R.filter(r=>inWin(r,14,28));
  const avg=(a,k)=>a.length?a.reduce((s,r)=>s+r[k],0)/a.length:null;
  const days=new Set(cur.map(r=>dateOf(r))).size;
  // 연속일
  let streak=0;{const ds=new Set(dated.map(r=>dateOf(r)));const p=n=>String(n).padStart(2,'0');for(let i=0;i<60;i++){const d=new Date(now-i*dayMs),k=d.getFullYear()+'-'+p(d.getMonth()+1)+'-'+p(d.getDate());if(ds.has(k))streak++;else if(i>0)break}}
  const sl=slope(R.slice(-10).map(r=>r.score)),dsc=avg(cur,'score')!==null&&avg(prev,'score')!==null?avg(cur,'score')-avg(prev,'score'):null;
  const dinr=avg(cur,'inr')!==null&&avg(prev,'inr')!==null?avg(cur,'inr')-avg(prev,'inr'):null;
  const f=(v,d,pre)=>v===null?'—':(pre&&v>0?'+':'')+v.toFixed(d);
  $('pKpi').innerHTML='<div><b>'+days+'일</b><span>최근 14일 훈련일</span></div><div><b>'+streak+'일</b><span>연속 훈련</span></div><div><b>'+f(dsc,0,1)+'</b><span>평균 점수 변화<br>(이전 14일 대비)</span></div>'
    +'<div><b>'+f(dinr,0,1)+'%p</b><span>압력 유지율 변화</span></div><div><b>'+(sl===null?'—':f(sl,1,1))+'</b><span>회당 점수 기울기<br>(최근 10회)</span></div><div><b>'+(R[R.length-1].lv>R[0].lv?'L'+R[0].lv+'→L'+R[R.length-1].lv:'L'+R[R.length-1].lv)+'</b><span>단계 이력</span></div>';
  // 진급 타임라인
  const tl=[];let lv=null;R.forEach(r=>{if(r.lv!==lv){lv=r.lv;tl.push('<span style="background:'+LVC[lv-1]+'">L'+lv+' '+(dateOf(r)==='날짜 미설정'?'#'+r.id:dateOf(r).slice(5))+'</span>')}});
  $('pTl').innerHTML=tl.length>1?'<div class="muted" style="margin-top:8px;font-size:12px">단계 변경 시점</div><div class="tl">'+tl.join('')+'</div>':'';
  // 해석
  const ins=[];
  if(days===0)ins.push(['w','최근 14일 훈련 없음 → 재평가 후 한 단계 낮춰 재시작 권장']);
  else if(days<4)ins.push(['w','최근 14일 훈련 '+days+'일 — 주 3회 이상이면 변화가 보임']);
  else ins.push(['','최근 14일 훈련 <b>'+days+'일</b>'+(streak>=3?' · '+streak+'일 연속':'')+' — 빈도 양호']);
  if(sl!==null){if(sl>0.8)ins.push(['','최근 10회 점수 상승 추세 (<b>회당 +'+sl.toFixed(1)+'</b>)']);else if(sl<-0.8)ins.push(['w','최근 10회 점수 하락 추세 (회당 '+sl.toFixed(1)+') → 단계 하향 또는 휴식 검토']);else ins.push(['','최근 10회 점수 정체 (회당 '+(sl>=0?'+':'')+sl.toFixed(1)+') → 같은 단계 3회 85점 이상이면 상향'])}
  if(dinr!==null&&dinr>=5)ins.push(['','압력 유지율 <b>+'+dinr.toFixed(0)+'%p</b> — 목표 범위 안에서 버티는 시간 증가']);
  const E=evalRows(curUser);
  if(E.length>=2){const b=E[0],l=E[E.length-1],g=b.pk>0?(l.pk/b.pk-1)*100:0,wk=Math.max(1,Math.round((dateOnly(l)-dateOnly(b))/dayMs/7));
    const tr=R.filter(r=>dateOnly(r)&&dateOnly(r)>=dateOnly(b)&&dateOnly(r)<=dateOnly(l)).length;
    ins.push([g>=0?'':'w','평가 '+E.length+'회 · '+wk+'주간 근력 <b>'+(g>0?'+':'')+g.toFixed(0)+'%</b>, 그 사이 훈련 '+tr+'회'+(tr>0?' (훈련 '+(tr/wk).toFixed(1)+'회/주)':'')])}
  $('pIns').innerHTML=ins.map(([k,t])=>'<div class="ins '+k+'">'+t+'</div>').join('');
  drawEvalTrend(E);
}
function drawEvalTrend(E){
  const card=$('eCard');if(E.length<2){card.style.display='none';return}card.style.display='block';
  const c=$('aEval');if(!c.clientWidth){setTimeout(()=>drawEvalTrend(E),200);return}
  const dpr=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;c.width=W*dpr;c.height=H*dpr;const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);
  const b=E[0],S=[['pk','근력',css('--acc')],['xmax','지속',css('--acc2')],['vol','날숨량',css('--ok')]];
  const ser=S.map(([k])=>E.map(r=>b[k]>0?r[k]/b[k]*100:100)),mx=Math.max(130,...ser.flat())*1.05,mn=Math.min(80,...ser.flat())*0.95;
  const P={l:30,r:8,t:8,b:18},w=W-P.l-P.r,h=H-P.t-P.b,x=i=>P.l+(E.length===1?w/2:i*w/(E.length-1)),y=v=>P.t+h-(v-mn)/(mx-mn)*h;
  g.font='11px sans-serif';g.strokeStyle=css('--line');g.lineWidth=1;g.fillStyle=css('--mute');
  [100,Math.floor(mx/10)*10].forEach(v=>{g.beginPath();g.moveTo(P.l,y(v));g.lineTo(W-P.r,y(v));g.stroke();g.fillText(v+'%',2,y(v)+4)});
  g.setLineDash([4,3]);g.strokeStyle=css('--mute');g.beginPath();g.moveTo(P.l,y(100));g.lineTo(W-P.r,y(100));g.stroke();g.setLineDash([]);
  ser.forEach((a,si)=>{g.strokeStyle=S[si][2];g.lineWidth=2;g.beginPath();a.forEach((v,i)=>i?g.lineTo(x(i),y(v)):g.moveTo(x(i),y(v)));g.stroke();g.fillStyle=S[si][2];a.forEach((v,i)=>{g.beginPath();g.arc(x(i),y(v),3.5,0,7);g.fill()})});
  g.fillStyle=css('--mute');g.fillText(dateOf(E[0]).slice(5),P.l,H-3);const t=dateOf(E[E.length-1]).slice(5);g.fillText(t,W-P.r-g.measureText(t).width,H-3);
  $('eLeg').innerHTML=S.map(([k,n,col])=>'<span><i style="background:'+col+'"></i>'+n+' <b>'+(ser[S.findIndex(z=>z[0]===k)].slice(-1)[0]).toFixed(0)+'%</b></span>').join('');
}
function drawTrend(R){
  const c=$('trend');if(!c.clientWidth)return;const dpr=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;
  c.width=W*dpr;c.height=H*dpr;const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);
  const P={l:26,r:8,t:8,b:18},w=W-P.l-P.r,h=H-P.t-P.b,y=v=>P.t+h-v/100*h;
  g.font='11px sans-serif';g.fillStyle=css('--mute');g.strokeStyle=css('--line');g.lineWidth=1;
  [0,50,100].forEach(v=>{g.beginPath();g.moveTo(P.l,y(v));g.lineTo(W-P.r,y(v));g.stroke();g.fillText(v,2,y(v)+4)});
  const D=R.slice(-30);if(!D.length){g.fillText('기록 없음',W/2-24,H/2);return}
  const x=i=>P.l+(D.length===1?w/2:i*w/(D.length-1));
  g.strokeStyle=css('--acc');g.lineWidth=2;g.beginPath();D.forEach((r,i)=>i?g.lineTo(x(i),y(r.score)):g.moveTo(x(i),y(r.score)));g.stroke();
  D.forEach((r,i)=>{g.fillStyle=LVC[r.lv-1]||'#888';g.beginPath();g.arc(x(i),y(r.score),4,0,7);g.fill()});
  g.fillStyle=css('--mute');g.fillText(dateOf(D[0]).slice(5),P.l,H-3);if(D.length>1){const t=dateOf(D[D.length-1]).slice(5);g.fillText(t,W-P.r-g.measureText(t).width,H-3)}
}

/* ---------- 실시간 ---------- */
async function poll(){
  if(polling)return;polling=true;
  try{const j=await (await fetch('/api/live?since='+seq,{cache:'no-store'})).json();
    if(j.seq<seq)buf=[];for(const v of j.p_d)buf.push(v/10);if(buf.length>WIN*2)buf=buf.slice(-WIN);
    seq=j.seq;st=j;failN=0;$('conn').classList.add('on');$('connT').textContent='연결됨';render();
    if(j.lastId!==lastId){const first=lastId===-1;lastId=j.lastId;if(!first&&j.lastId>0)showLatest();else{await loadRows();renderHist();paintLast();paintEval()}}
  }catch(e){if(++failN>3){$('conn').classList.remove('on');$('connT').textContent='연결 끊김'}}
  polling=false;
}
function render(){
  const s=st,pv=Math.abs(s.p)<0.05?0:s.p;$('pv').textContent=(pv>0?'+':'')+pv.toFixed(1);
  const ph=$('ph');ph.className='ph '+s.ph;ph.textContent={exh:'호기',inh:'흡기',rest:'휴식'}[s.ph];
  $('cyc').textContent=s.cyc;$('tc').textContent=s.tc;
  $('ringP').style.strokeDashoffset=(326.7*(1-Math.min(1,s.cyc/s.tc))).toFixed(1);
  $('band').textContent=s.lo+'~'+s.hi;$('el').textContent=s.st==='run'?(s.el/1000).toFixed(0)+' s':'';
  const go=$('go'),who=nm(curUser);
  const ev=s.md==='eval';
  if(s.st==='run'){go.textContent='정지';go.classList.add('stop');$('hint').textContent=ev?'평가 — 최대한 세게, 길게 내쉬기':'초록 띠 안에서 길게 내쉬기'}
  else if(s.st==='tare'){go.textContent='영점';go.classList.add('stop');$('hint').textContent=(ev?'평가 준비 — ':'')+'입을 떼고 잠시 대기'}
  else if(s.st==='save'){go.textContent='저장';go.classList.remove('stop');$('hint').textContent='결과 저장 중'}
  else{go.textContent='시작';go.classList.remove('stop');$('hint').textContent=who+' · 시작하면 1초 영점 후 측정'}
  go.disabled=!s.sens||s.st==='save'||(s.mv&&s.st==='idle')||pendingEval;
  if(pendingEval&&s.st==='idle'&&!s.mv&&s.lv===EVAL_LV){pendingEval=false;startEval()}
  const eb=$('evGo');eb.disabled=!s.sens||s.st!=='idle'||s.mv||pendingEval;eb.textContent=pendingEval?'L2로 이동 중…':(ev&&s.st!=='idle'?'평가 진행 중':'평가 시작');
  $('evCard').style.outline=ev&&s.st!=='idle'?'2px solid var(--deep)':'none';
  const busy=s.st!=='idle'||s.mv;
  document.querySelectorAll('#lv button').forEach(b=>{b.classList.toggle('on',+b.dataset.l===s.lv);b.disabled=busy||!s.homed});
  $('tare').disabled=s.st!=='idle';$('mv').textContent=s.mv?'디스크 회전 중…':(s.homed?'':'원점 미설정');$('lvTxt').textContent=s.homed?'현재 L'+s.lv:'';
  const w=[];if(!s.sens)w.push('센서(SDP31) 연결 확인 — SDA 21 · SCL 22 · 풀업 4.7 kΩ');
  if(!s.homed)w.push('디스크 원점 미설정 — 설정 › 디스크 원점');
  if(!s.tok)w.push('영점 중 흔들림 — 입을 떼고 영점 다시 잡기');
  if(!s.ts)w.push('장치 시각 미설정 — 화면을 새로고침하면 휴대폰 시각으로 맞춰짐');
  const wd=$('warn');wd.innerHTML=w.map(x=>'⚠ '+x).join('<br>');wd.style.display=w.length?'block':'none';
  draw();
}
function draw(){
  const c=$('cv');if(!c.clientWidth)return;const dpr=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;
  if(c.width!==Math.round(W*dpr)){c.width=W*dpr;c.height=H*dpr}
  const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);g.clearRect(0,0,W,H);
  const d=buf.slice(-WIN);let m=Math.max(5,(st.hi||10)*1.3);for(const v of d)m=Math.max(m,Math.abs(v)*1.1);
  const y=v=>H/2-v/m*(H/2-6);
  if(!(st.md==='eval'&&st.st!=='idle')){g.fillStyle=css('--band');g.fillRect(0,y(st.hi||0),W,y(st.lo||0)-y(st.hi||0))}
  g.strokeStyle=css('--line');g.lineWidth=1;g.beginPath();g.moveTo(0,H/2);g.lineTo(W,H/2);g.stroke();
  g.fillStyle=css('--mute');g.font='11px sans-serif';g.fillText('호기 +'+m.toFixed(0),4,12);g.fillText('흡기 −'+m.toFixed(0),4,H-4);
  seg(g,d.map((v,i)=>[W-(d.length-1-i)*W/(WIN-1),y(v),v]),2.4);
}

/* ---------- 설정 ---------- */
async function loadCfg(){
  try{cfg=await (await fetch('/api/config',{cache:'no-store'})).json();const c=cfg;
  $('rng').innerHTML=[0,1,2,3].map(i=>'<div class="li"><span class="badge" style="width:30px;height:30px;border-radius:9px;font-size:12px;background:'+LVC[i]+'">L'+(i+1)+'</span><label>Ø'+(8-i)+'</label><div class="pair"><input id="lo'+i+'" type="number" step="0.5" inputmode="decimal" value="'+c.lo[i]+'"><input id="hi'+i+'" type="number" step="0.5" inputmode="decimal" value="'+c.hi[i]+'"></div></div>').join('');
  $('thr').value=c.thr;$('tcIn').value=c.tc;$('inv').value=c.inv;$('spr').value=c.spr;$('sms').value=c.sms;$('mdir').value=c.mdir;
  $('sys').textContent='FW '+c.fw+' · Wi-Fi '+c.ssid+' · 저장공간 '+(c.fsUsed/1024).toFixed(0)+' / '+(c.fsTotal/1024).toFixed(0)+' KB · 기록 '+rows.length+'건';
  }catch(e){}
}
$('go').onclick=()=>{if(st.st==='idle')post('/api/start',{name:curUser});else post('/api/stop')};
let pendingEval=false;
function startEval(){post('/api/start',{name:curUser,mode:'eval'}).then(j=>j.ok&&toast('평가 시작 — 1초 영점 후 최대 노력 3회'))}
$('evGo').onclick=async()=>{
  if(curUser==='guest')return toast('평가는 사용자 선택 후 가능 (개인 기준 비교)');
  if(st.st!=='idle'||st.mv)return;
  if(st.lv===EVAL_LV)return startEval();
  if(!st.homed)return toast('디스크 원점 설정 필요');
  const j=await post('/api/level',{l:EVAL_LV});if(j.ok){pendingEval=true;render()}
};
$('evRep').onclick=()=>{const E=evalRows(curUser);if(!E.length)return toast(curUser==='guest'?'사용자를 먼저 선택하세요':'평가 기록 없음 — 평가 시작');openDetail(E[E.length-1].id)};
$('tare').onclick=()=>post('/api/tare').then(j=>j.ok&&toast('영점 완료 (1초)'));
document.querySelectorAll('#lv button').forEach(b=>b.onclick=()=>post('/api/level',{l:b.dataset.l}));
document.querySelectorAll('[data-j]').forEach(b=>b.onclick=()=>post('/api/jog',{n:b.dataset.j}));
$('home').onclick=()=>post('/api/home').then(j=>j.ok&&toast('L1(Ø8) 원점 저장됨'));
$('save').onclick=()=>{const d={thr:$('thr').value,tc:$('tcIn').value,inv:$('inv').value,spr:$('spr').value,sms:$('sms').value,mdir:$('mdir').value};
  for(let i=0;i<4;i++){d['lo'+i]=$('lo'+i).value;d['hi'+i]=$('hi'+i).value}post('/api/config',d).then(j=>{if(j.ok){toast('저장됨');loadCfg()}})};
$('del').onclick=async()=>{if(await ask('모든 측정 기록과 파형을 삭제할까요? 되돌릴 수 없음 (사용자 목록은 유지)'))post('/api/delete_all',{confirm:'yes'}).then(async()=>{await loadRows();renderHist();paintLast();loadCfg()})};

/* ---------- 시작 ---------- */
(async()=>{
  curUser=lstore('sbuser')||'guest';
  post('/api/time',{epoch:Math.floor(Date.now()/1000),tz:-new Date().getTimezoneOffset()});
  await loadUsers();await loadRows();await loadCfg();renderHist();paintLast();paintEval();
  setInterval(poll,200);poll();window.addEventListener('resize',()=>{draw();renderHist()});
})();
</script></body></html>
)HTML";
