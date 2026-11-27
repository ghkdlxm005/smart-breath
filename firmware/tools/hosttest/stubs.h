#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <stdexcept>
typedef uint32_t TickType_t;
#define pdMS_TO_TICKS(x) (x)
static uint32_t g_ms=0; static long g_iters=0, g_maxIters=0;
inline uint32_t millis(){return g_ms;}
inline TickType_t xTaskGetTickCount(){return g_ms;}
struct StopSim{};
extern volatile bool reqStart; static uint32_t g_startAt=2200;
inline void vTaskDelayUntil(TickType_t*w, TickType_t d){ *w+=d; g_ms=*w; if(g_ms==g_startAt) reqStart=true; if(++g_iters>g_maxIters) throw StopSim(); }
typedef int portMUX_TYPE;
#define portENTER_CRITICAL(x)
#define portEXIT_CRITICAL(x)
inline long lroundf_(float x){return lroundf(x);}
#define constrain(v,a,b) ((v)<(a)?(a):((v)>(b)?(b):(v)))
inline void xTaskCreatePinnedToCore(...){}
// motor / cfg stubs
struct Settings{float thr=1.0f;bool invert=false;int target=10;float lo[4]={12,7,4,2};float hi[4]={24,12,7,4};};
Settings cfg; portMUX_TYPE gMux;
volatile uint8_t mLevel=0;
#define SAMPLE_HZ 100
#define LIVE_DIV 5
#define LIVE_HZ 20
#define LIVE_RING 512
#define SESSION_MAX_S 180
#define EVAL_CYCLES 3
#define EVAL_MAX_S 60
#define SBUF_LEN (SESSION_MAX_S*LIVE_HZ)
#define MAX_CYCLES 80
#define TARE_MS 1000
#define BOOT_TARE_MS 2000
#define MIN_PHASE_MS 300
// sensor stub
float (*wave)(float t)=nullptr; float g_noise=0.3f, g_offset=1.7f;
inline bool sdpBegin(){return true;}
inline float frand(){return (rand()/(float)RAND_MAX)*2-1;}
inline bool sdpRead(float&pa){ pa = g_offset + wave(g_ms/1000.0f) + g_noise*frand(); return true; }
