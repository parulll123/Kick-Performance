#pragma once

/*
  dashboard.h — PERFORMANCE COMMAND v3.1 (REVISED)
  Perbaikan: 
  1. Fungsi animateValue sekarang mendukung unit (satuan) agar span unit tidak terhapus.
  2. Fungsi resetDisplay mengembalikan template HTML asli dengan span unit.
*/

static const char DASHBOARD_HTML[]  = R"rawhtml(
<!DOCTYPE html>
<html lang="id">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Performance Command — KickMeter</title>

    <style>
        @import url('https://fonts.googleapis.com/css2?family=Orbitron:wght@400;600;700;800&family=Rajdhani:wght@400;500;600;700&display=swap');

        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        :root {
            --bg: #07101f;
            --bg2: #0b1628;
            --panel: #101b2e;
            --panel2: #0d1728;
            --border: #203654;
            --border2: #2b466a;
            --text: #e8f0ff;
            --muted: #7e95b8;
            --muted2: #4d668d;

            --orange: #ff9f1a;
            --blue: #3b96ff;
            --green: #20d98b;
            --purple: #a66cff;
            --red: #ff3b3b;

            --font-main: 'Rajdhani', sans-serif;
            --font-tech: 'Orbitron', monospace;
        }

        html,
        body {
            width: 100%;
            min-height: 100%;
            background: radial-gradient(circle at top left, #0e2442 0%, #07101f 42%, #040913 100%);
            color: var(--text);
            font-family: var(--font-main);
        }

        body {
            overflow-x: hidden;
        }

        /* ================= LAYOUT ================= */

        .app {
            display: flex;
            min-height: 100vh;
        }

        .sidebar {
            width: 235px;
            min-height: 100vh;
            background: linear-gradient(180deg, #07111f, #09182c);
            border-right: 1px solid var(--border);
            display: flex;
            flex-direction: column;
            position: fixed;
            left: 0;
            top: 0;
            bottom: 0;
            transition: all 0.25s ease;
            z-index: 20;
        }

        .main {
            margin-left: 235px;
            width: calc(100% - 235px);
            padding: 18px 26px 28px;
            transition: all 0.25s ease;
        }

        /* ================= SIDEBAR COLLAPSE ================= */

        body.sidebar-collapsed .sidebar {
            width: 78px;
        }

        body.sidebar-collapsed .main {
            margin-left: 78px;
            width: calc(100% - 78px);
        }

        body.sidebar-collapsed .brand {
            padding: 22px 10px 18px;
        }

        body.sidebar-collapsed .brand h1,
        body.sidebar-collapsed .system-name,
        body.sidebar-collapsed .version {
            display: none;
        }

        body.sidebar-collapsed .logo-box {
            width: 48px;
            height: 48px;
            margin: 8px auto;
            border-width: 2px;
        }

        body.sidebar-collapsed .logo-box img {
            width: 36px;
            height: 36px;
        }

        body.sidebar-collapsed .nav-item {
            justify-content: center;
            padding: 0;
            gap: 0;
        }

        body.sidebar-collapsed .nav-item span:last-child {
            display: none;
        }

        body.sidebar-collapsed .nav-icon {
            width: auto;
        }

        body.sidebar-collapsed .reset-wrap {
            padding: 12px 8px 20px;
        }

        body.sidebar-collapsed .reset-btn {
            font-size: 0;
            height: 48px;
        }

        body.sidebar-collapsed .reset-btn::before {
            content: "↻";
            font-size: 22px;
        }

        /* ================= SIDEBAR ================= */

        .brand {
            padding: 28px 26px 18px;
            border-bottom: 1px solid rgba(32, 54, 84, 0.55);
        }

        .brand h1 {
            font-family: var(--font-tech);
            font-size: 17px;
            line-height: 1.25;
            letter-spacing: 2px;
            color: white;
        }

        .brand h1 span {
            color: var(--orange);
        }

        .logo-box {
            margin: 22px auto 14px;
            width: 90px;
            height: 90px;
            border: 2px solid var(--orange);
            border-radius: 50%;
            display: flex;
            align-items: center;
            justify-content: center;
            box-shadow: 0 0 22px rgba(255, 159, 26, 0.2);
            background: rgba(255, 159, 26, 0.04);
            overflow: hidden;
            padding: 6px;
            transition: all 0.25s ease;
        }

        .logo-box img {
            width: 72px;
            height: 72px;
            object-fit: contain;
            filter: drop-shadow(0 0 6px rgba(255, 159, 26, 0.3));
            transition: all 0.25s ease;
        }

        /* fallback jika gambar gagal load */
        .logo-box img.error-fallback {
            display: none;
        }

        .logo-fallback-svg {
            display: none;
            width: 60px;
            height: 60px;
        }

        .logo-box img.error-fallback ~ .logo-fallback-svg {
            display: block;
        }

        .system-name {
            text-align: center;
            color: #a7bad8;
            font-size: 17px;
        }

        .version {
            text-align: center;
            color: #7891b5;
            font-size: 14px;
            margin-top: 5px;
        }

        .nav {
            margin-top: 28px;
            flex: 1;
        }

        .nav-item {
            height: 58px;
            display: flex;
            align-items: center;
            gap: 16px;
            padding: 0 24px;
            color: #b7c7df;
            font-size: 17px;
            text-decoration: none;
            border-left: 4px solid transparent;
        }

        .nav-item.active {
            color: var(--orange);
            background: linear-gradient(90deg, rgba(255, 159, 26, 0.15), rgba(255, 159, 26, 0.02));
            border-left-color: var(--orange);
        }

        .nav-icon {
            font-size: 22px;
            width: 24px;
            text-align: center;
        }

        .reset-wrap {
            padding: 18px 16px 24px;
        }

        .reset-btn {
            width: 100%;
            height: 56px;
            border: 1px solid var(--red);
            background: rgba(255, 59, 59, 0.06);
            color: #ff4d4d;
            font-family: var(--font-main);
            font-size: 16px;
            font-weight: 700;
            border-radius: 10px;
            cursor: pointer;
            letter-spacing: 0.5px;
        }

        .reset-btn:hover {
            background: rgba(255, 59, 59, 0.14);
        }

        /* ================= TOPBAR ================= */

        .topbar {
            height: 52px;
            border-bottom: 1px solid var(--border);
            display: flex;
            align-items: center;
            justify-content: space-between;
        }

        .topbar-left {
            display: flex;
            align-items: center;
            height: 100%;
        }

        .sidebar-toggle {
            width: 46px;
            height: 38px;
            border: 1px solid var(--border);
            border-radius: 8px;
            background: rgba(13, 23, 40, 0.8);
            color: var(--orange);
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 22px;
            cursor: pointer;
            margin-right: 10px;
        }

        .sidebar-toggle:hover {
            background: rgba(255, 159, 26, 0.12);
        }

        .tabs {
            display: flex;
            height: 100%;
        }

        .tab {
            height: 100%;
            padding: 0 28px;
            display: flex;
            align-items: center;
            font-size: 17px;
            color: #c3d3eb;
            border-bottom: 2px solid transparent;
        }

        .tab.active {
            color: var(--orange);
            border-bottom-color: var(--orange);
            font-weight: 700;
        }

        .top-actions {
            display: flex;
            align-items: center;
            gap: 12px;
        }

        .live-badge {
            height: 38px;
            padding: 0 16px;
            border: 1px solid var(--border);
            border-radius: 8px;
            background: rgba(13, 23, 40, 0.75);
            display: flex;
            align-items: center;
            gap: 8px;
            color: var(--green);
            font-weight: 700;
        }

        .live-badge.offline {
            color: var(--red);
        }

        .live-dot {
            width: 9px;
            height: 9px;
            background: var(--green);
            border-radius: 50%;
            box-shadow: 0 0 10px var(--green);
        }

        .live-badge.offline .live-dot {
            background: var(--red);
            box-shadow: 0 0 10px var(--red);
        }

        .icon-btn {
            width: 46px;
            height: 38px;
            border: 1px solid var(--border);
            border-radius: 8px;
            background: rgba(13, 23, 40, 0.8);
            color: #c4d6f0;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 20px;
        }

        /* ================= CARDS ================= */

        .content {
            padding-top: 24px;
        }

        .metric-grid {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 18px;
            margin-bottom: 16px;
        }

        .card {
            background: linear-gradient(145deg, rgba(15, 30, 51, 0.96), rgba(8, 17, 32, 0.96));
            border: 1px solid var(--border);
            border-radius: 12px;
            box-shadow: 0 10px 26px rgba(0, 0, 0, 0.18);
        }

        .metric-card {
            padding: 28px 30px 24px;
            min-height: 188px;
            position: relative;
            overflow: hidden;
        }

        .metric-title {
            font-family: var(--font-tech);
            font-size: 14px;
            font-weight: 700;
            letter-spacing: 2px;
            margin-bottom: 18px;
        }

        .metric-title.orange { color: var(--orange); }
        .metric-title.blue   { color: var(--blue); }
        .metric-title.green  { color: var(--green); }

        .metric-icon {
            position: absolute;
            right: 30px;
            top: 34px;
            font-size: 48px;
            opacity: 0.9;
        }

        .metric-icon.orange { color: var(--orange); }
        .metric-icon.blue   { color: var(--blue); }
        .metric-icon.green  { color: var(--green); }

        .metric-value {
            font-family: var(--font-tech);
            font-size: 46px;
            font-weight: 800;
            letter-spacing: 1px;
            line-height: 1;
        }

        .metric-unit {
            font-family: var(--font-main);
            font-size: 28px;
            font-weight: 700;
            margin-left: 10px;
        }

        .unit-orange { color: var(--orange); }
        .unit-blue   { color: var(--blue); }
        .unit-green  { color: var(--green); }

        .metric-line {
            height: 1px;
            background: var(--border);
            margin: 22px 0 14px;
        }

        .metric-footer {
            display: flex;
            justify-content: space-between;
            font-size: 16px;
            color: #b5c7e2;
        }

        .metric-footer strong.orange { color: var(--orange); }
        .metric-footer strong.blue   { color: var(--blue); }
        .metric-footer strong.green  { color: var(--green); }

        /* ================= TABLE ================= */

        .table-card {
            margin-bottom: 14px;
        }

        .panel-header {
            height: 56px;
            border-bottom: 1px solid var(--border);
            display: flex;
            align-items: center;
            justify-content: space-between;
            padding: 0 20px;
        }

        .panel-title {
            font-family: var(--font-tech);
            font-size: 14px;
            letter-spacing: 2px;
            font-weight: 700;
        }

        .panel-count {
            font-size: 18px;
            color: var(--text);
        }

        .table-tools {
            display: flex;
            align-items: center;
            gap: 12px;
        }

        .csv-btn {
            height: 34px;
            padding: 0 14px;
            border: 1px solid var(--green);
            background: rgba(32, 217, 139, 0.08);
            color: var(--green);
            border-radius: 8px;
            font-family: var(--font-main);
            font-size: 14px;
            font-weight: 700;
            cursor: pointer;
            letter-spacing: 0.4px;
        }

        .csv-btn:hover {
            background: rgba(32, 217, 139, 0.16);
        }

        .table-wrap {
            max-height: 245px;
            overflow-y: auto;
        }

        .table-wrap::-webkit-scrollbar { width: 6px; }
        .table-wrap::-webkit-scrollbar-thumb {
            background: #244368;
            border-radius: 8px;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            font-size: 16px;
        }

        thead {
            background: rgba(5, 11, 21, 0.7);
            position: sticky;
            top: 0;
            z-index: 2;
        }

        th {
            height: 38px;
            color: #6180aa;
            font-family: var(--font-tech);
            font-size: 11px;
            letter-spacing: 1.5px;
            font-weight: 600;
            text-align: center;
            border-bottom: 1px solid var(--border);
        }

        td {
            height: 40px;
            text-align: center;
            color: #b8cbe6;
            border-bottom: 1px solid rgba(32, 54, 84, 0.45);
        }

        tbody tr:hover {
            background: rgba(59, 150, 255, 0.05);
        }

        .empty-row td {
            height: 74px;
            color: var(--muted2);
            letter-spacing: 1px;
        }

        /* ================= RESPONSIVE ================= */

        @media (max-width: 1050px) {
            .sidebar { width: 210px; }
            .main { margin-left: 210px; width: calc(100% - 210px); }
            body.sidebar-collapsed .sidebar { width: 78px; }
            body.sidebar-collapsed .main { margin-left: 78px; width: calc(100% - 78px); }
            .metric-grid { grid-template-columns: 1fr; }
        }

        @media (max-width: 760px) {
            .app { flex-direction: column; }
            .sidebar { position: relative; width: 100%; min-height: auto; }
            .main { margin-left: 0; width: 100%; padding: 14px; }
            body.sidebar-collapsed .sidebar { width: 100%; }
            body.sidebar-collapsed .main { margin-left: 0; width: 100%; }
            body.sidebar-collapsed .brand h1,
            body.sidebar-collapsed .system-name,
            body.sidebar-collapsed .version,
            body.sidebar-collapsed .nav-item span:last-child { display: block; }
            body.sidebar-collapsed .nav-item { justify-content: flex-start; padding: 0 24px; gap: 16px; }
            body.sidebar-collapsed .reset-btn { font-size: 16px; }
            body.sidebar-collapsed .reset-btn::before { content: ""; }
            .metric-grid { grid-template-columns: 1fr; }
            .topbar { overflow-x: auto; gap: 12px; }
            .tab { padding: 0 18px; }
            .table-tools { gap: 8px; }
            .csv-btn { font-size: 12px; padding: 0 10px; }
            .panel-count { font-size: 15px; }
        }
    </style>
</head>

<body>
    <div class="app">

        <aside class="sidebar">
            <div class="brand">
                <h1>PERFORMANCE<br><span>COMMAND</span></h1>

                <!-- Logo UNJ -->
                <div class="logo-box">
                    <img
                        id="logoImg"
                        src="https://spm.unj.ac.id/wp-content/uploads/2024/08/cropped-Logo-UNJ-PTNBH-RGB_Logo_Motto_Transparan.png"
                        alt="Logo UNJ"
                        onerror="this.classList.add('error-fallback'); this.onerror=null;"
                    />
                    <!-- SVG fallback jika gambar tidak bisa dimuat -->
                    <svg class="logo-fallback-svg" viewBox="0 0 80 90" xmlns="http://www.w3.org/2000/svg">
                        <path d="M40 4 L74 18 L74 52 Q74 75 40 86 Q6 75 6 52 L6 18 Z"
                              fill="none" stroke="#ff9f1a" stroke-width="3"/>
                        <path d="M40 11 L68 23 L68 51 Q68 70 40 80 Q12 70 12 51 L12 23 Z"
                              fill="rgba(255,159,26,0.08)" stroke="#ff9f1a" stroke-width="1.5" stroke-dasharray="3,2"/>
                        <ellipse cx="40" cy="28" rx="5" ry="8" fill="#ff9f1a" opacity="0.9"/>
                        <ellipse cx="38" cy="26" rx="2.5" ry="5" fill="#ffcc66" opacity="0.8"/>
                        <rect x="38" y="34" width="4" height="14" rx="2" fill="#ff9f1a"/>
                        <rect x="35" y="47" width="10" height="3" rx="1.5" fill="#ff9f1a"/>
                        <rect x="24" y="62" width="32" height="3" rx="1.5" fill="#ff9f1a" opacity="0.7"/>
                        <rect x="28" y="67" width="24" height="2.5" rx="1.2" fill="#ff9f1a" opacity="0.5"/>
                        <text x="40" y="60" text-anchor="middle"
                              font-family="'Orbitron', monospace" font-size="9" font-weight="800"
                              fill="#ff9f1a" letter-spacing="3">UNJ</text>
                    </svg>
                </div>

                <div class="system-name">KickMeter System</div>
                <div class="version">v3.1</div>
            </div>

            <nav class="nav">
                <a class="nav-item active">
                    <span class="nav-icon">▦</span>
                    <span>Dashboard</span>
                </a>
            </nav>

            <div class="reset-wrap">
                <button class="reset-btn" onclick="doTare()">↻ RESET & TARE</button>
            </div>
        </aside>

        <main class="main">

            <header class="topbar">
                <div class="topbar-left">
                    <button class="sidebar-toggle" onclick="toggleSidebar()" title="Toggle Sidebar">☰</button>

                    <div class="tabs">
                        <div class="tab active">DASHBOARD</div>
                    </div>
                </div>

                <div class="top-actions">
                    <div class="live-badge offline" id="liveBadge">
                        <span class="live-dot"></span>
                        <span id="liveText">OFFLINE</span>
                    </div>
                    <div class="icon-btn">⌁</div>
                    <div class="icon-btn">↪</div>
                </div>
            </header>

            <section class="content">

                <div class="metric-grid">
                    <div class="card metric-card">
                        <div class="metric-title orange">KECEPATAN</div>
                        <div class="metric-icon orange">⌁</div>
                        <div class="metric-value">
                            <span id="valSpeed">—</span>
                            <span class="metric-unit unit-orange">m/s</span>
                        </div>
                        <div class="metric-line"></div>
                        <div class="metric-footer">
                            <span>Best Speed Sesi</span>
                            <strong class="orange"><span id="bestSpeedTop">—</span> m/s</strong>
                        </div>
                    </div>

                    <div class="card metric-card">
                        <div class="metric-title blue">GAYA (NEWTON)</div>
                        <div class="metric-icon blue">〽</div>
                        <div class="metric-value">
                            <span id="valForceN">—</span>
                            <span class="metric-unit unit-blue">N</span>
                        </div>
                        <div class="metric-line"></div>
                        <div class="metric-footer">
                            <span>Gaya Puncak</span>
                            <strong class="blue"><span id="peakForceN">—</span> N</strong>
                        </div>
                    </div>

                    <div class="card metric-card">
                        <div class="metric-title green">POWER</div>
                        <div class="metric-icon green">ϟ</div>
                        <div class="metric-value">
                            <span id="valPowerW">—</span>
                            <span class="metric-unit unit-green">W</span>
                        </div>
                        <div class="metric-line"></div>
                        <div class="metric-footer">
                            <span>Power Puncak</span>
                            <strong class="green"><span id="peakPowerW">—</span> W</strong>
                        </div>
                    </div>
                </div>

                <div class="card table-card">
                    <div class="panel-header">
                        <div class="panel-title">RIWAYAT TENDANGAN</div>

                        <div class="table-tools">
                            <button class="csv-btn" onclick="downloadCSV()">⬇ DOWNLOAD CSV</button>
                            <div class="panel-count"><span id="histCount">0</span> records</div>
                        </div>
                    </div>

                    <div class="table-wrap">
                        <table>
                            <thead>
                                <tr>
                                    <th>#</th>
                                    <th>SPEED (M/S)</th>
                                    <th>WEIGHT (KG)</th>
                                    <th>FORCE (N)</th>
                                    <th>POWER (W)</th>
                                    <th>ΔT (S)</th>
                                    <th>TIME</th>
                                </tr>
                            </thead>
                            <tbody id="historyBody">
                                <tr class="empty-row">
                                    <td colspan="7">Belum ada data</td>
                                </tr>
                            </tbody>
                        </table>
                    </div>
                </div>

            </section>
        </main>
    </div>

    <script>
        let results = [];
        let lastCount = -1;
        let rowTimeMap = {};
        let bestSpeed = 0;
        let peakForce = 0;
        let peakPower = 0;

        const POLL_INTERVAL_MS = 1000;

        function setText(id, value) {
            const el = document.getElementById(id);
            if (el) el.textContent = value;
        }

        function fmt(num, dec = 2) {
            if (num === null || num === undefined || isNaN(num)) return '—';
            return Number(num).toFixed(dec);
        }

        function getClock() {
            const d = new Date();
            const yyyy = d.getFullYear();
            const mm = String(d.getMonth() + 1).padStart(2, '0');
            const dd = String(d.getDate()).padStart(2, '0');
            const hh = String(d.getHours()).padStart(2, '0');
            const mi = String(d.getMinutes()).padStart(2, '0');
            const ss = String(d.getSeconds()).padStart(2, '0');
            return `${yyyy}-${mm}-${dd} ${hh}:${mi}:${ss}`;
        }

        function toggleSidebar() {
            document.body.classList.toggle('sidebar-collapsed');
        }

        function setLive(ok) {
            const badge = document.getElementById('liveBadge');
            const text = document.getElementById('liveText');
            badge.classList.toggle('offline', !ok);
            text.textContent = ok ? 'LIVE' : 'OFFLINE';
        }

        async function pollData() {
            try {
                const res = await fetch('/api/results', { cache: 'no-store' });
                if (!res.ok) { setLive(false); return; }

                const data = await res.json();
                setLive(true);

                const arr = Array.isArray(data.results) ? data.results : [];

                arr.forEach(r => {
                    if (!rowTimeMap[r.num]) {
                        rowTimeMap[r.num] = getClock();
                    }
                });

                results = arr;

                if (arr.length !== lastCount) {
                    lastCount = arr.length;
                    updateDashboard();
                }

            } catch (err) {
                setLive(false);
            }
        }

        function updateDashboard() {
            if (results.length === 0) {
                resetDisplayOnly();
                renderTable();
                return;
            }

            const last = results[results.length - 1];

            bestSpeed = Math.max(...results.map(r => Number(r.speed) || 0));
            peakForce = Math.max(...results.map(r => (Number(r.weight) || 0) * 9.81));
            peakPower = Math.max(...results.map(r => (Number(r.power) || 0) * 9.81));

            const speed  = Number(last.speed)  || 0;
            const weight = Number(last.weight) || 0;
            const forceN = weight * 9.81;
            const powerW = (Number(last.power) || 0) * 9.81;

            setText('valSpeed',    fmt(speed, 2));
            setText('valForceN',   fmt(forceN, 1));
            setText('valPowerW',   fmt(powerW, 1));
            setText('bestSpeedTop', fmt(bestSpeed, 2));
            setText('peakForceN',  fmt(peakForce, 1));
            setText('peakPowerW',  fmt(peakPower, 1));

            renderTable();
        }

        function resetDisplayOnly() {
            ['valSpeed','valForceN','valPowerW','bestSpeedTop','peakForceN','peakPowerW'].forEach(id => setText(id, '—'));
            setText('histCount', '0');
        }

        function renderTable() {
            const tbody = document.getElementById('historyBody');
            const count = document.getElementById('histCount');
            if (!tbody || !count) return;

            count.textContent = results.length;

            if (results.length === 0) {
                tbody.innerHTML = `<tr class="empty-row"><td colspan="7">Belum ada data</td></tr>`;
                return;
            }

            const reversed = [...results].reverse();

            tbody.innerHTML = reversed.map(r => {
                const speed   = Number(r.speed)  || 0;
                const weight  = Number(r.weight) || 0;
                const deltaT  = Number(r.time)   || 0;
                const forceN  = weight * 9.81;
                const powerW  = (Number(r.power) || 0) * 9.81;
                const rowTime = rowTimeMap[r.num] || '—';

                return `
                    <tr>
                        <td>${r.num}</td>
                        <td>${fmt(speed, 2)}</td>
                        <td>${fmt(weight, 2)}</td>
                        <td>${fmt(forceN, 1)}</td>
                        <td>${fmt(powerW, 1)}</td>
                        <td>${fmt(deltaT, 3)}</td>
                        <td>${rowTime}</td>
                    </tr>
                `;
            }).join('');
        }

        function csvEscape(value) {
            if (value === null || value === undefined) return '';
            const str = String(value);
            if (str.includes(',') || str.includes('"') || str.includes('\n')) {
                return '"' + str.replace(/"/g, '""') + '"';
            }
            return str;
        }

        function downloadCSV() {
            if (!results || results.length === 0) {
                alert('Belum ada data untuk di-download.');
                return;
            }

            const header = ['No','Speed (m/s)','Weight (kg)','Force (N)','Power (W)','Delta Time (s)','Time'];

            const rows = results.map(r => {
                const speed   = Number(r.speed)  || 0;
                const weight  = Number(r.weight) || 0;
                const deltaT  = Number(r.time)   || 0;
                const forceN  = weight * 9.81;
                const powerW  = (Number(r.power) || 0) * 9.81;
                const rowTime = rowTimeMap[r.num] || getClock();

                return [r.num, fmt(speed,2), fmt(weight,2), fmt(forceN,1), fmt(powerW,1), fmt(deltaT,3), rowTime];
            });

            const csvContent = [
                header.map(csvEscape).join(','),
                ...rows.map(row => row.map(csvEscape).join(','))
            ].join('\n');

            const blob = new Blob([csvContent], { type: 'text/csv;charset=utf-8;' });
            const url  = URL.createObjectURL(blob);
            const a    = document.createElement('a');

            const now = new Date();
            const filename = 'kickmeter_results_'
                + now.getFullYear()
                + String(now.getMonth()+1).padStart(2,'0')
                + String(now.getDate()).padStart(2,'0')
                + '_'
                + String(now.getHours()).padStart(2,'0')
                + String(now.getMinutes()).padStart(2,'0')
                + String(now.getSeconds()).padStart(2,'0')
                + '.csv';

            a.href = url;
            a.download = filename;
            document.body.appendChild(a);
            a.click();
            document.body.removeChild(a);
            URL.revokeObjectURL(url);
        }

        async function doTare() {
            const ok = confirm('Reset data dan tare load cell?');
            if (!ok) return;

            try {
                await fetch('/api/tare', { cache: 'no-store' });

                results    = [];
                lastCount  = -1;
                rowTimeMap = {};
                bestSpeed  = 0;
                peakForce  = 0;
                peakPower  = 0;

                resetDisplayOnly();
                renderTable();

            } catch (err) {
                alert('Gagal melakukan reset & tare.');
            }
        }

        window.onload = () => {
            pollData();
            setInterval(pollData, POLL_INTERVAL_MS);
        };
    </script>

</body>
</html>
)rawhtml";