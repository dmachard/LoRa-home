#ifndef ADMIN_HTML_H
#define ADMIN_HTML_H

#include <pgmspace.h>

const char ADMIN_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="fr"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0"><title>LoRa@Home — Admin</title> <style>@import url('https://fonts.googleapis.com/css2?family=Plus+Jakarta+Sans:wght@300;400;500;600;700;800&display=swap');:root{--bg:#0f172a;--text:#f8fafc;--text-title:#fff;--text-h1:#f8fafc;--header-border:rgba(255,255,255,.05);--pill-bg:rgba(255,255,255,.05);--pill-border:rgba(255,255,255,.08);--pill-color:#cbd5e1;--card-bg:rgba(30,41,59,.5);--card-border-def:rgba(255,255,255,.05);--card-shadow:0 4px 6px -1px rgba(0,0,0,.2);--val-color:#f8fafc;--label-color:#64748b;--divider-border:rgba(255,255,255,.05);--footer-border:rgba(255,255,255,.04);--footer-color:#64748b;--btn-bg:rgba(255,255,255,.06);--btn-border:rgba(255,255,255,.12);--btn-color:#f8fafc}[data-theme="light"]{--bg:#f8fafc;--text:#0f172a;--text-title:#0f172a;--text-h1:linear-gradient(135deg,#0f172a 0%,#334155 100%);--header-border:#e2e8f0;--pill-bg:#fff;--pill-border:#cbd5e1;--pill-color:#334155;--card-bg:#fff;--card-border-def:#e2e8f0;--card-shadow:0 10px 30px -5px rgba(0,0,0,.06),0 4px 12px -2px rgba(0,0,0,.03);--val-color:#0f172a;--label-color:#64748b;--divider-border:#f1f5f9;--footer-border:#e2e8f0;--footer-color:#64748b;--btn-bg:#fff;--btn-border:#cbd5e1;--btn-color:#0f172a}a{text-decoration:none}body{font-family:'Plus Jakarta Sans',system-ui,-apple-system,sans-serif;background:var(--bg);color:var(--text);margin:0;padding:24px;min-height:100vh}.container{max-width:1200px;margin:0 auto}header{display:flex;justify-content:space-between;align-items:center;margin-bottom:32px;border-bottom:1px solid var(--header-border);padding-bottom:20px}h1{font-size:26px;font-weight:800;background:var(--text-h1);-webkit-background-clip:text;-webkit-text-fill-color:transparent;margin:0}.header-status-bar{display:inline-flex;align-items:center;gap:8px;font-size:12px;font-weight:500;color:var(--label-color);margin-top:4px;padding:0;background:none;border:none}.status-item{display:inline-flex;align-items:center;gap:5px}.status-sep{opacity:.35;font-size:10px}.altitude-pill input::-webkit-inner-spin-button,.altitude-pill input::-webkit-outer-spin-button{-webkit-appearance:none;margin:0}.altitude-pill input{-moz-appearance:textfield}.pill-dot{width:7px;height:7px;border-radius:50%;background:#10b981;box-shadow:0 0 8px rgba(16,185,129,.6)}.header-actions{display:flex;align-items:center;gap:8px}.stat-card{background:var(--card-bg);backdrop-filter:blur(8px);border:1px solid var(--card-border-def);border-radius:8px;padding:24px;display:flex;flex-direction:column;box-shadow:var(--card-shadow)}.gw-stat-card{background:rgba(17,24,39,.4);backdrop-filter:blur(24px);border:1px solid rgba(255,255,255,.05);border-radius:8px;padding:16px 20px;display:flex;align-items:center;justify-content:space-between;box-shadow:0 10px 25px -5px rgba(0,0,0,.3)}.stat-info{display:flex;flex-direction:column}.stat-val{font-size:22px;font-weight:800;color:#fff;margin-top:2px;letter-spacing:-.01em}.stat-label{font-size:11px;color:#64748b;letter-spacing:.02em;font-weight:600}.signal-bars{display:flex;align-items:flex-end;gap:3px;height:18px}.signal-bar{width:4px;background:rgba(255,255,255,.15);border-radius:2px}.signal-bar.active{background:#38bdf8}.signal-bar:nth-child(1){height:30%}.signal-bar:nth-child(2){height:50%}.signal-bar:nth-child(3){height:70%}.signal-bar:nth-child(4){height:100%}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:20px;align-items:start}.node-card{background:var(--card-bg);backdrop-filter:blur(8px);border:1px solid var(--card-border,var(--card-border-def));border-radius:8px;padding:24px;box-shadow:var(--card-shadow);transition:all .3s cubic-bezier(.4,0,.2,1);display:flex;flex-direction:column;position:relative;overflow:hidden;box-sizing:border-box}.node-card:hover{border-color:var(--card-border-hover,rgba(255,255,255,.15))}.node-card.offline{border-color:rgba(239,68,68,.15);background:var(--card-bg);opacity:.65}.node-card.offline:hover{border-color:rgba(239,68,68,.35);opacity:.85}.node-card.warning{border-color:rgba(245,158,11,.35)}.node-header{display:flex;justify-content:space-between;align-items:flex-start;margin-bottom:4px}.node-title-group{display:flex;flex-direction:column}.node-name{font-size:20px;font-weight:800;color:var(--text-title);letter-spacing:-.02em}.node-badge{padding:3px 8px;border-radius:4px;font-size:10px;font-weight:700;letter-spacing:.05em;text-transform:uppercase;border:1px solid transparent}.node-readings{display:grid;grid-template-columns:repeat(2,1fr);gap:16px 20px;padding:16px 0;border-top:1px solid var(--divider-border);margin-bottom:12px}.metric-item{display:flex;flex-direction:column;gap:4px;min-width:0}.metric-value-wrapper{display:flex;align-items:center;gap:8px}.metric-icon{width:18px;height:18px;flex-shrink:0}.metric-icon.temp{color:#f43f5e}.metric-icon.hum{color:#0ea5e9}.metric-icon.press{color:#8b5cf6}.metric-icon.light{color:#f59e0b}.metric-icon.co2{color:#10b981}.metric-icon.batt{color:#10b981}.metric-value{font-size:20px;font-weight:700;color:var(--val-color);letter-spacing:-.01em}.metric-value.text-val{font-size:16px;font-weight:700;letter-spacing:0}.metric-unit{font-size:13px;font-weight:600;color:var(--label-color);margin-left:2px}.metric-label{font-size:10px;color:var(--label-color);font-weight:700;text-transform:uppercase;letter-spacing:.05em}.node-footer{display:flex;flex-direction:column;gap:10px;padding-top:12px;border-top:1px solid var(--footer-border);font-size:11px;color:var(--footer-color)}.node-footer-simple{display:flex;align-items:center;justify-content:space-between;gap:8px;font-size:11px;color:var(--footer-color)}.footer-metric-simple{display:inline-flex;align-items:center;gap:6px}.footer-metric-simple b{color:var(--val-color)}.btn-diag-toggle{background:var(--btn-bg);border:1px solid var(--btn-border);color:var(--pill-color);padding:3px 8px;border-radius:4px;font-size:11px;font-weight:600;cursor:pointer;display:inline-flex;align-items:center;gap:4px;transition:all .15s ease}.btn-diag-toggle:hover{background:rgba(255,255,255,.12);color:var(--text-title)}.node-diag-drawer{margin-top:10px;padding:10px 12px;background:rgba(0,0,0,.03);border:1px solid var(--divider-border);border-radius:6px;font-size:11px}[data-theme="dark"] .node-diag-drawer{background:rgba(0,0,0,.25)}.diag-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:6px 12px}.diag-item{display:flex;align-items:center;gap:4px;color:var(--footer-color)}.diag-item b{color:var(--val-color)}.node-radio-icon{width:14px;height:14px;color:#64748b}.stat-divider{color:rgba(255,255,255,.08);font-weight:bold}.radio-badge{font-size:8px;font-weight:700;padding:1px 5px;border-radius:4px;text-transform:uppercase;letter-spacing:.03em;margin-left:6px;display:inline-block}.radio-badge.rssi-strong,.radio-badge.snr-clean{background:rgba(16,185,129,.1);color:#34d399;border:1px solid rgba(16,185,129,.15)}.radio-badge.rssi-medium,.radio-badge.snr-noisy{background:rgba(245,158,11,.1);color:#fbbf24;border:1px solid rgba(245,158,11,.15)}.radio-badge.rssi-weak,.radio-badge.snr-poor{background:rgba(239,68,68,.1);color:#f87171;border:1px solid rgba(239,68,68,.15)}.status-indicator{display:flex;align-items:center;gap:8px}.dot{width:8px;height:8px;border-radius:50%;background:#10b981;box-shadow:0 0 10px rgba(16,185,129,.8);position:relative}.dot::after{content:'';position:absolute;top:0;left:0;width:100%;height:100%;border-radius:50%;background:inherit;animation:dot-pulse 1.8s infinite ease-in-out}.dot.offline{background:#ef4444;box-shadow:0 0 10px rgba(239,68,68,.8)}.dot.warning{background:#f59e0b;box-shadow:0 0 10px rgba(245,158,11,.8)}@keyframes dot-pulse{0%{transform:scale(1);opacity:.8}100%{transform:scale(2.4);opacity:0}}.header-btn,.btn-lang-toggle,.btn-theme-toggle{background:transparent;color:var(--pill-color);border:1px solid transparent;padding:0 10px;height:32px;border-radius:7px;font-weight:600;font-size:12px;letter-spacing:.01em;cursor:pointer;display:inline-flex;align-items:center;justify-content:center;gap:5px;transition:background .15s ease,color .15s ease;white-space:nowrap;box-sizing:border-box;text-decoration:none !important}.header-btn:hover,.btn-lang-toggle:hover,.btn-theme-toggle:hover{background:rgba(255,255,255,.08);color:var(--text-title)}[data-theme="light"] .header-btn,[data-theme="light"] .btn-lang-toggle,[data-theme="light"] .btn-theme-toggle{background:transparent;border-color:transparent;color:#475569}[data-theme="light"] .header-btn:hover,[data-theme="light"] .btn-lang-toggle:hover,[data-theme="light"] .btn-theme-toggle:hover{background:#e2e8f0;color:#0f172a}.header-btn.btn-primary{background:#0284c7;color:#fff !important;border:1px solid transparent;padding:0 14px;margin-left:4px}.header-btn.btn-primary:hover{background:#0369a1}.header-btn.btn-icon-only{padding:0 10px}.header-btn:active,.btn-lang-toggle:active,.btn-theme-toggle:active{transform:translateY(0)}.btn-update{background:linear-gradient(135deg,#ef4444 0%,#dc2626 100%);color:white;border:none;padding:8px 14px;border-radius:6px;font-weight:700;text-decoration:none;font-size:12px;transition:all .2s;box-shadow:0 4px 12px rgba(239,68,68,.2)}.btn-update:hover{transform:translateY(-1px);box-shadow:0 6px 16px rgba(239,68,68,.3)}.btn-metrics{background:var(--btn-bg);color:var(--pill-color);border:1px solid var(--btn-border);padding:8px 14px;border-radius:6px;font-weight:700;text-decoration:none;font-size:13px;margin-right:8px;transition:all .2s}.btn-metrics:hover{color:var(--text-title);border-color:var(--btn-border);opacity:.85}.pulse-ring{width:12px;height:12px;background:#38bdf8;border-radius:50%;box-shadow:0 0 0 0 rgba(56,189,248,.7);animation:pulse 1.6s infinite;margin:0 auto 12px}@keyframes pulse{0%{transform:scale(.95);box-shadow:0 0 0 0 rgba(56,189,248,.7)}70%{transform:scale(1);box-shadow:0 0 0 10px rgba(56,189,248,0)}100%{transform:scale(.95);box-shadow:0 0 0 0 rgba(56,189,248,0)}}.tabs{display:flex;gap:8px;margin-bottom:28px}.tab-btn{background:rgba(255,255,255,.05);border:1px solid rgba(255,255,255,.08);color:#94a3b8;padding:8px 16px;border-radius:6px;font-weight:700;cursor:pointer;transition:all .2s;font-size:13px}.tab-btn:hover{background:rgba(255,255,255,.1);color:#fff}.tab-btn.active{background:#38bdf8;color:#fff;border-color:transparent}.tab-content{display:none}.tab-content.active{display:block}.form-group{margin-bottom:20px}label{display:block;font-size:11px;font-weight:600;text-transform:uppercase;color:#64748b;margin-bottom:8px;letter-spacing:.05em}input[type="text"],input[type="number"],select{width:100%;background:rgba(15,23,42,.6);border:1px solid rgba(255,255,255,.08);padding:10px 14px;border-radius:6px;color:#f8fafc;font-size:13px;transition:all .2s;box-sizing:border-box}input:focus,select:focus{border-color:#38bdf8;outline:none;box-shadow:0 0 0 3px rgba(56,189,248,.15)}.btn{background:#38bdf8;color:#fff;border:none;padding:8px 16px;border-radius:6px;font-weight:600;cursor:pointer;transition:all .2s;font-size:13px;display:inline-flex;align-items:center;justify-content:center;text-decoration:none !important}.btn:hover{transform:translateY(-1px);opacity:.95}.btn:disabled{opacity:.5;cursor:not-allowed;transform:none}.btn-secondary{background:rgba(255,255,255,.08);color:#fff;border:1px solid rgba(255,255,255,.1);box-shadow:none}.btn-secondary:hover{background:rgba(255,255,255,.12)}.btn-danger{background:linear-gradient(135deg,#ef4444 0%,#dc2626 100%);box-shadow:0 4px 12px rgba(239,68,68,.2)}.btn-success{background:linear-gradient(135deg,#10b981 0%,#059669 100%);box-shadow:0 4px 12px rgba(16,185,129,.2)}.hidden{display:none !important}.alert-notice{background:rgba(239,68,68,.1);border:1px solid rgba(239,68,68,.2);color:#fca5a5;padding:18px;border-radius:16px;margin-bottom:24px;font-size:13px;line-height:1.6}.alert-notice a{color:#38bdf8;text-decoration:underline;font-weight:600}.body-center{display:flex;align-items:center;justify-content:center}.card-update{background:linear-gradient(145deg,rgba(30,41,59,.5) 0%,rgba(15,23,42,.75) 100%);backdrop-filter:blur(20px);border:1px solid rgba(255,255,255,.05);border-radius:24px;padding:32px;width:100%;max-width:450px;box-shadow:0 20px 40px -15px rgba(0,0,0,.5);text-align:center}.card-update h3{font-size:20px;font-weight:800;margin-top:0;margin-bottom:24px;background:linear-gradient(135deg,#38bdf8 0%,#818cf8 100%);-webkit-background-clip:text;-webkit-text-fill-color:transparent}.card-update.error h3{background:linear-gradient(135deg,#ef4444 0%,#dc2626 100%);-webkit-background-clip:text;-webkit-text-fill-color:transparent}.card-update.success h3{background:linear-gradient(135deg,#10b981 0%,#059669 100%);-webkit-background-clip:text;-webkit-text-fill-color:transparent}.card-update p{color:#94a3b8;font-size:14px;margin-bottom:16px}.file-input-wrapper{margin-bottom:24px}input[type="file"]{display:none}.custom-file-upload{display:inline-block;padding:12px 24px;background:rgba(15,23,42,.6);border:1px dashed rgba(56,189,248,.4);border-radius:12px;cursor:pointer;font-size:14px;color:#38bdf8;transition:all .2s;width:80%}.custom-file-upload:hover{background:rgba(56,189,248,.1);border-color:#38bdf8}.btn-submit{background:linear-gradient(135deg,#38bdf8 0%,#818cf8 100%);border:none;color:#fff;padding:12px 28px;font-size:14px;font-weight:600;border-radius:12px;cursor:pointer;box-shadow:0 4px 12px rgba(56,189,248,.2);transition:all .2s}.btn-submit:hover{transform:translateY(-2px);box-shadow:0 6px 20px rgba(56,189,248,.35)}.btn-submit:active{transform:translateY(0)}.file-name{margin-top:8px;font-size:12px;color:#64748b}.btn-back{display:inline-block;margin-top:16px;font-size:13px;color:#64748b;text-decoration:none;transition:color .2s}.btn-back:hover{color:#f8fafc}.radio-scanner{position:relative;width:72px;height:72px;display:flex;align-items:center;justify-content:center;background:rgba(14,165,233,.08);border:1px solid rgba(14,165,233,.2);border-radius:50%;margin-bottom:4px;box-shadow:0 0 25px rgba(14,165,233,.15)}.radio-tower-icon{width:36px;height:36px;color:#38bdf8;filter:drop-shadow(0 0 8px rgba(56,189,248,.6))}.radio-tower-icon .wave{animation:radio-wave-pulse 2s infinite ease-in-out}.radio-tower-icon .wave-1{animation-delay:0s}.radio-tower-icon .wave-2{animation-delay:.6s}@keyframes radio-wave-pulse{0%,100%{opacity:.25}50%{opacity:1}}.scanning-card{grid-column:1 / -1;text-align:center;padding:60px 40px;color:#94a3b8;justify-content:center;display:flex;flex-direction:column;align-items:center;gap:16px}.scanning-text{display:flex;align-items:center;gap:4px;font-weight:700;font-size:13px;letter-spacing:.05em;text-transform:uppercase;color:#38bdf8}.loading-banner{display:flex;align-items:center;gap:12px;background:rgba(14,165,233,.1);border:1px solid rgba(14,165,233,.3);color:#38bdf8;padding:16px 20px;border-radius:14px;font-weight:600;font-size:14px;margin-bottom:24px;box-shadow:0 4px 15px rgba(0,0,0,.2);transition:all .3s ease}.spinner-icon{width:20px;height:20px;animation:spin-anim 1.2s linear infinite;flex-shrink:0}@keyframes spin-anim{from{transform:rotate(0deg)}to{transform:rotate(360deg)}}@media (max-width:768px){body{padding:12px}header{flex-direction:column;align-items:stretch;gap:16px;margin-bottom:20px;padding-bottom:16px}.header-actions{width:100%;justify-content:space-between}.header-status-bar{flex-wrap:wrap;gap:6px;margin-top:10px}.status-pill{font-size:11px;padding:4px 10px}.grid{grid-template-columns:1fr;gap:16px}.node-card{padding:18px;border-radius:16px}.node-name{font-size:18px}.node-readings{display:grid;grid-template-columns:repeat(2,1fr);gap:18px 12px;padding:16px 0}.metric-item{min-width:0}.metric-value{font-size:18px}.node-footer{flex-direction:column;align-items:flex-start;gap:8px}.node-footer-right{align-items:flex-start}}@media (max-width:480px){h1{font-size:22px}.header-actions{flex-wrap:wrap;gap:8px}.btn-metrics,.btn,.btn-theme-toggle,.btn-lang-toggle{font-size:12px;padding:8px 12px}.node-readings{grid-template-columns:repeat(2,1fr);gap:14px 8px}}.legend-panel{background:var(--card-bg);border:1px solid var(--card-border-def);border-radius:8px;padding:16px 20px;margin-bottom:24px;box-shadow:var(--card-shadow);backdrop-filter:blur(12px)}.legend-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px}.legend-header h3{margin:0;font-size:15px;font-weight:700;color:var(--text-title)}.legend-close{background:none;border:none;color:var(--label-color);font-size:16px;cursor:pointer;padding:4px 8px}.legend-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(280px,1fr));gap:16px}.legend-item{display:flex;gap:12px;align-items:flex-start;font-size:12px;line-height:1.5}.legend-item p{margin:2px 0 0 0;color:var(--label-color)}.legend-icon{font-size:18px;line-height:1}.logs-card-header{user-select:none;transition:opacity .2s ease}.logs-card-header:hover{opacity:.9}.btn-logs-toggle{background:rgba(56,189,248,.1);border:1px solid rgba(56,189,248,.25);color:#38bdf8;padding:5px 12px;border-radius:20px;font-size:11px;font-weight:600;display:inline-flex;align-items:center;gap:6px;transition:all .2s ease}[data-theme="light"] .btn-logs-toggle{background:rgba(2,132,199,.08);border:1px solid rgba(2,132,199,.2);color:#0284c7}.logs-card-header:hover .btn-logs-toggle{background:rgba(56,189,248,.2);border-color:rgba(56,189,248,.4);transform:translateY(-1px)}[data-theme="light"] .logs-card-header:hover .btn-logs-toggle{background:rgba(2,132,199,.15);border-color:rgba(2,132,199,.35)}.badge-count{background:rgba(255,255,255,.1);color:var(--pill-color);padding:2px 6px;border-radius:4px;font-size:11px;font-weight:700;margin-left:4px;min-width:14px;text-align:center;display:inline-block;transition:all .2s ease}.badge-count.has-errors{background:#ef4444;color:#fff;box-shadow:0 0 8px rgba(239,68,68,.6)}.badge-count.has-warning{background:#f59e0b;color:#fff;box-shadow:0 0 8px rgba(245,158,11,.6)}.badge-count.is-normal{background:rgba(16,185,129,.2);color:#34d399;border:1px solid rgba(16,185,129,.3)}</style> <style>.adm-wrap{max-width:720px;margin:0 auto;padding:24px 16px 48px}.adm-head{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;margin-bottom:24px}.adm-head h1{margin:0;font-size:20px;font-weight:700}.adm-nav{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.adm-nav a,.adm-nav button{font-size:12px;padding:6px 12px;text-decoration:none}.adm-card{background:var(--card-bg);border:1px solid var(--card-border-def);border-radius:12px;padding:20px;margin-bottom:16px}.adm-card h2{margin:0 0 14px;font-size:13px;font-weight:700;text-transform:uppercase;letter-spacing:.06em;color:var(--label-color)}.adm-row{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:12px}.adm-field{display:flex;flex-direction:column;gap:5px;margin-bottom:12px}.adm-field:last-child{margin-bottom:0}.adm-field label{font-size:12px;color:var(--label-color);font-weight:500}.adm-field input,.adm-field select{width:100%;box-sizing:border-box;padding:9px 11px;border-radius:8px;border:1px solid var(--divider-border);background:rgba(0,0,0,.18);color:var(--val-color);font-size:13px;font-family:inherit}.adm-field input:focus,.adm-field select:focus{outline:none;border-color:#38bdf8}.adm-hint{font-size:11px;color:var(--label-color)}.adm-pwd{position:relative;display:flex}.adm-pwd input{padding-right:38px}.adm-eye{position:absolute;right:6px;top:50%;transform:translateY(-50%);background:none;border:none;color:var(--label-color);cursor:pointer;padding:4px;display:flex;opacity:.7}.adm-eye:hover{opacity:1;color:var(--val-color)}.adm-inline{display:flex;gap:8px;align-items:center}.adm-inline input{flex:1;font-family:ui-monospace,monospace;font-size:12px}.adm-check{display:flex;align-items:center;gap:8px;font-size:13px;cursor:pointer;user-select:none}.adm-check input{width:16px;height:16px;cursor:pointer}.adm-ble{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap}.adm-status{display:flex;align-items:center;gap:8px;font-size:13px;font-weight:500}.adm-actions{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;margin-top:20px}.adm-notice{font-size:12px;color:#fbbf24;margin-top:10px}.adm-save-bar{position:sticky;bottom:12px}.adm-reset{background:transparent;border:1px solid rgba(239,68,68,.35);color:#f87171;border-radius:8px;padding:8px 14px;font-size:12px;cursor:pointer}.adm-reset:hover{background:rgba(239,68,68,.12)}.hidden{display:none !important}</style> </head><body><div class="adm-wrap"><header class="adm-head"><h1>LoRa@Home</h1><nav class="adm-nav"><button type="button" id="lang-toggle" class="btn btn-secondary" onclick="toggleLanguage()">FR</button><a href="/metrics" class="btn btn-secondary">Metrics</a><a href="/update" class="btn btn-secondary">OTA</a><a href="/" class="btn btn-secondary" data-i18n="back">Dashboard</a></nav></header><div id="gw-ble-container" class="adm-card"><div class="adm-ble"><div><h2 style="margin-bottom:4px;" data-i18n="ble_title">Bluetooth</h2><div class="adm-status"><span id="gw-status-dot" class="dot offline"></span><span id="gw-status-text" data-i18n="disconnected">Déconnecté</span></div></div><button type="button" class="btn" id="btn-gw-connect" data-i18n="connect">Connecter</button></div><div id="gw-ble-security-notice" class="adm-notice hidden" data-i18n="ble_insecure"> Bluetooth nécessite HTTPS, localhost ou un fichier local. </div></div><form id="gw-config-form" class="hidden"><div class="adm-card"><h2 data-i18n="sec_wifi">Wi-Fi & accès</h2><div class="adm-row"><div class="adm-field"><label for="gw_wifi_ssid" data-i18n="wifi_ssid">SSID</label><input type="text" id="gw_wifi_ssid" required autocomplete="off"></div><div class="adm-field"><label for="gw_wifi_pass" data-i18n="wifi_pass">Mot de passe Wi-Fi</label><div class="adm-pwd"><input type="password" id="gw_wifi_pass" required autocomplete="off"><button type="button" class="adm-eye" onclick="togglePwd('gw_wifi_pass', this)" aria-label="Show/hide"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7S1 12 1 12z"/><circle cx="12" cy="12" r="3"/></svg></button></div></div></div><div class="adm-row"><div class="adm-field"><label for="gw_admin_pass" data-i18n="admin_pass">Mot de passe admin</label><div class="adm-pwd"><input type="password" id="gw_admin_pass" required value="admin" autocomplete="off"><button type="button" class="adm-eye" onclick="togglePwd('gw_admin_pass', this)" aria-label="Show/hide"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7S1 12 1 12z"/><circle cx="12" cy="12" r="3"/></svg></button></div></div><div class="adm-field"><label for="gw_station_alt" data-i18n="altitude">Altitude (m)</label><input type="number" id="gw_station_alt" min="0" max="9000" value="0" required><span class="adm-hint" data-i18n="altitude_hint">Correction pression QNH (localStorage)</span></div></div></div><div class="adm-card"><h2 data-i18n="sec_ip">Réseau</h2><label class="adm-check" style="margin-bottom:12px;"><input type="checkbox" id="gw_use_static"><span data-i18n="use_static">IP statique</span></label><div id="gw-static-ip-fields" class="adm-row hidden"><div class="adm-field"><label for="gw_local_ip">IP</label><input type="text" id="gw_local_ip" placeholder="192.168.1.100"></div><div class="adm-field"><label for="gw_gateway_ip" data-i18n="gateway">Passerelle</label><input type="text" id="gw_gateway_ip" placeholder="192.168.1.1"></div><div class="adm-field"><label for="gw_subnet_mask" data-i18n="subnet">Masque</label><input type="text" id="gw_subnet_mask" placeholder="255.255.255.0"></div></div></div><div class="adm-card"><h2>LoRa (SX1262)</h2><div class="adm-row"><div class="adm-field"><label for="gw_lora_freq" data-i18n="freq">Fréquence (MHz)</label><select id="gw_lora_freq" required><option value="433.0">433.0</option><option value="868.1">868.1</option><option value="868.3">868.3</option><option value="868.5">868.5</option><option value="869.525">869.525</option><option value="915.0">915.0</option></select></div><div class="adm-field"><label for="gw_lora_bw" data-i18n="bw">Bande passante (kHz)</label><select id="gw_lora_bw" required><option value="62.5">62.5</option><option value="125.0">125.0</option><option value="250.0">250.0</option><option value="500.0">500.0</option></select></div></div><div class="adm-row"><div class="adm-field"><label for="gw_lora_sf">SF (6–12)</label><input type="number" id="gw_lora_sf" min="6" max="12" value="9" required></div><div class="adm-field"><label for="gw_lora_cr">CR (5–8)</label><input type="number" id="gw_lora_cr" min="5" max="8" value="5" required></div><div class="adm-field"><label for="gw_lora_sync">Sync Word</label><input type="text" id="gw_lora_sync" value="0x12" required placeholder="0x12"></div></div><div class="adm-field" style="margin-top:4px;"><label for="gw_aes_key" data-i18n="aes_key">Clé AES-128 (32 hex)</label><div class="adm-inline"><input type="text" id="gw_aes_key" minlength="32" maxlength="32" required placeholder="00112233..."><button type="button" class="btn btn-secondary" onclick="generateKey()" data-i18n="gen_key">Générer</button></div></div></div><div class="adm-actions"><button type="button" id="btn-gw-reset" class="adm-reset" data-i18n="reset">Réinitialiser</button><button type="submit" id="btn-save-gw-submit" class="btn btn-primary" data-i18n="save">Enregistrer</button></div></form></div> <script>const i18n = {
fr: {
back: "Dashboard", ble_title: "Bluetooth", disconnected: "Déconnecté", connected: "Connecté",
searching: "Recherche...", reading: "Lecture...", connect: "Connecter", disconnect: "Déconnecter",
ble_insecure: "Bluetooth nécessite HTTPS, localhost ou un fichier local.",
sec_wifi: "Wi-Fi & accès", wifi_ssid: "SSID", wifi_pass: "Mot de passe Wi-Fi",
admin_pass: "Mot de passe admin", altitude: "Altitude (m)", altitude_hint: "Correction pression QNH (localStorage)",
sec_ip: "Réseau", use_static: "IP statique", gateway: "Passerelle", subnet: "Masque",
freq: "Fréquence (MHz)", bw: "Bande passante (kHz)", aes_key: "Clé AES-128 (32 hex)",
gen_key: "Générer", reset: "Réinitialiser", save: "Enregistrer",
saved: "Configuration enregistrée. Redémarrage de la passerelle.",
save_err: "Erreur d'enregistrement.",
reset_confirm: "Réinitialiser la passerelle aux paramètres d'usine ?",
reset_ok: "Passerelle réinitialisée."
},
en: {
back: "Dashboard", ble_title: "Bluetooth", disconnected: "Disconnected", connected: "Connected",
searching: "Searching...", reading: "Reading...", connect: "Connect", disconnect: "Disconnect",
ble_insecure: "Bluetooth requires HTTPS, localhost, or a local file.",
sec_wifi: "Wi-Fi & access", wifi_ssid: "SSID", wifi_pass: "Wi-Fi password",
admin_pass: "Admin password", altitude: "Altitude (m)", altitude_hint: "QNH pressure correction (localStorage)",
sec_ip: "Network", use_static: "Static IP", gateway: "Gateway", subnet: "Subnet mask",
freq: "Frequency (MHz)", bw: "Bandwidth (kHz)", aes_key: "AES-128 key (32 hex)",
gen_key: "Generate", reset: "Factory reset", save: "Save",
saved: "Configuration saved. Gateway is rebooting.",
save_err: "Error saving configuration.",
reset_confirm: "Reset gateway to factory defaults?",
reset_ok: "Gateway reset."
}
};
let lang = localStorage.getItem('lang') || ((navigator.language || '').startsWith('fr') ? 'fr' : 'en');
const t = (k) => (i18n[lang] && i18n[lang][k]) || i18n.fr[k] || k;
function applyLang() {
document.documentElement.lang = lang;
document.querySelectorAll('[data-i18n]').forEach(el => { el.textContent = t(el.dataset.i18n); });
document.getElementById('lang-toggle').textContent = lang.toUpperCase();
}
function toggleLanguage() {
lang = lang === 'fr' ? 'en' : 'fr';
localStorage.setItem('lang', lang);
applyLang();
}
function togglePwd(id, btn) {
const input = document.getElementById(id);
const show = input.type === 'password';
input.type = show ? 'text' : 'password';
btn.style.opacity = show ? '1' : '0.7';
}
function generateKey() {
const bytes = new Uint8Array(16);
crypto.getRandomValues(bytes);
document.getElementById('gw_aes_key').value = Array.from(bytes, b => b.toString(16).padStart(2, '0')).join('');
}
class NimBLEDataPipe {
constructor(serviceUuid, charUuid) {
this.serviceUuid = serviceUuid.toLowerCase();
this.charUuid = charUuid.toLowerCase();
this.device = null;
this.characteristic = null;
this.rxBuffer = new Uint8Array(0);
this.expectedLen = 0;
this.expectedType = 0;
this.headerReceived = false;
this.onJson = null;
this.onDisconnect = null;
}
isConnected() { return this.device && this.device.gatt.connected; }
async connect(prefix) {
this.device = await navigator.bluetooth.requestDevice({
filters: [{ namePrefix: prefix }],
optionalServices: [this.serviceUuid]
});
this.device.addEventListener('gattserverdisconnected', () => this.handleDisconnect());
const server = await this.device.gatt.connect();
const service = await server.getPrimaryService(this.serviceUuid);
this.characteristic = await service.getCharacteristic(this.charUuid);
await this.characteristic.startNotifications();
this.characteristic.addEventListener('characteristicvaluechanged', e => this.handleReceive(e));
}
async disconnect() { if (this.isConnected()) await this.device.gatt.disconnect(); }
handleDisconnect() {
this.characteristic = null;
this.device = null;
this.rxBuffer = new Uint8Array(0);
this.headerReceived = false;
if (this.onDisconnect) this.onDisconnect();
}
handleReceive(event) {
const chunk = new Uint8Array(event.target.value.buffer);
const tmp = new Uint8Array(this.rxBuffer.length + chunk.length);
tmp.set(this.rxBuffer);
tmp.set(chunk, this.rxBuffer.length);
this.rxBuffer = tmp;
if (!this.headerReceived && this.rxBuffer.length >= 3) {
this.expectedType = this.rxBuffer[0];
this.expectedLen = this.rxBuffer[1] | (this.rxBuffer[2] << 8);
this.rxBuffer = this.rxBuffer.slice(3);
this.headerReceived = true;
}
if (this.headerReceived && this.rxBuffer.length >= this.expectedLen) {
const payload = this.rxBuffer.slice(0, this.expectedLen);
this.rxBuffer = new Uint8Array(0);
this.headerReceived = false;
if (this.expectedType === 0x00 && this.onJson) {
try { this.onJson(JSON.parse(new TextDecoder().decode(payload))); } catch (e) { console.error(e); }
}
}
}
async sendJson(obj) {
if (!this.characteristic) return;
const payload = new TextEncoder().encode(JSON.stringify(obj));
const buf = new Uint8Array(3 + payload.length);
buf[0] = 0x00;
buf[1] = payload.length & 0xFF;
buf[2] = (payload.length >> 8) & 0xFF;
buf.set(payload, 3);
await this.characteristic.writeValueWithResponse(buf);
}
}
const $ = (id) => document.getElementById(id);
const form = $('gw-config-form');
const bleContainer = $('gw-ble-container');
const btnConnect = $('btn-gw-connect');
const statusDot = $('gw-status-dot');
const statusText = $('gw-status-text');
const staticCheck = $('gw_use_static');
const staticFields = $('gw-static-ip-fields');
const gwPipe = new NimBLEDataPipe(
"f1e00003-c32a-4b28-86c7-67ab6b5d7a9f",
"f1e00004-c32a-4b28-86c7-67ab6b5d7a9f"
);
const setStatus = (state, key) => {
statusDot.className = 'dot' + (state ? ' ' + state : '');
statusText.textContent = t(key);
};
const updateStatic = () => {
staticFields.classList.toggle('hidden', !staticCheck.checked);
['gw_local_ip', 'gw_gateway_ip', 'gw_subnet_mask'].forEach(id => {
if (staticCheck.checked) $(id).setAttribute('required', '');
else $(id).removeAttribute('required');
});
};
staticCheck.addEventListener('change', updateStatic);
const fillForm = (json) => {
const f = parseFloat(json.lora_freq || 869.525);
$('gw_wifi_ssid').value = json.wifi_ssid || '';
$('gw_wifi_pass').value = json.wifi_pass || '';
$('gw_admin_pass').value = json.admin_pass || '';
staticCheck.checked = !!json.use_static;
$('gw_local_ip').value = json.local_ip || '';
$('gw_gateway_ip').value = json.gateway_ip || '';
$('gw_subnet_mask').value = json.subnet_mask || '';
$('gw_lora_freq').value = f === 869.525 ? '869.525' : f.toFixed(1);
$('gw_lora_bw').value = parseFloat(json.lora_bw || 125.0).toFixed(1);
$('gw_lora_sf').value = json.lora_sf || 9;
$('gw_lora_cr').value = json.lora_cr || 5;
$('gw_lora_sync').value = json.lora_sync || '0x12';
$('gw_aes_key').value = json.aes_key || '';
$('gw_station_alt').value = localStorage.getItem('station_altitude') || '0';
updateStatic();
};
if (!window.isSecureContext) $('gw-ble-security-notice').classList.remove('hidden');
const isHttpMode = location.protocol !== 'file:' &&
location.hostname !== '' &&
location.hostname !== 'localhost' &&
location.hostname !== '127.0.0.1';
if (isHttpMode) {
bleContainer.classList.add('hidden');
form.classList.remove('hidden');
fetch('/api/gw_config').then(r => r.json()).then(fillForm).catch(e => console.error(e));
}
gwPipe.onJson = (json) => {
if (json.aes_key) {
fillForm(json);
setStatus('', 'connected');
} else if (json.status === 'saved') {
alert(t('saved'));
} else if (json.status === 'reseted') {
alert(t('reset_ok'));
}
};
gwPipe.onDisconnect = () => {
setStatus('offline', 'disconnected');
btnConnect.textContent = t('connect');
if (!isHttpMode) form.classList.add('hidden');
};
btnConnect.addEventListener('click', async () => {
if (gwPipe.isConnected()) return gwPipe.disconnect();
try {
setStatus('warning', 'searching');
await gwPipe.connect('ESP32-LoRa-Gateway');
btnConnect.textContent = t('disconnect');
form.classList.remove('hidden');
setStatus('warning', 'reading');
await gwPipe.sendJson({ cmd: 'get_gw_config' });
} catch (e) {
console.error(e);
gwPipe.handleDisconnect();
}
});
form.addEventListener('submit', async (e) => {
e.preventDefault();
localStorage.setItem('station_altitude', $('gw_station_alt').value || '0');
const payload = {
wifi_ssid: $('gw_wifi_ssid').value.trim(),
wifi_pass: $('gw_wifi_pass').value.trim(),
admin_pass: $('gw_admin_pass').value.trim(),
use_static: staticCheck.checked,
local_ip: $('gw_local_ip').value.trim(),
gateway_ip: $('gw_gateway_ip').value.trim(),
subnet_mask: $('gw_subnet_mask').value.trim(),
lora_freq: parseFloat($('gw_lora_freq').value),
lora_bw: parseFloat($('gw_lora_bw').value),
lora_sf: parseInt($('gw_lora_sf').value, 10),
lora_cr: parseInt($('gw_lora_cr').value, 10),
lora_sync: $('gw_lora_sync').value.trim(),
aes_key: $('gw_aes_key').value.trim()
};
if (isHttpMode && !gwPipe.isConnected()) {
try {
const res = await fetch('/api/gw_config', {
method: 'POST',
headers: { 'Content-Type': 'application/json' },
body: JSON.stringify(payload)
});
const json = await res.json();
alert(json.status === 'saved' ? t('saved') : t('save_err'));
} catch (err) {
alert(err.message);
}
} else {
payload.cmd = 'set_gw_config';
await gwPipe.sendJson(payload);
}
});
$('btn-gw-reset').addEventListener('click', async () => {
if (!confirm(t('reset_confirm'))) return;
if (isHttpMode && !gwPipe.isConnected()) {
try {
const json = await (await fetch('/api/gw_reset', { method: 'POST' })).json();
if (json.status === 'reseted') alert(t('reset_ok'));
} catch (e) {
alert(e.message);
}
} else {
await gwPipe.sendJson({ cmd: 'reset_gw_config' });
}
});
applyLang();</script> </body></html>
)rawliteral";

#endif // ADMIN_HTML_H
