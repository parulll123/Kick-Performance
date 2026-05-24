#pragma once

// ── Dashboard HTML (stored in Flash/PROGMEM) ──────────────
// Di-include oleh main.cpp

const char DASHBOARD_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>KickMeter — Performance Command</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Rajdhani:wght@400;500;600;700&family=Orbitron:wght@400;700;900&family=Share+Tech+Mono&display=swap" rel="stylesheet">
<style>
*,*::before,*::after{box-sizing:border-box;margin:0;padding:0}
:root{
  --bg-base:#0a0e1a;--bg-panel:#0f1520;--bg-card:#141c2e;--bg-card2:#111827;
  --border:#1e2d47;--border-hi:#2a3f5f;--accent:#f5a623;--accent2:#e8952a;
  --green:#00e5a0;--green-dim:#00c47d;--blue:#3b9eff;--blue-dim:#2980d4;
  --purple:#a78bfa;--red:#ff5252;--text-primary:#e8edf5;
  --text-secondary:#8899b4;--text-dim:#4a5c78;
  --font-display:'Orbitron',monospace;--font-ui:'Rajdhani',sans-serif;
  --font-mono:'Share Tech Mono',monospace;--sidebar-w:220px;
}
html,body{height:100%;overflow:hidden}
body{background:var(--bg-base);color:var(--text-primary);font-family:var(--font-ui);font-size:15px;display:flex}
.sidebar{width:var(--sidebar-w);min-height:100vh;background:var(--bg-panel);border-right:1px solid var(--border);display:flex;flex-direction:column;flex-shrink:0}
.sidebar-brand{padding:20px 18px 16px;border-bottom:1px solid var(--border)}
.brand-logo{font-family:var(--font-display);font-size:11px;font-weight:700;color:var(--accent);letter-spacing:.12em;line-height:1.3}
.sidebar-user{display:flex;align-items:center;gap:10px;padding:14px 18px;border-bottom:1px solid var(--border)}
.user-avatar{width:36px;height:36px;background:linear-gradient(135deg,var(--accent),#c47a0a);border-radius:8px;display:flex;align-items:center;justify-content:center;font-size:16px}
.user-name{font-size:13px;font-weight:600;color:var(--text-primary);letter-spacing:.03em}
.user-role{font-size:11px;color:var(--text-dim)}
.sidebar-nav{flex:1;padding:12px 0}
.nav-item{display:flex;align-items:center;gap:10px;padding:11px 18px;cursor:pointer;color:var(--text-secondary);font-size:13px;font-weight:500;letter-spacing:.06em;text-transform:uppercase;transition:all .15s;border-left:3px solid transparent;text-decoration:none}
.nav-item:hover{background:rgba(245,166,35,.04);color:var(--text-primary)}
.nav-item.active{color:var(--accent);background:rgba(245,166,35,.08);border-left-color:var(--accent)}
.nav-icon{width:18px;text-align:center;font-size:15px}
.sidebar-bottom{padding:12px 0;border-top:1px solid var(--border)}
.main{flex:1;display:flex;flex-direction:column;overflow:hidden}
.topbar{display:flex;align-items:center;justify-content:space-between;padding:0 28px;height:56px;background:var(--bg-panel);border-bottom:1px solid var(--border);flex-shrink:0}
.topbar-tabs{display:flex}
.tab{padding:0 20px;height:56px;display:flex;align-items:center;font-size:13px;font-weight:600;letter-spacing:.08em;text-transform:uppercase;color:var(--text-dim);cursor:pointer;border-bottom:2px solid transparent;transition:all .15s}
.tab:hover{color:var(--text-secondary)}
.tab.active{color:var(--accent);border-bottom-color:var(--accent)}
.topbar-right{display:flex;align-items:center;gap:16px}
.live-badge{display:flex;align-items:center;gap:6px;background:rgba(0,229,160,.08);border:1px solid rgba(0,229,160,.25);border-radius:20px;padding:5px 12px;font-size:11px;font-weight:600;color:var(--green);letter-spacing:.1em}
.live-dot{width:7px;height:7px;border-radius:50%;background:var(--green);animation:blink 1.2s ease-in-out infinite}
@keyframes blink{0%,100%{opacity:1}50%{opacity:.25}}
.topbar-icon{width:34px;height:34px;background:var(--bg-card);border:1px solid var(--border);border-radius:8px;display:flex;align-items:center;justify-content:center;cursor:pointer;font-size:16px;color:var(--text-secondary)}
.content{flex:1;overflow-y:auto;padding:24px 28px}
.content::-webkit-scrollbar{width:4px}
.content::-webkit-scrollbar-thumb{background:var(--border-hi);border-radius:2px}
.page-header{margin-bottom:22px}
.page-title{font-family:var(--font-display);font-size:26px;font-weight:700;color:var(--text-primary);letter-spacing:.06em;line-height:1}
.page-sub{font-size:13px;color:var(--text-secondary);margin-top:6px;letter-spacing:.02em}
.metrics-row{display:grid;grid-template-columns:1fr 1fr 1fr;gap:16px;margin-bottom:20px}
.metric-card{background:var(--bg-card);border:1px solid var(--border);border-radius:12px;padding:20px 22px;position:relative;overflow:hidden;transition:border-color .2s}
.metric-card::before{content:'';position:absolute;inset:0;background:linear-gradient(135deg,rgba(255,255,255,.015) 0%,transparent 60%);pointer-events:none}
.metric-card.speed{border-top:2px solid var(--accent)}
.metric-card.force{border-top:2px solid var(--blue)}
.metric-card.power{border-top:2px solid var(--green)}
.metric-label{font-size:10px;font-weight:600;letter-spacing:.14em;text-transform:uppercase;color:var(--text-dim);margin-bottom:10px;display:flex;align-items:center;justify-content:space-between}
.metric-icon{font-size:16px;opacity:.7}
.metric-value{font-family:var(--font-display);font-size:48px;font-weight:900;line-height:1;letter-spacing:-.01em;transition:all .4s cubic-bezier(.34,1.56,.64,1)}
.metric-card.speed .metric-value{color:var(--accent)}
.metric-card.force .metric-value{color:var(--blue)}
.metric-card.power .metric-value{color:var(--green)}
.metric-unit{font-size:14px;font-weight:400;opacity:.7;margin-left:4px}
.metric-footer{margin-top:14px;display:flex;align-items:center;gap:8px}
.mini-bars{display:flex;align-items:flex-end;gap:4px;height:50px;margin-top:10px}
.mini-bar{flex:1;border-radius:3px 3px 0 0;background:rgba(245,166,35,.2);transition:height .4s ease,background .3s;min-height:4px}
.mini-bar.active{background:var(--accent)}
.force-gauge{margin-top:14px}
.gauge-track{height:6px;background:rgba(59,158,255,.15);border-radius:3px;overflow:hidden}
.gauge-fill{height:100%;background:linear-gradient(90deg,var(--blue-dim),var(--blue));border-radius:3px;width:0%;transition:width .5s cubic-bezier(.34,1.1,.64,1)}
.gauge-labels{display:flex;justify-content:space-between;font-size:10px;color:var(--text-dim);margin-top:4px;font-family:var(--font-mono)}
.sub-metrics{display:flex;gap:0;margin-top:14px;border:1px solid var(--border);border-radius:8px;overflow:hidden}
.sub-metric{flex:1;padding:8px 12px;border-right:1px solid var(--border)}
.sub-metric:last-child{border-right:none}
.sub-metric-label{font-size:9px;letter-spacing:.12em;text-transform:uppercase;color:var(--text-dim);margin-bottom:3px}
.sub-metric-val{font-family:var(--font-mono);font-size:14px;color:var(--text-primary);font-weight:600}
.power-status{display:flex;align-items:center;justify-content:space-between;background:rgba(0,229,160,.06);border:1px solid rgba(0,229,160,.2);border-radius:8px;padding:9px 14px;margin-top:14px}
.power-status-left{display:flex;align-items:center;gap:8px}
.power-status-icon{font-size:18px}
.power-status-label{font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim)}
.power-status-val{font-size:13px;font-weight:700;color:var(--green);letter-spacing:.05em}
.power-arrow{color:var(--green);font-size:18px;opacity:.7}
.bottom-row{display:grid;grid-template-columns:1fr 1fr;gap:16px;margin-bottom:16px}
.panel{background:var(--bg-card);border:1px solid var(--border);border-radius:12px;overflow:hidden}
.panel-header{display:flex;align-items:center;justify-content:space-between;padding:14px 18px;border-bottom:1px solid var(--border)}
.panel-title{font-size:12px;font-weight:700;letter-spacing:.1em;text-transform:uppercase;color:var(--text-primary)}
.legend{display:flex;gap:12px}
.legend-item{display:flex;align-items:center;gap:5px;font-size:10px;color:var(--text-dim);letter-spacing:.05em}
.legend-dot{width:8px;height:8px;border-radius:2px}
.chart-area{padding:16px 18px;height:200px;position:relative}
.chart-canvas{width:100%;height:100%}
.chart-x-labels{display:flex;justify-content:space-between;padding:4px 18px 10px;font-size:10px;color:var(--text-dim);font-family:var(--font-mono)}
.table-panel{background:var(--bg-card);border:1px solid var(--border);border-radius:12px;overflow:hidden;margin-bottom:16px}
.table-wrap{overflow-x:auto}
table{width:100%;border-collapse:collapse;font-size:13px}
thead th{padding:10px 14px;background:rgba(0,0,0,.3);color:var(--text-dim);font-size:10px;font-weight:600;letter-spacing:.1em;text-transform:uppercase;text-align:left;border-bottom:1px solid var(--border);white-space:nowrap}
tbody td{padding:9px 14px;border-bottom:1px solid rgba(30,45,71,.5);color:var(--text-secondary);font-family:var(--font-mono);font-size:12px;white-space:nowrap}
tbody tr:hover td{background:rgba(245,166,35,.03)}
tbody tr:last-child td{border-bottom:none}
.badge{display:inline-flex;align-items:center;padding:2px 8px;border-radius:4px;font-size:11px;font-weight:700;font-family:var(--font-mono)}
.badge-speed{background:rgba(245,166,35,.12);color:var(--accent)}
.badge-force{background:rgba(59,158,255,.12);color:var(--blue)}
.badge-power{background:rgba(0,229,160,.12);color:var(--green)}
.badge-time{background:rgba(167,139,250,.12);color:var(--purple)}
.stats-row{display:grid;grid-template-columns:1fr 1fr;gap:16px}
.stat-card{background:var(--bg-card);border:1px solid var(--border);border-radius:12px;padding:16px 20px;display:flex;align-items:center;gap:16px}
.stat-icon-wrap{width:44px;height:44px;border-radius:10px;display:flex;align-items:center;justify-content:center;font-size:20px;flex-shrink:0}
.stat-icon-wrap.orange{background:rgba(245,166,35,.12)}
.stat-icon-wrap.teal{background:rgba(0,229,160,.10)}
.stat-label{font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:4px}
.stat-value{font-family:var(--font-display);font-size:20px;font-weight:700;color:var(--text-primary)}
.stat-sub{font-size:11px;color:var(--text-dim);margin-top:1px;font-family:var(--font-mono)}
.action-bar{display:flex;gap:10px;margin-bottom:20px;flex-wrap:wrap}
.btn{display:inline-flex;align-items:center;gap:6px;padding:9px 18px;border:1px solid var(--border);border-radius:8px;font-family:var(--font-ui);font-size:12px;font-weight:600;letter-spacing:.08em;text-transform:uppercase;cursor:pointer;text-decoration:none;transition:all .15s;background:transparent;color:var(--text-secondary)}
.btn-primary{background:var(--accent);color:#0a0e1a;border-color:var(--accent)}
.btn-primary:hover{background:var(--accent2)}
.btn-ghost:hover{background:rgba(255,255,255,.04);color:var(--text-primary)}
.btn-danger{background:rgba(255,82,82,.1);color:var(--red);border-color:rgba(255,82,82,.3)}
.btn-danger:hover{background:rgba(255,82,82,.18)}
.flash{animation:flashIn .5s ease}
@keyframes flashIn{0%{box-shadow:0 0 0 0 rgba(245,166,35,.6)}50%{box-shadow:0 0 20px 6px rgba(245,166,35,.3)}100%{box-shadow:none}}
.empty-row td{text-align:center;color:var(--text-dim);padding:24px !important;font-family:var(--font-ui);font-size:13px;letter-spacing:.04em}
</style>
</head>
<body>

<aside class="sidebar">
  <div class="sidebar-brand">
    <div class="brand-logo">PERFORMANCE<br>COMMAND</div>
  </div>
  <div class="sidebar-user">
    <div class="user-avatar">⚡</div>
    <div>
      <div class="user-name">KICK OPS</div>
      <div class="user-role">Peak Performance</div>
    </div>
  </div>
  <nav class="sidebar-nav">
    <a class="nav-item active"><span class="nav-icon">▦</span> Dashboard</a>
    <a class="nav-item"><span class="nav-icon">◈</span> Speed Analytics</a>
    <a class="nav-item"><span class="nav-icon">✕</span> Strength Bench.</a>
    <a class="nav-item"><span class="nav-icon">⚡</span> Power Metrics</a>
  </nav>
  <div class="sidebar-bottom">
    <a class="nav-item" href="/update" target="_blank"><span class="nav-icon">↑</span> OTA Update</a>
    <a class="nav-item" onclick="resetSession()"><span class="nav-icon">↺</span> Reset Sesi</a>
  </div>
</aside>

<div class="main">
  <header class="topbar">
    <div class="topbar-tabs">
      <div class="tab active">Dashboard</div>
      <div class="tab">Analytics</div>
      <div class="tab">Reports</div>
    </div>
    <div class="topbar-right">
      <div class="live-badge">
        <span class="live-dot" id="liveDot"></span>
        <span id="liveText">CONNECTING</span>
      </div>
      <div class="topbar-icon">🔔</div>
      <div class="topbar-icon">⚙</div>
    </div>
  </header>

  <div class="content">
    <div class="page-header">
      <div class="page-title">OPERATIONAL OVERVIEW</div>
      <div class="page-sub">Real-time telemetric synchronization for biological performance nodes.</div>
    </div>

    <div class="action-bar">
      <button class="btn btn-primary" onclick="generateReport()">⬇ Generate Report</button>
      <button class="btn btn-ghost" onclick="tareScale()">⊖ Tare Scale</button>
      <button class="btn btn-danger" onclick="resetSession()">↺ Reset Sesi</button>
    </div>

    <div class="metrics-row">
      <!-- Speed -->
      <div class="metric-card speed" id="cardSpeed">
        <div class="metric-label">Speed (Kecepatan)<span class="metric-icon">◎</span></div>
        <div class="metric-value" id="valSpeed">—<span class="metric-unit">m/s</span></div>
        <div class="mini-bars" id="miniBars">
          <div class="mini-bar" style="height:20%"></div>
          <div class="mini-bar" style="height:35%"></div>
          <div class="mini-bar" style="height:50%"></div>
          <div class="mini-bar" style="height:40%"></div>
          <div class="mini-bar" style="height:65%"></div>
          <div class="mini-bar" style="height:55%"></div>
          <div class="mini-bar active" style="height:80%"></div>
        </div>
        <div class="metric-footer">
          <span style="color:var(--green);font-size:12px">▲ <span id="speedTrend">—</span></span>
          <span style="color:var(--text-dim);font-size:11px;margin-left:auto">LAST KICK</span>
        </div>
      </div>

      <!-- Force -->
      <div class="metric-card force" id="cardForce">
        <div class="metric-label">Strength (Kekuatan)<span class="metric-icon">✕</span></div>
        <div class="metric-value" id="valForce">—<span class="metric-unit">kg</span></div>
        <div class="force-gauge">
          <div class="gauge-track"><div class="gauge-fill" id="gaugeFill"></div></div>
          <div class="gauge-labels"><span>MIN 0</span><span>MAX</span></div>
        </div>
        <div class="sub-metrics">
          <div class="sub-metric">
            <div class="sub-metric-label">Consistency</div>
            <div class="sub-metric-val" id="valConsistency">—%</div>
          </div>
          <div class="sub-metric">
            <div class="sub-metric-label">Stamina</div>
            <div class="sub-metric-val" id="valStamina">—</div>
          </div>
        </div>
      </div>

      <!-- Power -->
      <div class="metric-card power" id="cardPower">
        <div class="metric-label">Accumulated Result<span class="metric-icon">⚡</span></div>
        <div style="font-size:11px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:6px">TOTAL POWER OUTPUT</div>
        <div class="metric-value" id="valPower">—<span class="metric-unit">W</span></div>
        <div class="power-status">
          <div class="power-status-left">
            <span class="power-status-icon">⚡</span>
            <div>
              <div class="power-status-label">Status</div>
              <div class="power-status-val" id="powerStatus">STANDBY</div>
            </div>
          </div>
          <span class="power-arrow">↗</span>
        </div>
      </div>
    </div>

    <div class="bottom-row">
      <!-- Chart -->
      <div class="panel">
        <div class="panel-header">
          <span class="panel-title">Performance History</span>
          <div class="legend">
            <div class="legend-item"><div class="legend-dot" style="background:var(--accent)"></div>Speed</div>
            <div class="legend-item"><div class="legend-dot" style="background:var(--blue)"></div>Force</div>
            <div class="legend-item"><div class="legend-dot" style="background:var(--green)"></div>Power</div>
          </div>
        </div>
        <div class="chart-area"><canvas class="chart-canvas" id="perfChart"></canvas></div>
        <div class="chart-x-labels"><span>—</span><span>—</span><span>—</span><span>—</span><span>NOW</span><span>—</span></div>
      </div>

      <!-- Last Kick Detail -->
      <div class="panel">
        <div class="panel-header"><span class="panel-title">Last Kick Detail</span></div>
        <div style="padding:18px;">
          <div style="display:grid;grid-template-columns:1fr 1fr;gap:12px;">
            <div style="background:var(--bg-card2);border:1px solid var(--border);border-radius:8px;padding:14px;">
              <div style="font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:6px">Waktu Tempuh (Δt)</div>
              <div style="font-family:var(--font-display);font-size:24px;font-weight:700;color:var(--purple)" id="valDeltaT">—</div>
              <div style="font-size:11px;color:var(--text-dim);margin-top:2px">detik</div>
            </div>
            <div style="background:var(--bg-card2);border:1px solid var(--border);border-radius:8px;padding:14px;">
              <div style="font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:6px">Gaya (Newton)</div>
              <div style="font-family:var(--font-display);font-size:24px;font-weight:700;color:var(--blue)" id="valNewton">—</div>
              <div style="font-size:11px;color:var(--text-dim);margin-top:2px">N</div>
            </div>
            <div style="background:var(--bg-card2);border:1px solid var(--border);border-radius:8px;padding:14px;">
              <div style="font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:6px">Speed (m/s)</div>
              <div style="font-family:var(--font-display);font-size:24px;font-weight:700;color:var(--accent)" id="valSpeedMs">—</div>
              <div style="font-size:11px;color:var(--text-dim);margin-top:2px">m/s</div>
            </div>
            <div style="background:var(--bg-card2);border:1px solid var(--border);border-radius:8px;padding:14px;">
              <div style="font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--text-dim);margin-bottom:6px">Total Tendangan</div>
              <div style="font-family:var(--font-display);font-size:24px;font-weight:700;color:var(--green)" id="valTotal">0</div>
              <div style="font-size:11px;color:var(--text-dim);margin-top:2px">kick(s)</div>
            </div>
          </div>
        </div>
      </div>
    </div>

    <!-- History Table -->
    <div class="table-panel">
      <div class="panel-header">
        <span class="panel-title">Riwayat Tendangan</span>
        <span style="font-size:11px;color:var(--text-dim);font-family:var(--font-mono)" id="histCount">0 records</span>
      </div>
      <div class="table-wrap">
        <table>
          <thead>
            <tr><th>#</th><th>Kecepatan</th><th>Gaya</th><th>Power</th><th>Δt</th><th>Konsistensi</th></tr>
          </thead>
          <tbody id="historyBody">
            <tr class="empty-row"><td colspan="6">Belum ada data — lakukan tendangan pertama</td></tr>
          </tbody>
        </table>
      </div>
    </div>

    <!-- Bottom Stats -->
    <div class="stats-row">
      <div class="stat-card">
        <div class="stat-icon-wrap orange">⏱</div>
        <div>
          <div class="stat-label">Efficiency Rating</div>
          <div class="stat-value"><span id="effGrade">—</span></div>
          <div class="stat-sub" id="effLabel">Belum ada data</div>
        </div>
      </div>
      <div class="stat-card">
        <div class="stat-icon-wrap teal">◈</div>
        <div>
          <div class="stat-label">Total Kicks Sesi</div>
          <div class="stat-value"><span id="totalKicksStat">0</span></div>
          <div class="stat-sub">tendangan tercatat</div>
        </div>
      </div>
    </div>

    <div style="height:20px"></div>
  </div>
</div>

<script>
// ── State ──────────────────────────────────────────────────
let results = [];
let chartData = { speed: [], force: [], power: [] };
let ws = null;
let wsReconnectTimer = null;

// ── WebSocket ──────────────────────────────────────────────
function connectWS() {
  // Koneksi ke WebSocket ESP32 di /ws
  ws = new WebSocket('ws://' + location.host + '/ws');

  ws.onopen = () => {
    setLive(true);
    if (wsReconnectTimer) { clearTimeout(wsReconnectTimer); wsReconnectTimer = null; }
  };

  ws.onclose = () => {
    setLive(false);
    // Reconnect setelah 3 detik
    wsReconnectTimer = setTimeout(connectWS, 3000);
  };

  ws.onerror = () => setLive(false);

  ws.onmessage = (e) => {
    try {
      const d = JSON.parse(e.data);
      if (d.results !== undefined) {
        // Dump riwayat saat baru connect
        results = d.results || [];
        renderHistory();
      } else if (d.type === 'kick') {
        handleNewKick(d);
      }
    } catch(err) { console.error('[WS] Parse error:', err); }
  };
}

function setLive(ok) {
  document.getElementById('liveDot').style.background = ok ? 'var(--green)' : 'var(--red)';
  document.getElementById('liveText').textContent = ok ? 'LIVE SYNC ACTIVE' : 'RECONNECTING...';
}

// ── Handle data tendangan baru ─────────────────────────────
function handleNewKick(d) {
  // Update kartu utama
  animateValue('valSpeed',   d.velocity_kmh, 1);
  animateValue('valForce',   d.force_kgf,    3);
  animateValue('valPower',   d.power,        1);
  animateValue('valDeltaT',  d.deltaT,       3);
  animateValue('valNewton',  d.force_n,      2);
  animateValue('valSpeedMs', d.velocity_ms,  2);

  document.getElementById('valTotal').textContent        = d.total;
  document.getElementById('totalKicksStat').textContent  = d.total;
  document.getElementById('valConsistency').textContent  = d.consistency.toFixed(1) + '%';
  document.getElementById('valStamina').textContent      = d.consistency > 80 ? 'HIGH' : d.consistency > 50 ? 'MED' : 'LOW';

  // Gauge kekuatan (skala 0-200 kg)
  const pct = Math.min(100, (d.force_kgf / 200) * 100);
  document.getElementById('gaugeFill').style.width = pct + '%';

  // Status power
  let status = 'NORMAL';
  if (d.power > 5000)      status = 'PEAK THRESHOLD';
  else if (d.power > 2000) status = 'HIGH OUTPUT';
  document.getElementById('powerStatus').textContent = status;

  // Efficiency
  const eff = calcEfficiency(d.power);
  document.getElementById('effGrade').textContent = eff.grade;
  document.getElementById('effLabel').textContent  = eff.label;

  // Speed trend vs tendangan sebelumnya
  if (results.length > 0) {
    const prev = results[results.length - 1];
    const diff = d.velocity_kmh - prev.vk;
    document.getElementById('speedTrend').textContent =
      (diff >= 0 ? '+' : '') + diff.toFixed(1) + ' m/s';
  }

  // Simpan ke riwayat lokal
  results.push({
    v: d.velocity_ms, vk: d.velocity_kmh,
    f: d.force_n,     fk: d.force_kgf,
    p: d.power,       dt: d.deltaT,
    c: d.consistency
  });

  // Update chart
  chartData.speed.push(d.velocity_kmh);
  chartData.force.push(d.force_kgf);
  chartData.power.push(d.power / 100);
  if (chartData.speed.length > 10) {
    chartData.speed.shift(); chartData.force.shift(); chartData.power.shift();
  }

  renderHistory();
  updateChart();
  updateMiniBars();
  flashCard('cardSpeed');
  flashCard('cardForce');
  flashCard('cardPower');
}

// ── Render tabel riwayat ───────────────────────────────────
function renderHistory() {
  const tbody = document.getElementById('historyBody');
  document.getElementById('histCount').textContent = results.length + ' records';

  if (results.length === 0) {
    tbody.innerHTML = '<tr class="empty-row"><td colspan="6">Belum ada data — lakukan tendangan pertama</td></tr>';
    return;
  }

  tbody.innerHTML = [...results].reverse().slice(0, 20).map((r, i) => {
    const n = results.length - i;
    const cColor = r.c > 80 ? 'var(--green)' : r.c > 50 ? 'var(--accent)' : 'var(--red)';
    return `<tr>
      <td style="color:var(--text-dim)">${n}</td>
      <td><span class="badge badge-speed">${r.vk.toFixed(1)} m/s</span></td>
      <td><span class="badge badge-force">${r.fk.toFixed(2)} kg</span></td>
      <td><span class="badge badge-power">${r.p.toFixed(1)} W</span></td>
      <td><span class="badge badge-time">${r.dt.toFixed(3)}s</span></td>
      <td><span style="color:${cColor};font-weight:700">${r.c.toFixed(1)}%</span></td>
    </tr>`;
  }).join('');
}

// ── Chart canvas ───────────────────────────────────────────
function updateChart() {
  const canvas = document.getElementById('perfChart');
  const ctx = canvas.getContext('2d');
  const W = canvas.offsetWidth, H = canvas.offsetHeight;
  canvas.width = W; canvas.height = H;
  ctx.clearRect(0, 0, W, H);

  ctx.strokeStyle = 'rgba(30,45,71,.5)';
  ctx.lineWidth = 1;
  for (let i = 0; i <= 4; i++) {
    const y = H - H * i / 4;
    ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(W, y); ctx.stroke();
  }

  [
    { data: chartData.speed, color: '#f5a623' },
    { data: chartData.force, color: '#3b9eff' },
    { data: chartData.power, color: '#00e5a0' }
  ].forEach(ds => {
    if (ds.data.length < 2) return;
    const max = Math.max(...ds.data, 1);
    const pts = ds.data.map((v, i) => ({
      x: (i / (ds.data.length - 1)) * W,
      y: H - (v / max) * H * 0.85 - H * 0.05
    }));
    const grad = ctx.createLinearGradient(0, 0, 0, H);
    grad.addColorStop(0, ds.color + '22');
    grad.addColorStop(1, ds.color + '00');
    ctx.beginPath();
    ctx.moveTo(pts[0].x, H);
    pts.forEach(p => ctx.lineTo(p.x, p.y));
    ctx.lineTo(pts[pts.length-1].x, H);
    ctx.closePath();
    ctx.fillStyle = grad; ctx.fill();
    ctx.beginPath();
    ctx.strokeStyle = ds.color; ctx.lineWidth = 2; ctx.lineJoin = 'round';
    pts.forEach((p, i) => i === 0 ? ctx.moveTo(p.x, p.y) : ctx.lineTo(p.x, p.y));
    ctx.stroke();
  });
}

function updateMiniBars() {
  const bars = document.querySelectorAll('.mini-bar');
  const data = chartData.speed.slice(-7);
  const max  = Math.max(...data, 1);
  bars.forEach((bar, i) => {
    bar.style.height = Math.max(5, ((data[i] || 0) / max) * 100) + '%';
    bar.classList.toggle('active', i === bars.length - 1);
  });
}

// ── Utilities ──────────────────────────────────────────────
function animateValue(id, target, decimals) {
  const el = document.getElementById(id);
  const current = parseFloat(el.textContent) || 0;
  const diff = target - current;
  let step = 0;
  const timer = setInterval(() => {
    step++;
    el.textContent = (current + diff * (step / 20)).toFixed(decimals);
    if (step >= 20) { el.textContent = target.toFixed(decimals); clearInterval(timer); }
  }, 16);
}

function flashCard(id) {
  const el = document.getElementById(id);
  el.classList.remove('flash');
  void el.offsetWidth;
  el.classList.add('flash');
}

function calcEfficiency(power) {
  if (power > 8000) return { grade: 'A++', label: 'OPTIMAL' };
  if (power > 5000) return { grade: 'A+',  label: 'EXCELLENT' };
  if (power > 3000) return { grade: 'A',   label: 'VERY GOOD' };
  if (power > 1500) return { grade: 'B+',  label: 'GOOD' };
  if (power > 500)  return { grade: 'B',   label: 'AVERAGE' };
  return { grade: 'C', label: 'BELOW AVERAGE' };
}

// ── Tombol Tare — GET /api/tare ────────────────────────────
async function tareScale() {
  try {
    const res = await fetch('/api/tare');
    if (res.ok) {
      alert('Tare berhasil ✓');
    } else {
      alert('Tare gagal: ' + res.status);
    }
  } catch(e) {
    alert('Tidak bisa terhubung ke perangkat');
  }
}

// ── Tombol Reset — POST /api/reset ─────────────────────────
async function resetSession() {
  if (!confirm('Reset semua riwayat sesi ini?')) return;
  try {
    const res = await fetch('/api/reset', { method: 'POST' });
    if (res.ok) {
      // Bersihkan tampilan lokal
      results = [];
      chartData = { speed: [], force: [], power: [] };
      renderHistory();
      updateChart();
      updateMiniBars();
      ['valSpeed','valForce','valPower','valDeltaT','valNewton','valSpeedMs'].forEach(id => {
        document.getElementById(id).textContent = '—';
      });
      document.getElementById('valTotal').textContent       = '0';
      document.getElementById('totalKicksStat').textContent = '0';
      document.getElementById('gaugeFill').style.width      = '0%';
      document.getElementById('effGrade').textContent       = '—';
      document.getElementById('effLabel').textContent       = 'Belum ada data';
      document.getElementById('speedTrend').textContent     = '—';
    }
  } catch(e) {
    alert('Tidak bisa terhubung ke perangkat');
  }
}

// ── Tombol Export CSV ──────────────────────────────────────
function generateReport() {
  if (results.length === 0) { alert('Belum ada data untuk diekspor'); return; }
  const rows = results.map((r, i) =>
    `${i+1},${r.vk.toFixed(2)},${r.fk.toFixed(3)},${r.p.toFixed(2)},${r.dt.toFixed(3)},${r.c.toFixed(1)}`
  ).join('\n');
  const csv  = 'No,Speed(m/s),Force(kg),Power(W),DeltaT(s),Consistency(%)\n' + rows;
  const blob = new Blob([csv], { type: 'text/csv' });
  const a    = document.createElement('a');
  a.href     = URL.createObjectURL(blob);
  a.download = 'kickmeter_' + Date.now() + '.csv';
  a.click();
}

// ── Init ───────────────────────────────────────────────────
window.addEventListener('load', () => {
  connectWS();
  updateChart();
  window.addEventListener('resize', updateChart);
});
</script>
</body>
</html>
)rawhtml";