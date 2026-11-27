// =====================================================================
//  store.h — LittleFS 저장, 시간(휴대폰에서 받음), 배터리
//  /sessions.csv   : 세션 요약 1줄/회 (UTF-8 BOM, 엑셀 호환)
//  /s/000012.csv   : 세션 원시 파형 (20 Hz, t_s,dp_pa)
// =====================================================================
#pragma once
#include <LittleFS.h>
#include <time.h>

#define SUM_PATH "/sessions.csv"
static const char SUM_HEADER[] =
  "\xEF\xBB\xBFid,datetime,user,level,cycles,duration_s,exh_peak_pa,exh_mean_pa,"
  "inh_peak_pa,in_range_pct,rhythm_cv,score,score_pressure,score_rhythm,score_cycles,"
  "mode,exh_max_s,vol_idx\n";

bool     fsOk = false;
uint32_t nextId = 1;

// ---------- 시간 ----------
volatile bool timeSet = false;
int32_t  tzMin = 540;                 // KST 기본

void setTimeFromPhone(uint32_t epoch, int32_t tz) {
  struct timeval tv = { (time_t)epoch, 0 };
  settimeofday(&tv, nullptr);
  tzMin = tz; timeSet = true;
}

void nowString(char *out, size_t n, uint32_t secAgo = 0) {
  if (!timeSet) { snprintf(out, n, "uptime+%lus", (unsigned long)(millis() / 1000 - secAgo)); return; }
  time_t t = time(nullptr) - secAgo + tzMin * 60;
  struct tm tmv; gmtime_r(&t, &tmv);
  strftime(out, n, "%Y-%m-%d %H:%M:%S", &tmv);
}

// ---------- 배터리 ----------
volatile float battV = 0;
volatile int   battPct = -1;          // -1 = 미연결/측정불가

int liPct(float v) {
  static const float V[] = {3.30f, 3.50f, 3.60f, 3.70f, 3.75f, 3.80f, 3.90f, 4.00f, 4.10f, 4.20f};
  static const int   P[] = {0,     5,     10,    25,    40,    50,    65,    80,    92,    100};
  if (v <= V[0]) return 0;
  for (int i = 1; i < 10; i++) if (v <= V[i]) return P[i-1] + (int)((v - V[i-1]) / (V[i] - V[i-1]) * (P[i] - P[i-1]));
  return 100;
}

void battUpdate() {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(PIN_BATT);
  float v = (mv / 16.0f) * 2.0f / 1000.0f;   // 1:1 분압
  battV = v;
  battPct = (v < 2.5f) ? -1 : liPct(v);
}

// ---------- 파일 ----------
// v1.2 이하 기록 파일: 머리글만 새 형식으로 교체 (기존 행은 그대로, 없는 칸 = 훈련으로 처리)
void migrateHeader() {
  File f = LittleFS.open(SUM_PATH, "r");
  if (!f) return;
  String h = f.readStringUntil('\n');
  if (h.indexOf("mode") >= 0) { f.close(); return; }
  File g = LittleFS.open("/sessions.tmp", "w");
  if (!g) { f.close(); return; }
  g.print(SUM_HEADER);
  uint8_t b[256]; size_t n;
  while ((n = f.read(b, sizeof b)) > 0) g.write(b, n);
  f.close(); g.close();
  LittleFS.remove(SUM_PATH);
  LittleFS.rename("/sessions.tmp", SUM_PATH);
  Serial.println("[FS] 기록 머리글 v1.3 형식으로 변경");
}

void fsBegin() {
  fsOk = LittleFS.begin(true);              // 실패 시 자동 포맷
  if (!fsOk) { Serial.println("[FS] LittleFS 실패"); return; }
  if (!LittleFS.exists("/s")) LittleFS.mkdir("/s");
  if (!LittleFS.exists(SUM_PATH)) { File f = LittleFS.open(SUM_PATH, "w"); f.print(SUM_HEADER); f.close(); }
  else migrateHeader();
  prefs.begin("sb", true); nextId = prefs.getUInt("sid", 1); prefs.end();
}

void rawPath(uint32_t id, char *out, size_t n) { snprintf(out, n, "/s/%06lu.csv", (unsigned long)id); }

// 남은 공간이 need 보다 작으면 가장 오래된 파형 파일부터 삭제
void pruneRaw(size_t need) {
  for (int guard = 0; guard < 500; guard++) {
    if (LittleFS.totalBytes() - LittleFS.usedBytes() >= need) return;
    File d = LittleFS.open("/s");
    if (!d) return;
    String oldest; File e;
    while ((e = d.openNextFile())) {
      String n = e.name(); e.close();
      if (oldest.length() == 0 || n < oldest) oldest = n;   // 000012.csv 형식 → 문자열 비교 = 번호 비교
    }
    d.close();
    if (oldest.length() == 0) return;
    LittleFS.remove(String("/s/") + oldest);
  }
}

// ---------- 사용자 목록 (/users.txt, 한 줄에 한 명) ----------
#define USERS_PATH "/users.txt"
#define MAX_USERS  30

int userList(String *out, int maxN) {
  int n = 0;
  File f = LittleFS.open(USERS_PATH, "r");
  if (!f) return 0;
  while (f.available() && n < maxN) {
    String l = f.readStringUntil('\n'); l.trim();
    if (l.length()) out[n++] = l;
  }
  f.close();
  return n;
}

// 0 성공, 1 이미 있음, 2 인원 초과, 3 저장 실패
int userAdd(const char *name) {
  String u[MAX_USERS]; int n = userList(u, MAX_USERS);
  for (int i = 0; i < n; i++) if (u[i] == name) return 1;
  if (n >= MAX_USERS) return 2;
  File f = LittleFS.open(USERS_PATH, "a");
  if (!f) return 3;
  f.print(name); f.print('\n'); f.close();
  return 0;
}

bool userDel(const char *name) {
  String u[MAX_USERS]; int n = userList(u, MAX_USERS);
  File f = LittleFS.open(USERS_PATH, "w");
  if (!f) return false;
  for (int i = 0; i < n; i++) if (u[i] != name) { f.print(u[i]); f.print('\n'); }
  f.close();
  return true;
}

// 세션 저장 (loop 에서 호출)
void saveSession(Result &r) {
  r.id = nextId++;
  prefs.begin("sb", false); prefs.putUInt("sid", nextId); prefs.end();
  if (!fsOk) { r.saved = false; return; }

  // 1) 요약
  File f = LittleFS.open(SUM_PATH, "a");
  if (f) {
    f.printf("%lu,%s,%s,L%u,%d,%.1f,%.1f,%.1f,%.1f,%.0f,%.3f,%d,%d,%d,%d,%s,%.1f,%.2f\n",
             (unsigned long)r.id, r.when, r.user, r.level + 1, r.cycles, r.durS,
             r.exhPeak, r.exhMean, r.inhPeak, r.inRange, r.cv, r.score, r.sP, r.sR, r.sC,
             r.mode ? "eval" : "train", r.exhMaxS, r.volIdx);
    f.close();
  }
  // 2) 원시 파형 — 공간이 모자라면 오래된 파형부터 삭제 (요약은 유지)
  size_t need = sLen * 12 + 32 * 1024;
  pruneRaw(need);
  if (LittleFS.totalBytes() - LittleFS.usedBytes() > need) {
    char path[20]; rawPath(r.id, path, sizeof path);
    File g = LittleFS.open(path, "w");
    if (g) {
      g.print("t_s,dp_pa\n");
      uint32_t n = sLen;
      char line[24];
      for (uint32_t i = 0; i < n; i++) {
        int len = snprintf(line, sizeof line, "%.2f,%.1f\n", i / (float)LIVE_HZ, sbuf[i] / 10.0f);
        g.write((const uint8_t *)line, len);
      }
      g.close();
    }
  }
  r.saved = true;
}

void deleteAll() {
  File d = LittleFS.open("/s");
  if (d) {
    File e;
    while ((e = d.openNextFile())) {
      String p = String("/s/") + e.name();
      e.close();
      LittleFS.remove(p);
    }
    d.close();
  }
  File f = LittleFS.open(SUM_PATH, "w"); f.print(SUM_HEADER); f.close();
}
