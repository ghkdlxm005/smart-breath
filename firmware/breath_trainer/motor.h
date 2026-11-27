// =====================================================================
//  motor.h — 28BYJ-48 + ULN2003, 4공 디스크 회전 (90° = 1단계)
//  - 반스텝, 단방향 회전(백래시 방향 고정), 정지 후 코일 OFF
//  - 단계·이동중 플래그를 NVS 에 저장 → 이동 중 전원 차단 시 '원점 필요' 표시
//  - 디스크: 0° Ø8(L1) / 90° Ø7(L2) / 180° Ø6(L3) / 270° Ø5(L4)
// =====================================================================
#pragma once

enum MotorCmdType : uint8_t { MC_LEVEL, MC_JOG, MC_HOME };
struct MotorCmd { MotorCmdType type; int32_t val; };

QueueHandle_t motorQ;
volatile bool    mMoving = false;
volatile bool    mHomed  = false;   // 위치를 알고 있는가
volatile uint8_t mLevel  = 0;       // 0..3 (화면 표시 L1..L4)
int32_t  mQuarter = 0;              // 누적 90° 횟수 (단방향 증가)
int32_t  mPos     = 0;              // 누적 반스텝
uint8_t  mPhase   = 0;              // 코일 상(0..7)

static const uint8_t HALF[8][4] = {
  {1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},
  {0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}
};
static const uint8_t MPINS[4] = {PIN_IN1, PIN_IN2, PIN_IN3, PIN_IN4};

void coilsOff() { for (int i = 0; i < 4; i++) digitalWrite(MPINS[i], LOW); }

void stepOnce(int dir) {
  if (cfg.mdir) dir = -dir;
  mPhase = (mPhase + (dir > 0 ? 1 : 7)) & 7;
  for (int i = 0; i < 4; i++) digitalWrite(MPINS[i], HALF[mPhase][i]);
  vTaskDelay(pdMS_TO_TICKS(cfg.stepMs < 1 ? 1 : cfg.stepMs));
}

void saveMotorState(bool moving) {
  prefs.begin("sb", false);
  prefs.putBool("mv", moving);
  prefs.putUChar("lv", mLevel);
  prefs.end();
}

int32_t posOfQuarter(int32_t q) { return lroundf(q * cfg.spr / 4.0f); }

void moveSteps(int32_t n) {
  int dir = n >= 0 ? 1 : -1;
  for (int32_t i = 0; i < labs(n); i++) stepOnce(dir);
  mPos += n;
  coilsOff();
}

void motorTask(void *) {
  MotorCmd c;
  for (;;) {
    if (xQueueReceive(motorQ, &c, portMAX_DELAY) != pdTRUE) continue;
    mMoving = true;
    if (c.type == MC_LEVEL) {
      int target = constrain(c.val, 0, 3);
      int dq = (target - mLevel + 4) % 4;          // 항상 정방향
      if (dq) {
        saveMotorState(true);
        mQuarter += dq;
        moveSteps(posOfQuarter(mQuarter) - mPos);
        mLevel = target;
        saveMotorState(false);
      }
    } else if (c.type == MC_JOG) {                  // 수동 미세조정 (원점 맞추기)
      moveSteps(constrain(c.val, -2048, 2048));
    } else if (c.type == MC_HOME) {                 // 현재 위치 = L1(Ø8)
      mLevel = 0; mQuarter = 0; mPos = 0; mHomed = true;
      saveMotorState(false);
    }
    mMoving = false;
  }
}

void motorBegin() {
  for (int i = 0; i < 4; i++) { pinMode(MPINS[i], OUTPUT); }
  coilsOff();
  prefs.begin("sb", true);
  bool wasMoving = prefs.getBool("mv", false);
  bool known     = prefs.isKey("lv");
  mLevel = prefs.getUChar("lv", 0) & 3;
  prefs.end();
  mHomed   = known && !wasMoving;
  mQuarter = mLevel;
  mPos     = posOfQuarter(mQuarter);
  motorQ = xQueueCreate(4, sizeof(MotorCmd));
  xTaskCreatePinnedToCore(motorTask, "motor", 3072, nullptr, 2, nullptr, 1);
}

bool motorSend(MotorCmdType t, int32_t v) {
  MotorCmd c{t, v};
  return xQueueSend(motorQ, &c, 0) == pdTRUE;
}
