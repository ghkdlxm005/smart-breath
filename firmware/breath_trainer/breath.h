// =====================================================================
//  breath.h — 100 Hz 측정 태스크, 호기/흡기 판정, 세션·점수
//  부호: + = 호기(내쉼), - = 흡기(들숨)
// =====================================================================
#pragma once

enum SessState : uint8_t { S_IDLE, S_TARE, S_RUN, S_SAVE };
enum Phase     : uint8_t { PH_REST, PH_EXH, PH_INH };

struct Cycle {            // 호기 1회
  uint32_t tStart;        // 세션 시작 기준 [ms]
  uint16_t durMs;
  float    peak, mean;    // 호기 최대/평균 [Pa]
  float    inhPeak;       // 직전 흡기 최대 크기 [Pa, 양수]
  uint16_t nIn, nAll;     // 목표 띠 안 샘플 수 / 호기 전체 샘플 수
  float    vol;           // 날숨량 지수 = ∫√ΔP dt [Pa^0.5·s] (유량 ∝ √ΔP, 보정 전 상대값)
};

struct Result {
  uint32_t id = 0;
  char     when[24] = "";
  char     user[24] = "";
  uint8_t  level = 0;
  int      cycles = 0;
  float    durS = 0, exhPeak = 0, exhMean = 0, inhPeak = 0;
  float    inRange = 0, cv = 0;
  int      score = 0, sP = 0, sR = 0, sC = 0;
  uint8_t  mode = 0;                     // 0 = 훈련, 1 = 평가
  float    exhMaxS = 0, volIdx = 0;      // 최장 날숨 [s] / 최대 날숨량 지수
  bool     saved = false;
};

// ---- 공유 상태 (gMux 로 보호) ----
volatile bool     sensorOk  = false;
volatile float    pNow      = 0;         // 필터 값 [Pa]
volatile Phase    phase     = PH_REST;
volatile SessState sState   = S_IDLE;
volatile int      nCycles   = 0;
volatile uint32_t sessStartMs = 0;
volatile bool     reqStart = false, reqStop = false, reqTare = false;
volatile bool     pendingSave = false;
volatile uint32_t i2cErrors = 0;
volatile bool     tareOk = true;         // 마지막 영점이 안정적이었나

int16_t  liveRing[LIVE_RING];           // 0.1 Pa 단위
volatile uint32_t liveSeq = 0;          // 다음에 쓸 일련번호

int16_t  sbuf[SBUF_LEN];                // 세션 원시(20 Hz, 0.1 Pa)
volatile uint32_t sLen = 0;
Cycle    cyc[MAX_CYCLES];
Result   cur, last;                     // 진행 중 / 마지막 결과
char     pendingUser[24] = "";
uint8_t  sessLevel = 0;
volatile uint8_t pendingMode = 0;       // 다음 세션 모드 (웹에서 지정)
volatile uint8_t sessMode = 0;          // 진행 중 세션 모드
inline int sessTarget() { return sessMode ? EVAL_CYCLES : cfg.target; }

float    offsetPa = 0;

// ---------- 점수 ----------
void computeScore(Result &r, int n, uint32_t durMs, uint8_t lv) {
  r.mode   = sessMode;
  r.cycles = n;
  r.durS   = durMs / 1000.0f;
  r.level  = lv;
  float sumM = 0, pk = 0, ipk = 0; uint32_t inN = 0, allN = 0;
  for (int i = 0; i < n; i++) {
    sumM += cyc[i].mean;
    if (cyc[i].peak > pk) pk = cyc[i].peak;
    if (cyc[i].inhPeak > ipk) ipk = cyc[i].inhPeak;
    inN += cyc[i].nIn; allN += cyc[i].nAll;
    if (cyc[i].durMs / 1000.0f > r.exhMaxS) r.exhMaxS = cyc[i].durMs / 1000.0f;
    if (cyc[i].vol > r.volIdx) r.volIdx = cyc[i].vol;
  }
  r.exhPeak = pk; r.inhPeak = ipk;
  r.exhMean = n ? sumM / n : 0;
  r.inRange = allN ? 100.0f * inN / allN : 0;     // 호기 시간 중 목표 띠 안 비율
  // 리듬: 호기 시작 간격의 변동계수(CV)
  float cv = 1.0f;
  if (n >= 3) {
    float s = 0, s2 = 0; int m = n - 1;
    for (int i = 1; i < n; i++) { float d = (cyc[i].tStart - cyc[i-1].tStart) / 1000.0f; s += d; s2 += d*d; }
    float mu = s / m, var = s2 / m - mu*mu;
    cv = mu > 0 ? sqrtf(var > 0 ? var : 0) / mu : 1.0f;
  }
  r.cv = cv;
  r.sP = lroundf(50.0f * r.inRange / 100.0f);
  r.sR = lroundf(30.0f * fmaxf(0.0f, 1.0f - cv / 0.5f));
  r.sC = lroundf(20.0f * fminf(1.0f, (float)n / (sessTarget() > 0 ? sessTarget() : 1)));
  r.score = r.sP + r.sR + r.sC;
  if (r.mode) { r.score = r.sP = r.sR = r.sC = 0; }   // 평가는 점수 대신 지표(근력·지속·날숨량)
}

// ---------- 측정 태스크 ----------
void sensorTask(void *) {
  TickType_t wake = xTaskGetTickCount();
  float ema = 0; bool emaInit = false;
  int failRun = 0;
  uint32_t nextTry = 0;
  // 영점
  float tareSum = 0, tareSq = 0; int tareN = 0; uint32_t tareEnd = millis() + BOOT_TARE_MS; bool taring = true;
  // 위상
  Phase ph = PH_REST;
  uint32_t exhStart = 0; float exhSum = 0, exhSq = 0; int exhN = 0, exhIn = 0; float exhPk = 0; float inhPk = 0;
  // 20 Hz 다운샘플
  float accLive = 0; int accN = 0;

  for (;;) {
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(1000 / SAMPLE_HZ));
    uint32_t now = millis();

    // 센서 미연결 → 1 s 마다 재시도
    if (!sensorOk) {
      if (now >= nextTry) { sensorOk = sdpBegin(); nextTry = now + 1000;
        if (sensorOk) { taring = true; tareSum = 0; tareSq = 0; tareN = 0; tareEnd = now + BOOT_TARE_MS; } }
      continue;
    }
    float raw;
    if (!sdpRead(raw)) {
      i2cErrors = i2cErrors + 1;
      if (++failRun >= 5) { sensorOk = false; failRun = 0; }
      continue;                                   // 이번 샘플은 건너뜀
    }
    failRun = 0;
    if (cfg.invert) raw = -raw;

    // 요청 처리
    if (reqTare && sState == S_IDLE) { reqTare = false; taring = true; tareSum = 0; tareSq = 0; tareN = 0; tareEnd = now + TARE_MS; }
    if (reqStart && sState == S_IDLE && !pendingSave) {
      reqStart = false; sState = S_TARE; taring = true; tareSum = 0; tareSq = 0; tareN = 0; tareEnd = now + TARE_MS;
    }
    reqStart = false;

    // 영점 진행
    if (taring) {
      tareSum += raw; tareSq += raw * raw; tareN++;
      if (now >= tareEnd) {
        taring = false;
        // 영점 중 흔들림(호흡)이 크면 기존 영점 유지
        float mu = tareN ? tareSum / tareN : 0, var = tareN ? tareSq / tareN - mu * mu : 0;
        // SDP31 영점오차는 ±0.2 Pa 수준 → 3 Pa 넘게 벗어나면 불고 있는 것으로 판단
        tareOk = (tareN > 10) && (var < 0.8f * 0.8f) && (fabsf(mu) < 3.0f);
        if (tareOk) offsetPa = mu;
        emaInit = false;
        if (sState == S_TARE) {                     // 세션 시작
          portENTER_CRITICAL(&gMux);
          sState = S_RUN; sessStartMs = now; sLen = 0; nCycles = 0;
          cur = Result(); strncpy(cur.user, pendingUser, sizeof cur.user - 1); sessLevel = mLevel; sessMode = pendingMode;
          portEXIT_CRITICAL(&gMux);
          ph = PH_REST; inhPk = 0;
        }
      }
    }

    float p = raw - offsetPa;
    if (!emaInit) { ema = p; emaInit = true; }
    ema += 0.25f * (p - ema);                     // ≈ 4샘플 평활
    pNow = ema;

    // 화면용 20 Hz
    accLive += ema; accN++;
    if (accN >= LIVE_DIV) {
      float v = accLive / accN; accLive = 0; accN = 0;
      int16_t q = (int16_t)constrain(lroundf(v * 10), -32000, 32000);
      portENTER_CRITICAL(&gMux);
      liveRing[liveSeq % LIVE_RING] = q; liveSeq = liveSeq + 1;
      if (sState == S_RUN && sLen < SBUF_LEN) { sbuf[sLen] = q; sLen = sLen + 1; }
      portEXIT_CRITICAL(&gMux);
    }

    // 위상 판정 (히스테리시스)
    float thr = cfg.thr, rel = cfg.thr * 0.5f;
    bool running = (sState == S_RUN);
    uint32_t tRel = now - sessStartMs;
    if (ph != PH_EXH && ema > thr) {
      ph = PH_EXH; exhStart = tRel; exhSum = 0; exhSq = 0; exhN = 0; exhIn = 0; exhPk = 0;
    } else if (ph != PH_INH && ema < -thr) {
      ph = PH_INH; inhPk = 0;
    }
    if (ph == PH_EXH) {
      exhSum += ema; exhSq += sqrtf(fmaxf(ema, 0.0f)); exhN++; if (ema > exhPk) exhPk = ema;
      if (ema >= cfg.lo[sessLevel] && ema <= cfg.hi[sessLevel]) exhIn++;
      if (ema < rel) {                              // 호기 종료
        uint32_t dur = tRel - exhStart;
        if (running && dur >= MIN_PHASE_MS && nCycles < MAX_CYCLES) {
          Cycle &c = cyc[nCycles];
          c.tStart = exhStart; c.durMs = dur; c.peak = exhPk;
          c.mean = exhN ? exhSum / exhN : 0; c.inhPeak = inhPk;
          c.nIn = exhIn; c.nAll = exhN; c.vol = exhSq / SAMPLE_HZ;
          nCycles = nCycles + 1; inhPk = 0;
        }
        ph = (ema < -thr) ? PH_INH : PH_REST;
      }
    } else if (ph == PH_INH) {
      if (-ema > inhPk) inhPk = -ema;
      if (ema > -rel) ph = PH_REST;
    }
    phase = ph;

    // 세션 종료 조건
    if (running) {
      bool done = reqStop || (sessTarget() > 0 && nCycles >= sessTarget() && ph != PH_EXH)
                  || tRel >= (sessMode ? EVAL_MAX_S : SESSION_MAX_S) * 1000UL;
      if (done) {
        reqStop = false;
        computeScore(cur, nCycles, tRel, sessLevel);
        sState = S_SAVE; pendingSave = true;       // 파일 저장은 loop() 에서
      }
    } else if (sState == S_TARE && reqStop) { reqStop = false; sState = S_IDLE; taring = false; }
    else reqStop = false;
  }
}

void breathBegin() {
  xTaskCreatePinnedToCore(sensorTask, "sensor", 4096, nullptr, 3, nullptr, 1);
}
