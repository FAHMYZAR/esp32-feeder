#pragma once

#include <Arduino.h>

namespace feeder {

class WebPage {
 public:
  static const char* html();
};

inline constexpr char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Pakan Ikan Otomatis</title>
<style>
:root{color-scheme:dark;--bg:#0f172a;--card:#1e293b;--line:#334155;--text:#f8fafc;--muted:#94a3b8;--blue:#0284c7;--green:#10b981;--red:#ef4444;--purple:#8b5cf6}
*{box-sizing:border-box}body{margin:0;padding:16px;background:var(--bg);color:var(--text);font:15px system-ui,sans-serif}.app{max-width:540px;margin:auto;display:grid;gap:14px}header,.card{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:16px}header{display:flex;justify-content:space-between;align-items:center}h1{margin:0;font-size:1.25rem;color:#38bdf8}.badge{padding:4px 9px;border-radius:20px;font-size:.75rem;font-weight:700}.online{background:#064e3b;color:#6ee7b7}.offline{background:#450a0a;color:#fca5a5}.title{margin-bottom:10px;font-weight:700;color:#cbd5e1;font-size:.95rem}.clock{text-align:center;padding:8px 0}.time{font-size:2.8rem;font-weight:800;color:#38bdf8;font-variant-numeric:tabular-nums}.date{color:var(--muted);font-size:.9rem;margin-top:2px}button{width:100%;border:0;border-radius:8px;padding:12px;color:white;background:var(--blue);font:inherit;font-weight:700;cursor:pointer}button:active{transform:scale(.98)}.btn-feed{background:var(--green);font-size:1.1rem;padding:14px}.btn-sync{background:#334155;margin-top:10px}.status-row{display:flex;justify-content:space-between;margin:6px 0;font-size:.9rem}.val{font-weight:700}.sched-list{display:grid;gap:8px;margin-top:10px}.sched-item{display:flex;justify-content:space-between;align-items:center;padding:10px 12px;background:#0f172a;border-radius:8px;border:1px solid var(--line)}.sched-time{font-size:1.2rem;font-weight:700;color:#38bdf8}.sched-add{display:flex;gap:8px;margin-top:12px}input[type=time]{flex:1;background:#0f172a;border:1px solid var(--line);border-radius:8px;padding:10px;color:white;font:inherit}
</style>
</head>
<body>
<main class="app">
<header><h1>🐟 Feeder Otomatis</h1><span id="conn" class="badge online">TERHUBUNG</span></header>
<section class="card">
<div class="title">Waktu RTC (DS3231)</div>
<div class="clock"><div id="time" class="time">--:--:--</div><div id="date" class="date">----/--/--</div></div>
<button class="btn-sync" onclick="syncPhoneTime()">🕒 Sinkronkan Jam HP ke RTC</button>
</section>
<section class="card">
<div class="title">Status Feeder</div>
<div class="status-row"><span style="color:var(--muted)">Status:</span><span id="state" class="val">Standby</span></div>
<div class="status-row"><span style="color:var(--muted)">Sudut Servo:</span><span id="angle" class="val">20°</span></div>
<div style="margin-top:12px"><button class="btn-feed" onclick="feedNow()">🍽️ Beri Pakan Sekarang</button></div>
</section>
<section class="card">
<div class="title">Jadwal Makan Otomatis</div>
<div id="schedList" class="sched-list"></div>
<div class="sched-add"><input type="time" id="newTime" value="08:00"><button style="width:auto;padding:10px 16px" onclick="addSchedule()">+ Tambah</button></div>
</section>
</main>
<script>
const $=id=>document.getElementById(id);let pending=false;
async function feedNow(){await fetch('/api/feed',{method:'POST'});update();}
async function syncPhoneTime(){const n=new Date();const body=`year=${n.getFullYear()}&month=${n.getMonth()+1}&day=${n.getDate()}&hour=${n.getHours()}&minute=${n.getMinutes()}&second=${n.getSeconds()}`;await fetch('/api/time',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});update();}
async function addSchedule(){const v=$('newTime').value;if(!v)return;const [h,m]=v.split(':');await fetch(`/api/schedule?hour=${h}&minute=${m}`,{method:'POST'});update();}
async function update(){if(pending)return;pending=true;try{const r=await fetch('/api/status');if(!r.ok)throw Error();const d=await r.json();$('time').textContent=d.time||'--:--:--';$('date').textContent=d.date||'----/--/--';$('state').textContent=d.feeder.state;$('angle').textContent=d.feeder.angle+'°';$('conn').textContent='TERHUBUNG';$('conn').className='badge online';let html='';(d.schedules||[]).forEach((s,i)=>{html+=`<div class="sched-item"><span class="sched-time">${String(s.hour).padStart(2,'0')}:${String(s.minute).padStart(2,'0')}</span><span style="font-size:0.8rem;color:${s.fedToday?'#10b981':'#94a3b8'}">${s.fedToday?'Sudah makan':'Menunggu'}</span></div>`;});$('schedList').innerHTML=html||'<div style="color:var(--muted);font-size:0.85rem">Belum ada jadwal</div>';}catch(e){$('conn').textContent='TERPUTUS';$('conn').className='badge offline';}finally{pending=false;}}
setInterval(update,2000);update();
</script>
</body>
</html>
)rawliteral";

inline const char* WebPage::html(){return INDEX_HTML;}

}  // namespace feeder
