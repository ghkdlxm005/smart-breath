// =====================================================================
//  sdp31.h — Sensirion SDP31 차압센서 (I2C 0x21, ±500 Pa)
//  - 연속측정(차압 평균) 0x3615, 스케일 60 count/Pa, CRC-8(0x31, init 0xFF)
//  - 연속 5회 실패 시 버스 재초기화
// =====================================================================
#pragma once
#include <Wire.h>

#define SDP_ADDR   0x21
#define SDP_SCALE  60.0f

uint8_t sdpCrc(const uint8_t *d, int n) {
  uint8_t c = 0xFF;
  for (int i = 0; i < n; i++) {
    c ^= d[i];
    for (int b = 0; b < 8; b++) c = (c & 0x80) ? (uint8_t)((c << 1) ^ 0x31) : (uint8_t)(c << 1);
  }
  return c;
}

bool sdpCmd(uint16_t cmd) {
  Wire.beginTransmission(SDP_ADDR);
  Wire.write(cmd >> 8);
  Wire.write(cmd & 0xFF);
  return Wire.endTransmission() == 0;
}

bool sdpBegin() {
  Wire.end();
  Wire.begin(PIN_SDA, PIN_SCL, 100000);
  Wire.setTimeOut(10);
  sdpCmd(0x3FF9);                 // 이전 연속측정 정지(무시 가능)
  delay(2);
  Wire.beginTransmission(0x00);   // general call soft reset
  Wire.write(0x06);
  Wire.endTransmission();
  delay(25);
  if (!sdpCmd(0x3615)) return false;  // 연속측정 시작 (차압, 평균)
  delay(20);
  return true;
}

// 성공 시 true, pa 에 차압[Pa]
bool sdpRead(float &pa) {
  uint8_t b[3];
  if (Wire.requestFrom((uint8_t)SDP_ADDR, (uint8_t)3) != 3) return false;
  for (int i = 0; i < 3; i++) b[i] = Wire.read();
  if (sdpCrc(b, 2) != b[2]) return false;
  int16_t raw = (int16_t)((b[0] << 8) | b[1]);
  pa = raw / SDP_SCALE;
  return true;
}
