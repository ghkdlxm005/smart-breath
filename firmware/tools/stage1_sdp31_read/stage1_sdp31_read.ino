/* ============================================================
 *  스마트 호흡 훈련기 — 펌웨어 1단계: SDP31 차압 센서 읽기
 *  SB-001-C Rev.G
 *
 *  하는 일
 *    1) I2C 스캔으로 센서 주소 확인
 *    2) SDP31 연속 측정 시작 (차압 모드, 읽을 때까지 평균)
 *    3) 100 Hz로 읽어서 시리얼 출력
 *    4) 부팅 직후 2초간 무호흡 상태로 두면 자동 영점 보정
 *
 *  결선
 *    SDP31 VDD -> 3V3      SDA -> GPIO21 (+4.7k 풀업 -> 3V3)
 *    SDP31 GND -> GND      SCL -> GPIO22 (+4.7k 풀업 -> 3V3)
 *
 *  부호 규약
 *    + = 호기(날숨), - = 흡기(들숨)
 *    반대로 나오면 INVERT_SIGN 을 true 로 바꾸거나 튜브 두 개를 바꿔 끼울 것
 * ============================================================ */

#include <Wire.h>

#define PIN_SDA   21
#define PIN_SCL   22

static const uint8_t  SDP_ADDR     = 0x21;   // SDP31 기본 주소 (스캔 결과로 확인)
static const uint16_t CMD_START_DP = 0x3615; // 연속 측정 · 차압 · 읽을 때까지 평균
static const uint16_t CMD_STOP     = 0x3FF9;

static const bool     INVERT_SIGN  = false;  // 날숨이 음수로 나오면 true
static const uint32_t SAMPLE_US    = 10000;  // 100 Hz
static const uint32_t TARE_MS      = 2000;   // 부팅 후 영점 측정 구간

float    g_scale  = 60.0f;   // SDP31 기본 스케일 (1 Pa = 60 LSB), 센서가 실제값을 알려줌
float    g_offset = 0.0f;    // 영점
uint32_t g_next   = 0;

/* ---------- CRC-8 (다항식 0x31, 초기값 0xFF) ---------- */
uint8_t crc8(const uint8_t *data, int len) {
  uint8_t crc = 0xFF;
  for (int i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++)
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
  }
  return crc;
}

bool sendCmd(uint16_t cmd) {
  Wire.beginTransmission(SDP_ADDR);
  Wire.write((uint8_t)(cmd >> 8));
  Wire.write((uint8_t)(cmd & 0xFF));
  return Wire.endTransmission() == 0;
}

/* ---------- I2C 스캔 ---------- */
void i2cScan() {
  Serial.println(F("\n[I2C 스캔]"));
  int found = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  응답 주소: 0x%02X", a);
      if (a == 0x21) Serial.print(F("   <- SDP31"));
      if (a == 0x22) Serial.print(F("   <- SDP32 (범위 +-125 Pa)"));
      if (a == 0x23) Serial.print(F("   <- SDP33"));
      Serial.println();
      found++;
    }
  }
  if (found == 0)
    Serial.println(F("  응답 없음 - 결선과 풀업 저항(4.7k) 확인"));
}

/* ---------- 측정값 읽기 (9바이트: 차압/온도/스케일) ---------- */
bool readSensor(float &dp_pa, float &temp_c) {
  uint8_t b[9];
  if (Wire.requestFrom((int)SDP_ADDR, 9) != 9) return false;
  for (int i = 0; i < 9; i++) b[i] = Wire.read();

  if (crc8(&b[0], 2) != b[2]) return false;
  if (crc8(&b[3], 2) != b[5]) return false;
  if (crc8(&b[6], 2) != b[8]) return false;

  int16_t raw_dp    = (int16_t)((b[0] << 8) | b[1]);
  int16_t raw_temp  = (int16_t)((b[3] << 8) | b[4]);
  int16_t raw_scale = (int16_t)((b[6] << 8) | b[7]);

  if (raw_scale != 0) g_scale = (float)raw_scale;

  dp_pa  = (float)raw_dp / g_scale;
  temp_c = (float)raw_temp / 200.0f;
  if (INVERT_SIGN) dp_pa = -dp_pa;
  return true;
}

/* ---------- 영점 보정 ---------- */
void tare() {
  Serial.printf("\n[영점 보정] %lu ms 동안 숨을 불지 마십시오\n", (unsigned long)TARE_MS);
  uint32_t t0 = millis();
  double  sum = 0; uint32_t n = 0;
  float dp, tc;
  while (millis() - t0 < TARE_MS) {
    if (readSensor(dp, tc)) { sum += dp; n++; }
    delay(10);
  }
  g_offset = (n > 0) ? (float)(sum / n) : 0.0f;
  Serial.printf("  표본 %lu개, 영점 = %.3f Pa\n", (unsigned long)n, g_offset);
}

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println(F("\n=== 스마트 호흡 훈련기 - 1단계: 센서 읽기 ==="));

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(100000);

  i2cScan();

  // 소프트 리셋 (general call)
  Wire.beginTransmission(0x00);
  Wire.write(0x06);
  Wire.endTransmission();
  delay(25);

  if (!sendCmd(CMD_START_DP)) {
    Serial.println(F("\n[오류] 센서가 응답하지 않습니다. 주소와 결선을 확인하십시오."));
    while (true) delay(1000);
  }
  delay(20);                      // 첫 측정 준비 (데이터시트 8 ms 이상)
  Serial.println(F("\n[연속 측정 시작] 차압 모드 0x3615"));

  tare();

  Serial.println(F("\n시간[ms]\t차압[Pa]\t온도[C]\t상태"));
  g_next = micros();
}

void loop() {
  // 100 Hz 고정 주기
  if ((int32_t)(micros() - g_next) < 0) return;
  g_next += SAMPLE_US;

  float dp, tc;
  if (!readSensor(dp, tc)) {
    Serial.println(F("CRC 오류 또는 읽기 실패"));
    return;
  }
  dp -= g_offset;

  // 호흡 판정 (문턱 1 Pa)
  const char *phase = "정지";
  if (dp >  1.0f) phase = "호기";
  if (dp < -1.0f) phase = "흡기";

  // 10샘플(100 ms)마다 한 줄만 출력 - 시리얼이 밀리지 않게
  static int k = 0;
  static float acc = 0;
  acc += dp;
  if (++k >= 10) {
    Serial.printf("%lu\t%.3f\t%.1f\t%s\n",
                  (unsigned long)millis(), acc / 10.0f, tc, phase);
    k = 0; acc = 0;
  }
}
