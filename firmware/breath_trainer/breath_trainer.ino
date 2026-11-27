// =====================================================================
//  스마트 호흡 훈련기 펌웨어 v1.0  (SB-001-C Rev.H)
//  ESP32 단독 동작: 측정 + 모터 + 저장 + 웹(SoftAP)  — 노트북·인터넷 불필요
//
//  보드   : ESP32 Dev Module (arduino-esp32 core 3.x)
//  파티션 : Default 4MB with spiffs (LittleFS 영역 1.4 MB 사용)
//  라이브러리 : 추가 설치 없음 (WiFi, WebServer, DNSServer, LittleFS, Preferences, Wire 내장)
//
//  구조
//   core1 sensorTask (prio 3) : SDP31 100 Hz → 필터 → 호기/흡기 판정 → 세션
//   core1 motorTask  (prio 2) : 단계 변경 명령 큐 → 28BYJ-48 회전
//   loop()                    : 웹서버, DNS, 세션 파일 저장, 배터리, 시리얼 명령
//
//  시리얼 명령 (115200, 와이파이 문제 시 백업 시연용)
//   s 훈련 시작  e 평가 시작  x 정지  t 영점  1~4 단계  h 현재위치=원점(L1)  ? 상태
// =====================================================================
#include "config.h"
#include "sdp31.h"
#include "motor.h"
#include "breath.h"
#include "store.h"
#include "web.h"

void printStatus() {
  Serial.printf("[ST] sens=%d st=%s ph=%s p=%.2fPa cyc=%d/%d L%u homed=%d mv=%d batt=%.2fV(%d%%) fs=%d err=%lu\n",
    sensorOk, stName(), phName(), (float)pNow, (int)nCycles, sessTarget(), mLevel + 1, mHomed, mMoving,
    (float)battV, (int)battPct, fsOk, (unsigned long)i2cErrors);
}

void serialCmd() {
  while (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case 's': if (sensorOk && sState == S_IDLE && !pendingSave) { strcpy(pendingUser, "serial"); pendingMode = 0; sessMode = 0; reqStart = true; } break;
      case 'e': if (sensorOk && sState == S_IDLE && !pendingSave) { strcpy(pendingUser, "serial"); pendingMode = 1; sessMode = 1; reqStart = true; } break;
      case 'x': reqStop = true; break;
      case 't': reqTare = true; break;
      case 'h': motorSend(MC_HOME, 0); break;
      case '1': case '2': case '3': case '4':
        if (mHomed && sState == S_IDLE && !mMoving) motorSend(MC_LEVEL, c - '1'); break;
      case '?': printStatus(); break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\n=== Smart Breath Trainer FW %s ===\n", FW_VERSION);
  analogSetPinAttenuation(PIN_BATT, ADC_11db);
  loadSettings();
  fsBegin();
  motorBegin();
  breathBegin();
  webBegin();
  battUpdate();
  printStatus();
}

void loop() {
  webLoop();
  serialCmd();

  // 세션 저장 (파일 쓰기는 측정 태스크가 아닌 여기서)
  if (pendingSave) {
    Result r;
    portENTER_CRITICAL(&gMux); r = cur; portEXIT_CRITICAL(&gMux);
    nowString(r.when, sizeof r.when, (uint32_t)r.durS);   // 시작 시각
    saveSession(r);
    last = r;
    Serial.printf("[SESSION] id=%lu L%u cycles=%d score=%d (P%d R%d C%d) in=%.0f%% cv=%.2f\n",
      (unsigned long)r.id, r.level + 1, r.cycles, r.score, r.sP, r.sR, r.sC, r.inRange, r.cv);
    pendingSave = false;
    sState = S_IDLE;
  }

  // 배터리 2 s, 시리얼 파형 10 Hz (아두이노 플로터용)
  static uint32_t tB = 0, tP = 0;
  uint32_t now = millis();
  if (now - tB >= 2000) { tB = now; battUpdate(); }
  if (now - tP >= 100)  { tP = now; Serial.printf("dp:%.2f\n", (float)pNow); }
  delay(1);
}
