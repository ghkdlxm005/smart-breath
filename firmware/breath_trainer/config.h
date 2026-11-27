// =====================================================================
//  config.h — 핀, 상수, 런타임 설정(NVS 저장)
//  스마트 호흡 훈련기 SB-001-C Rev.H / ESP32 DevKit (WROOM-32)
// =====================================================================
#pragma once
#include <Arduino.h>
#include <Preferences.h>

#define FW_VERSION "1.3.0"

// ---------------- 핀 ----------------
#define PIN_SDA        21
#define PIN_SCL        22
#define PIN_IN1        32   // ULN2003 IN1
#define PIN_IN2        33   // ULN2003 IN2
#define PIN_IN3        25   // ULN2003 IN3
#define PIN_IN4        26   // ULN2003 IN4
#define PIN_BATT       34   // 배터리 분압(100k/100k), 스위치 뒤에서 탭
// GPIO4 : 예비(원점 센서 추가 시)

// ---------------- Wi-Fi (SoftAP) ----------------
#define AP_PREFIX      "SmartBreath-"   // + MAC 끝 4자리
#define AP_PASS        "breath1234"     // 8자 이상
#define AP_CHANNEL     6

// ---------------- 샘플링 ----------------
#define SAMPLE_HZ      100              // 센서 읽기
#define LIVE_DIV       5                // 100/5 = 20 Hz 를 화면·저장용으로
#define LIVE_HZ        (SAMPLE_HZ / LIVE_DIV)
#define LIVE_RING      512              // 화면용 링버퍼(약 25 s)
#define SESSION_MAX_S  180              // 세션 최대 길이
#define EVAL_CYCLES    3                // 평가 모드: 최대 노력 날숨 횟수
#define EVAL_MAX_S     60               // 평가 모드 최대 길이
#define SBUF_LEN       (SESSION_MAX_S * LIVE_HZ)
#define MAX_CYCLES     80
#define TARE_MS        1000             // 세션 시작 영점 시간
#define BOOT_TARE_MS   2000
#define MIN_PHASE_MS   300              // 호기 1회로 인정할 최소 길이
#define INTERLOCK_PA   2.0f             // 이 값 이상 불고 있으면 단계 변경 거부

// ---------------- 런타임 설정 (웹에서 수정, NVS 저장) ----------------
struct Settings {
  float thr       = 1.0f;     // 호기/흡기 판정 임계값 [Pa]
  bool  invert    = false;    // 부호 반전 (호기가 - 로 나오면 true)
  int   target    = 10;       // 목표 호흡 횟수
  float lo[4]     = {12, 7, 4, 2};   // 단계별 목표 호기 평균 하한 [Pa] (잠정)
  float hi[4]     = {24, 12, 7, 4};  // 상한 [Pa] (잠정)
  float spr       = 4075.77f; // 28BYJ-48 반스텝/회전
  int   stepMs    = 2;        // 반스텝 간격 [ms]
  bool  mdir      = false;    // 모터 방향 반전
};

Settings cfg;
Preferences prefs;

void loadSettings() {
  prefs.begin("sb", true);
  cfg.thr    = prefs.getFloat("thr", cfg.thr);
  cfg.invert = prefs.getBool("inv", cfg.invert);
  cfg.target = prefs.getInt("tc", cfg.target);
  for (int i = 0; i < 4; i++) {
    char k[4];
    snprintf(k, sizeof k, "l%d", i); cfg.lo[i] = prefs.getFloat(k, cfg.lo[i]);
    snprintf(k, sizeof k, "h%d", i); cfg.hi[i] = prefs.getFloat(k, cfg.hi[i]);
  }
  cfg.spr    = prefs.getFloat("spr", cfg.spr);
  cfg.stepMs = prefs.getInt("sms", cfg.stepMs);
  cfg.mdir   = prefs.getBool("mdir", cfg.mdir);
  prefs.end();
}

void saveSettings() {
  prefs.begin("sb", false);
  prefs.putFloat("thr", cfg.thr);
  prefs.putBool("inv", cfg.invert);
  prefs.putInt("tc", cfg.target);
  for (int i = 0; i < 4; i++) {
    char k[4];
    snprintf(k, sizeof k, "l%d", i); prefs.putFloat(k, cfg.lo[i]);
    snprintf(k, sizeof k, "h%d", i); prefs.putFloat(k, cfg.hi[i]);
  }
  prefs.putFloat("spr", cfg.spr);
  prefs.putInt("sms", cfg.stepMs);
  prefs.putBool("mdir", cfg.mdir);
  prefs.end();
}

// 공유 데이터 보호용 스핀락
portMUX_TYPE gMux = portMUX_INITIALIZER_UNLOCKED;
