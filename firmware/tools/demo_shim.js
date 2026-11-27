// 데모용 모의 API — ESP32 없이 브라우저 안에서 /api/* 를 흉내 (tools/mock_server.py 와 같은 동작)
(function(){
'use strict';
const S={st:'idle',ph:'rest',p:0,cyc:0,tc:10,lv:1,mv:false,homed:true,sens:true,bv:0,bp:-1,el:0,md:'train',ts:true,lo:[12,7,4,2],hi:[24,12,7,4],lastId:0,err:0,tok:true};
const users=['김동민','이서연','박준호'];
const rows=[],RAW={};
let seed=7;const rnd=()=>{seed=(seed*16807)%2147483647;return (seed-1)/2147483646};
const gauss=()=>{let u=0;for(let i=0;i<6;i++)u+=rnd();return (u-3)/Math.sqrt(.5)};
const pad=n=>String(n).padStart(2,'0');
const fmt=d=>d.getFullYear()+'-'+pad(d.getMonth()+1)+'-'+pad(d.getDate())+' '+pad(d.getHours())+':'+pad(d.getMinutes())+':'+pad(d.getSeconds());
const A={1:18,2:10,3:5.5,4:3};
const evwave=(t,a)=>{a=a||40;const k=(t%5)/5;if(k<0.6){const x=k/0.6;return a*(x<0.08?x/0.08:x>0.88?0.78*(1-x)/0.12:1-0.25*x)}return -9*Math.sin(Math.PI*(k-0.6)/0.4)};
let runTc=10;
(function seedRows(){
  const now=new Date();let i=0;
  for(let day=13;day>=1;day--){
    for(const [u,lv0] of [['김동민',1],['이서연',2]]){
      if(rnd()<0.25)continue;i++;
      const k=13-day,lv=Math.min(4,lv0+Math.floor(k/5)),sc=Math.min(100,Math.max(30,Math.round(55+k*3.6+gauss()*6)));
      const m=[18,10,5.5,3][lv-1]*(0.8+sc/400);
      const d=new Date(now);d.setDate(now.getDate()-day);d.setHours(9+Math.floor(rnd()*11),Math.floor(rnd()*60),0);
      rows.push([i,fmt(d),u,'L'+lv,10,(44+rnd()*4).toFixed(1),(m*1.15).toFixed(1),m.toFixed(1),(7+rnd()*3).toFixed(1),(sc*0.9).toFixed(0),(0.05+rnd()*0.1).toFixed(3),sc,Math.round(sc*0.45),Math.round(sc*0.3),20,'train',(2.3+rnd()*.4).toFixed(1),(Math.sqrt(m)*2.3).toFixed(2)].join(','));
      const fat=0.012+rnd()*0.03;RAW[i]=Array.from({length:900},(_,j)=>[j/20,((j%90)<45&&(j%90)>4?m*1.1*(1-fat*Math.floor(j/90))*(1+gauss()*0.06):((j%90)>50?-(6+rnd()*3)*Math.sin(Math.PI*((j%90)-50)/39):0))+(rnd()-.5)*.6]);
    }
    for(const [u,days,b] of [['김동민',[13,8,2],32],['이서연',[11,4],27]]){   // 호흡근 평가 (L2 고정, 주 1회 가정)
      const k=days.indexOf(day);if(k<0)continue;i++;
      const pk=b*(1+0.09*k)+(rnd()-.5)*2,xm=2.2+0.3*k,vol=Math.sqrt(pk)*xm*0.9;
      const d=new Date(now);d.setDate(now.getDate()-day);d.setHours(9+Math.floor(rnd()*11),Math.floor(rnd()*60),0);
      rows.push([i,fmt(d),u,'L2',3,(12+rnd()*3).toFixed(1),pk.toFixed(1),(pk*.88).toFixed(1),(8+rnd()*2).toFixed(1),0,'0.040',0,0,0,0,'eval',xm.toFixed(1),vol.toFixed(2)].join(','));
      RAW[i]=Array.from({length:260},(_,j)=>[j/20,evwave(j/20,pk)+(rnd()-.5)*.6]);
    }
  }
  S.lastId=i;
})();
let ring=[],seq=0,sessT=0,name='guest',ph='rest',mvEnd=0,mvTo=1;
const wave=t=>{const k=(t%4.5)/4.5;if(k<0.55){const x=k/0.55,a=A[S.lv];return a*(x<0.1?x/0.1:x>0.9?(1-x)/0.1:1)}return -8*Math.sin(Math.PI*(k-0.55)/0.45)};
function finish(){
  S.lastId++;const i=S.lastId,dur=+(S.el/1000).toFixed(1),a=A[S.lv];
  if(S.md==='eval'){
    const E=rows.filter(r=>r.split(',')[2]===name&&r.split(',')[15]==='eval'),pk=E.length?+E[E.length-1].split(',')[6]+2.6:34,xm=E.length?+E[E.length-1].split(',')[16]+0.2:2.4;
    rows.push([i,fmt(new Date()),name,'L'+S.lv,S.cyc,dur,pk.toFixed(1),(pk*.88).toFixed(1),'9.0',0,'0.030',0,0,0,0,'eval',xm.toFixed(1),(Math.sqrt(pk)*xm*0.9).toFixed(2)].join(','));
    RAW[i]=Array.from({length:Math.max(1,Math.floor(S.el/50))},(_,k)=>[k/20,evwave(k/20)]);S.st='idle';S.el=0;S.md='train';return;
  }
  const sc=Math.min(100,S.cyc>=S.tc?92:Math.round(40+S.cyc*5));
  rows.push([i,fmt(new Date()),name,'L'+S.lv,S.cyc,dur,(a+.3).toFixed(1),(a*.9).toFixed(1),'8.2',86,'0.031',sc,Math.round(sc*.47),Math.round(sc*.31),Math.round(20*Math.min(1,S.cyc/S.tc)),'train',(dur>0?2.5:0).toFixed(1),(Math.sqrt(a)*2.4).toFixed(2)].join(','));
  RAW[i]=Array.from({length:Math.max(1,Math.floor(S.el/50))},(_,k)=>[k/20,wave(k/20)]);
  S.st='idle';S.el=0;
}
setInterval(()=>{
  const now=performance.now()/1000;
  if(S.st==='tare'&&now-sessT>1){S.st='run';sessT=now;S.cyc=0}
  if(S.mv&&now>mvEnd){S.mv=false;S.lv=mvTo}
  const v=(S.st==='run'?(S.md==='eval'?evwave(now-sessT):wave(now-sessT)):0)+(rnd()-.5)*.4;
  S.p=v;ring.push(Math.round(v*10));seq++;if(ring.length>400)ring=ring.slice(-200);
  if(S.st==='run'){S.el=Math.round((now-sessT)*1000);
    if(v>1&&ph!=='exh')ph='exh';else if(v<0.5&&ph==='exh'){ph='rest';S.cyc++}
    if(v<-1)ph='inh';S.ph=ph;if(S.cyc>=runTc)finish();}
  else S.ph=v>1?'exh':v<-1?'inh':'rest';
},50);
const J=(o,code)=>new Response(JSON.stringify(o),{status:code||200,headers:{'Content-Type':'application/json'}});
const T=(t,ct)=>new Response(t,{status:200,headers:{'Content-Type':ct||'text/plain; charset=utf-8'}});
const ok=()=>J({ok:true}),fail=m=>J({ok:false,msg:m},409);
const HDR='id,datetime,user,level,cycles,duration_s,exh_peak_pa,exh_mean_pa,inh_peak_pa,in_range_pct,rhythm_cv,score,score_pressure,score_rhythm,score_cycles,mode,exh_max_s,vol_idx\n';
window.fetch=async function(input,init){
  const u=new URL(typeof input==='string'?input:input.url,'http://demo.local');
  const q=u.searchParams,path=u.pathname,method=(init&&init.method)||'GET';
  const body=init&&init.body?new URLSearchParams(String(init.body)):new URLSearchParams();
  const g=(k,d)=>body.has(k)?body.get(k):d;
  await new Promise(r=>setTimeout(r,8));
  if(method==='GET'){
    if(path==='/api/live'){let since=+q.get('since')||0;const head=seq;if(since>head||head-since>100)since=Math.max(0,head-100);
      const n=Math.min(head-since,ring.length);return J(Object.assign({},S,{tc:S.st!=='idle'?runTc:S.tc,seq:head,from:since,hz:20,lo:S.lo[S.lv-1],hi:S.hi[S.lv-1],p_d:n>0?ring.slice(-n):[]}))}
    if(path==='/api/config')return J({thr:1.0,inv:0,tc:S.tc,lo:S.lo,hi:S.hi,spr:4075.77,sms:2,mdir:0,fw:'1.3.0 (데모)',ssid:'SmartBreath-DEMO',fsUsed:24576,fsTotal:1441792});
    if(path==='/api/users')return T(users.map(x=>x+'\n').join(''));
    if(path==='/api/sessions'||path==='/sessions.csv')return T(HDR+rows.map(r=>r+'\n').join(''));
    if(path==='/raw.csv'){const i=+q.get('id');if(!RAW[i])return fail('파일 없음');return T('t_s,dp_pa\n'+RAW[i].map(([t,p])=>t.toFixed(2)+','+p.toFixed(1)+'\n').join(''),'text/csv')}
    return fail('없음');
  }
  switch(path){
    case '/api/start':if(S.mv)return fail('모터 이동 중');if(S.st!=='idle')return fail('이미 진행 중');name=g('name','guest');S.md=g('mode','')==='eval'?'eval':'train';runTc=S.md==='eval'?3:S.tc;S.st='tare';sessT=performance.now()/1000;return ok();
    case '/api/stop':if(S.st==='run')finish();else{S.st='idle';S.md='train'}return ok();
    case '/api/tare':if(S.st!=='idle')return fail('세션 중에는 불가');return ok();
    case '/api/level':{const l=+g('l','1');if(S.st!=='idle')return fail('세션 중에는 변경 불가');if(S.mv)return fail('모터 이동 중');if(Math.abs(S.p)>2)return fail('호흡 중에는 변경 불가');
      if(l===S.lv)return ok();const n=((l-S.lv)%4+4)%4;S.mv=true;mvTo=l;mvEnd=performance.now()/1000+n*2.04;return ok();}
    case '/api/users/add':{const n=(g('name','')||'').trim();if(!n)return fail('이름을 입력하세요');if(users.includes(n))return fail('이미 등록된 이름');if(users.length>=30)return fail('최대 30명');users.push(n);return ok();}
    case '/api/users/del':{const i=users.indexOf(g('name',''));if(i>=0)users.splice(i,1);return ok();}
    case '/api/delete_all':rows.length=0;for(const k in RAW)delete RAW[k];return ok();
    case '/api/config':S.tc=Math.max(1,Math.min(30,+g('tc',S.tc)));for(let i=0;i<4;i++){if(body.has('lo'+i))S.lo[i]=+g('lo'+i);if(body.has('hi'+i))S.hi[i]=+g('hi'+i)}return ok();
    default:return ok();
  }
};
document.addEventListener('click',e=>{const a=e.target.closest&&e.target.closest('a[download]');if(a){e.preventDefault();const t=document.getElementById('toast');if(t){t.textContent='데모에서는 파일 받기 비활성 (실제 기기에서 동작)';t.style.display='block';clearTimeout(t._h);t._h=setTimeout(()=>t.style.display='none',2400)}}},true);
})();
