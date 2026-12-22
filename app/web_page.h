#pragma once
#include <pgmspace.h>

static const char WEB_PAGE[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="nl"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,interactive-widget=resizes-content">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black">
<meta name="color-scheme" content="light dark">
<meta name="theme-color" content="#000000">
<script>function applyTheme(t){document.documentElement.dataset.theme=t;var m=function(n,v){var e=document.querySelector("meta[name="+n+"]");if(e)e.content=v};m("color-scheme",t);m("theme-color",t==="dark"?"#000000":"#ffffff");m("apple-mobile-web-app-status-bar-style",t==="dark"?"black":"default")}(function(){var t;try{t=localStorage.getItem("dwst_theme")}catch(e){}if(t!=="dark"&&t!=="light")t=matchMedia("(prefers-color-scheme: dark)").matches?"dark":"light";applyTheme(t)})()</script>
<title>MC7580</title>
<link rel="apple-touch-icon" href="/apple-touch-icon.png"><link rel="icon" type="image/png" href="/icon.png">
<meta name="apple-mobile-web-app-title" content="MC7580">
<style>
:root{--gb:#f2f2f7;--gc:#fff;--ge:#f2f2f7;--gec:#fff;--gi:#f2f2f7;--bg:#fff;--fg:#1b1b1b;--mut:#6b6b6b;--card:#f2f2f4;--acc:#4a46b0;--btn:#5b57c4;--mine:#5b57c4;--bd:#d9d9de;--bub:#f2f2f4;--lst:#fff;--warn:#fff3cd;--ok:#1a8f3c}
:root:not([data-theme=dark]) .row{--nl:36%;--al:88%}
:root[data-theme=dark]{--gb:#000;--gc:#1c1c1e;--ge:#1c1c1e;--gec:#2c2c2e;--gi:#2c2c2e;--bg:#111214;--fg:#eee;--mut:#9a9aa2;--card:#1d1e22;--acc:#9a97f2;--btn:#5b57c4;--bd:#33343a;--bub:#2c2c2e;--lst:#000;--mine:#5b57c4;--warn:#4a3c10;--ok:#4cc46f}
*{box-sizing:border-box}
html{height:100%;overflow:hidden;background:var(--lst)}
body{position:fixed;top:0;left:0;right:0;height:100%;margin:0;display:flex;flex-direction:column;background:var(--bg);color:var(--fg);font:16px/1.4 system-ui,sans-serif}
/* laptop or tablet: one centred column, like a chat app window, instead of stretching over the whole screen */
/* laptop: see the wide layout at the end of this style block */
header{padding:6px 12px;border-bottom:1px solid var(--bd);background:var(--lst);flex:none}
.top{display:flex;gap:8px;align-items:center}
#chRg{flex:none;max-width:42%;padding:0 14px;margin-left:auto}   /* the free space before it is for a button for direct messages */
#bk{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1);color:var(--fg)}
body.ddopen #chRg{display:none}
#bk .bkx,body.ddopen #bk .bk1{display:none}
body.ddopen #bk .bkx{display:block}
body.ddopen #cog{margin-left:auto}
/* while a list is open the arrow becomes a cross that closes it and returns to the chat */
#brand{display:none}
#chCh{flex:0 1 auto;max-width:56%;padding:0 18px;display:block;line-height:38px;cursor:default;-webkit-user-select:none;user-select:none}
.chip{flex:1;min-width:0;height:40px;text-align:left;background:rgba(120,120,128,.28);color:var(--fg);border:1px solid rgba(255,255,255,.1);border-radius:20px;padding:0 16px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#ddb{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:14;background:rgba(0,0,0,.94)}
#dd{display:none;position:absolute;left:8px;right:8px;z-index:15;max-height:78%;overflow-y:auto;background:var(--gb);border:0;border-radius:18px;padding:0 0 8px;box-shadow:0 0 0 1px rgba(255,255,255,.08),0 12px 36px rgba(0,0,0,.6)}
.ddh{padding:18px 16px 6px;font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.ddg{margin:0 12px;background:var(--gc);border-radius:12px;overflow:hidden}
.ddr{display:flex;align-items:center;position:relative}
.ddr+.ddr::before{content:'';position:absolute;top:0;left:14px;right:0;height:1px;background:var(--bd)}
.ddp{flex:1;min-width:0;text-align:left;background:none;color:var(--fg);border:0;border-radius:0;padding:10px 12px}
.ddp small{display:block}
.dds{background:none;border:0;font-size:20px;line-height:1;padding:0 14px;height:44px;min-width:50px;display:inline-flex;align-items:center;justify-content:center;color:var(--fg)}
.dds svg{display:block}
.ddn{display:flex;gap:8px;margin:20px 12px 0;padding:8px;background:var(--gc);border-radius:12px}
.ddn input{flex:1;min-width:0;background:none;border:0;border-radius:0;padding:10px 8px}
.ddf{padding:8px 16px 12px;font-size:12px;line-height:1.4;color:var(--mut)}
@keyframes ddin{from{opacity:0;transform:translateX(-26px)}}
@keyframes ddout{to{opacity:0;transform:translateX(-16px)}}
@keyframes ddbin{from{opacity:0}}
@keyframes ddbout{to{opacity:0}}
#dd{animation:ddin .24s cubic-bezier(.2,.9,.25,1)}
#ddb{animation:ddbin .2s ease-out}
#dd.out{animation:ddout .16s ease-in forwards;pointer-events:none}
#ddb.out{animation:ddbout .16s ease-in forwards;pointer-events:none}
@keyframes ddxo{from{grid-template-rows:0fr;opacity:0}to{grid-template-rows:1fr}}
.ddx{display:grid;grid-template-rows:1fr;position:relative}
.ddx.ani{animation:ddxo .26s ease-out}
.ddxi{min-height:0;overflow:hidden;padding:8px 12px 0}
.ddxi>*:last-child{margin-bottom:12px}
.ddxi .grp{background:var(--gi)}
.ddxi .gl{margin:14px 4px 6px}
.ddx::before,.ddx+.ddr::before{content:'';position:absolute;top:0;left:14px;right:0;height:1px;background:var(--bd)}
@media(prefers-reduced-motion:reduce){#dd,.ddx.ani{animation:none}}
.ddp:active{background:rgba(128,128,128,.22)}
.dds:active{opacity:.45}
.dds.chev svg{transition:transform .2s}
.dds.chev.open svg{transform:rotate(180deg)}
.dds.chev.open{color:var(--fg)!important}
.hib{background:none;border:0;border-radius:0;padding:0 2px;margin:-4px 0;height:26px;width:26px;display:inline-flex;align-items:center;justify-content:center;color:var(--mut);text-transform:none}
.hib svg{width:18px;height:18px}
.ddh.glh,.gl.glh{display:flex;align-items:center;justify-content:space-between}
.hlp{margin:0 4px 10px!important}
.ddh+.ddf{padding-top:0}
:is(#dd,#rgp) .shr:has(.shd):active{background:rgba(128,128,128,.22)}
:is(#dd,#rgp) .shkr{display:flex;align-items:center;gap:6px;padding:4px 6px 4px 16px}
:is(#dd,#rgp) .kin{flex:1;min-width:0;background:none;border:0;border-radius:0;padding:10px 0;color:var(--fg);font:16px/1.5 ui-monospace,Menlo,monospace;resize:none;overflow:hidden;white-space:pre;-webkit-appearance:none;outline:0}
:is(#dd,#rgp) .kin.kemp{font-family:inherit;white-space:pre-wrap;min-height:24px}
:is(#dd,#rgp) .kin::placeholder{color:var(--mut);font-family:inherit}
:is(#dd,#rgp) .kic{display:flex;flex:0 0 auto}
:is(#dd,#rgp) .kb{background:none;border:0;border-radius:0;padding:0;width:42px;height:44px;display:flex;align-items:center;justify-content:center;color:var(--acc)}
:is(#dd,#rgp) .kb:active{opacity:.45}
:is(#dd,#rgp) .kb.arm{color:#ff9f0a}
:is(#dd,#rgp) .shf.err{color:#ff453a}
:is(#dd,#rgp) .shr{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:48px;padding:0 16px;font-size:15px;color:var(--fg);border-bottom:1px solid var(--bd)}
:is(#dd,#rgp) .shr:last-child{border-bottom:0}
:is(#dd,#rgp) .shr input[type=text]{flex:1;min-width:0;background:none;border:0;border-radius:0;padding:12px 0;color:var(--fg);font-size:16px}
:is(#dd,#rgp) .shm{color:var(--mut)}
:is(#dd,#rgp) .shd{color:#ff453a;cursor:pointer}
:is(#dd,#rgp) .shf{font-size:12px;line-height:1.4;color:var(--mut);margin:7px 8px 0}
input,select,button,textarea{font:inherit;color:var(--fg);background:var(--bg);border:1px solid var(--bd);border-radius:8px;padding:8px}
textarea{width:100%;font-family:ui-monospace,Menlo,monospace;overflow-wrap:anywhere}
/* 16px keeps iOS from zooming in when a field is tapped; no coloured focus outline, same calm look as the message field */
input,select,textarea{font-size:16px}
input:focus,select:focus,textarea:focus,button:focus{outline:0}
button{background:var(--btn);color:#fff;border:0;cursor:pointer}
button.sec{background:var(--card);color:var(--fg);border:1px solid var(--bd)}
#cog{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1)}
#cog svg{display:block}
#ovt{flex:1;text-align:center}
#ovi[hidden]{display:none}
#ovi.on{color:var(--acc)}
#cfg .cfh{font-size:12px;line-height:1.4;color:var(--mut);margin:7px 8px 0}
#st{font-size:11.5px;color:var(--mut);margin-top:3px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#vu{height:3px;margin-top:5px;border-radius:2px;background:var(--bd);overflow:hidden}
#vu i{display:block;height:100%;width:1%;border-radius:2px;background:#34c759;transition:width .8s ease-out,background-color .8s}
#banner{display:none;background:var(--warn);padding:8px 12px;font-size:14px;flex:none}
#list{flex:1;min-height:0;background:var(--lst);border-top:13px solid transparent;overflow-y:auto;padding:10px 12px;-webkit-overflow-scrolling:touch;overscroll-behavior:contain}
.row{display:flex;align-items:flex-end;margin:0 0 10px;--nl:70%;--al:30%}
.row.mine{justify-content:flex-end}
.row{position:relative}
.row.swr .msg{transition:transform .22s cubic-bezier(.2,.9,.25,1)}
.swh{position:absolute;right:6px;top:50%;width:30px;height:30px;margin-top:-15px;border-radius:50%;background:rgba(120,120,128,.36);color:var(--fg);font:600 16px/30px -apple-system,system-ui,sans-serif;text-align:center;opacity:0;transform:scale(.5);pointer-events:none}
.swh.on{background:var(--acc);color:#fff}
.row.sys{justify-content:center}
.row.gn{margin-bottom:2px}
.row.in{animation:pop .34s cubic-bezier(.2,.9,.25,1);transform-origin:0 100%}
.row.in.mine{transform-origin:100% 100%}
@keyframes pop{from{opacity:0;transform:translateY(16px) scale(.94)}to{opacity:1;transform:none}}
@media(prefers-reduced-motion:reduce){.row.in{animation:none}}
.row.dchip{justify-content:center;margin:10px 0 12px}
.dchip span{flex:none;background:rgba(120,120,128,.28);border-radius:14px;padding:4px 12px;font-size:12px;color:var(--mut)}
.row.gp:not(.mine) .msg{border-top-left-radius:6px}
.row.gn:not(.mine) .msg{border-bottom-left-radius:6px}
.row.gp.mine .msg{border-top-right-radius:6px}
.row.gn.mine .msg{border-bottom-right-radius:6px}
.row.gn:not(.mine) .mt{display:none}
.row.gn.mine .mt .tm{display:none}
.mt{float:right;display:flex;flex-wrap:wrap;justify-content:flex-end;gap:2px 6px;font-size:11px;color:var(--mut);margin:6px 0 -1px 10px}
.msg.mine .mt{color:rgba(255,255,255,.72)}
#dn{position:absolute;right:12px;bottom:calc(100% + 10px);z-index:6;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.45);border:1px solid rgba(255,255,255,.12);color:var(--fg);opacity:0;pointer-events:none;transition:opacity .2s}
#dn.show{opacity:1;pointer-events:auto}
.msg{display:flow-root;background:var(--bub);border-radius:20px;padding:8px 13px 6px;max-width:88%;word-wrap:break-word;overflow-wrap:anywhere;cursor:pointer}
.msg.mine{background:var(--mine);color:#fff;max-width:88%}
.msg.mine .meta,.msg.mine .ms{color:rgba(255,255,255,.72)}
.msg.mine .ms.ok{color:#fff}
.msg.mine .ms.bad{color:#ffc2bd}
.msg.tome{box-shadow:inset 3px 0 0 var(--acc)}
.msg.sys{background:none;color:var(--mut);font-size:13px;text-align:center;max-width:100%;cursor:default;padding:4px}
.head{display:flex;align-items:center;gap:7px;margin-bottom:2px;min-width:0}
.who{font-weight:600;font-size:13px;color:hsl(var(--h),70%,var(--nl));white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.txt{display:inline;font-size:16px;line-height:1.4}
.txt a{color:var(--acc);text-decoration:underline;text-underline-offset:2px}
.msg.mine .txt a{color:#fff}
.meta{display:flex;flex-wrap:wrap;justify-content:flex-end;gap:2px 6px;font-size:11px;color:var(--mut);margin-top:2px}
.ms.ok{color:var(--ok);font-weight:600}
.kv b{font-weight:400;color:var(--mut)}
.men.me{background:var(--warn);border-radius:4px;padding:0 3px}
form#snd{position:relative;display:flex;gap:8px;align-items:flex-end;padding:8px 12px calc(8px + env(safe-area-inset-bottom,0px));background:var(--lst);flex:none}
form#snd textarea{flex:1;min-width:0;display:block;box-sizing:border-box;width:auto;height:44px;max-height:132px;resize:none;overflow-y:auto;border-radius:22px;padding:11px 18px;line-height:22px;font-family:inherit;background:var(--bg);overflow-wrap:anywhere;word-break:break-word;hyphens:auto;-webkit-hyphens:auto}
form#snd #atb{flex:none;width:44px;height:44px;padding:0;border-radius:50%;font-size:22px;line-height:1;background:var(--card);border:1px solid var(--bd)}
form#snd textarea.w,form#snd textarea.w:focus{border-color:#ff9f0a}
form#snd textarea.f,form#snd textarea.f:focus,form#snd textarea.o,form#snd textarea.o:focus{border-color:#ff453a}
form#snd #go:disabled{opacity:.35}
form#snd textarea:focus{outline:0;border-color:var(--bd);caret-color:var(--acc)}   /* same calm look with and without the keyboard */
form#snd #go{flex:none;width:44px;height:44px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center}
#ac{position:absolute;left:12px;right:12px;bottom:calc(100% + 6px);max-height:40vh;overflow-y:auto;overscroll-behavior:contain;background:var(--gec);border-radius:14px;box-shadow:0 8px 28px rgba(0,0,0,.35),0 0 0 .5px rgba(128,128,128,.3);z-index:5}
#ac[hidden]{display:none}
#ac button{display:block;width:100%;text-align:left;background:linear-gradient(rgba(120,120,128,.4),rgba(120,120,128,.4)) 16px 100%/calc(100% - 16px) 1px no-repeat;color:var(--fg);border:0;border-radius:0;padding:13px 16px;font:17px -apple-system,system-ui,sans-serif;-webkit-tap-highlight-color:transparent}
#ac button:active{background-color:rgba(120,120,128,.24)}
#ac button:last-child{background-image:none}
/* full-screen sheet for settings and message details */
#con,#ov{--ln:rgba(255,255,255,.16)}
#con{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:30;background:var(--lst);color:var(--fg);flex-direction:column;font:12px/1.45 ui-monospace,Menlo,monospace}
:root:not([data-theme=dark]) #con,:root:not([data-theme=dark]) #ov{--ln:var(--bd)}
#conh{display:flex;gap:8px;justify-content:space-between;align-items:center;padding:6px 10px;background:var(--card);border-bottom:1px solid var(--ln);font:600 14px -apple-system,system-ui,sans-serif;flex:none}
#conh button{background:none;border:0;color:var(--fg);font-size:14px;padding:6px 8px}
.ctab,.cact{display:flex;gap:2px;padding:3px;border-radius:20px;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1)}
.crt{display:flex;align-items:center;gap:8px;margin-left:auto}
.ctab button{padding:6px 13px !important;border-radius:16px !important}
.cact button{padding:6px 11px !important;border-radius:16px !important}
.ctab button.on{background:var(--mine) !important;color:#fff !important}
#con:not(.k-cli) #conu,#con.k-cli #conp{display:none}
#log,#rxl,#out,#conin{display:none;flex:1;min-height:0}
#con.k-log #log,#con.k-rx #rxl,#con.k-cli #out{display:block}
#con.k-cli #conin{display:flex;flex:none}
#conrz{display:none}
#log{margin:0;padding:8px 12px;overflow-y:auto;white-space:pre-wrap;overflow-wrap:anywhere;-webkit-overflow-scrolling:touch;color:var(--fg)}
#rxl{overflow-y:auto;-webkit-overflow-scrolling:touch;font:14px/1.45 -apple-system,system-ui,sans-serif}
#out{padding:10px 12px 4px;overflow-y:auto;-webkit-overflow-scrolling:touch}
.cb{width:fit-content;max-width:88%;margin:0 0 8px;padding:8px 12px;border-radius:16px;white-space:pre-wrap;overflow-wrap:anywhere;font:12.5px/1.5 ui-monospace,Menlo,monospace}
.cb.me{margin-left:auto;background:var(--mine);color:#fff;border-bottom-right-radius:4px}
.cb.re{background:var(--bub);color:var(--fg);border-bottom-left-radius:4px}
#conin{align-items:flex-end;gap:8px;padding:8px 12px calc(8px + env(safe-area-inset-bottom,0px));background:var(--lst);border-top:1px solid var(--ln)}
#conin input{flex:1;min-width:0;height:44px;border-radius:22px;padding:0 18px;font:16px ui-monospace,Menlo,monospace;background:var(--bg);color:var(--fg);border:1px solid var(--bd)}
#conin input:focus{outline:0;caret-color:var(--acc)}
#cgo{flex:none;width:44px;height:44px;padding:0;border-radius:50%;background:var(--btn);border:0;display:flex;align-items:center;justify-content:center}
.rxc{display:flex;gap:10px;padding:11px 12px;border-bottom:1px solid var(--ln)}
.rxb{flex:none;width:24px;height:24px;border-radius:6px;border:1.5px solid var(--acc);color:var(--acc);font:600 13px/21px system-ui,sans-serif;text-align:center}
.rxb.t{background:var(--mine);border-color:var(--mine);color:#fff}
.rxt{flex:1;min-width:0}
.rxh{display:flex;justify-content:space-between;align-items:flex-start;gap:8px}
.rxh b{font-weight:600;color:var(--fg);overflow-wrap:anywhere}
.rxh i{font-style:normal;font-size:11px;letter-spacing:.04em;color:var(--acc);margin-left:6px}
.rxs{flex:none;display:flex;align-items:center;gap:5px;font-size:12px;color:var(--mut)}
.rxs svg{width:22px;height:17px}
.rxm{color:var(--mut);font-size:12px;margin:1px 0 4px}
.rxr{display:flex;gap:8px;font:12px/1.5 ui-monospace,Menlo,monospace}
.rxr>span:first-child{flex:none;width:118px;color:var(--mut)}
.rxr>span:last-child{flex:1;min-width:0;color:var(--fg);overflow-wrap:anywhere}
.rh{display:inline-block;margin-right:5px}
#ov{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:20;background:var(--lst);flex-direction:column}
#ovh{display:flex;justify-content:space-between;gap:8px;align-items:center;padding:6px 12px;border-bottom:1px solid var(--ln);background:var(--lst);font-weight:600;flex:none}
#conh #conx,#ovx,#ovi{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1);color:var(--fg);font-size:0}
#ovc{flex:1;min-height:0;overflow-y:auto;padding:12px}
.quote{background:var(--card);border-radius:10px;padding:8px 10px;margin-bottom:10px;overflow-wrap:anywhere}
.kv{margin:4px 0}
#ovc h4{margin:16px 0 6px}
.path .hop{padding:6px 10px;border-left:3px solid var(--acc);margin-left:6px;overflow-wrap:anywhere}
.path .hop.end{border-left-color:var(--ok);font-weight:600}
.path .arr{color:var(--mut);margin-left:10px;line-height:1.1}
.msgd .quote{background:var(--bub);border-radius:16px;border-bottom-left-radius:4px;padding:10px 14px;margin:2px 0 12px;font-size:16px}
.msgd .kv{display:flex;gap:10px;margin:0;padding:10px 0;border-bottom:1px solid var(--ln);font-size:14px}
.msgd .kv b{flex:none;width:130px;font-weight:400;color:var(--mut)}
.msgd .kv span{flex:1;min-width:0;overflow-wrap:anywhere}
.msgd h4{margin:20px 0 4px;font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.msgd .meta{margin:12px 0 2px;font-size:13px;color:var(--mut)}
.msgd .path .hop{display:flex;align-items:center;gap:10px;margin:0;padding:10px 0;border-left:0;border-bottom:1px solid var(--ln);font-weight:400}
.msgd .path .hop .nb{flex:none;width:24px;height:24px;border-radius:6px;border:1.5px solid var(--acc);color:var(--acc);font:600 12px/21px system-ui,sans-serif;text-align:center}
.msgd .path .hop.end .nb{background:var(--mine);border-color:var(--mine);color:#fff}
.msgd .path .hop .nm{flex:1;min-width:0;font-size:14px}
.msgd .path .hop.end .nm{font-weight:600}
.msgd .path .hop .id{flex:none;font:12px ui-monospace,Menlo,monospace;color:var(--mut)}
.msgd .path .arr{display:none}
.msgd small{color:var(--mut);line-height:1.5}
.spin{display:inline-block;animation:sp 2.2s linear infinite}
@keyframes sp{to{transform:rotate(360deg)}}
@media(prefers-reduced-motion:reduce){.spin{animation:none}}
.ms.bad{color:#d9534f;font-weight:600}
#st svg{height:11px;width:14px;vertical-align:-1px;margin-right:3px}
#st .ok{color:#34c759;font-weight:600}
#st .dim{opacity:.45}
.gl{margin:20px 4px 6px;font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.gl:first-child{margin-top:6px}
.grp{background:var(--card);border-radius:14px;overflow:hidden}
#cfg .fl{display:flex;align-items:center;justify-content:space-between;gap:12px;margin:0;padding:0 16px;min-height:48px;font-size:15px;color:var(--fg);border-bottom:1px solid var(--ln)}
#cfg .fl:last-child{border-bottom:0}
#cfg .fl>span{flex:none}
#cfg .fl input,#cfg .fl select{flex:1;min-width:0;width:auto;text-align:right;text-align-last:right;background:none;border:0;border-radius:0;padding:12px 0;color:var(--mut);font-size:16px;-webkit-appearance:none;appearance:none}
#cfg .fl input::placeholder{color:var(--mut)}
.swrow{padding-top:10px !important;padding-bottom:10px !important}
.swrow .t{flex:1;min-width:0;font-size:15px;color:var(--fg)}
.pbtn{display:block;width:100%;margin-top:22px;padding:14px;border-radius:24px;font-size:16px}
label.sw{position:relative;display:inline-block;width:51px;height:31px;flex:none;margin:0}
label.sw input{position:absolute;inset:0;width:100%;height:100%;margin:0;opacity:0;z-index:1;cursor:pointer}
.sl{position:absolute;inset:0;border-radius:31px;background:#8e8e93;transition:background .2s}
.sl::before{content:"";position:absolute;left:2px;top:2px;width:27px;height:27px;border-radius:50%;background:#fff;box-shadow:0 2px 4px rgba(0,0,0,.3);transition:transform .2s}
label.sw input:checked+.sl{background:#34c759}
label.sw input:checked+.sl::before{transform:translateX(20px)}
#cfg input,#cfg select{width:100%}
.row{display:flex;gap:8px}.row>*{flex:1}
small{color:var(--mut)}

/* where you stopped reading: a NIEUW line above the first unread message and a pill that jumps to it */
#nw{display:none;position:absolute;left:50%;transform:translateX(-50%);z-index:6;max-width:86%;padding:9px 16px;border-radius:20px;background:var(--gl-bg);border:1px solid var(--gl-bd);box-shadow:var(--gl-sh),0 6px 18px rgba(0,0,0,.35);-webkit-backdrop-filter:blur(18px) saturate(1.6);backdrop-filter:blur(18px) saturate(1.6);color:var(--fg);font-weight:600;font-size:14px;white-space:nowrap}
#nw.show{display:block;animation:nwin .2s ease-out}
@keyframes nwin{from{opacity:0;transform:translate(-50%,-8px)}}
.row.newl{display:flex;align-items:center;gap:10px;margin:6px 4px 14px;color:var(--acc);font-size:12px;font-weight:700;letter-spacing:.1em}
.row.newl::before,.row.newl::after{content:'';flex:1;height:1px;background:var(--acc);opacity:.45}
.row.newl span{flex:none;background:var(--gl-bg);border:1px solid var(--gl-bd);box-shadow:var(--gl-sh);border-radius:14px;padding:4px 12px;font-size:12px;font-weight:600;letter-spacing:.04em;color:var(--acc)}
/* liquid glass, like the iOS bars: a soft lit surface, a bright upper edge, a faint lower edge, a little depth */
:root{--gl-bg:linear-gradient(180deg,rgba(255,255,255,.95),rgba(255,255,255,.6) 60%,rgba(255,255,255,.8)),rgba(235,235,240,.7);--gl-bd:rgba(0,0,0,.07);--gl-sh:inset 0 1px 0 #fff,inset 0 -1px 0 rgba(0,0,0,.05),0 4px 14px rgba(0,0,0,.1)}
:root[data-theme=dark]{--gl-bg:linear-gradient(180deg,rgba(255,255,255,.12),rgba(255,255,255,.03) 55%,rgba(255,255,255,.07)),rgba(40,40,44,.7);--gl-bd:rgba(255,255,255,.13);--gl-sh:inset 0 1px 0 rgba(255,255,255,.34),inset 0 -1px 0 rgba(255,255,255,.07),inset 0 0 14px rgba(255,255,255,.04),0 4px 14px rgba(0,0,0,.4)}
.chip,#bk,#cog,#conh #conx,#ovx,#ovi,.ctab,.cact,#dn,.dchip span,form#snd #atb{background:var(--gl-bg);border:1px solid var(--gl-bd);box-shadow:var(--gl-sh)}
#dn{-webkit-backdrop-filter:blur(18px) saturate(1.6);backdrop-filter:blur(18px) saturate(1.6)}   /* a blur only where messages scroll underneath; the bars and pills have a plain surface behind them */
.dchip span{box-shadow:var(--gl-sh)}

/* the lists as an iOS sheet: a light surface to the bottom of the screen, large rounded top corners, grouped rounded
   cards inside, tall rows with a hairline that starts after the left margin */
#dd{left:0;right:0;bottom:0;max-height:none;border-radius:28px 28px 0 0;background:var(--gb);padding:6px 0 calc(28px + env(safe-area-inset-bottom,0px));box-shadow:0 -1px 0 rgba(0,0,0,.06),0 -12px 40px rgba(0,0,0,.18)}
:root[data-theme=dark] #dd{background:var(--gc);box-shadow:0 -1px 0 rgba(255,255,255,.1),0 -12px 40px rgba(0,0,0,.6)}
.ddg,.ddn{border-radius:22px;margin-left:16px;margin-right:16px}
:root[data-theme=dark] .ddg,:root[data-theme=dark] .ddn{background:var(--gec)}
.ddn{margin-top:30px;padding:6px 6px 6px 10px}
.ddh{padding:20px 32px 8px}
.ddf{padding:8px 32px 12px}
.ddp{padding:16px 18px;font-size:17px}
.dds{height:56px}
.ddr+.ddr::before,.ddx::before,.ddx+.ddr::before{left:18px}
.ddxi{padding:8px 16px 0}

/* settings as an iOS sheet, like the channel list: a light surface, grouped rounded cards, tall rows; the node (name + ID) on top */
#ov.cfgs{background:var(--gb)}
:root[data-theme=dark] #ov.cfgs{background:var(--gc)}
#ov.cfgs #ovh{background:transparent;border-bottom:0;padding:10px 16px 6px}
#ov.cfgs #ovc{padding:8px 16px calc(28px + env(safe-area-inset-bottom,0px))}
#cfg .grp{border-radius:22px;background:var(--gc)}
:root[data-theme=dark] #cfg .grp{background:var(--gec)}
#cfg .fl{min-height:56px;padding:0 18px;font-size:17px;border-bottom:0;position:relative}
#cfg .fl+.fl::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#cfg .gl{margin:30px 20px 8px}
#cfg .cfh{margin:8px 20px 0}
.prof{display:flex;align-items:center;gap:16px;padding:16px 18px;background:var(--gc);border-radius:22px;margin-top:4px}
:root[data-theme=dark] .prof{background:var(--gec)}
.pbd{flex:1;min-width:0}
#cfg .prof input{display:block;width:100%;padding:2px 0;border:0;background:none;border-radius:0;font-size:24px;font-weight:600;color:var(--fg)}
#pid{display:flex;align-items:center;gap:6px;width:100%;padding:4px 0 0;border:0;background:none;border-radius:0;text-align:left;font-size:14px;color:var(--mut)}
#pid span:first-child{min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#pid .ch{margin-left:auto;flex:none}
/* calm start: the page fades in once the first messages are in, instead of filling up piece by piece */
:root{background:var(--bg)}
body{transition:opacity .35s ease-out}
#brandv{text-align:center;padding:14px 0 30px}
#brandv .bn{font-size:22px;font-weight:700;letter-spacing:.3px;color:var(--fg)}
#brandv .bn b{font-weight:700;color:#7b78e8}
#brandv small{display:block;margin-top:4px;color:var(--mut);font-size:13px}
body>*{transition:opacity .35s ease-out}
body.boot>*:not(#splash){opacity:0}
#splash{position:fixed;top:0;left:0;right:0;bottom:0;display:flex;align-items:center;justify-content:center;font:700 36px/1 system-ui,sans-serif;letter-spacing:.5px;color:var(--fg);background:var(--lst);z-index:99;pointer-events:none;opacity:0;visibility:hidden;transition:opacity .35s ease-out,visibility 0s .35s}
#splash b{font-weight:700;color:#7b78e8;margin-left:2px}
body.boot #splash{opacity:1;visibility:visible;transition:none}
/* laptop / wide window: the channel list is always on the left (a third), the chat on the right */
#rgp{display:none}
@media(min-width:900px){
 :root{--lw:clamp(300px,33.3vw,440px);--cl:max(16px,calc((100vw - var(--lw) - 780px)/2))}   /* --cl: space left of the chat column's content */
 html{background:var(--lst)}
 body{background:var(--lst);left:0;right:0;width:auto;margin:0;border:0;display:grid;grid-template-columns:var(--lw) minmax(0,1fr);grid-template-rows:auto auto minmax(0,1fr) auto}
 header{grid-column:1/3;grid-row:1;padding:8px 16px}
 #banner{grid-column:2;grid-row:2}
 #list{grid-column:2;grid-row:3;padding:10px var(--cl)}
 form#snd{grid-column:2;grid-row:4;padding-left:calc(var(--cl) - 4px);padding-right:calc(var(--cl) - 4px)}
 #ac{left:calc(var(--cl) - 4px);right:calc(var(--cl) - 4px)}
 #bk{display:none}
  header{position:relative}
  #brand{display:block;position:absolute;left:20px;top:8px;line-height:38px;font-size:20px;font-weight:700;letter-spacing:.3px;color:var(--fg);-webkit-user-select:none;user-select:none;pointer-events:none}
  #brand b{font-weight:700;color:#7b78e8;margin-left:1px}
  #conrz{display:block;position:absolute;right:0;bottom:0;width:24px;height:24px;cursor:nwse-resize;touch-action:none;z-index:3;background:linear-gradient(135deg,transparent 55%,rgba(128,128,128,.55) 55%,rgba(128,128,128,.55) 62%,transparent 62%,transparent 72%,rgba(128,128,128,.55) 72%,rgba(128,128,128,.55) 79%,transparent 79%)}
  #ovh,#conh{cursor:grab;touch-action:none;user-select:none;-webkit-user-select:none}
  #ovh button,#conh button,#conh input{cursor:pointer}
 #chCh{margin-left:calc(var(--lw) + var(--cl) - 16px);max-width:calc(100vw - var(--lw) - 300px)}   /* the channel name sits above the chat, with its region next to it; settings stay on the right */
 #chRg{margin-left:0}
 #cog{margin-left:auto}
 #st,#vu{margin-left:calc(var(--lw) + var(--cl) - 16px)}   /* status line and activity bar line up with the channel name */
 #st{font-size:13.5px;margin-top:6px}
 #vu{height:4px;margin-top:7px}
 #dd{display:block!important;position:static;grid-column:1;grid-row:2/5;top:auto;left:auto;right:auto;bottom:auto;max-height:none;border-radius:0 0 22px 0;margin-bottom:8px;box-shadow:none;animation:none!important;transform:none;opacity:1!important;border-right:1px solid var(--bd);border-bottom:1px solid var(--bd);background:var(--gb);overflow-y:auto;padding:0 0 16px}
 :root[data-theme=dark] #dd{background:var(--gc)}
 #ddb{display:none!important}
 #rgp{display:none;position:absolute;top:60px;left:16px;width:340px;max-height:min(70vh,560px);overflow-y:auto;z-index:16;background:var(--gc);border-radius:20px;padding:0 0 10px;box-shadow:0 0 0 1px rgba(128,128,128,.25),0 16px 48px rgba(0,0,0,.45)}
 :root:not([data-theme=dark]) #rgp{background:var(--gb)}
 :root:not([data-theme=dark]) #rgp .ddg{background:var(--gc)}
 :root[data-theme=dark] #rgp .ddg{background:var(--gec)}
 body.rgopen #rgp{display:block;animation:rgin .16s ease-out}
 @keyframes rgin{from{opacity:0;transform:translateY(-6px)}}
 .ddh{padding:18px 20px 8px}
 .ddf{padding:8px 20px 12px}
 .ddg{margin:0 12px}
 .ddn{margin:22px 12px 0}
 .ddr.cur{background:rgba(91,87,196,.2)}
 .ddr:not(.cur) .ddp:hover{background:rgba(128,128,128,.14)}
 #nw{left:calc(var(--lw) + (100% - var(--lw))/2)}
 #ov{left:50%;top:50%;right:auto;bottom:auto;transform:translate(calc(-50% + var(--ox,0px)),calc(-50% + var(--oy,0px)));width:min(560px,92vw);height:min(780px,90vh);border-radius:26px;overflow:hidden;box-shadow:0 0 0 1px rgba(128,128,128,.3),0 20px 60px rgba(0,0,0,.5)}
 #con{left:50%;top:50%;right:auto;bottom:auto;transform:translate(calc(-50% + var(--ox,0px)),calc(-50% + var(--oy,0px)));width:var(--cw,min(900px,94vw));height:var(--chh,min(760px,90vh));border-radius:20px;overflow:hidden;box-shadow:0 0 0 1px rgba(128,128,128,.3),0 20px 60px rgba(0,0,0,.5)}
}
</style></head><body class="boot"><div id="splash" aria-hidden="true">MC<b>7580</b></div>
<header>
<div class="top">
<span id="brand" aria-hidden="true">MC<b>7580</b></span>
<button type="button" id="bk" aria-label="Kanalenlijst"><svg class="bk1" width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg><svg class="bkx" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button>
<span class="chip" id="chCh">kanaal</span>
<button type="button" class="chip" id="chRg">regio ▾</button>
<button type="button" class="sec" id="cog" aria-label="Instellingen"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round" aria-hidden="true"><path d="M9.75 4.64 L10.05 1.99 L13.95 1.99 L14.25 4.64 L15.61 5.20 L17.70 3.54 L20.46 6.30 L18.80 8.39 L19.36 9.75 L22.01 10.05 L22.01 13.95 L19.36 14.25 L18.80 15.61 L20.46 17.70 L17.70 20.46 L15.61 18.80 L14.25 19.36 L13.95 22.01 L10.05 22.01 L9.75 19.36 L8.39 18.80 L6.30 20.46 L3.54 17.70 L5.20 15.61 L4.64 14.25 L1.99 13.95 L1.99 10.05 L4.64 9.75 L5.20 8.39 L3.54 6.30 L6.30 3.54 L8.39 5.20 Z"/><circle cx="12" cy="12" r="3.1"/></svg></button>
</div>
<div id="st">laden...</div><div id="vu"><i id="vui"></i></div>
</header>
<button type="button" id="nw"></button>
<div id="ddb"></div><div id="dd"></div><div id="rgp"></div>
<div id="banner">Nog geen wifi ingesteld. Tik op ⚙ rechtsboven, kies je netwerk en voer het wachtwoord in.</div>
<div id="list"></div>
<form id="snd" autocomplete="off">
<button type="button" id="dn" aria-label="Naar het laatste bericht"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button>
<div id="ac" hidden></div>
<button type="button" class="sec" id="atb" title="Noem iemand">@</button>
<textarea id="txt" rows="1" placeholder="Bericht naar het kanaal..." enterkeyhint="send" autocapitalize="sentences" required></textarea>
<button type="submit" id="go" aria-label="Stuur"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M12 19V5M5 12l7-7 7 7"/></svg></button>
</form>
<div id="con" class="k-cli"><div id="conh"><button type="button" id="conx" aria-label="Sluiten"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><span class="ctab"><button type="button" id="tcli" class="on">CLI</button><button type="button" id="tlog">Log</button><button type="button" id="trx">RX</button></span><span class="crt"><span class="cact"><button type="button" id="conu">Update</button><button type="button" id="conp">Pauze</button><button type="button" id="conc">Wis</button></span></span></div><pre id="log"></pre><div id="rxl"></div><div id="out"></div><form id="conin"><input id="cmd" autocapitalize="off" autocorrect="off" spellcheck="false" enterkeyhint="send" placeholder="opdracht, bv. help"><button type="submit" id="cgo" aria-label="Stuur"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M12 19V5M5 12l7-7 7 7"/></svg></button></form></div>
<div id="ov"><div id="ovh"><button type="button" id="ovx" aria-label="Sluiten"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><span id="ovt"></span><button type="button" id="ovi" aria-label="Uitleg" hidden><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M12 11v5"/><circle cx="12" cy="8" r=".6" fill="currentColor"/></svg></button></div><div id="ovc"></div></div>
<div id="cfgbox" hidden>
<form id="cfg">
<div class="prof"><div class="pbd"><input name="name" id="f_name" maxlength="20" placeholder="Naam" aria-label="Naam" autocomplete="off"><button type="button" id="pid"><span id="pidt">Node-ID</span><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true" style="flex:none;margin-left:auto"><circle cx="8" cy="15" r="4"/><path d="M11 12l9-9M16 7l3 3M14 9l2 2"/></svg><span class="ch" style="margin-left:0">›</span></button></div></div>
<div class="gl">Radio</div>
<div class="grp">
<label class="fl"><span>Frequentie (MHz)</span><input name="freq" id="f_freq" inputmode="decimal"></label>
<label class="fl"><span>Bandbreedte (kHz)</span><input name="bw" id="f_bw" inputmode="decimal"></label>
<label class="fl"><span>SF</span><input name="sf" id="f_sf" inputmode="numeric"></label>
<label class="fl"><span>CR</span><input name="cr" id="f_cr" inputmode="numeric"></label>
</div>
<p class="cfh">Pas dit alleen aan als je netwerk een andere radio-instelling gebruikt. Alle nodes in een netwerk moeten dezelfde frequentie, bandbreedte, SF en CR hebben.</p>
<div class="gl">Berichten</div>
<div class="grp"><div class="fl swrow"><span class="t">Auto herhalen</span><label class="sw"><input type="checkbox" id="f_ar"><span class="sl"></span></label></div></div>
<p class="cfh">Stuurt je bericht opnieuw (na 5 seconden, maximaal 3 keer) als geen repeater het herhaalt.</p>
<div class="gl">Weergave</div>
<div class="grp"><div class="fl swrow"><span class="t">Donkere modus</span><label class="sw"><input type="checkbox" id="f_dark"><span class="sl"></span></label></div></div>
<p class="cfh">Het uiterlijk verandert pas na Opslaan en herstarten.</p>
<div class="gl">Wifi</div>
<div class="grp">
<label class="fl"><span>Netwerk</span><select id="f_net"></select></label>
<label class="fl"><span>Of typ de naam</span><input name="ssid" id="f_ssid" autocapitalize="off"></label>
<label class="fl"><span>Wachtwoord</span><input name="pass" id="f_pass" type="password" autocomplete="new-password" placeholder="leeg = ongewijzigd"></label>
</div>
<p class="cfh">Kies je netwerk in de lijst, of typ de naam als het niet verschijnt. Laat het wachtwoord leeg om het huidige te houden.</p>
<button type="submit" class="pbtn">Opslaan en herstarten</button>
<div id="infobox"><p><small id="info"></small></p>
<p><small id="sys" style="line-height:1.6"></small></p></div>
<div id="brandv"><div class="bn">MC<b>7580</b></div><small id="bver"></small></div>
</form>
</div>
<script>
const $=id=>document.getElementById(id);
const txt=$('txt'),ac=$('ac'),L=$('list');
let LIM=137;   // longest message in bytes: the node adds the sender name and ': ' to it
function chk(){const n=new TextEncoder().encode(txt.value).length;txt.classList.toggle('w',n>=LIM-17&&n<LIM);txt.classList.toggle('f',n===LIM);txt.classList.toggle('o',n>LIM);$('go').disabled=n>LIM}
function grow(){chk();txt.style.height='auto';txt.style.height=Math.min(txt.scrollHeight,132)+'px';if(typeof stick!=='undefined'&&stick&&typeof bottom==='function')bottom()}
const MQ=matchMedia('(min-width:900px)'),wide=()=>MQ.matches;   // laptop: the channel list stays open on the left, the chat is on the right
let last=0,first=true,me='',stick=true,fast=0,ovMode='';
const els={};
let names=[];
try{names=JSON.parse(localStorage.getItem('dwst_names')||'[]')}catch(e){}
function noteName(n){
 if(!n||n===me)return;
 names=names.filter(x=>x!==n);names.unshift(n);
 if(names.length>30)names.length=30;
 try{localStorage.setItem('dwst_names',JSON.stringify(names))}catch(e){}
}
function fmtFull(t){return t<1600000000?'onbekend (klok nog niet gesynchroniseerd)':new Date(t*1000).toLocaleString('nl-NL')}
function statText(s,n,r,f){
 if(s>=2)return '✓✓ herhaald'+(n>1?' ('+n+'×)':'')+(r>0?' · na '+r+'× opnieuw sturen':'');
 if(f)return '✗ geen herhaling gehoord na '+r+'× opnieuw sturen';
 return (s==1?'✓ verzonden':'wacht op zender')+(r>0?' · opnieuw verstuurd '+r+'/3':'')+' · wacht op herhaling';
}
function stat(el,s,n,r,f){
 el.className='ms'+(s>=2?' ok':f?' bad':'');
 el.textContent='';
 if(s<2&&!f){const i=document.createElement('span');i.className='spin';i.textContent='↻';el.appendChild(i);el.appendChild(document.createTextNode(' '))}
 el.appendChild(document.createTextNode(statText(s,n,r,f)));
}
function fill(el,text){
 // mentions stay as plain "@[naam]" text, like the rest; only a mention of yourself gets a soft highlight.
 // web links (http/https) become real links that open in a new tab.
 const re=/@\[([^\]]+)\]|https?:\/\/[^\s<>"]+/g;let i=0,m,mine=false;
 while((m=re.exec(text))){
  if(m[1]!==undefined){
   if(m[1]!==me)continue;
   if(m.index>i)el.appendChild(document.createTextNode(text.slice(i,m.index)));
   const s=document.createElement('span');s.className='men me';s.textContent=m[0];
   mine=true;el.appendChild(s);i=re.lastIndex;
  }else{
   const u=m[0].replace(/[.,;:!?)\]]+$/,'');
   if(u.length<9)continue;
   if(m.index>i)el.appendChild(document.createTextNode(text.slice(i,m.index)));
   const a=document.createElement('a');a.href=u;a.target='_blank';a.rel='noopener noreferrer';a.textContent=u;
   el.appendChild(a);i=m.index+u.length;re.lastIndex=i;
  }
 }
 if(i<text.length)el.appendChild(document.createTextNode(text.slice(i)));
 return mine;
}
let prevWho=null,prevRow=null,prevDay='',gen=0;
/* history in this browser: the node keeps messages in RAM only, so every message the page sees is also kept here
   (per channel, newest 120). After a node restart or a page reload the older messages are shown from this copy. */
const hist={},archRows={};
function histGet(ch){
 if(!hist[ch]){try{hist[ch]=JSON.parse(localStorage.getItem('dwst.h.'+ch)||'[]')}catch(e){hist[ch]=[]}if(!Array.isArray(hist[ch]))hist[ch]=[]}
 return hist[ch];
}
let histT=0;const histD=new Set();   // channels with something new to save
function remember(m){
 if(!shownCh||m.k==2)return;
 const a=histGet(shownCh);
 if(a.some(o=>o.t===m.t&&o.x===m.x))return;
 a.push({t:m.t,k:m.k,h:m.h,x:m.x});histD.add(shownCh);
 while(a.length>120)a.shift();
 clearTimeout(histT);
 histT=setTimeout(()=>{try{for(const c of histD)if(hist[c])localStorage.setItem('dwst.h.'+c,JSON.stringify(hist[c]))}catch(e){}histD.clear()},1500);   // only what changed, not every channel each time
}
function renderArch(){
 if(!shownCh)return;
 histGet(shownCh).forEach(o=>{archRows[o.t+'|'+o.x]=add({i:0,t:o.t,k:o.k,h:o.h,x:o.x,a:1})});
 bottom();   // the saved messages start at the bottom, so nothing jumps when the real ones arrive
}
function hmT(t){return t<1600000000?'':new Date(t*1000).toLocaleTimeString('nl-NL',{hour:'2-digit',minute:'2-digit'})}
function dayLabel(t){
 const d=new Date(t*1000),n=new Date(),y=new Date(n),k=x=>x.getFullYear()*400+x.getMonth()*32+x.getDate();
 y.setDate(n.getDate()-1);
 return k(d)===k(n)?'Vandaag':k(d)===k(y)?'Gisteren':d.toLocaleDateString('nl-NL',{weekday:'short',day:'numeric',month:'short'});
}
function hue(n){let h=0;for(const c of n)h=(h*31+c.codePointAt(0))%360;return h}
function add(m){
 const g=gen;
 const row=document.createElement('div');row.className='row'+(m.k==1?' mine':m.k==2?' sys':'');
 const d=document.createElement('div');
 d.className='msg'+(m.k==1?' mine':m.k==2?' sys':'');
 if(m.k==2){d.textContent=m.x;row.appendChild(d);L.appendChild(row);prevWho=null;prevRow=null;return row}
 if(m.i)d.onclick=e=>{if(e.target.closest('a'))return;if(g===gen&&!String(getSelection()))showMsg(m.i)};   // older rows (before a node restart) have no details any more
 const i=m.x.indexOf(': ');
 let who='',txtp=m.x;
 if(i>0&&i<40){who=m.x.slice(0,i);txtp=m.x.slice(i+2);if(m.k==0)noteName(who)}
 row.style.setProperty('--h',hue(who||'?'));
 if(m.k==0&&who)row.dataset.who=who;
 if(m.t>=1600000000){row.dataset.t=m.t;row.dataset.k=m.k}   // for the NIEUW line   // swipe left on it = reply with @name
 if(m.t>=1600000000){   // a label whenever the day changes, like Signal
  const dk=new Date(m.t*1000).toDateString();
  if(dk!==prevDay){
   prevDay=dk;prevWho=null;prevRow=null;
   const c=document.createElement('div');c.className='row dchip';
   const cs=document.createElement('span');cs.textContent=dayLabel(m.t);c.appendChild(cs);L.appendChild(c);
  }
 }
 const key=m.k+'|'+who;
 const same=prevWho===key&&prevRow;
 if(same){prevRow.classList.add('gn');row.classList.add('gp')}   // same sender in a row: one block
 prevWho=key;prevRow=row;
 if(!first&&!m.a)row.classList.add('in');
 const hops=m.h==0?'direct':m.h+' hop'+(m.h>1?'s':'');
 if(m.k==0){
  if(!same){
   const hd=document.createElement('div');hd.className='head';
   if(who){const w=document.createElement('span');w.className='who';w.textContent=who;hd.appendChild(w)}
   d.appendChild(hd);
  }
 }
 const body=document.createElement('div');body.className='txt';
 if(fill(body,txtp)&&m.k==0)d.classList.add('tome');
 d.appendChild(body);
 const meta=document.createElement('div');meta.className='mt';
 const tm=document.createElement('span');tm.className='tm';tm.textContent=hmT(m.t)+(m.k==0?(m.t>=1600000000?' · ':'')+hops:'');meta.appendChild(tm);
 if(m.k==1&&m.i){const sp=document.createElement('span');stat(sp,m.s,m.n,m.r,m.f);meta.appendChild(sp);els[m.i]=sp}
 d.appendChild(meta);
 row.appendChild(d);L.appendChild(row);
 if(!m.a)remember(m);
 return row;
}
function bottom(){sb++;anim=false;L.scrollTop=L.scrollHeight}
/* a new message: the list glides up (about a quarter of a second) instead of jumping; a touch stops it.
   Runs on the phone only: no extra traffic, and nothing for the node to do. */
var sb=0,anim=false;
function glide(){
 const from=L.scrollTop,gap=L.scrollHeight-L.clientHeight-from;
 if(gap<2)return;
 if(gap>700||matchMedia('(prefers-reduced-motion:reduce)').matches){bottom();return}
 const id=++sb,t0=performance.now();anim=true;
 (function f(now){
  if(id!==sb)return;
  const p=Math.min(1,(now-t0)/300),e=1-Math.pow(1-p,3);
  L.scrollTop=from+(L.scrollHeight-L.clientHeight-from)*e;
  if(p<1)requestAnimationFrame(f);else{anim=false;stick=true}
 })(t0);
}
L.addEventListener('touchstart',()=>{sb++;anim=false},{passive:true});
L.addEventListener('wheel',()=>{sb++;anim=false},{passive:true});
/* keep the page light when it stays open for days: at most 250 rows in the DOM */
function prune(){
 let n=L.children.length-250;
 if(n>0){while(n-->0)L.removeChild(L.firstChild);
  for(const k in els)if(+k<last-240)delete els[k]}
}
/* where you stopped reading, per channel, by message time (kept in this browser). Opening a channel with newer
   messages puts a NIEUW line above the first of them; a pill at the top jumps there while that line is out of sight. */
let rm={},rmT=0,newRow=null,newN=0,needNew=true,rtq=false,newSeen=false;
try{rm=JSON.parse(localStorage.getItem('dwst_rm')||'{}')||{}}catch(e){rm={}}
function rmSave(){clearTimeout(rmT);rmT=setTimeout(()=>{try{localStorage.setItem('dwst_rm',JSON.stringify(rm))}catch(e){}},1200)}
function readTick(){   // the newest message that is fully in view counts as read
 if(!shownCh||needNew||document.hidden||(ddType&&!wide()))return;
 const lb=L.getBoundingClientRect().bottom;
 for(let r=L.lastElementChild;r;r=r.previousElementSibling){
  if(!r.dataset.t)continue;
  if(r.getBoundingClientRect().bottom<=lb+2){const t=+r.dataset.t;if(t>(rm[shownCh]||0)){rm[shownCh]=t;rmSave()}return}
 }
}
function nwUpdate(){
 const b=$('nw');
 if(!newRow||!newRow.isConnected){b.classList.remove('show');return}
 const nr=newRow.getBoundingClientRect(),lr=L.getBoundingClientRect();
 if(nr.bottom>=lr.top+4&&nr.top<=lr.bottom)newSeen=true;   // the line has been in view: the pill has done its job and stays away
 if(!newSeen&&nr.bottom<lr.top+4){
  b.textContent='↑ '+(newN===1?'1 nieuw bericht':newN+' nieuwe berichten');
  b.style.top=(document.querySelector('header').offsetHeight+14)+'px';b.classList.add('show');
 }else b.classList.remove('show');
}
function clearNew(){if(newRow){newRow.remove();newRow=null}newN=0;newSeen=false;nwUpdate()}
function markNew(){
 clearNew();
 const mk=rm[shownCh];if(!mk)return;   // a channel never opened here: nothing to compare with
 let fr=null;
 for(const r of L.children)if(r.dataset.k==='0'&&+r.dataset.t>mk){if(!fr)fr=r;newN++}
 if(!fr){newN=0;return}
 newRow=document.createElement('div');newRow.className='row newl';
 newRow.appendChild(document.createElement('span')).textContent='NIEUW';
 if(fr.classList.contains('gp')){   // same sender as the row above: after the line it needs its own name and time again
  const pr=fr.previousElementSibling;
  if(pr)pr.classList.remove('gn');
  fr.classList.remove('gp');
  const d=fr.firstElementChild;
  if(d&&fr.dataset.who&&!d.querySelector('.head')){
   const hd=document.createElement('div');hd.className='head';
   const w=document.createElement('span');w.className='who';w.textContent=fr.dataset.who;hd.appendChild(w);
   d.insertBefore(hd,d.firstChild);
  }
 }
 L.insertBefore(newRow,fr);
}
/* the list shows ONE channel; the node keeps the messages of the favourite channels too */
let shownCh=null;
function resetView(){
 clearNew();needNew=true;
 L.innerHTML='';last=0;first=true;stick=true;prevWho=null;prevRow=null;prevDay='';
 for(const k in els)delete els[k];
 for(const k in archRows)delete archRows[k];
 gen++;
}
function showChannel(ch){
 if(shownCh===ch)return;
 const had=shownCh!==null;
 shownCh=ch;
 if(had)resetView();
 renderArch();
 if(had)poll();
}
let polling=false;
async function poll(){
 if(polling)return;   // never two requests for the same messages at once
 polling=true;
 const want=shownCh;
 try{
  const j=await (await fetch('/api/messages?after='+last+'&ch='+encodeURIComponent(want||''))).json();
  if(want!==shownCh){polling=false;poll();return}   // switched channel while waiting: drop this answer and ask for the new channel at once
  j.msgs.forEach(m=>{const k=m.t+'|'+m.x,r=archRows[k];if(r){r.remove();delete archRows[k]}add(m)});last=j.last;
  (j.upd||[]).forEach(u=>{const e=els[u.i];if(e)stat(e,u.s,u.n,u.r,u.f)});
  prune();
  if(needNew&&!j.more){needNew=false;markNew()}   // all messages are in: where did you stop reading?
  if(first){bottom();nwUpdate()}
  else if(stick){if(j.msgs.length>6)bottom();else if(j.msgs.length)glide()}
  first=false;
  document.body.classList.remove('boot');
  if(j.more)setTimeout(poll,40);   // the node sends at most 50 at a time
 }catch(e){}
 polling=false;
}
/* signal bars: n = 0..4 */
const SIGC=['#ff453a','#ff453a','#ff9f0a','#a8d948','#34c759'];   // 0-1 red, 2 orange, 3 light green, 4 green
function bars(n){let r='';for(let i=1;i<=4;i++){const h=2+i*2.2;r+='<rect x="'+((i-1)*3.6)+'" y="'+(11-h)+'" width="2.4" height="'+h+'" rx=".6" fill="currentColor" opacity="'+(i<=n?1:.25)+'"/>'}return '<svg viewBox="0 0 14 11" style="color:'+SIGC[n]+'">'+r+'</svg>'}
function wifiIcon(r){const n=r>-55?4:r>-67?3:r>-75?2:r>-85?1:0;
 return '<svg viewBox="0 0 16 12" style="color:'+SIGC[n]+'"><g fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round"><path d="M1.5 4.2a9.5 9.5 0 0 1 13 0" opacity="'+(n>=4?1:.25)+'"/><path d="M3.7 6.6a6.3 6.3 0 0 1 8.6 0" opacity="'+(n>=3?1:.25)+'"/><path d="M5.9 9a3.1 3.1 0 0 1 4.2 0" opacity="'+(n>=2?1:.25)+'"/></g><circle cx="8" cy="10.8" r="1.1" fill="currentColor" opacity="'+(n>=1?1:.25)+'"/></svg>'}
const esc=t=>String(t).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
/* channel load as a thin VU line under the status bar: the airtime of all traffic heard in the last minute.
   Scale 0-20 % over the full width; colour: green <5 %, yellow <10 %, orange <15 %, red above. */
function vu(ld){
 const c=ld<50?'#34c759':ld<100?'#ffd60a':ld<150?'#ff9f0a':'#ff453a';
 const i=$('vui');i.style.width=Math.max(1,Math.min(100,ld/2))+'%';i.style.background=c;
 $('vu').title='Drukte laatste minuut: '+(ld/10).toFixed(1)+'% (airtime van al het ontvangen verkeer, alle kanalen)';
}
function dur(sec){
 const d=Math.floor(sec/86400),h=Math.floor(sec%86400/3600),m=Math.floor(sec%3600/60);
 return (d?d+'d ':'')+(d||h?h+'u ':'')+m+'m';
}
/* version, build time, uptime and memory use: bottom of the settings */
function sysInfo(s){
 const b=s.gb?new Date(s.gb*1000):null;
 const bt=b?String(b.getDate()).padStart(2,'0')+'-'+String(b.getMonth()+1).padStart(2,'0')+'-'+b.getFullYear()+' '+String(b.getHours()).padStart(2,'0')+':'+String(b.getMinutes()).padStart(2,'0'):'onbekend';
 const used=s.ht?Math.round((s.ht-s.hf)*100/s.ht):0;
 $('bver').textContent=s.gv?'versie '+String(s.gv).replace(/^MC7580 v/,''):'';
 $('sys').innerHTML='Commit <b>'+esc(s.gc||'onbekend')+'</b> · gebouwd '+bt+'<br>Uptime '+dur(s.up)+' · RAM geheugen '+used+'%<br>CPU '+Math.round(s.c1/10)+'% (1 min) · '+Math.round(s.c5/10)+'% (5 min) · '+Math.round(s.c15/10)+'% (15 min)<br>Per kern: '+Math.round(s.k0/10)+'% · '+Math.round(s.k1/10)+'%<br>Flash: firmware '+Math.round(s.fw/10)+'% · opslag '+(s.fs/10).toFixed(1).replace('.',',')+'% ('+s.fsk+' KB)<br>IP-adres '+esc(s.ip||'');
}
function stline(s){
 let h='';
 h+=s.ap?'eigen netwerk MC7580-Setup':'<span title="wifi '+s.wr+' dBm">'+wifiIcon(s.wr)+esc(s.ssid)+'</span>';
 const d=new Date(s.t*1000),hm=String(d.getHours()).padStart(2,'0')+':'+String(d.getMinutes()).padStart(2,'0');
 h+=' · '+(s.t>1700000000?hm:'--:--')+(s.ntp?' <span class="ok" title="tijd via NTP">✓</span>':' <span class="dim" title="tijd van je browser, nog niet via NTP">~</span>');
 h+=' · '+s.freq+' MHz SF'+s.sf+' BW'+s.bw+' CR'+s.cr;
 if(s.lr!==undefined){const r=s.lr,n=r>-90?4:r>-105?3:r>-115?2:1;
  h+=' · <span class="'+(s.la>300?'dim':'')+'" title="laatste LoRa-pakket '+s.la+' s geleden, SNR '+s.ls+' dB">'+bars(n)+r+'</span>';
 }else h+=' · <span class="dim">'+bars(0).replace(SIGC[0],'#8e8e93')+'geen ontvangst</span>';
 $('st').innerHTML=h;
 vu(s.ld||0);
 sysInfo(s);
}
let lastUp=0;
async function state(){
 try{
  const s=await (await fetch('/api/state')).json();
  me=s.name;
  stline(s);
  if(s.lk)$('sys').innerHTML+='<br>🔒 Vergrendeld: berichten versturen en wisselen tussen bekende kanalen';
  lkOn=!!s.lk;
  privCh=new Set(s.pk||[]);
  const hold=swHold&&Date.now()<swHold.until&&s.channel!==swHold.n;   // we already show the new channel; the node is still switching
  if(swHold&&s.channel===swHold.n)swHold=null;
  cur.rg=s.scope;if(!hold)cur.ch=s.channel;chips();
  if(!hold)showChannel(s.channel);
  if(favsLoaded&&!hold){addWatch('ch',s.channel);if(s.scope)addWatch('rg',s.scope)}
  if(s.up<lastUp){sendWatch();for(const k in els)delete els[k];for(const k in archRows)delete archRows[k];gen++;last=0;poll()}   // node restarted: it forgot the names to listen for, and its message numbers start over
  lastUp=s.up;
  if(ddType||Date.now()-seenT>30000)refreshSeen();
  if(ovMode!=='cfg'){
   $('f_ar').checked=s.ar;
   $('f_name').value=s.name;
   $('f_freq').value=s.freq;$('f_bw').value=s.bw;$('f_sf').value=s.sf;$('f_cr').value=s.cr;$('f_ssid').value=s.ssid;
   const sel=$('f_net');sel.innerHTML='<option value="">- kies -</option>';
   [...new Set(s.nets)].forEach(n=>{const o=document.createElement('option');o.value=o.textContent=n;sel.appendChild(o)});
  }
  $('pidt').textContent='Node-ID '+s.id;
  LIM=Math.max(20,150-new TextEncoder().encode(s.name).length);chk();
  $('banner').style.display=(s.ap&&!s.ssid)?'block':'none';
 }catch(e){}
}

/* full-screen sheet with a close cross; the phone's back gesture closes it too */
let ovOpen=false,ovHome=null,ovNode=null;
$('pid').onclick=()=>openIdentity();
function openOv(title,node,mode,home){
 closeDD();
 $('ov').classList.toggle('cfgs',mode==='cfg');
 if(ovHome&&ovNode&&ovNode!==node)ovHome.appendChild(ovNode);   // another sheet was open (settings): put it back first
 $('ovt').textContent=title;
 const c=$('ovc');c.innerHTML='';c.appendChild(node);
 ovMode=mode||'';ovHome=home||null;ovNode=home?node:null;
 const hs=c.querySelectorAll('.cfh');hs.forEach(h=>h.style.display='none');$('ovi').hidden=!hs.length;$('ovi').classList.remove('on');
 $('ov').style.display='flex';
 if(!ovOpen){history.pushState({ov:1},'');ovOpen=true}
}
function hideOv(){
 $('ov').style.display='none';$('ov').style.removeProperty('--ox');$('ov').style.removeProperty('--oy');
 if(ovHome&&ovNode)ovHome.appendChild(ovNode);
 ovHome=ovNode=null;ovMode='';ovOpen=false;
}
$('ovi').onclick=()=>{const hs=$('ovc').querySelectorAll('.cfh'),show=hs.length&&hs[0].style.display==='none';hs.forEach(h=>h.style.display=show?'':'none');$('ovi').classList.toggle('on',!!show)};
$('ovx').onclick=()=>{if(ovOpen)history.back();else hideOv()};
addEventListener('popstate',hideOv);
// laptop: settings and console are windows you can drag by their top bar, so the chat underneath stays readable
function dragWin(h,w){
 h.addEventListener('dblclick',e=>{if(!e.target.closest('button,input,textarea,a')){w.style.removeProperty('--ox');w.style.removeProperty('--oy')}});   // double-click the bar: back to the middle
 h.addEventListener('pointerdown',e=>{
 if(!wide()||e.button||e.target.closest('button,input,textarea,a'))return;
 const x0=e.clientX,y0=e.clientY,ox=parseFloat(w.style.getPropertyValue('--ox'))||0,oy=parseFloat(w.style.getPropertyValue('--oy'))||0,r=w.getBoundingClientRect();
 const bl=r.left-ox,bt=r.top-oy,ww=r.width;   // position without the drag offset
 h.setPointerCapture(e.pointerId);h.style.cursor='grabbing';
 const mv=m=>{
  const nx=Math.max(120-ww-bl,Math.min(innerWidth-120-bl,ox+m.clientX-x0)),ny=Math.max(-bt,Math.min(innerHeight-56-bt,oy+m.clientY-y0));   // the title bar always stays on screen
  w.style.setProperty('--ox',nx+'px');w.style.setProperty('--oy',ny+'px')};
 const up=()=>{h.style.cursor='';h.removeEventListener('pointermove',mv);h.removeEventListener('pointerup',up);h.removeEventListener('pointercancel',up)};
 h.addEventListener('pointermove',mv);h.addEventListener('pointerup',up);h.addEventListener('pointercancel',up)})}
dragWin($('ovh'),$('ov'));dragWin($('conh'),$('con'));
// laptop: the console window can be resized from its bottom-right corner (the top-left corner stays put)
(()=>{const w=$('con'),g=document.createElement('div');g.id='conrz';g.title='Formaat aanpassen';w.appendChild(g);
 g.addEventListener('pointerdown',e=>{
  if(!wide()||e.button)return;e.preventDefault();e.stopPropagation();
  const r=w.getBoundingClientRect(),x0=e.clientX,y0=e.clientY,ox=parseFloat(w.style.getPropertyValue('--ox'))||0,oy=parseFloat(w.style.getPropertyValue('--oy'))||0;
  g.setPointerCapture(e.pointerId);
  const mv=m=>{
   const nw=Math.max(420,Math.min(innerWidth-r.left-8,r.width+m.clientX-x0)),nh=Math.max(300,Math.min(innerHeight-r.top-8,r.height+m.clientY-y0));
   w.style.setProperty('--cw',nw+'px');w.style.setProperty('--chh',nh+'px');
   w.style.setProperty('--ox',(ox+(nw-r.width)/2)+'px');w.style.setProperty('--oy',(oy+(nh-r.height)/2)+'px')};   // the box grows around its centre, so shift it to keep the top-left corner in place
  const up=()=>{g.removeEventListener('pointermove',mv);g.removeEventListener('pointerup',up);g.removeEventListener('pointercancel',up)};
  g.addEventListener('pointermove',mv);g.addEventListener('pointerup',up);g.addEventListener('pointercancel',up)})})();


$('cog').onclick=()=>openOv('Instellingen',$('cfg'),'cfg',$('cfgbox'));
$('f_ar').onchange=()=>{fetch('/api/retry',{method:'POST',body:new URLSearchParams({on:$('f_ar').checked?1:0})}).catch(()=>{})};
/* donkere modus: alleen in deze browser bewaard */
$("f_dark").checked=document.documentElement.dataset.theme==="dark";
$('f_net').onchange=e=>{if(e.target.value)$('f_ssid').value=e.target.value};


/* console: tap the info block 4 times -> live log (top half) and a command line (below) */
let conOn=false,logPos=0,logTm=0,logPause=false,taps=[];
function conAdd(el,t,keep){
 const near=el.scrollHeight-el.scrollTop-el.clientHeight<40;
 let x=el.textContent+t;if(x.length>keep)x=x.slice(x.length-keep);
 el.textContent=x;if(near)el.scrollTop=el.scrollHeight;
}
async function logPoll(){
 clearTimeout(logTm);
 if(!conOn)return;
 if(!logPause){
  try{
   const r=await fetch('/api/log?after='+logPos,{cache:'no-store'});
   if(r.ok){
    const p=+r.headers.get('X-Pos'),t=await r.text();
    if(p<logPos)conAdd($('log'),'--- node herstart ---\n',20000);
    logPos=p;
    if(t)conAdd($('log'),t,20000);
   }
   if(conTab==='rx')await rxPoll();
  }catch(e){}
 }
 logTm=setTimeout(logPoll,1000);
}

/* RX log tab: the packets the radio heard, with the details of the MeshCore app's Rx Log */
let conTab='cli',rxSeq=0;
const RXR=['TRANSPORT_FLOOD','FLOOD','DIRECT','TRANSPORT_DIRECT'];
const RXY=['REQUEST','RESPONSE','TEXT_MSG','ACK','ADVERT','GROUP_TEXT','GROUP_DATA','ANON_REQUEST','PATH','TRACE','MULTIPART','CONTROL'];
function hx(n){return n.toString(16).padStart(2,'0')}
function rxCard(p){
 const hs=(p.l>>6)+1,cnt=p.l&63,hops=[];
 for(let i=0;i<cnt;i++)hops.push(p.p.substr(i*hs*2,hs*2));
 const tm=p.t?new Date(p.t*1000).toLocaleTimeString('nl-NL'):'';
 const s=p.s/4,n=s>=8?4:s>=4?3:s>=0?2:s>=-5?1:0;
 const row=(l,v)=>'<div class="rxr"><span>'+l+'</span><span>'+v+'</span></div>';
 let d=row('Hash',p.h.toUpperCase())+row('Pad',cnt+(cnt==1?' hop':' hops')+(cnt?': '+hops.map(h=>'<span class="rh">'+h+'</span>').join(''):''))+row('Hash-grootte',hs+(hs>1?' bytes':' byte')+' per hop');
 if(p.r==0||p.r==3)d+=row('Transportcodes',hx(p.c[0]>>8)+hx(p.c[0]&255)+' , '+hx(p.c[1]>>8)+hx(p.c[1]&255));
 if(p.y==5||p.y==6)d+=row('Kanaalhash',hx(p.a));
 if(p.y==0||p.y==1||p.y==2||p.y==8)d+=row('Van → naar',hx(p.b)+' → '+hx(p.a));
 const c=document.createElement('div');c.className='rxc';
 c.innerHTML='<div class="rxb'+(p.r==0||p.r==3?' t':'')+'">'+(p.r==0||p.r==3?'T':p.r==1?'F':'D')+'</div><div class="rxt"><div class="rxh"><span><b>'+(RXY[p.y]||('TYPE_'+p.y))+'</b><i>'+(RXR[p.r]||p.r)+'</i></span><span class="rxs">'+bars(n)+(s%0.5===0?s.toFixed(1):s.toFixed(2))+' dB</span></div><div class="rxm">'+tm+' · '+p.n+' bytes</div>'+d+'</div>';
 return c;
}
async function rxPoll(){
 const r=await fetch('/api/rx?after='+rxSeq,{cache:'no-store'});
 if(!r.ok)return;
 const j=await r.json(),el=$('rxl');
 if(j.n<rxSeq){rxSeq=0;el.innerHTML=''}        // node restarted: its numbers begin again
 const near=el.scrollHeight-el.scrollTop-el.clientHeight<60;
 j.p.forEach(p=>el.appendChild(rxCard(p)));
 rxSeq=j.n;
 while(el.children.length>100)el.removeChild(el.firstChild);
 if(near||j.p.length&&el.children.length==j.p.length)el.scrollTop=el.scrollHeight;
}
function conTabSet(t){
 conTab=t;
 $('tlog').classList.toggle('on',t==='log');$('trx').classList.toggle('on',t==='rx');
 $('tcli').classList.toggle('on',t==='cli');$('con').className='k-'+t;
 if(t==='rx')rxPoll().catch(()=>{});
}
$('tlog').onclick=()=>conTabSet('log');
$('trx').onclick=()=>conTabSet('rx');
$('tcli').onclick=()=>conTabSet('cli');
function conOpen(){
 closeDD();conTabSet("cli");
 if(wide()){   // laptop: the console takes the place of the settings window instead of opening on top of it
  const o=$('ov'),c=$('con');
  if(o.style.display==='flex'){c.style.setProperty('--ox',o.style.getPropertyValue('--ox')||'0px');c.style.setProperty('--oy',o.style.getPropertyValue('--oy')||'0px');hideOv()}
 }
 $('con').style.display='flex';conOn=true;logPause=false;$('conp').textContent='Pauze';
 logPoll();
}
function conClose(){
 conOn=false;clearTimeout(logTm);$('con').style.display='none';$('con').style.removeProperty('--ox');$('con').style.removeProperty('--oy');$('con').style.removeProperty('--cw');$('con').style.removeProperty('--chh');$('cmd').blur();
 if($('ov').style.display==='flex'){if(ovOpen)history.back();else hideOv()}   // the settings under it close too: back in the chat
}
$('conx').onclick=conClose;
$('conu').onclick=()=>{location.href='/update'};   // firmware update lives here, out of the way
$('conc').onclick=()=>{if(conTab==='rx')$('rxl').innerHTML='';else if(conTab==='cli')$('out').innerHTML='';else $('log').textContent=''};
$('conp').onclick=()=>{logPause=!logPause;$('conp').textContent=logPause?'Verder':'Pauze'};
$('infobox').addEventListener('click',e=>{
 if(e.target.closest('a,button'))return;
 const n=Date.now();taps=taps.filter(t=>n-t<2000);taps.push(n);
 if(taps.length>=3){taps=[];conOpen()}
});
function cliAdd(k,t){
 const o=$('out'),near=o.scrollHeight-o.scrollTop-o.clientHeight<60,d=document.createElement('div');
 d.className='cb '+k;d.textContent=t.replace(/\s+$/,'');o.appendChild(d);
 while(o.children.length>60)o.removeChild(o.firstChild);
 if(near||k==='me')o.scrollTop=o.scrollHeight;
}
cliAdd('re','Typ help voor de opdrachten. Met update open je de firmware-update.');
$('conin').addEventListener('submit',async e=>{
 e.preventDefault();
 const c=$('cmd').value.trim();$('cmd').value='';
 if(!c)return;
 if(c.toLowerCase()==='clear'){$('out').innerHTML='';return}
 if(c.toLowerCase()==='update'){location.href='/update';return}
 cliAdd('me',c);
 try{
  const r=await fetch('/api/cmd',{method:'POST',body:new URLSearchParams({c})});
  cliAdd('re',await r.text());
 }catch(err){cliAdd('re','geen verbinding')}
});

/* identity: back up / restore the private key (same 128-hex format as the MeshCore apps' prv.key) */
function openIdentity(){
 const box=document.createElement('div');
 const w=document.createElement('div');w.className='quote';
 w.textContent='Je private sleutel is je identiteit. Wie hem heeft, kan onder jouw naam berichten sturen. Deel hem nooit en bewaar hem veilig.';
 box.appendChild(w);
 head(box,'Sleutel bewaren');
 const out=document.createElement('textarea');out.readOnly=true;out.rows=5;out.style.cssText='display:none;margin-top:8px';
 const msg=document.createElement('div');msg.className='meta';msg.style.margin='6px 0';
 const show=document.createElement('button');show.type='button';show.className='sec';show.textContent='Toon private sleutel';
 const cp=document.createElement('button');cp.type='button';cp.className='sec';cp.textContent='Kopieer';cp.style.display='none';
 const dl=document.createElement('button');dl.type='button';dl.className='sec';dl.textContent='Bewaar als prv.key';dl.style.display='none';
 const pubi=document.createElement('div');pubi.className='kv';
 show.onclick=async()=>{
  try{
   const r=await fetch('/api/id/export',{method:'POST'});if(!r.ok)throw 0;
   const j=await r.json();
   out.value=j.prv;out.style.display='block';cp.style.display=dl.style.display='';show.style.display='none';
   pubi.textContent='Publieke sleutel: '+j.pub;
   out.focus();out.select();
  }catch(e){msg.textContent='Ophalen mislukt.'}
 };
 cp.onclick=async()=>{
  try{await navigator.clipboard.writeText(out.value);msg.textContent='Gekopieerd.'}
  catch(e){out.focus();out.select();msg.textContent='Selecteer de tekst en kopieer hem zelf.'}
 };
 dl.onclick=()=>{
  const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([out.value],{type:'text/plain'}));
  a.download='prv.key';document.body.appendChild(a);a.click();a.remove();
 };
 const row=document.createElement('div');row.style.cssText='display:flex;gap:8px;flex-wrap:wrap;margin-top:8px';
 row.appendChild(show);row.appendChild(cp);row.appendChild(dl);
 box.appendChild(row);box.appendChild(out);box.appendChild(pubi);box.appendChild(msg);

 head(box,'Sleutel terugzetten');
 const inp=document.createElement('textarea');inp.rows=5;inp.placeholder='plak hier je private sleutel (128 tekens)';
 inp.style.cssText='margin-top:8px';inp.autocapitalize='off';inp.spellcheck=false;
 const imp=document.createElement('button');imp.type='button';imp.textContent='Terugzetten en herstarten';imp.style.marginTop='8px';
 const msg2=document.createElement('div');msg2.className='meta';msg2.style.margin='6px 0';
 let armed=0;
 imp.onclick=async()=>{
  const k=inp.value.replace(/\s+/g,'');
  if(!/^[0-9a-fA-F]{128}$/.test(k)){msg2.textContent='Dat is geen private sleutel: 128 hex-tekens (0-9, a-f) verwacht.';return}
  if(Date.now()-armed>6000){armed=Date.now();imp.textContent='Zeker weten? Tik nogmaals';msg2.textContent='Je huidige identiteit wordt vervangen en gaat verloren als je hem niet hebt bewaard. De bewaarde berichten verdwijnen.';return}
  imp.disabled=true;
  try{
   const r=await fetch('/api/id/import',{method:'POST',body:new URLSearchParams({k})});
   if(!r.ok){msg2.textContent=await r.text();imp.disabled=false;imp.textContent='Terugzetten en herstarten';armed=0;return}
   msg2.textContent='Opgeslagen. De node herstart, deze pagina laadt zo opnieuw...';
   setTimeout(()=>location.reload(),9000);
  }catch(e){msg2.textContent='Mislukt, probeer opnieuw.';imp.disabled=false}
 };
 box.appendChild(inp);box.appendChild(imp);box.appendChild(msg2);
 openOv('Identiteit',box);
}

/* message details: receive path through the repeaters */
function kv(box,k,v){
 const d=document.createElement('div');d.className='kv';
 const b=document.createElement('b');b.textContent=k;d.appendChild(b);const w=document.createElement('span');w.textContent=v;d.appendChild(w);box.appendChild(d);
}
function head(box,t){const h=document.createElement('h4');h.textContent=t;box.appendChild(h)}
function rname(p){return p.n?p.n+(p.a?' (mogelijk)':'')+' · '+p.h:p.h+' · onbekende repeater'}
function pathBox(parts){
 const o=document.createElement('div');o.className='path';
 parts.forEach((t,i)=>{
  if(i){const a=document.createElement('div');a.className='arr';a.textContent='↓';o.appendChild(a)}
  const r=document.createElement('div');r.className='hop'+(i==0||i==parts.length-1?' end':'');
  const k=t.lastIndexOf(' · '),nb=document.createElement('span'),nm=document.createElement('span');
  const unk=k>0&&t.slice(k+3)==='onbekende repeater';     // unknown repeaters: id only
  nb.className='nb';nb.textContent=i+1;nm.className='nm';nm.textContent=unk?'Onbekende repeater':k>0?t.slice(0,k):t;
  r.appendChild(nb);r.appendChild(nm);
  if(k>0){const d=document.createElement('span');d.className='id';d.textContent=unk?t.slice(0,k):t.slice(k+3);r.appendChild(d)}
  o.appendChild(r);
 });
 return o;
}
async function showMsg(id){
 const box=document.createElement('div');box.className='msgd';box.textContent='laden...';
 openOv('Bericht',box);
 try{
  const r=await fetch('/api/msg?i='+id);if(!r.ok)throw 0;
  const j=await r.json();box.innerHTML='';
  const q=document.createElement('div');q.className='quote';q.textContent=j.x;box.appendChild(q);
  kv(box,'Tijd',fmtFull(j.t));
  kv(box,'Regio',(j.g===''?'geen (zonder scope)':j.g==='?'?'onbekende regio':j.g)+(j.c?' ('+j.c.toString(16).padStart(4,'0')+')':''));
  const self=(me||'MC7580')+' (deze node)';
  if(j.k==0){
   kv(box,'Hops',j.h==0?'direct ontvangen, geen repeater ertussen':String(j.h));
   kv(box,'Signaal laatste schakel','SNR '+j.snr+' dB');
   const i=j.x.indexOf(': ');
   head(box,'Ontvangstpad');
   box.appendChild(pathBox([i>0?j.x.slice(0,i):'afzender',...j.p.map(rname),self]));
  }else{
   kv(box,'Status',statText(j.s,j.n,j.r,j.f));
   if(j.e.length){
    head(box,'Teruggehoord via');
    j.e.forEach((e,n)=>{
     const t=document.createElement('div');t.className='meta';t.textContent='Kopie '+(n+1)+' · SNR '+e.snr+' dB';box.appendChild(t);
     box.appendChild(pathBox([self,...e.p.map(rname),'terug bij deze node']));
    });
    if(j.n>j.e.length)kv(box,'Let op','nog '+(j.n-j.e.length)+' kopie(ën) niet getoond');
   }else kv(box,'Herhaling','nog niet gehoord');
  }
  const n=document.createElement('p');n.innerHTML='<small>Repeaternamen komen uit adverts die deze node heeft opgevangen; onbekende repeaters tonen alleen hun id.</small>';box.appendChild(n);
 }catch(e){box.textContent='Details niet (meer) beschikbaar: het bericht staat niet meer in het geheugen.'}
}

async function save(fd){
 const r=await fetch('/api/settings',{method:'POST',body:new URLSearchParams(fd)});
 if(r.ok){try{localStorage.setItem("dwst_theme",$("f_dark").checked?"dark":"light")}catch(e){}document.body.innerHTML='<p style="padding:20px">Opgeslagen. De node herstart; deze pagina herlaadt zo. Bij nieuw wifi: zoek het nieuwe adres of ga naar mc7580.local</p>';setTimeout(()=>location.reload(),9000)}
 else alert('Opslaan mislukt: '+await r.text());
}
$('cfg').onsubmit=e=>{e.preventDefault();save(new FormData($('cfg')))};

/* channel / region menu: favourites, what has been heard on the radio, and names you chose to listen for.
   The node can only recognise names it is told to try (CAND plus your own); it shows what it really hears. */
const CAND={ch:['public'],rg:[]};
let favs={ch:[],rg:[],wl:{ch:[],rg:[]},hd:{ch:[],rg:[]},off:[]},cur={ch:'',rg:''},seen={ch:[],rg:[],oc:0,ur:0,sr:0},ddType='',favT=0;
function normN(t,x){
 x=String(x).trim().toLowerCase().replace(/\s+/g,'-').replace(/^#+/,'').replace(/[^a-z0-9._-]/g,'');
 if(!x)return '';
 return t=='ch'?(x=='public'?'public':'#'+x):x;
}
function cleanList(a,max){return Array.isArray(a)?a.filter(x=>typeof x==='string'&&x.length<=24).slice(0,max):[]}
let favsLoaded=false,lkOn=false;   // lkOn: locked node, only switching between names it already knows
async function loadFavs(){
 let v=null;
 try{v=await (await fetch('/api/favs')).json()}catch(e){}
 if(!v||typeof v!=='object'||!Object.keys(v).length){try{v=JSON.parse(localStorage.getItem('dwst_favs')||'null')}catch(e){}}
 v=v||{};const wl=v.wl||{},hd=v.hd||{};
 favs={ch:cleanList(v.ch,20),rg:cleanList(v.rg,20),wl:{ch:cleanList(wl.ch,12),rg:cleanList(wl.rg,12)},hd:{ch:cleanList(hd.ch,12),rg:cleanList(hd.rg,12)},off:cleanList(v.off,4)};
 favsLoaded=true;
}
/* a channel can be switched off (only "public", which is very busy): not stored, not counted, greyed out in the list.
   The channel you are in is never off. */
function isOff(n){return n==='public'&&favs.off.includes('public')&&cur.ch!=='public'}
function sendWatch(){
 const u=(...a)=>[...new Set([].concat(...a))].join(',');
 const ch=u(favs.ch,favs.wl.ch,favs.hd.ch,CAND.ch),rg=u(favs.rg,favs.wl.rg,favs.hd.rg,CAND.rg);
 fetch('/api/watch',{method:'POST',body:new URLSearchParams({ch,rg})}).catch(()=>{});
 const st=[...favs.ch.map(n=>'*'+n),...favs.wl.ch.filter(n=>!favs.ch.includes(n))].filter(x=>!isOff(x.replace(/^\*/,''))).slice(0,8);   // favourites first (*), then the other channels you set up; the node keeps their messages in the background
 fetch('/api/store',{method:'POST',body:new URLSearchParams({ch:st.join(',')})}).catch(()=>{});
}
function saveFavs(watch){
 if(lkOn)return;   // locked: the node refuses new names anyway
 const s=JSON.stringify(favs);
 try{localStorage.setItem('dwst_favs',s)}catch(e){}
 clearTimeout(favT);
 favT=setTimeout(()=>fetch('/api/favs',{method:'POST',body:new URLSearchParams({v:s})}).catch(()=>{}),400);
 if(watch!==false)sendWatch();
}
/* every 15 s: fetch what the node hears and remember newly heard names (so the list survives a restart) */
let seenT=0,ddRank={};
async function refreshSeen(){
 seenT=Date.now();
 try{
  seen=await (await fetch('/api/seen')).json();
  let ch=false;
  ['ch','rg'].forEach(t=>{
   (seen[t]||[]).forEach(x=>{
    if(x.c>0&&!favs.hd[t].includes(x.n)){favs.hd[t].unshift(x.n);if(favs.hd[t].length>12)favs.hd[t].length=12;ch=true}
   });
  });
  if(ch)saveFavs(false);
  markSeen();
  if(ddType&&!infoOpen&&!$('dd').contains(document.activeElement)&&!$('rgp').contains(document.activeElement))buildDD();   // do not wipe a name being typed
 }catch(e){}
}
/* "n messages heard" counts what is new since you last looked: per channel the node's counter at that moment.
   The channel you are in counts as read. The node's counter starts at 0 after a restart, so a lower number resets the mark. */
let rd={};try{rd=JSON.parse(localStorage.getItem('dwst_rd')||'{}')}catch(e){}
function cntOf(n){const x=(seen.ch||[]).find(y=>y.n===n);return x?x.c:0}
function markSeen(){
 let ch=false;
 (seen.ch||[]).forEach(x=>{if(rd[x.n]===undefined||x.c<rd[x.n]){rd[x.n]=x.c;ch=true}});   // first sight: nothing is new yet
 if(cur.ch&&rd[cur.ch]!==cntOf(cur.ch)){rd[cur.ch]=cntOf(cur.ch);ch=true}
 if(ch)try{localStorage.setItem('dwst_rd',JSON.stringify(rd))}catch(e){}
}
function fresh(n){return rd[n]===undefined||isOff(n)?0:Math.max(0,cntOf(n)-rd[n])}
function chips(){
 const dt=wide()?'':ddType;
 $('chCh').textContent=dt=='rg'?'Regio':dt?'Kanalen':(favs.ch.includes(cur.ch)?'★ ':'')+(cur.ch||'kanaal');   // the channel you are in; "Kanalen" while the list is open
 $('chRg').textContent=(cur.rg||'geen scope')+' ▾';
 txt.placeholder='Naar '+(cur.ch||'het kanaal')+'...';   // where your message goes
}
function ago(a){return a<0?'':a<60?'zojuist':a<3600?Math.floor(a/60)+' min geleden':Math.floor(a/3600)+' u geleden'}
function toggleFav(t,n){
 const f=favs[t],i=f.indexOf(n);
 if(i>=0)f.splice(i,1);else f.unshift(n);
 if(f.length>20)f.length=20;
 saveFavs();chips();
}
let swHold=null;
async function doSwitch(t,n,typed){
 if(t=='ch'){   // at once: close the list and show the channel from what this phone already has; the node follows in the background
  markSeen();   // the channel you leave counts as read up to the last known count
  const prev=cur.ch;
  cur.ch=n;swHold={n,until:Date.now()+6000};chips();closeDD();showChannel(n);
  let r=null,msg='';
  try{r=await fetch('/api/switch',{method:'POST',body:new URLSearchParams({channel:n})});if(!r.ok)msg=await r.text()}catch(e){msg='Geen verbinding met de node'}
  if(msg){swHold=null;if(cur.ch===n){cur.ch=prev;chips();showChannel(prev)}alert(msg);return}
  addWatch(t,n);
  fast=Date.now()+8000;setTimeout(poll,300);setTimeout(state,900);refreshSeen();
  return;
 }
 const r=await fetch('/api/switch',{method:'POST',body:new URLSearchParams(t=='ch'?{channel:n}:{scope:n,scopeset:1})});
 if(!r.ok){alert(await r.text());return}
 addWatch(t,n);   // every channel/region you switch to is remembered and listened for from now on
 cur[t]=n;chips();closeDD();
 if(t=='ch')showChannel(n);
 fast=Date.now()+8000;setTimeout(poll,700);setTimeout(state,900);
}
/* remove a channel/region from favourites, history and listening list; its stored messages go too */
function forget(t,n){
 favs[t]=favs[t].filter(y=>y!==n);
 favs.wl[t]=favs.wl[t].filter(y=>y!==n);
 favs.hd[t]=favs.hd[t].filter(y=>y!==n);
 seen[t]=(seen[t]||[]).filter(x=>x.n!==n);
 saveFavs();
}
function addWatch(t,n){
 if(n==='public'&&favs.off.includes('public')){favs.off=favs.off.filter(x=>x!=='public');saveFavs()}   // going to it switches it on again
 if(!n||favs.wl[t].includes(n)||favs.ch.includes(n)||favs.rg.includes(n))return;
 favs.wl[t].unshift(n);if(favs.wl[t].length>12)favs.wl[t].length=12;
 saveFavs();
}

/* channel / region info sheet (iOS style): private key and delete. The lock in the list marks private channels. */
const INFO_IC='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M12 11v5"/><circle cx="12" cy="8" r=".6" fill="currentColor"/></svg>';
const LOCK_IC='<svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-2px;margin-left:6px"><rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V7a4 4 0 0 1 8 0v4"/></svg>';
const CHEV_IC='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M6 9l6 6 6-6"/></svg>';
function hbtn(target){   // small (i) that shows or hides a help text
 const b=document.createElement('button');b.type='button';b.className='hib';b.innerHTML=INFO_IC;b.setAttribute('aria-label','Uitleg');
 b.onclick=()=>{const show=target.style.display==='none';target.style.display=show?'':'none';b.style.color=show?'var(--acc)':''};
 return b;
}
const IC=d=>'<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round">'+d+'</svg>';
const COPY_IC=IC('<rect x="9" y="9" width="11" height="11" rx="2.5"/><path d="M5 15V6.5A2.5 2.5 0 0 1 7.5 4H15"/>');
const TRASH_IC=IC('<path d="M4 7h16M10 11v6M14 11v6"/><path d="M6 7l1 12.2A1.8 1.8 0 0 0 8.8 21h6.4a1.8 1.8 0 0 0 1.8-1.8L18 7M9 7V4.6c0-.3.3-.6.6-.6h4.8c.3 0 .6.3.6.6V7"/>');
const PASTE_IC=IC('<rect x="5.5" y="5" width="13" height="16" rx="2.5"/><path d="M9 5v-.6A1.4 1.4 0 0 1 10.4 3h3.2A1.4 1.4 0 0 1 15 4.4V5M9 12h6M9 16h4"/>');
const REF_IC=IC('<path d="M20 11a8 8 0 0 0-14.6-3M4.5 4.5V8H8"/><path d="M4 13a8 8 0 0 0 14.6 3M19.5 19.5V16H16"/>');
const CHECK_IC='<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-3px;margin-left:8px"><path d="M5 12.5l4.5 4.5L19 7"/></svg>';
const CHECK_HAND='<svg width="23" height="23" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-5px;margin-left:8px;color:var(--acc)"><path d="M4.2 13.2c1.7 1.3 3.2 3 4.4 5 2-4.8 6-10.2 11.6-14.4"/></svg>';
let privCh=new Set(),infoOpen=null,ddxAnim=false;
function mk(tag,cls,txt){const e=document.createElement(tag);if(cls)e.className=cls;if(txt!=null)e.textContent=txt;return e}
function copyTxt(s){   // navigator.clipboard only works on https; this node is plain http
 try{if(navigator.clipboard&&window.isSecureContext){navigator.clipboard.writeText(s);return}}catch(e){}
 const a=document.createElement('textarea');a.value=s;a.style.cssText='position:fixed;opacity:0';document.body.appendChild(a);a.select();a.setSelectionRange(0,99);
 try{document.execCommand('copy')}catch(e){}
 a.remove();
}
function closeInfo(){infoOpen=null}
function openInfo(t,n){   // the settings of a channel or region unfold inside the list, under their own row
 infoOpen=infoOpen&&infoOpen.t===t&&infoOpen.n===n?null:{t,n};ddxAnim=true;buildDD();
}
async function keyCall(n,k){
 const r=await fetch('/api/key',{method:'POST',body:new URLSearchParams({ch:n,k:k})});
 const t=await r.text();
 if(!r.ok)throw new Error(t);
 return t;
}
function keyChanged(n){   // the node empties the messages of that channel; so does this page
 delete hist[n];try{localStorage.removeItem('dwst.h.'+n)}catch(e){}
 if(n===cur.ch){location.reload();return true}
 sendWatch();buildDD();return false;
}
async function mountInfo(t,n,body){
 let armKey=0,armDel=0,note='';
 let drawNo=0;
 async function draw(){
  const my=++drawNo,priv=t==='ch'&&privCh.has(n);
  let key='';   // fetch first, build after: two overlapping draws must not both fill the sheet
  if(priv){try{const r=await fetch('/api/keyget',{method:'POST',body:new URLSearchParams({ch:n})});if(r.ok)key=await r.text()}catch(e){}}
  if(my!==drawNo)return;
  body.textContent='';
  const row=(g,l,v,cls)=>{const r=mk('div','shr');r.appendChild(mk('span',cls,l));if(v!=null)r.appendChild(typeof v==='string'?mk('span','shm',v):v);g.appendChild(r);return r};
  const grp=()=>{const g=mk('div','grp');body.appendChild(g);return g};
  if(t==='ch'&&n==='public'){   // fixed key: nothing to set, only on or off
   const g1=grp(),here=cur.ch==='public';
   const lb=mk('label','sw'),cb=document.createElement('input');cb.type='checkbox';cb.checked=!favs.off.includes('public')||here;cb.disabled=here;lb.appendChild(cb);lb.appendChild(mk('span','sl'));
   row(g1,'Ingeschakeld',lb);
   cb.onchange=()=>{
    favs.off=favs.off.filter(x=>x!=='public');
    if(!cb.checked)favs.off.push('public');
    saveFavs();buildDD();
   };
   body.appendChild(mk('p','shf',here?'Je zit nu in dit kanaal. Kies eerst een ander kanaal om het uit te schakelen.':'Uitgeschakeld: berichten van public worden niet meer bewaard of geteld. Het kanaal blijft in de lijst staan om het weer aan te zetten.'));
  }else if(t==='ch'){
   const g1=grp();
   const lb=mk('label','sw'),cb=document.createElement('input');cb.type='checkbox';cb.checked=priv;lb.appendChild(cb);lb.appendChild(mk('span','sl'));
   row(g1,'Privékanaal',lb);
   cb.onchange=async()=>{
    cb.disabled=true;
    try{await keyCall(n,cb.checked?'new':'');if(cb.checked)privCh.add(n);else privCh.delete(n);if(keyChanged(n))return;note=''}catch(e){note=e.message}
    draw();
   };
   if(!priv&&note)body.appendChild(mk('p','shf',note));
   if(priv){   // key, copy and wipe only show while the switch is on
   const glk=mk('div','gl glh');glk.appendChild(mk('span',null,'Sleutel'));
   const help=mk('p','shf hlp',priv?'Wie deze sleutel heeft, kan meelezen en schrijven in dit kanaal. Tik op de sleutel om een andere in te voeren. Met de prullenbak wis je hem; daarna kun je een sleutel plakken of een nieuwe maken.':'Plak een sleutel van iemand anders, of maak met de cirkelpijlen zelf een sleutel.');
   help.style.display='none';glk.appendChild(hbtn(help));body.appendChild(glk);body.appendChild(help);
   const g2=grp();
   const fmt=k=>k.length===32?k.slice(0,8)+' '+k.slice(8,16)+'\n'+k.slice(16,24)+' '+k.slice(24):k;
   const kr=mk('div','shkr');g2.appendChild(kr);
   const ta=document.createElement('textarea');ta.className='kin'+(priv?'':' kemp');ta.rows=priv?2:1;ta.wrap=priv?'off':'soft';
   ta.setAttribute('autocapitalize','off');ta.setAttribute('autocorrect','off');ta.autocomplete='off';ta.spellcheck=false;
   ta.placeholder='Sleutel plakken…';
   ta.value=priv?fmt(key):'';
   kr.appendChild(ta);
   const foot=mk('p','shf',note);foot.style.display=note?'':'none';
   body.appendChild(foot);
   const commit=async()=>{
    const v=ta.value.replace(/\s/g,'').toLowerCase();
    if(v===''||v===key){ta.value=priv?fmt(key):'';return}
    if(!/^[0-9a-f]{32}$/.test(v)){foot.textContent='Een sleutel heeft 32 tekens: cijfers 0-9 en letters a-f.';foot.style.display='';foot.classList.add('err');return}
    try{await keyCall(n,v);privCh.add(n);if(keyChanged(n))return;note='Sleutel opgeslagen.'}catch(e){note=e.message}
    draw();
   };
   ta.onchange=commit;
   ta.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();ta.blur()}};
   const ic=mk('div','kic');kr.appendChild(ic);
   const kbtn=(svg,label,fn)=>{const b=mk('button','kb');b.type='button';b.innerHTML=svg;b.setAttribute('aria-label',label);b.onclick=fn;ic.appendChild(b);return b};
   const say=(m,err)=>{foot.classList.toggle('err',!!err);foot.textContent=m;foot.style.display=m?'':'none'};
   if(priv){
    // a key is filled in: copy it, or wipe it (tap twice; afterwards the field is empty and paste / new key show up)
    const cpy=kbtn(COPY_IC,'Kopieer sleutel',()=>{copyTxt(key);cpy.innerHTML=CHECK_IC;cpy.firstChild.style.margin='0';setTimeout(()=>{cpy.innerHTML=COPY_IC},1500)});
    const del=kbtn(TRASH_IC,'Sleutel wissen',async()=>{
     if(Date.now()-armKey>4000){armKey=Date.now();del.classList.add('arm');say('Tik nogmaals om de sleutel te wissen. Zonder sleutel kun je dit kanaal niet meer lezen, tenzij je de sleutel opnieuw invoert.');setTimeout(()=>del.classList.remove('arm'),4000);return}
     try{await keyCall(n,'');privCh.delete(n);if(keyChanged(n))return;note=''}catch(e){note=e.message}
     draw();
    });
   }else{
    // empty field: paste a key from someone else, or let the node make a new one
    kbtn(PASTE_IC,'Sleutel plakken',async()=>{
     let v='';
     try{if(navigator.clipboard&&window.isSecureContext)v=await navigator.clipboard.readText()}catch(e){}
     if(v){ta.value=v;commit();return}
     ta.focus();say('Houd je vinger in het veld en kies Plak.')   // plain http: iOS gives no direct clipboard access
    });
    kbtn(REF_IC,'Nieuwe sleutel maken',async()=>{
     try{await keyCall(n,'new');privCh.add(n);if(keyChanged(n))return;note='Nieuwe sleutel gemaakt.'}catch(e){note=e.message}
     draw();
    });
   }
   }
  }
  if(!(t==='ch'&&n==='public')){
   body.appendChild(mk('div','gl',''));
   if(n===cur[t]){body.appendChild(mk('p','shf','Je zit nu in dit '+(t==='ch'?'kanaal':'regio')+'. Kies eerst een ander '+(t==='ch'?'kanaal':'regio')+' om dit te verwijderen.'))}
   else{
    const g3=grp();
    const d=row(g3,t==='ch'?'Kanaal verwijderen':'Regio verwijderen',null,'shd');
    d.onclick=async()=>{
     if(Date.now()-armDel>4000){armDel=Date.now();d.firstChild.textContent='Tik nogmaals om te wissen';return}
     forget(t,n);
     if(t==='ch'){delete hist[n];try{localStorage.removeItem('dwst.h.'+n)}catch(e){}if(privCh.has(n)){privCh.delete(n);try{await keyCall(n,'')}catch(e){}}}
     closeInfo();buildDD();
    };
   }
  }
 }
 await draw();
}
const STAR_ON='<svg width="22" height="22" viewBox="0 0 24 24" fill="currentColor" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"><path d="M12 3.2l2.7 5.6 6.1.8-4.5 4.2 1.1 6.1L12 17l-5.4 2.9 1.1-6.1L3.2 9.6l6.1-.8z"/></svg>';
const STAR_OFF=STAR_ON.replace('fill="currentColor"','fill="none"');
function addInfo(gg,r,t,n){
 const x=document.createElement('div');x.className='ddx'+(ddxAnim?' ani':'');
 const inner=document.createElement('div');inner.className='ddxi';x.appendChild(inner);gg.appendChild(x);
 const reveal=ddxAnim;ddxAnim=false;
 mountInfo(t,n,inner).then(()=>{
  if(!reveal)return;
  setTimeout(()=>{   // keep the row and its settings in view
   const dd=$('dd'),need=x.offsetTop+x.offsetHeight-(dd.scrollTop+dd.clientHeight)+12;
   if(need>0)dd.scrollTo({top:Math.min(dd.scrollTop+need,r.offsetTop-8),behavior:'smooth'});
  },280);
 });
}
/* the list: on a phone one sheet; on a laptop the channels stay on the left and the regions open as a small menu under the region button */
let wrg=false;
function buildDD(){buildInto(ddType,$('dd'));if(wrg)buildInto('rg',$('rgp'))}
function closeRg(){wrg=false;document.body.classList.remove('rgopen')}
function buildInto(t,dd){
 const keep=dd.scrollTop;
 dd.innerHTML='';
 const cnt={},age={};
 (seen[t]||[]).forEach(x=>{cnt[x.n]=x.c;age[x.n]=x.a});
 const rk=n=>ddRank[n]===undefined?1e9:ddRank[n];   // newest message first; channels never heard keep their place at the end
 const fav=t=='rg'?[]:[...favs[t]].sort((a,b)=>rk(a)-rk(b));   // regions have no favourites: every region you used or heard is simply listed
 const heard=Object.keys(cnt).filter(n=>cnt[n]>0&&!fav.includes(n)).sort((a,b)=>rk(a)-rk(b)||cnt[b]-cnt[a]);
 const before=favs.hd[t].filter(n=>!fav.includes(n)&&!heard.includes(n));
 const wl=[...new Set(t=='rg'?[...favs.rg,...favs.wl.rg]:favs.wl[t])].filter(n=>!fav.includes(n)&&!heard.includes(n)&&!before.includes(n));
 const offP=t=='ch'&&isOff('public');
 if(offP)[fav,heard,before,wl].forEach(a=>{const i=a.indexOf('public');if(i>=0)a.splice(i,1)});   // switched off: greyed out at the end of the list
 const shown=new Set([...fav,...heard,...before,...wl]);
 const row=n=>{
  const off=t=='ch'&&isOff(n);
  const r=document.createElement('div');r.className='ddr'+(n===cur[t]?' cur':'');
  const b=document.createElement('button');b.type='button';b.className='ddp';
  b.appendChild(document.createTextNode(n||'geen scope'));
  if(n===cur[t]){const ck=document.createElement('span');ck.innerHTML=CHECK_HAND;b.appendChild(ck)}
  if(t==='ch'&&privCh.has(n)){const lk=document.createElement('span');lk.innerHTML=LOCK_IC;lk.style.color='var(--mut)';b.appendChild(lk)}
  const nw=t=='ch'?fresh(n):cnt[n];
  if(n&&nw>0){const m=document.createElement('small');m.textContent=nw+(t=='ch'?(nw==1?' bericht':' berichten'):(nw==1?' pakket':' pakketten'))+' gehoord · '+ago(age[n]);b.appendChild(m)}
  const okSw=!lkOn||(t=='ch'?(n==='public'||n===cur.ch||favs.ch.includes(n)):(n===''||n===cur.rg||favs.rg.includes(n)||favs.wl.rg.includes(n)||favs.hd.rg.includes(n)));
  b.onclick=()=>doSwitch(t,n);if(off){b.disabled=true;b.style.opacity='.4'}else if(!okSw){b.disabled=true;b.style.opacity='.4'}r.appendChild(b);
  if(n&&t!='rg'&&!lkOn&&!off){const s=document.createElement('button');s.type='button';s.className='dds';const on=favs[t].includes(n);s.innerHTML=on?STAR_ON:STAR_OFF;s.setAttribute('aria-label',on?'Geen favoriet meer':'Favoriet');s.style.color=on?'var(--fg)':'var(--mut)';s.onclick=()=>{toggleFav(t,n);buildDD()};r.appendChild(s)}
  if(n&&!lkOn){   // info sheet: private key, delete (public: on / off)
   const x=document.createElement('button');x.type='button';x.className='dds';x.setAttribute('aria-label','Instellingen');x.innerHTML=CHEV_IC;x.classList.add('chev');if(infoOpen&&infoOpen.t===t&&infoOpen.n===n)x.classList.add('open');x.style.color='var(--mut)';x.onclick=()=>openInfo(t,n);r.appendChild(x);
  }
  else if(n){const ph=document.createElement('button');ph.type='button';ph.className='dds';ph.innerHTML='<svg width="22" height="22" viewBox="0 0 24 24"></svg>';ph.style.visibility='hidden';ph.disabled=true;r.appendChild(ph)}
  return r;
 };
 let firstH=null;
 const sec=(title,list)=>{
  if(!list.length)return;
  const h=document.createElement('div');h.className='ddh';h.textContent=title;h.dataset.t=title;dd.appendChild(h);
  if(!firstH)firstH=h;
  const gg=document.createElement('div');gg.className='ddg';dd.appendChild(gg);
  list.forEach(n=>{const r=row(n);gg.appendChild(r);if(infoOpen&&infoOpen.t===t&&infoOpen.n===n)addInfo(gg,r,t,n)});
 };
 if(t=='rg'){const g0=document.createElement('div');g0.className='ddg';g0.style.marginTop='10px';g0.appendChild(row(''));dd.appendChild(g0)}
 if(t=='ch'){   // one card: favourites first, then the other channels, the newest on top
  sec('Kanalen',[...(cur[t]&&!shown.has(cur[t])&&!offP?[cur[t]]:[]),...fav,...heard,...before,...wl,...(offP?['public']:[])]);
 }else{
  if(cur[t]&&!shown.has(cur[t]))sec('Huidig',[cur[t]]);
  sec('Favorieten',fav);
  sec('Gehoord op de radio',heard);
  sec('Eerder gehoord',before);
  sec('Eerder gebruikt',wl);
 }
 if(!fav.length&&!heard.length&&!before.length&&!wl.length){
  const e=document.createElement('div');e.className='ddf';e.textContent='Nog niets gehoord. Zodra er pakketten van een '+(t=='ch'?'kanaal':'regio')+' binnenkomen, verschijnt die hier vanzelf.';dd.appendChild(e);
 }
 const f=document.createElement('form');f.className='ddn';
 const i=document.createElement('input');i.placeholder=t=='ch'?'naam, bv. test':'regio, bv. nl-ut';i.autocapitalize='off';
 const g=document.createElement('button');g.type='submit';g.textContent='Ga';
 f.appendChild(i);f.appendChild(g);
 f.onsubmit=e=>{e.preventDefault();const n=normN(t,i.value);if(n)doSwitch(t,n,true)};
 if(!lkOn)dd.appendChild(f);
 const note=document.createElement('div');note.className='ddf';
 note.textContent=t=='ch'?'Je kanalen blijven ook op de achtergrond bewaard (max. 8, samen 200 berichten). Is het vol, dan gaan eerst de oudste berichten van gewone kanalen weg, dan van favorieten. Onbekend verkeer: '+seen.oc+'.'
  :'Zonder scope: '+seen.ur+' · andere scope: '+seen.sr+'.';
 if(lkOn)note.textContent='🔒 Vergrendeld: je kunt wisselen tussen de bekende '+(t=='ch'?'favoriete kanalen':'regio\'s')+'. Nieuwe toevoegen kan pas na unlock.';
 if(firstH&&!lkOn){   // the explanation sits behind a small (i) in the first heading
  firstH.className+=' glh';firstH.textContent='';firstH.appendChild(document.createElement('span')).textContent=firstH.dataset.t||'';
  note.style.display='none';firstH.after(note);firstH.appendChild(hbtn(note));
 }else dd.appendChild(note);
 dd.scrollTop=keep;
}
/* the list opens at once from what the page already knows (no waiting for the node), slides in, and is refreshed
   in the background; the order only changes if you have not touched the list yet, so rows never move under your finger */
let ddOut=0,ddTouched=false;
async function openDD(t){
 if(wide()){   // laptop: the channels are always there; the regions open as a small menu under the region button
  infoOpen=null;
  if(t==='rg'){if(wrg){closeRg();return}wrg=true;$('rgp').style.top=(document.querySelector('header').offsetHeight+4)+'px';$('rgp').style.left=Math.max(8,Math.min($('chRg').getBoundingClientRect().left,innerWidth-356))+'px';document.body.classList.add('rgopen')}
  else closeRg();
  chips();buildDD();if(Date.now()-seenT>2000)refreshSeen();return
 }
 if(ddType===t){closeDD();return}
 clearTimeout(ddOut);
 ddType=t;document.body.classList.add('ddopen');chips();
 const rank=()=>{ddRank={};(seen[t]||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})};
 rank();buildDD();ddTouched=false;
 const hh=document.querySelector('header').offsetHeight;
 $('dd').style.top=(hh+10)+'px';$('ddb').style.top=hh+'px';
 if($('dd').style.display!=='block'||$('dd').classList.contains('out')){   // not open yet, or still sliding out
  $('dd').classList.remove('out');$('ddb').classList.remove('out');
  $('dd').style.display='block';$('ddb').style.display='block';
 }
 await refreshSeen();
 if(ddType===t&&!ddTouched){rank();buildDD()}
}
['touchstart','pointerdown','focusin'].forEach(ev=>$('dd').addEventListener(ev,()=>{ddTouched=true},{passive:true}));
function closeDD(){
 if(wide()){closeRg();ddType='ch';infoOpen=null;chips();buildDD();return}
 const was=$('dd').style.display==='block';
 ddType='';infoOpen=null;document.body.classList.remove('ddopen');chips();   // an unfolded channel is folded again for the next time
 clearTimeout(ddOut);
 if(!was){$('dd').style.display='none';$('ddb').style.display='none';return}
 $('dd').classList.add('out');$('ddb').classList.add('out');
 ddOut=setTimeout(()=>{$('dd').style.display='none';$('ddb').style.display='none';$('dd').classList.remove('out');$('ddb').classList.remove('out')},170);
}
$('bk').onclick=()=>{if(ddType)closeDD();else openDD('ch')};   // in the chat: the list; in a list: back to the chat
$('chRg').onclick=()=>openDD('rg');
$('ddb').onclick=closeDD;

/* sending */
$('go').onpointerdown=e=>e.preventDefault();   // keep the keyboard open
$('snd').onsubmit=async e=>{
 e.preventDefault();const t=txt.value.trim();if(!t||$('go').disabled)return;
 const r=await fetch('/api/send',{method:'POST',body:new URLSearchParams({text:t,t:Math.floor(Date.now()/1000)})});
 if(r.ok){txt.value='';grow();ac.hidden=true;stick=true;fast=Date.now()+30000;txt.focus();poll();setTimeout(poll,150);setTimeout(poll,400);setTimeout(poll,900)}
 else alert(await r.text());
};

/* @name suggestions: recently seen senders, the newest at the bottom (next to the keyboard) */
function acUpdate(){
 const pos=txt.selectionStart||0,mm=/@([^\s@\[\]]*)$/.exec(txt.value.slice(0,pos));
 if(!mm){ac.hidden=true;return}
 const q=mm[1].toLowerCase(),list=names.filter(n=>n.toLowerCase().includes(q)).slice(0,8).reverse();
 if(!list.length){ac.hidden=true;return}
 ac.innerHTML='';
 list.forEach(n=>{const b=document.createElement('button');b.type='button';b.textContent=n;b.onclick=()=>pick(n,mm.index);ac.appendChild(b)});
 ac.hidden=false;ac.scrollTop=ac.scrollHeight;
}
/* picking a name: the list stays under the finger until the tap is complete (click), and a mousedown on it
   never moves focus, so the on-screen keyboard stays open and nothing underneath gets tapped */
ac.addEventListener('mousedown',e=>e.preventDefault());
ac.addEventListener('touchstart',()=>{if(document.activeElement===txt)txt.focus({preventScroll:true})},{passive:true});
function pick(n,at){
 const pos=txt.selectionStart||txt.value.length,v=txt.value;
 txt.value=v.slice(0,at)+'@['+n+'] '+v.slice(pos);grow();
 const p=at+n.length+4;txt.setSelectionRange(p,p);txt.focus({preventScroll:true});ac.hidden=true;
}
txt.addEventListener('input',()=>{if(/[\r\n]/.test(txt.value))txt.value=txt.value.replace(/\s*[\r\n]+\s*/g,' ');grow();acUpdate()});
txt.addEventListener('keydown',e=>{if(e.key==='Enter'&&!e.shiftKey){e.preventDefault();$('go').click()}});
txt.addEventListener('click',acUpdate);
$('atb').onpointerdown=e=>{
 e.preventDefault();const p=txt.selectionStart||0,m=/@([^\s@\[\]]*)$/.exec(txt.value.slice(0,p));
 if(m){txt.value=txt.value.slice(0,m.index)+txt.value.slice(p);grow();txt.setSelectionRange(m.index,m.index);txt.focus();ac.hidden=true;return}   // second tap: close the list and remove the @
 txt.value=txt.value.slice(0,p)+'@'+txt.value.slice(p);grow();txt.setSelectionRange(p+1,p+1);txt.focus();acUpdate();
};

/* swipes (touch only, nothing is sent to the node):
   - a message from someone else to the left: their @[name] goes into the message field
   - anywhere in the chat to the right: the channel list; in the list to the right: back to the chat
   The first 24 px of the screen are left to iOS (its own back swipe). */
(function(){
 let x0=0,y0=0,mode='',row=null,hint=null,dx=0,ok=false;
 const TH=64,MAX=96;
 const done=()=>{if(row){row.classList.add('swr');const d=row.querySelector('.msg');if(d){d.style.transform='';setTimeout(()=>{d.style.willChange=''},260)}if(hint){hint.style.opacity=0;const h=hint,r=row;setTimeout(()=>{h.remove();r.classList.remove('swr')},260)}}row=null;hint=null;mode=''};
 function reply(n){
  const v=txt.value,tag='@['+n+'] ';
  if(v.indexOf('@['+n+']')>=0){txt.focus();return}
  const p=txt.selectionStart==null?v.length:txt.selectionStart,pre=v.slice(0,p),pad=pre&&!/\s$/.test(pre)?' ':'';
  txt.value=pre+pad+tag+v.slice(p);grow();
  const q=(pre+pad+tag).length;txt.setSelectionRange(q,q);txt.focus();
 }
 document.addEventListener('touchstart',e=>{
  done();ok=false;dx=0;
  if(e.touches.length!==1)return;
  const t=e.touches[0],el=e.target;x0=t.clientX;y0=t.clientY;
  if(x0<24||!el.closest||el.closest('input,textarea,#ac'))return;
  if(!ddType&&el.closest('button,a'))return;   // in the list the rows are buttons: a swipe may start on them
  if(ddType&&!wide()){ok=!!el.closest('#dd,#ddb')}
  else{ok=!!el.closest('#list');if(ok)row=el.closest('.row[data-who]')}
 },{passive:true});
 document.addEventListener('touchmove',e=>{
  if(!ok||e.touches.length!==1)return;
  const t=e.touches[0];dx=t.clientX-x0;const dy=t.clientY-y0;
  if(!mode){
   if(Math.abs(dx)<10&&Math.abs(dy)<10)return;
   mode=Math.abs(dx)>Math.abs(dy)*1.5?'h':'v';
   if(mode==='h'&&row&&dx<0){hint=document.createElement('div');hint.className='swh';hint.textContent='@';row.appendChild(hint)}
  }
  if(mode!=='h'||!row||!hint)return;
  const m=Math.min(-dx,MAX),pull=m>TH?TH+(m-TH)*.25:m;   // a little resistance past the threshold
  row.classList.remove('swr');const d=row.querySelector('.msg');if(d){d.style.willChange='transform';d.style.transform='translateX('+(-Math.max(0,pull))+'px)'}   // its own layer only while it moves
  hint.style.opacity=Math.min(1,m/TH);hint.style.transform='scale('+(.5+Math.min(1,m/TH)*(m>=TH?.6:.5))+')';hint.classList.toggle('on',m>=TH);
 },{passive:true});
 document.addEventListener('touchend',()=>{
  if(!ok||mode!=='h'){done();return}
  const r=row,go=hint&&-dx>=TH;
  if(go&&r&&r.dataset.who){reply(r.dataset.who)}
  else if(!wide()&&(dx>=TH&&!r||dx>=TH&&r&&!hint)){ddType?closeDD():openDD('ch')}
  done();
 },{passive:true});
 document.addEventListener('touchcancel',()=>done(),{passive:true});
})();

/* on-screen keyboard: the page height follows the visible area (animated), the top bar stays,
   and the list keeps the newest message in view while it resizes */
const vv=window.visualViewport;
let fu=0,fb=false;
function follow(ms){
 fu=Math.max(fu,performance.now()+ms);
 if(fb)return;fb=true;
 (function f(){
  if(stick||document.activeElement===txt)bottom();
  if(performance.now()<fu)requestAnimationFrame(f);else fb=false;
 })();
}
function fit(){
 const h=vv?vv.height:innerHeight,top=vv?vv.offsetTop:0;
 document.body.style.height=h+'px';document.body.style.top=top+'px';
 window.scrollTo(0,0);
 follow(450);
}
addEventListener('scroll',()=>window.scrollTo(0,0));
if(vv){vv.addEventListener('resize',fit);vv.addEventListener('scroll',fit)}
else addEventListener('resize',fit);
addEventListener('orientationchange',()=>setTimeout(fit,300));
txt.addEventListener('focus',()=>{fit();setTimeout(fit,100);setTimeout(fit,400)});
txt.addEventListener('blur',()=>{ac.hidden=true;setTimeout(fit,100)});
L.addEventListener('scroll',()=>{if(anim)return;const d=L.scrollHeight-L.scrollTop-L.clientHeight;stick=d<80;$('dn').classList.toggle('show',d>240)});
L.addEventListener('scroll',()=>{if(rtq)return;rtq=true;requestAnimationFrame(()=>{rtq=false;readTick();nwUpdate()})},{passive:true});
setInterval(readTick,2000);
$('nw').onpointerdown=e=>e.preventDefault();
$('nw').onclick=()=>{if(!newRow)return;newSeen=true;$('nw').classList.remove('show');stick=false;L.scrollTo({top:L.scrollTop+newRow.getBoundingClientRect().top-L.getBoundingClientRect().top-10,behavior:'smooth'})};
$('dn').onpointerdown=e=>e.preventDefault();   // keep the keyboard as it is
$('dn').onclick=()=>{stick=true;L.scrollTo({top:L.scrollHeight,behavior:'smooth'})};

function tick(){(document.hidden?Promise.resolve():poll()).finally(()=>setTimeout(tick,document.hidden?10000:Date.now()<fast?1000:3000))}
document.addEventListener('visibilitychange',()=>{if(!document.hidden){poll();state()}});
async function bootList(){await refreshSeen();if(ddType||ovOpen)return;if((seen.ch||[]).some(x=>x.n!==cur.ch&&fresh(x.n)>0))openDD('ch')}
fit();loadFavs().then(()=>{if(wide()){ddType='ch';chips();buildDD()}sendWatch();return state()}).then(tick).then(bootList);setInterval(()=>{if(!document.hidden)state()},5000);
MQ.onchange=()=>{closeRg();const d=$('dd');document.body.classList.remove('ddopen');d.classList.remove('out');$('ddb').classList.remove('out');$('ddb').style.display='none';infoOpen=null;if(wide()){ddType='ch';chips();buildDD()}else{ddType='';chips();d.style.display='none'}};   // window made wider or narrower
document.addEventListener('pointerdown',e=>{if(wrg&&!e.target.closest('#rgp,#chRg'))closeRg()});
addEventListener('keydown',e=>{if(e.key==='Escape'&&wrg)closeRg()});
setTimeout(()=>document.body.classList.remove('boot'),2500);   // slow node: show the page anyway
</script></body></html>
)rawliteral";
