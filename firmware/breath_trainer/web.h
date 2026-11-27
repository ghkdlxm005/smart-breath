// =====================================================================
//  web.h — SoftAP + DNS(캡티브) + 내장 웹서버 (외부 라이브러리 없음)
//  휴대폰/노트북을 SmartBreath-XXXX 에 연결 → http://192.168.4.1
// =====================================================================
#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include "page.h"
#include "icon.h"

WebServer server(80);
DNSServer dns;
char apSsid[24];

// ---------- 유틸 ----------
void sendJson(const String &s, int code = 200) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", s);
}
void ok()                    { sendJson("{\"ok\":true}"); }
void fail(const char *msg)   { sendJson(String("{\"ok\":false,\"msg\":\"") + msg + "\"}", 409); }

void cleanName(String s, char *out, size_t n) {   // CSV 안전: , " 줄바꿈 제거
  s.trim();
  size_t j = 0;
  for (size_t i = 0; i < s.length() && j < n - 1; i++) {
    char c = s[i];
    if (c == ',' || c == '"' || c == '\n' || c == '\r' || c == ';') c = ' ';
    out[j++] = c;
  }
  out[j] = 0;
  // UTF-8 다중바이트 중간에서 잘렸으면 정리
  while (j > 0 && (out[j-1] & 0xC0) == 0x80) j--;
  if (j > 0 && (out[j-1] & 0xC0) == 0xC0) j--;
  out[j] = 0;
  if (!out[0]) strncpy(out, "guest", n);
}

const char *stName() {
  switch (sState) { case S_TARE: return "tare"; case S_RUN: return "run"; case S_SAVE: return "save"; default: return "idle"; }
}
const char *phName() {
  switch (phase) { case PH_EXH: return "exh"; case PH_INH: return "inh"; default: return "rest"; }
}

String resultJson(const Result &r) {
  char b[480];
  snprintf(b, sizeof b,
    "{\"id\":%lu,\"when\":\"%s\",\"user\":\"%s\",\"level\":%u,\"cycles\":%d,\"dur\":%.1f,"
    "\"exhPeak\":%.1f,\"exhMean\":%.1f,\"inhPeak\":%.1f,\"inRange\":%.0f,\"cv\":%.3f,"
    "\"score\":%d,\"sP\":%d,\"sR\":%d,\"sC\":%d,\"mode\":\"%s\",\"exhMax\":%.1f,\"vol\":%.2f,\"saved\":%s}",
    (unsigned long)r.id, r.when, r.user, r.level + 1, r.cycles, r.durS, r.exhPeak, r.exhMean,
    r.inhPeak, r.inRange, r.cv, r.score, r.sP, r.sR, r.sC, r.mode ? "eval" : "train", r.exhMaxS, r.volIdx,
    r.saved ? "true" : "false");
  return String(b);
}

// ---------- 핸들러 ----------
void hLive() {
  uint32_t since = server.hasArg("since") ? strtoul(server.arg("since").c_str(), nullptr, 10) : 0;
  uint32_t head = liveSeq;
  if (since > head || head - since > LIVE_RING - 8) since = head > 100 ? head - 100 : 0;
  if (head - since > 100) since = head - 100;

  String s; s.reserve(1200);
  char b[420];
  uint32_t el = (sState == S_RUN) ? (millis() - sessStartMs) : 0;
  snprintf(b, sizeof b,
    "{\"seq\":%lu,\"from\":%lu,\"hz\":%d,\"st\":\"%s\",\"ph\":\"%s\",\"p\":%.2f,\"cyc\":%d,\"tc\":%d,\"md\":\"%s\","
    "\"lv\":%u,\"mv\":%s,\"homed\":%s,\"sens\":%s,\"bv\":%.2f,\"bp\":%d,\"el\":%lu,\"ts\":%s,"
    "\"lo\":%.1f,\"hi\":%.1f,\"lastId\":%lu,\"err\":%lu,\"tok\":%s,\"p_d\":[",
    (unsigned long)head, (unsigned long)since, LIVE_HZ, stName(), phName(), (float)pNow, (int)nCycles,
    (sState == S_IDLE) ? cfg.target : sessTarget(), (sState != S_IDLE && sessMode) ? "eval" : "train",
    mLevel + 1, mMoving ? "true" : "false", mHomed ? "true" : "false", sensorOk ? "true" : "false",
    (float)battV, (int)battPct, (unsigned long)el, timeSet ? "true" : "false",
    cfg.lo[mLevel], cfg.hi[mLevel], (unsigned long)last.id, (unsigned long)i2cErrors, tareOk ? "true" : "false");
  s += b;
  for (uint32_t i = since; i < head; i++) {
    if (i != since) s += ',';
    s += liveRing[i % LIVE_RING];
  }
  s += "]}";
  sendJson(s);
}

void hStart() {
  if (!sensorOk)            return fail("센서 미연결");
  if (mMoving)              return fail("모터 이동 중");
  if (sState != S_IDLE || pendingSave) return fail("이미 진행 중");
  cleanName(server.arg("name"), pendingUser, sizeof pendingUser);
  pendingMode = (server.arg("mode") == "eval") ? 1 : 0;
  sessMode = pendingMode;
  reqStart = true;
  ok();
}
void hStop() { reqStop = true; ok(); }
void hTare() {
  if (sState != S_IDLE) return fail("세션 중에는 불가");
  reqTare = true; ok();
}
void hLevel() {
  int l = server.arg("l").toInt();
  if (l < 1 || l > 4)          return fail("단계 1~4");
  if (!mHomed)                 return fail("원점 설정 필요");
  if (sState != S_IDLE)        return fail("세션 중에는 변경 불가");
  if (mMoving)                 return fail("모터 이동 중");
  if (fabsf(pNow) > INTERLOCK_PA) return fail("호흡 중에는 변경 불가");
  motorSend(MC_LEVEL, l - 1) ? ok() : fail("명령 대기열 가득");
}
void hJog() {
  if (sState != S_IDLE || mMoving) return fail("지금은 불가");
  motorSend(MC_JOG, server.arg("n").toInt()); ok();
}
void hHome() {
  if (sState != S_IDLE || mMoving) return fail("지금은 불가");
  motorSend(MC_HOME, 0); ok();
}
void hTime() {
  uint32_t e = strtoul(server.arg("epoch").c_str(), nullptr, 10);
  if (e > 1700000000UL) setTimeFromPhone(e, server.hasArg("tz") ? server.arg("tz").toInt() : 540);
  ok();
}
void hResult() { sendJson(resultJson(last)); }

void hConfigGet() {
  char b[420];
  snprintf(b, sizeof b,
    "{\"thr\":%.2f,\"inv\":%d,\"tc\":%d,\"lo\":[%.1f,%.1f,%.1f,%.1f],\"hi\":[%.1f,%.1f,%.1f,%.1f],"
    "\"spr\":%.2f,\"sms\":%d,\"mdir\":%d,\"fw\":\"%s\",\"ssid\":\"%s\",\"fsUsed\":%u,\"fsTotal\":%u}",
    cfg.thr, cfg.invert, cfg.target, cfg.lo[0], cfg.lo[1], cfg.lo[2], cfg.lo[3],
    cfg.hi[0], cfg.hi[1], cfg.hi[2], cfg.hi[3], cfg.spr, cfg.stepMs, cfg.mdir, FW_VERSION, apSsid,
    fsOk ? (unsigned)LittleFS.usedBytes() : 0, fsOk ? (unsigned)LittleFS.totalBytes() : 0);
  sendJson(b);
}
void hConfigSet() {
  if (sState != S_IDLE) return fail("세션 중에는 불가");
  if (server.hasArg("thr"))  cfg.thr    = constrain(server.arg("thr").toFloat(), 0.2f, 20.0f);
  if (server.hasArg("inv"))  cfg.invert = server.arg("inv").toInt() != 0;
  if (server.hasArg("tc"))   cfg.target = constrain(server.arg("tc").toInt(), 1, MAX_CYCLES);
  for (int i = 0; i < 4; i++) {
    String kl = "lo" + String(i), kh = "hi" + String(i);
    if (server.hasArg(kl)) cfg.lo[i] = server.arg(kl).toFloat();
    if (server.hasArg(kh)) cfg.hi[i] = server.arg(kh).toFloat();
  }
  if (server.hasArg("spr"))  cfg.spr    = constrain(server.arg("spr").toFloat(), 1000.0f, 9000.0f);
  if (server.hasArg("sms"))  cfg.stepMs = constrain(server.arg("sms").toInt(), 1, 20);
  if (server.hasArg("mdir")) cfg.mdir   = server.arg("mdir").toInt() != 0;
  saveSettings();
  ok();
}

void hSessionsCsv() {
  if (!fsOk || !LittleFS.exists(SUM_PATH)) return fail("저장소 없음");
  File f = LittleFS.open(SUM_PATH, "r");
  server.sendHeader("Content-Disposition", "attachment; filename=\"sessions.csv\"");
  server.sendHeader("Cache-Control", "no-store");
  server.streamFile(f, "text/csv; charset=utf-8");
  f.close();
}
void hSessionsView() {        // 화면 표 출력용 (BOM 없이 그대로)
  if (!fsOk || !LittleFS.exists(SUM_PATH)) { server.send(200, "text/plain", ""); return; }
  File f = LittleFS.open(SUM_PATH, "r");
  server.sendHeader("Cache-Control", "no-store");
  server.streamFile(f, "text/plain; charset=utf-8");
  f.close();
}
void hRaw() {
  char path[20]; rawPath(strtoul(server.arg("id").c_str(), nullptr, 10), path, sizeof path);
  if (!fsOk || !LittleFS.exists(path)) return fail("파일 없음");
  File f = LittleFS.open(path, "r");
  server.sendHeader("Content-Disposition", String("attachment; filename=\"session_") + server.arg("id") + ".csv\"");
  server.streamFile(f, "text/csv");
  f.close();
}
void hDeleteAll() {
  if (server.arg("confirm") != "yes") return fail("confirm=yes 필요");
  if (sState != S_IDLE) return fail("세션 중에는 불가");
  deleteAll(); ok();
}
void hUsers() {
  String u[MAX_USERS]; int n = fsOk ? userList(u, MAX_USERS) : 0;
  String s; for (int i = 0; i < n; i++) { s += u[i]; s += '\n'; }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain; charset=utf-8", s);
}
void hUserAdd() {
  if (!fsOk) return fail("저장소 오류");
  char name[24]; cleanName(server.arg("name"), name, sizeof name);
  if (!strcmp(name, "guest")) return fail("이름을 입력하세요");
  switch (userAdd(name)) {
    case 0: return ok();
    case 1: return fail("이미 등록된 이름");
    case 2: return fail("최대 30명");
    default: return fail("저장 실패");
  }
}
void hUserDel() {
  char name[24]; cleanName(server.arg("name"), name, sizeof name);
  userDel(name) ? ok() : fail("삭제 실패");
}
void hRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", PAGE_HTML);
}
void hManifest() {            // 홈 화면 추가 (웹 앱)
  server.sendHeader("Cache-Control", "max-age=86400");
  server.send_P(200, "application/manifest+json", MANIFEST_JSON);
}
void hIcon() {
  server.sendHeader("Cache-Control", "max-age=86400");
  server.send_P(200, "image/png", (const char *)ICON_PNG, ICON_PNG_LEN);
}
void hNotFound() {            // 캡티브 포털: 모든 주소 → 메인 페이지
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void webBegin() {
  WiFi.mode(WIFI_AP);
  uint8_t mac[6]; WiFi.softAPmacAddress(mac);
  snprintf(apSsid, sizeof apSsid, "%s%02X%02X", AP_PREFIX, mac[4], mac[5]);
  WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
  WiFi.softAP(apSsid, AP_PASS, AP_CHANNEL, 0, 4);
  WiFi.setSleep(false);
  dns.start(53, "*", IPAddress(192,168,4,1));

  server.on("/", hRoot);
  server.on("/manifest.json", hManifest);
  server.on("/icon.png", hIcon);
  server.on("/api/live", hLive);
  server.on("/api/start", HTTP_POST, hStart);
  server.on("/api/stop", HTTP_POST, hStop);
  server.on("/api/tare", HTTP_POST, hTare);
  server.on("/api/level", HTTP_POST, hLevel);
  server.on("/api/jog", HTTP_POST, hJog);
  server.on("/api/home", HTTP_POST, hHome);
  server.on("/api/time", HTTP_POST, hTime);
  server.on("/api/result", hResult);
  server.on("/api/config", HTTP_GET, hConfigGet);
  server.on("/api/config", HTTP_POST, hConfigSet);
  server.on("/api/sessions", hSessionsView);
  server.on("/sessions.csv", hSessionsCsv);
  server.on("/raw.csv", hRaw);
  server.on("/api/delete_all", HTTP_POST, hDeleteAll);
  server.on("/api/users", HTTP_GET, hUsers);
  server.on("/api/users/add", HTTP_POST, hUserAdd);
  server.on("/api/users/del", HTTP_POST, hUserDel);
  server.onNotFound(hNotFound);
  server.begin();
  Serial.printf("[WiFi] SSID=%s  PASS=%s  →  http://192.168.4.1\n", apSsid, AP_PASS);
}

void webLoop() {
  dns.processNextRequest();
  server.handleClient();
}
