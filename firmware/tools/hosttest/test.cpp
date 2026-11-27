#include "stubs.h"
#include "breath_body.h"
float T=4.5f, A=18.0f, B=10.0f, t0=3.5f; int shape=0;
float breathWave(float t){
  if(t<t0) return 0;
  float tt=t-t0; float k=fmodf(tt,T)/T;
  if(k<0.55f){ float x=k/0.55f;
    if(shape==0) return A*sinf(M_PI*x);
    // 플래토형: 10% 상승, 80% 유지, 10% 하강
    if(x<0.1f) return A*x/0.1f; if(x>0.9f) return A*(1-x)/0.1f; return A; }
  return -B*sinf(M_PI*(k-0.55f)/0.45f);
}
void run(const char*name, float a, float period, int lvl, float noise, int shp, float start, int md=0){
  pendingMode=md; sessMode=md;
  A=a; T=period; mLevel=lvl; g_noise=noise; shape=shp; t0=start; g_ms=0; g_iters=0; g_maxIters=100*200;
  sState=S_IDLE; pendingSave=false; nCycles=0; sensorOk=false; reqStart=false; offsetPa=0; tareOk=true;
  wave=breathWave;
  try{ sensorTask(nullptr);}catch(StopSim&){}
  printf("%-24s off=%5.2f tok=%d st=%d cyc=%2d score=%3d (P%2d R%2d C%2d) mean=%4.1f peak=%4.1f inh=%4.1f in=%3.0f%% cv=%.3f dur=%4.1fs md=%d exhMax=%.1fs vol=%.2f\n",
   name, offsetPa, tareOk, sState, (int)nCycles, cur.score, cur.sP, cur.sR, cur.sC, cur.exhMean, cur.exhPeak, cur.inhPeak, cur.inRange, cur.cv, cur.durS, cur.mode, cur.exhMaxS, cur.volIdx);
}
int main(){
  srand(1);
  run("L1 사인 A18",18,4.5,0,0.3,0,3.5);
  run("L1 플래토 A18",18,4.5,0,0.3,1,3.5);
  run("L1 플래토 A8(약함)",8,4.5,0,0.3,1,3.5);
  run("L4 플래토 A3",3,4.5,3,0.3,1,3.5);
  run("L4 플래토 A3 노이즈0.8",3,4.5,3,0.8,1,3.5);
  run("L1 빠른호흡 T2.5",18,2.5,0,0.3,1,3.5);
  run("영점중 호흡(t0=0)",18,4.5,0,0.3,1,0.0);
  run("무호흡(타임아웃)",0,4.5,0,0.3,1,999);
  run("평가 L2 최대 A40",40,4.5,1,0.3,1,3.5,1);
  run("평가 L2 최대 A60 T6",60,6,1,0.3,1,3.5,1);
  run("평가 무호흡(60s)",0,4.5,1,0.3,1,999,1);
  run("평가 후 훈련 복귀",18,4.5,0,0.3,1,3.5,0);
}
