#pragma once

namespace esphome {
namespace niceui {

// Панель управления Tion 3S: самодостаточная страница (без внешних зависимостей).
const char APP_HTML[] = R"html(<!DOCTYPE html>
<html lang="ru"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Tion">
<meta name="theme-color" content="#0b1118">
<title>Tion 3S</title>
<link rel="manifest" href="/manifest.json">
<link rel="apple-touch-icon" href="/appicon.png">
<link rel="icon" href="/appicon.png">
<style>
:root{
  --bg:#0b1118;--bg1:#152232;--card:#141c26;--card2:#1a2431;--line:#26333f;
  --tx:#eaf1f7;--tx2:#8fa3b3;--accent:#ff8a4c;--accent2:#ffb38a;
  --cool:#4cc3ff;--ok:#39d98a;--arc1:#1d2935;
}
[data-theme="light"]{
  --bg:#eef2f6;--bg1:#dbe4ec;--card:#ffffff;--card2:#eef2f6;--line:#d4dde5;
  --tx:#182229;--tx2:#5f7080;--arc1:#d4dde5;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;margin:0;padding:0}
html,body{height:100%}
body{
  background:radial-gradient(120% 90% at 50% 0%,var(--bg1) 0%,var(--bg) 60%);
  color:var(--tx);font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;
  display:flex;flex-direction:column;align-items:center;min-height:100dvh;
  padding:max(14px,env(safe-area-inset-top)) 16px max(16px,env(safe-area-inset-bottom));
  user-select:none;-webkit-user-select:none;
}
h1{font-size:15px;font-weight:600;color:var(--tx2);letter-spacing:.4px;display:flex;gap:8px;align-items:center;margin-bottom:4px;width:min(90vw,380px)}
.dot{width:8px;height:8px;border-radius:50%;background:var(--ok);box-shadow:0 0 8px var(--ok)}
.dot.off{background:#e0564f;box-shadow:0 0 8px #e0564f}
.dial{position:relative;width:min(72vw,300px);aspect-ratio:1;margin:10px 0 2px}
.dial svg{width:100%;height:100%;display:block}
.dial-center{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center}
.tval{font-size:64px;font-weight:200;line-height:1}
.tval sup{font-size:22px;font-weight:300;color:var(--tx2)}
.tcur{margin-top:6px;font-size:13px;color:var(--tx2)}
.tcur b{color:var(--tx);font-weight:500}
.tcur b.hot{color:#ff8a4c}
.ctl{display:flex;gap:34px;margin:2px 0 10px}
.ctl button{
  width:58px;height:58px;border-radius:50%;border:1px solid var(--line);
  background:var(--card);color:var(--tx);font-size:30px;font-weight:300;cursor:pointer;
  transition:transform .12s,background .2s;
}
.ctl button:active{transform:scale(.9);background:var(--card2)}
.label{font-size:11px;letter-spacing:1.4px;text-transform:uppercase;color:var(--tx2);margin:10px 0 8px;text-align:center}
.seg{display:flex;gap:6px;width:min(90vw,380px)}
.seg button{
  flex:1;padding:13px 0;border-radius:14px;border:1px solid var(--line);
  background:var(--card);color:var(--tx2);font-size:16px;font-weight:600;cursor:pointer;
  transition:all .2s;
}
.seg button.on{background:linear-gradient(160deg,var(--accent),var(--accent2));color:#211008;border-color:transparent;box-shadow:0 4px 18px rgba(255,138,76,.35)}
.modes{display:flex;gap:6px;width:min(90vw,380px)}
.modes button{
  flex:1;padding:12px 0;border-radius:14px;border:1px solid var(--line);
  background:var(--card);color:var(--tx2);font-size:13px;font-weight:500;cursor:pointer;transition:all .2s;
}
.modes button.on{background:var(--card2);color:var(--tx);border-color:var(--accent);box-shadow:0 0 0 1px var(--accent) inset}
.grid2{display:flex;gap:6px;width:min(90vw,380px);margin-bottom:2px}
.grid2 button{
  flex:1;padding:13px 0;border-radius:14px;border:1px solid var(--line);
  background:var(--card);color:var(--tx2);font-size:14px;font-weight:500;cursor:pointer;transition:all .2s;
}
.grid2 button.on{background:var(--card2);color:var(--tx);border-color:var(--ok);box-shadow:0 0 0 1px var(--ok) inset}
.boost.on{background:linear-gradient(160deg,#ffd54c,#ffb34c)!important;color:#211008!important;border-color:transparent!important}
.snd.on{color:var(--tx)!important;border-color:var(--ok)!important;box-shadow:0 0 0 1px var(--ok) inset!important}
.busy{opacity:.55;pointer-events:none;transition:opacity .2s}
.spin{width:16px;height:16px;border:2px solid var(--tx2);border-top-color:transparent;border-radius:50%;animation:sp .9s linear infinite;opacity:.8;margin:8px auto 0}
@keyframes sp{to{transform:rotate(360deg)}}
footer{margin-top:auto;padding-top:14px;font-size:11px;color:var(--tx2);opacity:.6}
/* Телефоны: iOS (в т.ч. PWA standalone) рисует статус-бар поверх страницы,
   а env(safe-area-inset-top) в standalone ненадёжен — гарантированные 50px */
@media (max-width: 640px){
  body{padding-top:78px}
}
@media (max-height:880px){
  .dial{width:min(58vw,240px,34vh);margin:4px 0 0}
  .tval{font-size:46px}
  .tcur{font-size:11px;margin-top:2px}
  .ctl{gap:22px;margin:0 0 4px}
  .ctl button{width:46px;height:46px;font-size:24px}
  .label{margin:6px 0 6px}
  .seg button,.modes button,.grid2 button{padding:9px 0;border-radius:12px;font-size:13px}
  h1{margin-bottom:0}
}
</style>
</head><body>
<h1><span class="dot" id="conn"></span><span style="flex:1">TION 3S</span><button id="theme" title="Тема" style="all:unset;cursor:pointer;font-size:18px;color:var(--tx2);padding:0 6px"></button></h1>

<div class="dial">
  <svg viewBox="0 0 200 200">
    <circle cx="100" cy="100" r="84" fill="none" id="arc-bg" stroke="#1d2935" stroke-width="13"/>
    <circle id="arc" cx="100" cy="100" r="84" fill="none" stroke="url(#gr)" stroke-width="13"
      stroke-linecap="round" transform="rotate(135 100 100)"
      stroke-dasharray="396" stroke-dashoffset="396"/>
    <defs><linearGradient id="gr" x1="0" y1="1" x2="1" y2="0">
      <stop offset="0" stop-color="#4cc3ff"/><stop offset="1" stop-color="#ff8a4c"/>
    </linearGradient></defs>
  </svg>
  <div class="dial-center">
    <div class="tval"><span id="tset">--</span><sup>°</sup></div>
    <div class="tcur">на выходе <b id="tnow">--</b></div>
    <div class="tcur">на входе с улицы <b id="tout">--</b></div>
    <div class="tcur">нагреватель <b id="heat">--</b></div>
    <div class="tcur">потребление <b id="pwr">--</b></div>
    <div class="spin" id="spin" style="display:none"></div>
  </div>
</div>

<div class="ctl">
  <button id="minus" aria-label="меньше">−</button>
  <button id="plus" aria-label="больше">+</button>
</div>

<div class="label">Мощность</div>
<div class="seg" id="fans"></div>

<div class="label">Режим</div>
<div class="modes" id="modes">
  <button data-m="OFF">Выкл</button>
  <button data-m="HEAT">Обогрев</button>
  <button data-m="FAN_ONLY">Вентиляция</button>
  <button data-m="HEAT_COOL">Авто</button>
</div>

<div class="label">Забор воздуха</div>
<div class="grid2" id="intake">
  <button data-o="outdoor">Улица</button>
  <button data-o="indoor">Рецирк.</button>
  <button data-o="mixed">Смешан.</button>
</div>

<div class="label">Турбо</div>
<div class="grid2">
  <button id="boost" class="boost"> Boost</button>
</div>

<div class="label">Звук кнопок</div>
<div class="grid2">
  <button id="snd" class="snd">🔔 Сигнал</button>
</div>

<div class="label">Связь с бризером</div>
<div class="grid2">
  <button id="relink">🔗 Переподключить BLE</button>
</div>

<footer id="ft">tion-3s.local · UI v1.13</footer>
<script>
const MIN=0,MAX=30,ARC=396;
let st={mode:null,tset:null,tnow:null,fan:null,intake:null,boost:false,sound:false,alive:true,problem:false,heat:null};
let pending=null;let pollTimer=null;
const $=id=>document.getElementById(id);

function draw(){
  $('spin').style.display=pending?'block':'none';
  // Связи с бризером нет — показываем прочерки, а не последние полученные
  // значения: плата держит их в кэше, и они выглядят как «живые».
  if(!st.alive){
    $('tset').textContent='--';
    $('tnow').textContent='--';
    $('tout').textContent='--';
    $('pwr').textContent='--';
    $('heat').textContent='--';
    $('heat').classList.remove('hot');
    $('arc').style.strokeDashoffset=ARC;
    $('conn').classList.add('off');
    return;
  }
  if(st.tset!=null){
    $('tset').textContent=Math.round(st.tset);
    const p=Math.max(0,Math.min(1,(st.tset-MIN)/(MAX-MIN)));
    $('arc').style.strokeDashoffset=ARC*(1-p*0.75);
  }
  if(st.tnow!=null)$('tnow').textContent=Math.round(st.tnow)+'°';
  // Нагреватель показываем фактом (флаг с бризера), а ватты — оценкой:
  // мощность не измеряется, ТЭН считается паспортными 1450 Вт + таблица вентилятора.
  $('heat').textContent=st.heat==null?'--':(st.heat?'ВКЛ':'ВЫКЛ');
  $('heat').classList.toggle('hot',st.heat===true);
  document.querySelectorAll('#fans button').forEach(b=>{
    b.classList.toggle('on',+b.dataset.f===st.fan);
    b.classList.toggle('wait',!!(pending&&pending.field==='fan_mode'&&+b.dataset.f===+pending.value));
  });
  document.querySelectorAll('#modes button').forEach(b=>b.classList.toggle('on',b.dataset.m===st.mode));
  document.querySelectorAll('#intake button').forEach(b=>b.classList.toggle('on',b.dataset.o===st.intake));
  $('boost').classList.toggle('on',st.boost===true||st.boost==='on');
  $('snd').classList.toggle('on',st.sound===true||st.sound==='on');
  $('conn').classList.toggle('off',!st.alive);
  $('fans').classList.toggle('busy',!!(pending&&pending.field==='fan_mode'));
  $('modes').classList.toggle('busy',!!(pending&&pending.field==='mode'));
  $('intake').classList.toggle('busy',!!(pending&&pending.field==='intake'));
  $('boost').classList.toggle('busy',!!(pending&&pending.field==='boost'));
  $('snd').classList.toggle('busy',!!(pending&&pending.field==='sound'));
}

async function get(u){const r=await fetch(u);return r.ok?r.json():null}

function send(field,value){
  pending={field:field,value:value,until:Date.now()+10000};
  draw();
  fetch('/appcmd?field='+encodeURIComponent(field)+'&value='+encodeURIComponent(value),{method:'POST'}).catch(()=>{});
  schedule();
}
function schedule(){if(pending&&pollTimer==null)pollTimer=setTimeout(()=>{pollTimer=null;poll()},900)}

// conf: если по полю есть ожидание — не перетирать оптимистичное значение,
// пока сервер не подтвердит его (или не истечёт таймаут 10с)
function conf(field,server){
  if(pending&&pending.field===field){
    const want=pending.value;
    const got=(field==='boost')?((want==='on')===server):(String(server)===String(want));
    if(got||Date.now()>pending.until){pending=null;}
    else return field==='boost'?(want==='on'):want;
  }
  return server;
}

async function poll(){
  try{
    const c=await get('/climate/Climate');
    if(c){
      const tn=parseFloat(c.current_temperature);
      st.tnow=Number.isFinite(tn)?tn:st.tnow;
      const ts=conf('target_temperature',Number.isFinite(parseFloat(c.target_temperature))?parseFloat(c.target_temperature):null);
      st.tset=ts==null?null:+ts;
      st.mode=conf('mode',c.mode);
      const fv=conf('fan_mode',parseInt(c.custom_fan_mode||c.fan_mode||0)||null);
      st.fan=fv==null?null:+fv;
      st.alive=c.state!=='UNAVAILABLE'&&c.state!=='NA'&&c.target_temperature!=='nan';
    }
    // Честный признак живости линка: binary_sensor «State Problem» поднимается,
    // когда бризер не ответил за state_timeout (30 с). Климат при этом продолжает
    // отдавать последние значения — по нему «обрыв» не видно.
    const pr=await get('/binary_sensor/State Problem');
    if(pr)st.problem=(pr.value===true||pr.state==='ON');
    if(st.problem)st.alive=false;
    const sel=await get('/select/Air Intake');
    if(sel){const iv=conf('intake',sel.value);if(iv)st.intake=iv;}
    const o=await get('/sensor/Outdoor Temperature');
    if(o&&o.value!=null)$('tout').textContent=Math.round(o.value)+'°';
    const pw=await get('/sensor/Power');
    if(pw&&pw.value!=null){const w=pw.value*1000;
      // Мощность — расчётная (1450 Вт ТЭН + таблица вентилятора), поэтому «~».
      $('pwr').textContent=w>=950?'~'+(w/1000).toFixed(1)+' кВт':'~'+Math.round(w)+' Вт';}
    const ht=await get('/binary_sensor/Heater');
    st.heat=ht?(ht.value===true||ht.state==='ON'):null;
    const bs=await get('/switch/Boost');
    if(bs)st.boost=conf('boost',bs.state==='ON');
    const sn=await get('/switch/Buzzer');
    if(sn)st.sound=conf('sound',sn.state==='ON');
  }catch(e){st.alive=false}
  draw();
  schedule();
}

$('minus').onclick=()=>{if(st.tset==null)return;const v=Math.max(MIN,Math.round(st.tset)-1);st.tset=v;draw();send('target_temperature',v)};
$('plus').onclick=()=>{if(st.tset==null)return;const v=Math.min(MAX,Math.round(st.tset)+1);st.tset=v;draw();send('target_temperature',v)};
// Делегирование: обработчики на контейнерах, работают и для динамических кнопок
$('fans').addEventListener('click',e=>{const b=e.target.closest('button');if(!b)return;st.fan=+b.dataset.f;draw();send('fan_mode',b.dataset.f)});
$('modes').addEventListener('click',e=>{const b=e.target.closest('button');if(!b)return;st.mode=b.dataset.m;draw();send('mode',b.dataset.m)});
$('intake').addEventListener('click',e=>{const b=e.target.closest('button');if(!b)return;st.intake=b.dataset.o;draw();send('intake',b.dataset.o)});
$('boost').onclick=()=>{const v=!(st.boost===true||st.boost==='on');st.boost=v;draw();send('boost',v?'on':'off')};
$('snd').onclick=()=>{const v=!(st.sound===true||st.sound==='on');st.sound=v;draw();send('sound',v?'on':'off')};
// Переподключение BLE: рвём GATT и поднимаем заново (без ребута платы)
$('relink').onclick=()=>{send('reconnect','1');const b=$('relink');b.classList.add('busy');setTimeout(()=>b.classList.remove('busy'),4000)};

(function buildFans(){const f=$('fans');for(let i=1;i<=6;i++){const b=document.createElement('button');b.textContent=i;b.dataset.f=i;f.appendChild(b)}})();

const themeBtn=$('theme');
function applyTheme(){
  const t=localStorage.getItem('theme')||'auto';
  const dark=t==='dark'||(t==='auto'&&!matchMedia('(prefers-color-scheme: light)').matches);
  document.documentElement.dataset.theme=dark?'dark':'light';
  themeBtn.textContent=t==='auto'?'◐':(dark?'☾':'☀');
  const ab=document.getElementById('arc-bg');
  if(ab)ab.setAttribute('stroke',dark?'#1d2935':'#d4dde5');
  const m=document.querySelector('meta[name=theme-color]');
  if(m)m.content=dark?'#0b1118':'#eef2f6';
}
themeBtn.onclick=()=>{const o=['auto','dark','light'];const c=localStorage.getItem('theme')||'auto';
  localStorage.setItem('theme',o[(o.indexOf(c)+1)%3]);applyTheme();};
matchMedia('(prefers-color-scheme: light)').addEventListener('change',applyTheme);
applyTheme();
poll();setInterval(poll,3000);
</script>
</body></html>)html";

const char MANIFEST_JSON[] = R"json({
  "name": "Tion 3S",
  "short_name": "Tion",
  "description": "Управление бризером Tion 3S",
  "start_url": "/app",
  "scope": "/",
  "display": "standalone",
  "orientation": "portrait",
  "background_color": "#0b1118",
  "theme_color": "#0b1118",
  "icons": [
    {"src": "/appicon.png", "sizes": "512x512", "type": "image/png", "purpose": "any"},
    {"src": "/appicon.png", "sizes": "512x512", "type": "image/png", "purpose": "maskable"}
  ]
})json";

const char SW_JS[] = R"js(const C='tion-ui-v10';
self.addEventListener('install',e=>{e.waitUntil(caches.open(C).then(c=>c.addAll(['/app','/manifest.json','/appicon.png','/sw.js'])).then(()=>self.skipWaiting()))});
self.addEventListener('activate',e=>{e.waitUntil(caches.keys().then(k=>Promise.all(k.filter(x=>x!==C).map(x=>caches.delete(x)))).then(()=>self.clients.claim()))});
self.addEventListener('fetch',e=>{
  if(e.request.method!=='GET')return;
  const u=e.request.url;
  const isApp=u.includes('/app'),isMeta=u.includes('/manifest')||u.includes('/appicon');
  if(!isApp&&!isMeta)return;
  if(isApp){
    // сеть вперёд: обновления интерфейса доходят сразу; кэш — только офлайн-резерв
    e.respondWith(fetch(e.request).then(x=>{const c=x.clone();caches.open(C).then(cc=>cc.put(e.request,x));return x}).catch(()=>caches.match('/app')));
  }else{
    e.respondWith(caches.match(e.request).then(r=>r||fetch(e.request).then(x=>{const c=x.clone();caches.open(C).then(cc=>cc.put(e.request,x));return x})));
  }
});)js";

}  // namespace niceui
}  // namespace esphome
