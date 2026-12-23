#pragma once
// Single-page control UI, served from flash.
static const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Mechanical Wrist</title>
<style>
 :root{--bg:#111827;--card:#1f2937;--fg:#f3f4f6;--mut:#9ca3af;--on:#16a34a;--off:#4b5563;--acc:#2563eb}
 *{box-sizing:border-box}
 body{margin:0;font-family:system-ui,Arial,sans-serif;background:var(--bg);color:var(--fg);padding:16px;max-width:760px;margin:auto}
 header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px}
 h1{font-size:1.3rem;margin:0}
 h2{font-size:1.05rem;margin:0 0 10px}
 .card{background:var(--card);border-radius:12px;padding:14px;margin-bottom:12px}
 button{border:0;border-radius:8px;padding:10px 14px;font-size:1rem;color:#fff;background:var(--off);cursor:pointer}
 button.active{background:var(--acc)}
 button.power{width:100%;font-weight:600;margin-bottom:10px}
 button.power.on{background:var(--on)}
 button.stop{background:#dc2626;font-weight:700}
 button.power.hold{background:#d97706}
 button:disabled{opacity:.55;cursor:default}
 .row{display:flex;gap:8px;margin-bottom:10px}
 .row button{flex:1}
 input[type=range]{width:100%;margin:6px 0 8px}
 small,label{color:var(--mut)}
 b{color:var(--fg)}
 #conn{font-size:.85rem;color:var(--mut)}
</style></head><body>
<header><h1>Mechanical Wrist</h1><span id="conn">connecting…</span></header>
<div class="card"><button class="stop power" id="stop">⏹ STOP &amp; RELEASE</button></div>
<div class="card">
  <h2 id="name">Stepper motor</h2>
  <button class="power" id="run"></button>
  <button class="power" id="hold"></button>
  <div class="row"><button id="cw">⟳ Clockwise</button><button id="ccw">⟲ Counter-CW</button></div>
  <label for="speed">Speed: <b id="speedVal"></b> steps/s</label>
  <input type="range" id="speed" min="1">
  <small>Position: <span id="pos">0</span> steps</small>
</div>
<script>
const $ = id => document.getElementById(id);
let state = null;

async function api(path){
  try{
    const r = await fetch(path, {cache:'no-store'});
    state = await r.json();
    $('conn').textContent = 'connected';
    render();
  }catch(e){ $('conn').textContent = 'offline'; }
}

$('stop').onclick  = () => api('/api/stop');
$('run').onclick   = () => state && api(`/api/stepper?run=${state.running?0:1}`);
$('hold').onclick  = () => state && api(`/api/stepper?hold=${state.hold?0:1}`);
$('cw').onclick    = () => api('/api/stepper?dir=cw');
$('ccw').onclick   = () => api('/api/stepper?dir=ccw');
$('speed').oninput  = e => $('speedVal').textContent = e.target.value;
$('speed').onchange = e => api(`/api/stepper?speed=${e.target.value}`);

function render(){
  const s = state, run = $('run'), hold = $('hold'), speed = $('speed');
  $('name').textContent = s.name;
  run.textContent = s.running ? 'RUNNING – tap to stop' : 'STOPPED – tap to start';
  run.className = 'power' + (s.running ? ' on' : '');
  hold.disabled = s.running;
  if(s.running){
    hold.textContent = s.hold ? 'Will HOLD position when stopped' : 'Will FREE-WHEEL when stopped';
    hold.className = 'power';
  }else{
    hold.textContent = s.hold ? 'HOLDING POSITION – tap to release' : 'FREE-WHEELING – tap to hold position';
    hold.className = 'power' + (s.hold ? ' hold' : '');
  }
  $('cw').className  = s.cw ? 'active' : '';
  $('ccw').className = s.cw ? '' : 'active';
  $('pos').textContent = s.pos;
  speed.max = s.max;
  if(document.activeElement !== speed){
    speed.value = s.speed;
    $('speedVal').textContent = s.speed;
  }
}

api('/api/status');
setInterval(() => api('/api/status'), 1500);
</script></body></html>)rawliteral";
