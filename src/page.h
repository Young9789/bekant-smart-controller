#pragma once
const char page[] PROGMEM = R"html(<!doctype html>
<html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>BEKANT · Simulator</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#10191c;color:#eef6f4;font:16px system-ui}
main{max-width:440px;margin:6vh auto;padding:22px}header,footer{display:flex;justify-content:space-between;align-items:center}
b{letter-spacing:2px}small{color:#92e8c2}section{background:#1e3034;padding:24px;border-radius:24px;margin:26px 0 18px}
strong{font-size:68px;font-weight:500;letter-spacing:-3px}p{margin:4px 0;color:#bbcec9}
meter{width:100%;accent-color:#92e8c2}div{display:grid;grid-template-columns:1fr 1fr;gap:12px}
button{border:0;background:#263b40;color:inherit;border-radius:16px;font:bold 18px system-ui;padding:20px 4px;cursor:pointer;touch-action:manipulation}
button:active{background:#43625e}button:last-child{grid-column:span 2;color:#ffbaad;background:#462e30}
span{display:block;color:#9dedca;font-weight:400;margin-top:5px}footer{font-size:13px;color:#acbdbb;margin-top:22px}
</style>
<main><header><b>BEKANT</b><small>가상 책상 · v0.3.1</small></header>
<section><p>현재 높이</p><strong id="h">—</strong> cm<meter min="650" max="1250" id="bar"></meter><p id="state">연결 중…</p></section>
<div><button data-api="down">▼ 0.5 cm</button><button data-api="up">▲ 0.5 cm</button>
<button data-api="memory/1">M1<span id="one">—</span></button>
<button data-api="memory/2">M2<span id="two">—</span></button>
<button data-api="stop">정지</button></div>
<footer>저장하려면 기기의 M1 또는 M2를 3초간 누른 뒤 놓으세요.</footer></main>
<script>
const el=id=>document.getElementById(id), cm=n=>(n/10).toFixed(1);
let seq=0;
async function request(path='status'){
 const ticket=++seq;
 try{
  const r=await fetch('/api/'+path,{method:path==='status'?'GET':'POST',headers:{'X-Desk':'sim'},cache:'no-store',signal:AbortSignal.timeout(3000)});
  if(!r.ok)throw Error(r.status===409?'기기의 버튼을 놓아 주세요':'연결 확인 필요');
  const s=await r.json();
  if(ticket!==seq)return;
  el('h').textContent=cm(s.height);el('bar').value=s.height;
  el('one').textContent=cm(s.memory1)+' cm';el('two').textContent=cm(s.memory2)+' cm';
  el('state').textContent=s.status+(s.target?' → '+cm(s.target)+' cm':'');
 }catch(e){if(ticket===seq)el('state').textContent='갱신 실패 · '+e.message}
}
document.querySelectorAll('button').forEach(btn=>btn.onclick=()=>request(btn.dataset.api));
async function poll(){if(!document.hidden)await request();setTimeout(poll,500)}poll();
</script></html>)html";
