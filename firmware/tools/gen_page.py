# tools/app.html → breath_trainer/page.h, tools/icon.png → breath_trainer/icon.h
# 실행: python tools/gen_page.py   (화면 수정은 app.html 에서만)
import os
D=os.path.dirname(os.path.abspath(__file__)); B=os.path.join(D,'..','breath_trainer')
html=open(os.path.join(D,'app.html'),encoding='utf-8').read()
assert ')HTML"' not in html, '구분자 충돌'
hdr='''// =====================================================================
//  page.h — 휴대폰용 웹 앱 화면 v1.2 (외부 CDN 없음, ESP32 메모리에 내장)
//  원본: tools/app.html  →  tools/gen_page.py 로 이 파일 생성 (직접 수정 금지)
//  탭: 훈련 / 기록 / 설정 · 하단 탭바 · 결과지 시트 · 홈 화면 추가 지원
// =====================================================================
#pragma once

static const char PAGE_HTML[] PROGMEM = R"HTML('''
open(os.path.join(B,'page.h'),'w',encoding='utf-8').write(hdr+html+')HTML";\n')
png=open(os.path.join(D,'icon.png'),'rb').read()
arr=',\n'.join(','.join('0x%02x'%b for b in png[i:i+16]) for i in range(0,len(png),16))
man='{"name":"스마트 호흡 훈련기","short_name":"호흡훈련","start_url":"/","display":"standalone","background_color":"#F2F5F4","theme_color":"#0E3B3A","lang":"ko","icons":[{"src":"/icon.png","sizes":"192x192","type":"image/png"}]}'
open(os.path.join(B,'icon.h'),'w',encoding='utf-8').write('''// =====================================================================
//  icon.h — 홈 화면 아이콘(192 px PNG) + 웹 앱 manifest  (tools/gen_page.py 생성)
// =====================================================================
#pragma once

static const char MANIFEST_JSON[] PROGMEM = R"JSON(%s)JSON";

static const uint8_t ICON_PNG[] PROGMEM = {
%s
};
static const size_t ICON_PNG_LEN = sizeof(ICON_PNG);
''' % (man,arr))
print('page.h', len(html.encode()), 'B / icon.h', len(png), 'B')
