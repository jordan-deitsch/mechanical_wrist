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
 button:focus-visible{outline:3px solid var(--fg);outline-offset:2px}
 .move{display:flex;gap:12px;margin-bottom:12px}
 .move button{flex:1 1 0;min-width:0;min-height:200px;padding:12px 4px;border-radius:16px;background:var(--acc);font-size:clamp(.95rem,4.4vw,1.4rem);font-weight:700;
  touch-action:none;user-select:none;-webkit-user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
 .move button span{display:block;font-size:4rem;line-height:1.2}
 .move button.on{background:var(--on)}
 #free{width:100%;font-weight:600;margin-bottom:14px}
 #free.hold{background:#b45309}
 input[type=range]{width:100%;margin:6px 0 8px}
 small,label{color:var(--mut)}
 b{color:var(--fg)}
 #conn{font-size:.85rem;color:var(--mut)}
</style></head><body>
<header><h1>Mechanical Wrist</h1><span id="conn">connecting…</span></header>
<div class="move">
  <button id="ccw"><span>⟲</span>Counterclockwise</button>
  <button id="cw"><span>⟳</span>Clockwise</button>
</div>
<div class="card">
  <button id="free">…</button>
  <label for="speed">Speed: <b id="speedVal"></b> steps/s</label>
  <input type="range" id="speed" min="1">
  <small>Position: <span id="pos">0</span> steps</small>
</div>
<script>
const $ = id => document.getElementById(id);
let state = null;     // last status from the ESP32
let held = null;      // direction button being pressed: 'cw', 'ccw' or null
let pending = {};     // parameters waiting to be sent
let busy = false;

// Requests go out one at a time, so a release can never overtake its press.
async function request(path){
  busy = true;
  const abort = new AbortController(), timer = setTimeout(() => abort.abort(), 2000);
  try{
    const r = await fetch(path, {cache:'no-store', signal:abort.signal});
    state = await r.json();
    $('conn').textContent = 'connected';
  }catch(e){
    // Don't start moving again by itself when the connection returns.
    held = null;
    delete pending.run;
    $('conn').textContent = 'offline';
  }
  clearTimeout(timer);
  busy = false;
  render();
  if(Object.keys(pending).length) flush();
}
function flush(){
  const q = new URLSearchParams(pending);
  pending = {};
  request('/api/stepper?' + q);
}
function send(params){
  Object.assign(pending, params);
  if(!busy) flush();
}

function press(dir){
  if(held) return;
  held = dir;
  send({dir, run:1});
  render();
}
function release(dir){
  if(!held || (dir && dir !== held)) return;
  held = null;
  send({run:0});
  render();
}

for(const dir of ['cw','ccw']){
  const b = $(dir), up = () => release(dir);
  b.onpointerdown = e => {
    if(e.button) return;
    b.setPointerCapture(e.pointerId);
    press(dir);
  };
  b.onpointerup = b.onpointercancel = b.onlostpointercapture = b.onblur = up;
  b.oncontextmenu = e => e.preventDefault();
  b.onkeydown = e => {
    if(e.key !== ' ' && e.key !== 'Enter') return;
    e.preventDefault();
    if(!e.repeat) press(dir);
  };
  b.onkeyup = e => { if(e.key === ' ' || e.key === 'Enter') up(); };
}
window.onblur = window.onpagehide = () => release();
document.onvisibilitychange = () => { if(document.hidden) release(); };

$('free').onclick   = () => state && send({hold: state.hold ? 0 : 1});
$('speed').oninput  = e => $('speedVal').textContent = e.target.value;
$('speed').onchange = e => send({speed: e.target.value});

function render(){
  $('cw').className  = held === 'cw' ? 'on' : '';
  $('ccw').className = held === 'ccw' ? 'on' : '';
  if(!state) return;
  const s = state, free = $('free'), speed = $('speed');
  free.textContent = s.hold ? 'HOLDING POSITION – tap to free-wheel' : 'FREE-WHEELING – tap to hold position';
  free.className = s.hold ? 'hold' : '';
  $('pos').textContent = s.pos;
  speed.max = s.max;
  if(document.activeElement !== speed){
    speed.value = s.speed;
    $('speedVal').textContent = s.speed;
  }
}

// While a button is held, repeat the run command: the ESP32 stops the motor
// if these stop arriving (RUN_TIMEOUT_MS in config.h).
setInterval(() => { if(held && !busy) send({dir:held, run:1}); }, 250);
setInterval(() => { if(!held && !busy) request('/api/status'); }, 1500);
request('/api/status');
</script></body></html>)rawliteral";
