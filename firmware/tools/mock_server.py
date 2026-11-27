# ESP32 API 모의 서버 — 펌웨어(web.h)와 같은 엔드포인트·JSON 형식
# 실행: python tools/mock_server.py  →  브라우저 http://127.0.0.1:8765  (하드웨어 없이 화면 시험)
import http.server, json, math, random, threading, time, urllib.parse, re, sys
import os
src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "breath_trainer", "page.h")
html = open(src, encoding="utf-8").read()
html = re.search(r'R"HTML\((.*)\)HTML"', html, re.S).group(1)
ICON = open(os.path.join(os.path.dirname(os.path.abspath(src)), 'icon.h'), encoding='utf-8').read()
S = dict(st='idle', ph='rest', p=0.0, cyc=0, tc=10, lv=1, mv=False, homed=True, sens=True,
         bv=0, bp=-1, el=0, md='train', ts=True, lo=[12,7,4,2], hi=[24,12,7,4], lastId=0, err=0, tok=True)
users=['김동민','이서연','박준호']
import datetime as _dt
rows=[]; RAW={}
def _seed():
    random.seed(3); base=_dt.datetime(2026,11,10,14,0); i=0
    for day in range(10):
        for u,lv0 in (('김동민',1),('이서연',2)):
            if random.random()<0.25: continue
            i+=1; lv=min(4,lv0+day//4); sc=min(100,max(30,int(55+day*4+random.gauss(0,7)))); m=[18,10,5.5,3][lv-1]*(0.8+sc/400)
            dt=(base+_dt.timedelta(days=day,minutes=random.randint(0,300))).strftime('%Y-%m-%d %H:%M:%S')
            ext='' if i<=3 else f',train,{2.3+random.random()*.4:.1f},{(m**.5)*2.3:.2f}'   # 앞 3건 = v1.2 이하 형식(칸 없음) 호환 시험
            rows.append(f'{i},{dt},{u},L{lv},10,{44+random.random()*4:.1f},{m*1.15:.1f},{m:.1f},{7+random.random()*3:.1f},{sc*0.9:.0f},{0.05+random.random()*0.1:.3f},{sc},{int(sc*0.45)},{int(sc*0.3)},20'+ext)
            fat=0.012+random.random()*0.03; RAW[i]=[(k/20, (m*1.1*(1-fat*(k//90))*(1+random.gauss(0,0.06)) if 4<(k%90)<45 else (-(6+random.random()*3)*math.sin(math.pi*((k%90)-50)/39) if (k%90)>50 else 0))+random.uniform(-.3,.3)) for k in range(900)]
        for u,days,b in (('김동민',(0,4,8),32),('이서연',(1,7),27)):     # 호흡근 평가 (L2 고정, 주 1회 가정)
            if day in days:
                i+=1; k=days.index(day); pk=b*(1+0.09*k)+random.uniform(-1,1); xm=2.2+0.3*k; vol=(pk**.5)*xm*0.9
                dt=(base+_dt.timedelta(days=day,minutes=random.randint(0,300))).strftime('%Y-%m-%d %H:%M:%S')
                rows.append(f'{i},{dt},{u},L2,3,{12+random.random()*3:.1f},{pk:.1f},{pk*.88:.1f},{8+random.random()*2:.1f},0,0.040,0,0,0,0,eval,{xm:.1f},{vol:.2f}')
                RAW[i]=[(t/20, evwave(t/20,pk)+random.uniform(-.3,.3)) for t in range(260)]
    S['lastId']=i
ring=[]; seq=0; t0=time.time(); sess_t=0; cyc_t=[]; last={}; lock=threading.Lock(); name='guest'
A={1:18,2:10,3:5.5,4:3}
run_tc=10
def evwave(t,a=40):
    k=(t%5)/5
    if k<0.6:
        x=k/0.6; return a*(x/0.08 if x<0.08 else 0.78*(1-x)/0.12 if x>0.88 else 1-0.25*x)
    return -9*math.sin(math.pi*(k-0.6)/0.4)
def wave(t):
    k=(t%4.5)/4.5
    if k<0.55:
        x=k/0.55; a=A[S['lv']]; return a*(x/0.1 if x<0.1 else (1-x)/0.1 if x>0.9 else 1)
    return -8*math.sin(math.pi*(k-0.55)/0.45)
def sim():
    global seq,sess_t
    ph='rest'
    while True:
        time.sleep(0.05)
        with lock:
            now=time.time()
            if S['st']=='tare' and now-sess_t>1: S['st']='run'; sess_t=now; S['cyc']=0
            v=((evwave(now-sess_t) if S['md']=='eval' else wave(now-sess_t)) if S['st']=='run' else 0)+random.uniform(-.2,.2)
            S['p']=v; ring.append(int(v*10)); seq+=1
            if S['st']=='run':
                S['el']=int((now-sess_t)*1000)
                if v>1 and ph!='exh': ph='exh'
                elif v<0.5 and ph=='exh': ph='rest'; S['cyc']+=1
                if v<-1: ph='inh'
                S['ph']=ph
                if S['cyc']>=run_tc: finish()
            else: S['ph']='exh' if v>1 else 'inh' if v<-1 else 'rest'
def finish():
    S['lastId']+=1; i=S['lastId']
    if S['md']=='eval':
        dt=time.strftime('%Y-%m-%d %H:%M:%S'); rows.append(f"{i},{dt},{name},L{S['lv']},{S['cyc']},{S['el']/1000:.1f},40.3,35.1,9.0,0,0.030,0,0,0,0,eval,3.0,17.10")
        RAW[i]=[(k/20, evwave(k/20)) for k in range(int(S['el']/50))]; S['st']='idle'; S['el']=0; S['md']='train'; return
    last.update(id=i,when=time.strftime('%Y-%m-%d %H:%M:%S'),user=name,level=S['lv'],cycles=S['cyc'],dur=round(S['el']/1000,1),
      exhPeak=A[S['lv']]+.3,exhMean=A[S['lv']]*.9,inhPeak=8.2,inRange=86,cv=0.031,score=92,sP=43,sR=29,sC=20,saved=True)
    rows.append(f"{i},{last['when']},{name},L{S['lv']},{S['cyc']},{last['dur']},{last['exhPeak']:.1f},{last['exhMean']:.1f},8.2,86,0.031,92,43,29,20,train,2.5,9.80")
    RAW[i]=[(k/20, wave(k/20)) for k in range(int(S['el']/50))]
    S['st']='idle'; S['el']=0
class H(http.server.BaseHTTPRequestHandler):
    def log_message(self,*a): pass
    def out(self,code,body,ct='application/json'):
        b=body.encode() if isinstance(body,str) else body
        self.send_response(code); self.send_header('Content-Type',ct); self.send_header('Content-Length',len(b)); self.end_headers(); self.wfile.write(b)
    def ok(self): self.out(200,'{"ok":true}')
    def fail(self,m): self.out(409,json.dumps({'ok':False,'msg':m},ensure_ascii=False))
    def do_GET(self):
        u=urllib.parse.urlparse(self.path); q=urllib.parse.parse_qs(u.query)
        if u.path=='/': return self.out(200,html,'text/html; charset=utf-8')
        if u.path=='/manifest.json': return self.out(200,re.search(r'R"JSON\((.*)\)JSON"',ICON,re.S).group(1),'application/manifest+json')
        if u.path=='/icon.png': return self.out(200,open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'icon.png'),'rb').read(),'image/png')
        if u.path=='/api/live':
            since=int(q.get('since',['0'])[0])
            with lock:
                head=seq
                if since>head or head-since>100: since=max(0,head-100)
                d=dict(S); d.update(tc=run_tc if S['st']!='idle' else S['tc'],seq=head,**{'from':since},hz=20,lo=S['lo'][S['lv']-1],hi=S['hi'][S['lv']-1],p_d=ring[len(ring)-(head-since):] if head>since else [])
            return self.out(200,json.dumps(d))
        if u.path=='/api/result': return self.out(200,json.dumps(last or {'id':0}))
        if u.path=='/api/config': return self.out(200,json.dumps(dict(thr=1.0,inv=0,tc=S['tc'],lo=S['lo'],hi=S['hi'],spr=4075.77,sms=2,mdir=0,fw='1.3.0',ssid='SmartBreath-A1B2',fsUsed=24576,fsTotal=1441792)))
        if u.path=='/api/users': return self.out(200,''.join(x+'\n' for x in users),'text/plain; charset=utf-8')
        if u.path=='/raw.csv':
            i=int(q.get('id',['0'])[0])
            if i not in RAW: return self.fail('파일 없음')
            return self.out(200,'t_s,dp_pa\n'+''.join(f'{t:.2f},{p:.1f}\n' for t,p in RAW[i]),'text/csv')
        if u.path in('/api/sessions','/sessions.csv'):
            return self.out(200,'﻿id,datetime,user,level,cycles,duration_s,exh_peak_pa,exh_mean_pa,inh_peak_pa,in_range_pct,rhythm_cv,score,score_pressure,score_rhythm,score_cycles,mode,exh_max_s,vol_idx\n'+''.join(r+'\n' for r in rows),'text/plain; charset=utf-8')
        self.out(302,'')
    def do_POST(self):
        global sess_t,name
        n=int(self.headers.get('Content-Length',0)); q=urllib.parse.parse_qs(self.rfile.read(n).decode())
        g=lambda k,d='':q.get(k,[d])[0]; p=self.path
        with lock:
            if p=='/api/start':
                if S['st']!='idle': return self.fail('이미 진행 중')
                global run_tc
                name=g('name','guest'); S['md']='eval' if g('mode')=='eval' else 'train'; run_tc=3 if S['md']=='eval' else S['tc']
                S['st']='tare'; sess_t=time.time(); return self.ok()
            if p=='/api/stop':
                if S['st']=='run': finish()
                else: S['st']='idle'; S['md']='train'
                return self.ok()
            if p=='/api/level':
                if S['st']!='idle': return self.fail('세션 중에는 변경 불가')
                S['lv']=int(g('l','1')); return self.ok()
            if p=='/api/users/add':
                n=g('name').strip()
                if not n: return self.fail('이름을 입력하세요')
                if n in users: return self.fail('이미 등록된 이름')
                users.append(n); return self.ok()
            if p=='/api/users/del':
                n=g('name')
                if n in users: users.remove(n)
                return self.ok()
            if p=='/api/delete_all':
                rows.clear(); RAW.clear(); return self.ok()
            if p=='/api/config':
                S['tc']=int(g('tc',S['tc'])); return self.ok()
        self.ok()
_seed()
threading.Thread(target=sim,daemon=True).start()
http.server.ThreadingHTTPServer(('127.0.0.1',8765),H).serve_forever()
