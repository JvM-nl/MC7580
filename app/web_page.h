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
html{height:100%;overflow:hidden;overscroll-behavior-x:none;background:var(--lst)}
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
@media(min-width:900px){#dd.cv{position:relative}#dd.cv::after,#dd.cv::before{content:'';position:absolute;right:0;bottom:0;width:240px;height:110px;box-sizing:border-box;border-radius:0 0 22px 0;pointer-events:none;-webkit-mask-image:linear-gradient(to top,#000 0,#000 35%,transparent 100%),linear-gradient(to left,#000 0,#000 35%,transparent 100%);-webkit-mask-composite:source-in;mask-image:linear-gradient(to top,#000 0,#000 35%,transparent 100%),linear-gradient(to left,#000 0,#000 35%,transparent 100%);mask-composite:intersect}#dd.cv::after{border:1px solid var(--acc);border-top:0;border-left:0}#dd.cv::before{right:1px;bottom:1px;width:239px;height:109px;border:3px solid #000;border-top:0;border-left:0;border-radius:0 0 21px 0;z-index:1}}
@media(max-width:899px){#dd.cv::before{content:'';position:absolute;left:11px;right:11px;bottom:calc(9px + env(safe-area-inset-bottom,0px));height:119px;box-sizing:border-box;border:3px solid #000;border-top:0;border-radius:0 0 45px 45px;pointer-events:none;-webkit-mask-image:linear-gradient(to top,#000 0,#000 30%,transparent 100%);mask-image:linear-gradient(to top,#000 0,#000 30%,transparent 100%)}#dd.cv::after{content:'';position:absolute;left:10px;right:10px;bottom:calc(8px + env(safe-area-inset-bottom,0px));height:120px;box-sizing:border-box;border:1px solid var(--acc);border-top:0;border-radius:0 0 46px 46px;pointer-events:none;-webkit-mask-image:linear-gradient(to top,#000 0,#000 30%,transparent 100%);mask-image:linear-gradient(to top,#000 0,#000 30%,transparent 100%)}}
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
#lkb{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:none;align-items:center;justify-content:center;color:var(--fg)}
#lgn{position:fixed;top:0;left:0;right:0;bottom:0;z-index:300;display:none;flex-direction:column;align-items:center;justify-content:flex-start;padding:max(48px,16vh) 24px 24px;overflow-y:auto;background:var(--bg);color:var(--fg)}
body.lgnon #lgn{display:flex}
#lgn .bn{font:700 34px/1 system-ui,sans-serif;letter-spacing:.5px}#lgn .bn b{color:var(--acc)}
#lgn p{color:var(--mut);font-size:14px;margin:8px 0 28px}
#lgn input{width:100%;max-width:320px;box-sizing:border-box;height:48px;border-radius:16px;border:0;padding:0 16px;font-size:17px;background:rgba(120,120,128,.2);color:var(--fg)}
#lgn .er{min-height:20px;color:#ff6b61;font-size:14px;margin:10px 0 4px}
#lgn #lgr{background:none;color:var(--mut);height:40px;margin-top:14px;font-size:15px}
#lgn #lgr[hidden]{display:none}
#lgn button{width:100%;max-width:320px;height:48px;border-radius:24px;border:0;background:#5a55c3;color:#fff;font-size:17px;cursor:pointer}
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
.loc{display:inline-flex;flex:none;color:var(--mut);opacity:.75;padding:4px 6px;margin:-4px -2px;text-decoration:none}
.loc:active{opacity:1;color:var(--acc)}
.txt{display:inline;font-size:16px;line-height:1.4}
.txt a{color:var(--acc);text-decoration:underline;text-underline-offset:2px}
.msg.mine .txt a{color:#fff}
.meta{display:flex;flex-wrap:wrap;justify-content:flex-end;gap:2px 6px;font-size:11px;color:var(--mut);margin-top:2px}
.ms.ok{color:var(--ok);font-weight:600}
.kv b{font-weight:400;color:var(--mut)}
.men.me{background:var(--warn);border-radius:4px;padding:0 3px}
form#snd{position:relative;display:flex;gap:8px;align-items:flex-end;padding:8px 12px calc(8px + env(safe-area-inset-bottom,0px));background:var(--lst);flex:none}
textarea,input{-webkit-hyphens:none;hyphens:none}
form#snd textarea{flex:1;min-width:0;display:block;box-sizing:border-box;width:auto;height:44px;max-height:132px;resize:none;overflow-y:auto;border-radius:22px;padding:11px 18px;line-height:22px;font-family:inherit;background:var(--bg);overflow-wrap:anywhere;word-break:break-word;hyphens:auto;-webkit-hyphens:auto}
.msg .qt{border-left:3px solid #8b88ff;padding:1px 0 1px 8px;margin:0 0 5px;font-size:13px;line-height:1.35;opacity:.75;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#rb{position:absolute;left:12px;right:12px;bottom:100%;margin-bottom:4px;display:none;align-items:center;gap:10px;padding:7px 8px 7px 12px;border-radius:14px;background:var(--card);border:1px solid var(--bd);font-size:14px;z-index:5}
#rb.on{display:flex}
#rb i{flex:none;width:3px;align-self:stretch;background:#8b88ff;border-radius:2px}
#rb span{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;color:var(--mut)}
#rb b{color:#8b88ff;font-weight:600}
#rb button{flex:none;width:30px;height:30px;padding:0;border-radius:50%;background:none;border:0;font-size:18px;line-height:1;color:var(--mut)}
form#snd #atb{flex:none;width:44px;height:44px;padding:0;border-radius:50%;font-size:22px;line-height:1;background:var(--card);border:1px solid var(--bd)}
form#snd textarea.w,form#snd textarea.w:focus{border-color:#ff9f0a}
form#snd textarea.f,form#snd textarea.f:focus,form#snd textarea.o,form#snd textarea.o:focus{border-color:#ff453a}
form#snd #go:disabled{opacity:.35}
form#snd textarea:focus{outline:0;border-color:var(--bd);caret-color:var(--acc)}   /* same calm look with and without the keyboard */
form#snd #go{flex:none;width:52px;height:52px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;transition:opacity .2s ease,transform .25s cubic-bezier(.34,1.56,.64,1)}
form#snd #go:active{transform:scale(.88);transition-duration:.08s}
form#snd #go.fly{animation:gob .5s cubic-bezier(.3,1.4,.5,1)}
form#snd #go.fly svg{animation:goa .5s linear}
@keyframes gob{0%{transform:scale(.86)}45%{transform:scale(1.12)}100%{transform:none}}
@keyframes goa{0%{transform:none;opacity:1;animation-timing-function:ease-in}28%{transform:translateY(-34px) scale(.7);opacity:0}29%{transform:translateY(30px) scale(.7);opacity:0;animation-timing-function:cubic-bezier(.2,.9,.3,1.25)}100%{transform:none;opacity:1}}
@media(prefers-reduced-motion:reduce){form#snd #go,form#snd #go.fly,form#snd #go.fly svg{transition:none;animation:none}}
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
.ctab button{padding:6px 10px !important;border-radius:16px !important}
.cact button{padding:6px 11px !important;border-radius:16px !important}
.ctab button.on{background:var(--mine) !important;color:#fff !important}
#con.k-cli #conp,#con.k-st #conp{display:none}
#log,#rxl,#stl,#out{display:none;flex:1;min-height:0}
#con.k-log #log,#con.k-rx #rxl,#con.k-st #stl,#con.k-cli #out{display:block}
#cstt{padding:9px 18px;font:600 15px -apple-system,system-ui,sans-serif;color:var(--fg)}
#stl{overflow-y:auto;-webkit-overflow-scrolling:touch;padding:6px 12px 16px;font:14px/1.45 -apple-system,system-ui,sans-serif}
.sts{font-size:12px;color:var(--mut);margin:14px 4px 6px}
.stg{background:var(--card);border-radius:14px;padding:2px 12px}
.str{padding:8px 0;border-bottom:.5px solid var(--ln)}.str:last-child{border:0}
.sth{display:flex;justify-content:space-between;gap:10px}.stp{color:var(--mut);white-space:nowrap}
.stb{height:6px;background:rgba(120,120,128,.25);border-radius:3px;margin-top:5px;overflow:hidden}.stb div{height:6px;border-radius:3px}
.ste,.stn{color:var(--mut);font-size:13px;padding:10px 0}.stn{padding:12px 4px 0}
/* Ontvangst statistieken: same look as the settings screens (grouped cards, plain centred title) */
#con.k-st,#con.k-log,#con.k-cli{background:var(--gb)}:root[data-theme=dark] #con.k-st,:root[data-theme=dark] #con.k-log,:root[data-theme=dark] #con.k-cli{background:var(--gc)}
#con.k-st #conh,#con.k-log #conh,#con.k-cli #conh{background:transparent;border-bottom:0;padding:10px 16px 6px}
#con.k-st #cstt,#con.k-log #cstt,#con.k-cli #cstt{flex:1;justify-content:center;background:none;border:0;box-shadow:none;padding:0;font:600 17px -apple-system,system-ui,sans-serif}
#con.k-log #log{flex:1;margin:8px 16px 0;padding:14px 18px;border-radius:22px;background:var(--gc);font-size:12px}
:root[data-theme=dark] #con.k-log #log{background:var(--gec)}
#con.k-log #lgf{margin:12px 16px calc(14px + env(safe-area-inset-bottom,0px));padding:0 18px;height:48px;border-radius:24px;border:0;background:var(--gc)}
:root[data-theme=dark] #con.k-log #lgf{background:var(--gec)}
#con.k-st #stl{padding:8px 16px calc(28px + env(safe-area-inset-bottom,0px))}
#con.k-st .sts{font-size:13px;margin:26px 20px 8px}#con.k-st .sts:first-child{margin-top:12px}
#con.k-st .stg{background:var(--gc);border-radius:22px;padding:0 18px}
:root[data-theme=dark] #con.k-st .stg{background:var(--gec)}
#con.k-st .str{padding:14px 0;font-size:16px}#con.k-st .str:last-child{border:0}
#con.k-st .stb{height:8px;border-radius:4px;margin-top:8px}#con.k-st .stb div{height:8px;border-radius:4px}
#con.k-st .ste{font-size:15px;padding:16px 0}
#con.k-st .stn{font-size:12px;padding:10px 20px 0}
/* CLI: a plain terminal like the log (same card, same font, no bubbles) */
#con.k-cli #out{flex:1;margin:0;padding:6px 16px calc(14px + env(safe-area-inset-bottom,0px));font:12px/1.45 ui-monospace,Menlo,monospace;cursor:text}
#con.k-cli .pr{display:flex;align-items:center;height:18px}
#con.k-cli .pr b{font-weight:400;color:var(--mut);margin-right:6px}
#con.k-cli .pr input{flex:none;width:133.33%;margin-right:-33.33%;min-width:0;height:22px;padding:0;border:0;border-radius:0;background:none;box-shadow:none;outline:0;color:var(--fg);font:16px ui-monospace,Menlo,monospace;caret-color:var(--acc);transform:scale(.75);transform-origin:0 50%}
#con.k-cli .cl.er{color:#ff6b62}
#con.k-cli .cl.er::before{content:"\2715";display:inline-flex;align-items:center;justify-content:center;width:15px;height:15px;margin-right:8px;border-radius:50%;background:#ff453a;color:#fff;font-size:9px;vertical-align:1px}
#con.k-cli .cl{width:auto;max-width:none;margin:0 0 6px;padding:0;border-radius:0;background:none;color:var(--fg);font:inherit}
#con.k-cli .cl.me::before{content:"> ";opacity:.55}
#con.k-cli .cl.me{margin-left:0;color:var(--fg);background:none}
#lgf{display:none;flex:none;margin:6px 10px 10px;padding:9px 14px;border-radius:14px;border:1px solid var(--ln);background:var(--card);color:var(--fg);font:16px -apple-system,system-ui,sans-serif;outline:none}
#con.k-log #lgf{display:block}
#conrz{display:none}
#log{margin:0;padding:8px 12px;overflow-y:auto;white-space:pre-wrap;overflow-wrap:anywhere;-webkit-overflow-scrolling:touch;color:var(--fg)}
#rxl{overflow-y:auto;-webkit-overflow-scrolling:touch;font:14px/1.45 -apple-system,system-ui,sans-serif}
#out{padding:10px 12px 4px;overflow-y:auto;-webkit-overflow-scrolling:touch}
.cl{width:fit-content;max-width:88%;margin:0 0 8px;padding:8px 12px;border-radius:16px;white-space:pre-wrap;overflow-wrap:anywhere;font:12.5px/1.5 ui-monospace,Menlo,monospace}
.cl.me{margin-left:auto;background:var(--mine);color:#fff;border-bottom-right-radius:4px}
.cl.re{background:var(--bub);color:var(--fg);border-bottom-left-radius:4px}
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
.rs{position:fixed;inset:0;display:flex;align-items:center;justify-content:center;padding:24px;background:var(--bg);color:var(--fg)}
.rsc{background:var(--card);border-radius:22px;padding:30px 24px;max-width:340px;text-align:center}
.rsc h2{font-size:19px;font-weight:600;margin:16px 0 6px}
.rsc p{margin:0;font-size:15px;line-height:1.45}
.rsc small{display:block;margin-top:14px;font-size:12.5px;line-height:1.4;color:var(--mut)}
.rsp{width:34px;height:34px;margin:0 auto;border-radius:50%;border:3px solid var(--ln,rgba(128,128,128,.3));border-top-color:var(--acc);animation:rsr .9s linear infinite}
@keyframes rsr{to{transform:rotate(360deg)}}
@media(prefers-reduced-motion:reduce){.rsp{animation-duration:2.4s}}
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
.msgd .hvg{background:var(--card);border-radius:18px;padding:0 16px;margin-top:6px}
.msgd .hvr{padding:12px 0;border-bottom:.5px solid var(--ln);cursor:pointer}.msgd .hvr:last-child{border:0}
.msgd .hvt{display:flex;justify-content:space-between;gap:10px;font-size:15px}.msgd .hvt .hvs{flex:none;font-size:12px;color:var(--mut);white-space:nowrap;padding-top:2px}
.msgd .hvb{height:6px;border-radius:3px;background:rgba(120,120,128,.25);margin-top:7px;overflow:hidden}.msgd .hvb div{height:6px;border-radius:3px}
.msgd .hvr .path{margin-top:8px}.msgd .hvr .path[hidden]{display:none}
.msgd .hvh{font-size:12px;color:var(--mut);margin:8px 4px 0}
.msgd .path .hop{display:flex;align-items:center;gap:10px;margin:0;padding:10px 0;border-left:0;border-bottom:1px solid var(--ln);font-weight:400}
.msgd .path .hop:last-child{border-bottom:0}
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
#cfg:not(.pon) .pf{display:none}
#pushTb{flex:1;text-align:right;background:none;border:0;color:var(--btn);font-size:15px;padding:12px 0;cursor:pointer}#pushTb:disabled{opacity:.5}
#cfg:not(.xon) .xi{display:none}
.xbt{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px;margin:0 0 8px}
.xbt button{padding:14px 10px;border-radius:22px;font-size:16px;background:var(--gc);color:var(--fg);border:0;cursor:pointer;transition:opacity .15s}:root[data-theme=dark] .xbt button{background:var(--gec)}
.xbt button:active{opacity:.6}
#x_up{grid-column:1/-1}
.xlp{margin:0;border-top:1px solid var(--ln)}.xlp .xlt{margin:0 0 10px;color:var(--mut);font-size:14px;line-height:1.4}.xlp+.fl{border-top:1px solid var(--ln)}
.xlk{padding:12px 16px;margin-top:8px}.xlk input{display:block;width:100%;box-sizing:border-box;height:44px;border:0;border-radius:12px;background:rgba(120,120,128,.18);padding:0 12px;font-size:16px;color:var(--fg);margin:0 0 10px}
.xlk .xb{display:block;width:100%;padding:12px;border-radius:12px;border:0;background:rgba(120,120,128,.24);color:var(--fg);font-size:16px;margin:0 0 10px;cursor:pointer}.xlk .xb:last-child{margin-bottom:0}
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
.chip,#bk,#lkb,#cog,#conh #conx,#ovx,#ovi,.ctab,.cact,.dmtab,#dn,.dchip span,form#snd #atb{background:var(--gl-bg);border:1px solid var(--gl-bd);box-shadow:var(--gl-sh)}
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
#idb .idh{font-size:13px;line-height:1.45;color:var(--mut);margin:4px 20px 0;overflow-wrap:anywhere}
#idb .gl{margin:26px 20px 8px}
#idb .grp{background:var(--gc);border-radius:22px;overflow:hidden}
:root[data-theme=dark] #idb .grp{background:var(--gec)}
#idb .fl{display:flex;align-items:center;position:relative;width:100%;min-height:56px;padding:0 18px;border:0;border-radius:0;background:none;color:var(--fg);font-size:17px;text-align:left;cursor:pointer}
#idb .fl+.fl::before,#idb textarea+.fl::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#idb textarea{display:block;width:100%;box-sizing:border-box;border:0;border-radius:0;background:none;color:var(--fg);font:13px/1.45 ui-monospace,Menlo,monospace;padding:14px 18px;resize:none;outline:none}
#idb .idp{padding:12px 18px;font-size:12px;line-height:1.4;color:var(--mut);overflow-wrap:anywhere;border-top:1px solid var(--ln)}
#idb .pbtn{margin-top:16px}
#ov.cfgs{background:var(--gb)}
:root[data-theme=dark] #ov.cfgs{background:var(--gc)}
#ov.cfgs .msgd .quote{background:var(--gc);border-radius:22px;padding:16px 18px;margin:4px 0 0;font-size:17px;line-height:1.5}
#ov.cfgs .msgd .kvg,#ov.cfgs .msgd .hvg{background:var(--gc);border-radius:22px;overflow:hidden}
:root[data-theme=dark] #ov.cfgs .msgd .quote,:root[data-theme=dark] #ov.cfgs .msgd .kvg,:root[data-theme=dark] #ov.cfgs .msgd .hvg{background:var(--gec)}
#ov.cfgs .msgd .kvg{margin-top:12px}
#ov.cfgs .msgd .kv{position:relative;align-items:center;padding:14px 18px;border-bottom:0;font-size:16px}
#ov.cfgs .msgd .kv+.kv::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#ov.cfgs .msgd .hvg{padding:0 18px;margin-top:0}
#ov.cfgs .msgd .hvg>.path{padding:8px 0 14px}
#ov.cfgs .msgd h4{margin:26px 20px 8px;font-size:13px}
#ov.cfgs .msgd .cfh{margin:10px 20px 0;font-size:12px;line-height:1.5;color:var(--mut)}#ov.cfgs .msgd .cfh small{font-size:inherit}
#ov.cfgs #ovh{background:transparent;border-bottom:0;padding:10px 16px 6px}
#ov.cfgs #ovc{padding:8px 16px calc(28px + env(safe-area-inset-bottom,0px))}
#cfg .grp{border-radius:22px;background:var(--gc)}
:root[data-theme=dark] #cfg .grp{background:var(--gec)}
#cfg .fl{min-height:56px;padding:0 18px;font-size:17px;border-bottom:0;position:relative}
#cfg .fl+.fl::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#cfg .gl{margin:30px 20px 8px}
#cfg .cs{background:var(--gc);border-radius:22px;margin:12px 0 0;overflow:hidden}
:root[data-theme=dark] #cfg .cs{background:var(--gec)}
#cfg .csh{display:flex;align-items:center;justify-content:space-between;width:100%;min-height:56px;padding:0 18px;border:0;background:none;color:var(--fg);font-size:17px;font-weight:600;text-align:left;cursor:pointer}
#cfg .csh svg{flex:none;color:var(--mut);transition:transform .2s}
#cfg .cs.o .csh svg:last-child{transform:rotate(180deg)}
#cfg .csh .ic{margin-right:14px;color:var(--mut)}#cfg .csh span{flex:1;min-width:0}
#cfg .cs:not(.o) .csb{display:none}
#cfg .cs.o .csb{border-top:1px solid var(--ln);padding:0 0 14px}
#cfg .csb .grp,:root[data-theme=dark] #cfg .csb .grp{background:none;border-radius:0}
#cfg .csb .cfh{margin:8px 18px 0}
#cfg .csb .gl{margin:18px 18px 8px}
#cfg .csb .xbt{margin:0 18px 8px}
#cfg .csb .xbt button,:root[data-theme=dark] #cfg .csb .xbt button{background:rgba(120,120,128,.2)}
#pid svg:first-of-type{color:var(--ok)}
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
  body.lk #brand{left:68px}   /* the lock button sits at the left: the logo moves to its right */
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
/* directe berichten: twee chips in de kop, tellers, gesprekkenlijst */
#chDm{display:none;flex:0 1 auto;max-width:46%;padding:0 18px;line-height:38px;white-space:nowrap}
body.ddopen #chDm{display:block}
body.ddopen #chDm[hidden]{display:none}
body.ddopen #chCh,body.ddopen #chDm{cursor:pointer;padding:0 14px;min-width:0;overflow:hidden;text-overflow:ellipsis}
#chCh.on,#chDm.on{background:var(--btn);border-color:rgba(255,255,255,.28);color:#fff;font-weight:600}
.cb{display:inline-block;margin-left:7px;min-width:20px;padding:0 6px;border-radius:10px;background:#7b78e8;color:#fff;font-size:13px;line-height:20px;text-align:center;font-weight:600;vertical-align:1px}
#bk{position:relative}
#bk.hn{width:auto;min-width:40px;padding:0 9px 0 10px;border-radius:20px;gap:3px}
#bk .cb{margin:0}
body.dmv #chRg{display:none}
body.dmv #cog{margin-left:auto}
body.dmv form#snd #atb{display:none!important}
.dmrow .dmp{display:flex;align-items:center;gap:12px;padding:10px 12px}
.dmav{flex:none;width:44px;height:44px;border-radius:50%;display:flex;align-items:center;justify-content:center;font-weight:700;font-size:18px;color:#fff;background:hsl(var(--h),42%,46%)}
.dmb{flex:1;min-width:0}
.dmn{font-weight:400;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dmx{color:var(--mut);font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dmt{flex:none;text-align:right;font-size:12px;color:var(--mut);display:flex;flex-direction:column;align-items:flex-end;gap:3px}
.dmt .cb{margin:0}
.ddxi .grp:has(+.dmdel){margin-bottom:10px}
.dmdel{display:block;width:100%;text-align:left;background:var(--gi);color:#ff453a;border:0;border-radius:12px;padding:13px 16px;font:17px -apple-system,system-ui,sans-serif}
.dmdel.arm{background:#ff453a;color:#fff}
.dmnote{font-size:12px;line-height:1.4;color:var(--mut);padding:8px 4px 0}
.dmtabs{display:none;gap:8px;padding:12px 14px 2px}
.dmtab{flex:1;height:38px;text-align:center;padding:0 10px;border-radius:19px;color:var(--fg);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}   /* the glass look comes from the shared rule above */
.dmtab.on{background:var(--btn);border-color:rgba(255,255,255,.28);color:#fff;font-weight:600}
.rtry{background:none;border:0;padding:0;color:inherit;text-decoration:underline;font:inherit}
@media(min-width:900px){#chDm{display:none!important}.dmtabs{display:flex}}
.hr{display:flex;align-items:center;gap:14px}
.ngf{display:flex;gap:8px;align-items:center}.ngf .nbq{flex:1;min-width:0;margin:0}.ngf .nbk{height:44px;border-radius:22px;padding:0 22px}
body.dmv #chCh{cursor:pointer}
#di{padding:4px 0 30px}
#di .dih{display:flex;flex-direction:column;align-items:center;gap:8px;padding:10px 0 6px}
#di .dmav{width:76px;height:76px;font-size:32px}
#di h2{margin:0;font-size:22px;font-weight:600;text-align:center;overflow-wrap:anywhere}
#di .dis{font-size:13px;color:var(--mut)}
#di .gl2{margin:26px 20px 8px;font-size:13px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
#di .dic,#di .dirow input,#di .dibtn{background:var(--gc)}
:root[data-theme=dark] #di .dic,:root[data-theme=dark] #di .dirow input,:root[data-theme=dark] #di .dibtn{background:var(--gec)}
#di .dic{border-radius:22px;padding:16px 18px;font-size:16px;line-height:1.5}
#di .dik{font:13px/1.5 ui-monospace,Menlo,monospace;overflow-wrap:anywhere;user-select:all;-webkit-user-select:all}
#di .dirow{display:flex;gap:8px;align-items:center}
#di .dirow input{flex:1;min-width:0;height:56px;border-radius:22px;border:0;padding:0 18px;font-size:17px;color:var(--fg)}
#di .dirow .nbk{height:56px;border-radius:22px;padding:0 22px}
#di .dibtn{display:block;width:100%;margin-top:10px;height:56px;border-radius:22px;border:0;color:var(--btn);font-size:17px}
#di .dibtn.red{color:#ff6b62;margin-top:28px}
#di .nbt{padding:10px 20px 0}
.dmnew{background:none;border:0;padding:0;color:var(--acc);font:600 15px -apple-system,system-ui,sans-serif;text-transform:none;letter-spacing:0}
.dmwait{border:1px dashed var(--bd);border-radius:14px;margin:12px 12px 0;overflow:hidden}
.dmav.gr{background:#3a3a3e;color:#aaa}
.dmx.wt{color:#ff9f0a}
#nb{padding:0 0 24px}
.nbq{display:block;width:100%;height:44px;border-radius:12px;background:var(--card);border:0;padding:0 14px;margin:6px 0 2px;font-size:17px;color:var(--fg)}
.nbh{padding:16px 6px 6px;font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.nbg{background:var(--card);border-radius:14px;overflow:hidden}
.nbr{display:flex;align-items:center;gap:12px;padding:10px 12px;position:relative}
.nbr+.nbr::before{content:'';position:absolute;top:0;left:68px;right:0;height:1px;background:var(--bd)}
.nbb{flex:1;min-width:0}
.nbn1{font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.nbs{font-size:13px;color:var(--mut)}
.nbs.ok{color:#34c759}.nbs.no{color:#ff9f0a}
.nbk{flex:none;height:34px;border-radius:17px;padding:0 16px;border:0;font-weight:600;font-size:15px;background:var(--btn);color:#fff}
.nbk.sc{background:rgba(120,120,128,.28);color:var(--fg)}
.nbk:disabled{opacity:.5}
.nbt{font-size:13px;line-height:1.45;color:var(--mut);padding:12px 4px 2px}
.nbman{background:var(--card);border-radius:14px;margin-top:14px;overflow:hidden}
.nbman>button{display:flex;width:100%;align-items:center;justify-content:space-between;gap:12px;background:none;border:0;padding:12px 14px;color:var(--fg);font:inherit;text-align:left;cursor:pointer;transition:opacity .15s}
.nbman>button:active{opacity:.6}
.nbman>button small{display:block;color:var(--mut)}
.nbman>button svg{flex:none;color:var(--mut);transition:transform .2s}.nbman>button.up svg{transform:rotate(90deg)}
.nbman .mb{padding:0 14px 14px}
.nbman .mb .nbk{margin-top:10px}
.nbman input,.nbman textarea{display:block;width:100%;box-sizing:border-box;border-radius:12px;background:rgba(120,120,128,.18);border:0;padding:0 12px;margin-top:8px;font-size:16px;color:var(--fg);font-family:inherit}
.nbman input{height:44px}
.nbman textarea{height:88px;padding:10px 12px;resize:none;font-family:ui-monospace,Menlo,monospace;word-break:break-all;line-height:1.35}
#cfg button.fl{width:100%;text-align:left;background:none;border:0;border-radius:0;color:var(--fg);cursor:pointer}
#cfg .swrow+button.fl{border-top:1px solid var(--ln)}
#cfg button.fl+button.fl{border-top:1px solid var(--ln)}
.advch{display:flex;gap:8px;flex-wrap:wrap;margin:8px 0 6px}
.avf{height:32px;padding:0 14px;border-radius:16px;font-size:14px;color:var(--fg);background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1);white-space:nowrap}
.avf.on{background:var(--btn);border-color:rgba(255,255,255,.28);color:#fff;font-weight:600}
.avg{background:var(--card);border-radius:14px;overflow:hidden;margin-top:10px}
.avr{position:relative;overflow:hidden}
.avr+.avr{border-top:1px solid var(--bd)}
.avc{position:relative;z-index:1;display:flex;align-items:center;gap:12px;padding:10px 12px;background:var(--card);transition:transform .2s;touch-action:pan-y;-webkit-user-select:none;user-select:none}
.avc.drag{transition:none}
.avd{position:absolute;right:0;top:0;bottom:0;width:90px;background:#ff453a;color:#fff;border:0;border-radius:0;font-weight:600;font-size:16px}
.avt{flex:none;font-size:12px;color:var(--mut);border:1px solid var(--bd);border-radius:10px;padding:2px 9px}
.avw{display:block;width:100%;text-align:left;background:var(--card);border:0;border-radius:14px;padding:13px 16px;margin-top:14px;font:17px -apple-system,system-ui,sans-serif;color:#ff453a}
.avw small{display:block;color:var(--mut);font-size:13px;margin-top:2px}
.avw.arm{background:#ff453a;color:#fff}.avw.arm small{color:#fff}
/* a bubble is as wide as its text (like Signal), not stretched to the maximum by the general ".row>*{flex:1}" */
.row>.msg{flex:0 1 auto}
@media(min-width:900px){.msg,.msg.mine{max-width:min(88%,560px)}}
:root[data-theme=dark]{color-scheme:dark}
/* Groepen | Berichten: one grey capsule with a lighter pill for the chosen side (no colour; only the counters are purple) */
:root{--sgb:rgba(118,118,128,.16);--sgp:#fff;--sgt:#1b1b1b}
:root[data-theme=dark]{--sgb:#1c1c1e;--sgp:#4a4a50;--sgt:#fff}
#seg{display:contents}
#seg.sw{display:flex;flex:0 1 auto;min-width:0;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px}
#seg.sw .chip{flex:0 1 auto;height:34px;line-height:32px;max-width:none;padding:0 16px;background:none;border:0;box-shadow:none;color:var(--mut);border-radius:19px}
#seg.sg{display:flex;flex:0 1 auto;min-width:0;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px}
#seg.sg .chip{flex:0 1 auto;height:34px;line-height:32px;max-width:none;background:none;border:0;box-shadow:none;border-radius:19px;padding:0 16px;min-width:0}
#seg.sg{margin-right:auto}   /* the settings button stays at the far right (it used to be pushed there by the region chip) */
#seg.sg #chCh{margin-left:0;color:var(--fg)}
#seg.sg #chRg{flex:none;margin-left:0;padding:0 14px 0 15px;color:var(--mut);border-radius:0 19px 19px 0;background:linear-gradient(var(--gl-bd),var(--gl-bd)) left center/1px 18px no-repeat}
@media(min-width:900px){#seg.sg{margin-left:calc(var(--lw) + var(--cl) - 16px)}}
#seg.sw .chip.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
.dmtabs{margin:12px 14px 2px;padding:3px;gap:0;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px}
.dmtabs .dmtab{height:34px;background:none;border:0;box-shadow:none;color:var(--mut);border-radius:19px}
.dmtabs .dmtab.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
:root[data-theme=light]{color-scheme:light}
select option{background:var(--gc);color:var(--fg)}
#cfg.rpm>:not(#rptabs):not(#rp){display:none!important}
#rptabs{display:flex;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px;margin:4px 0 10px}
#rptabs[hidden],#rp[hidden]{display:none}
#rptabs button,.rpc button{flex:1;height:34px;border:0;background:none;color:var(--mut);border-radius:19px;font-size:15px;font-weight:500;cursor:pointer}
#rptabs button.on,.rpc button.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
.rpc button{flex:none;padding:0 18px;height:36px;border-radius:20px;background:rgba(120,120,128,.24);color:var(--fg);font-size:15px;font-weight:600;box-shadow:none}
.rpc button.on{background:var(--btn);color:#fff;box-shadow:none}
.rpc{display:flex;gap:10px;justify-content:center;background:none;border:0;padding:0;margin:4px 0 16px}
#rp .rr+.rr::before{left:16px}
#rp .rr.nk{cursor:default}
#rp .rhd{padding:6px 16px 14px;background:none;border-radius:0;text-align:center}
#rp .rhd .n{font-size:22px;font-weight:700}
#rp .ab2{display:flex;flex-direction:column;align-items:flex-end;gap:6px}#rp .abr{width:130px;height:6px;border-radius:3px;background:rgba(128,128,128,.3);overflow:hidden;flex:none}#rp .abr i{display:block;height:100%;border-radius:3px;background:#34c759}
#rp .term{box-sizing:border-box;max-width:100%;overflow-y:auto;overflow-x:hidden;-webkit-overflow-scrolling:touch;padding:10px 12px 4px;background:var(--lst);border-radius:16px;margin:0 0 8px;font-family:ui-monospace,Menlo,monospace}
#rp .term{font-size:12px;line-height:1.45;cursor:text;padding:12px 16px calc(12px + env(safe-area-inset-bottom,0px))}
#rp .term .cl{margin:0 0 6px;padding:0;border-radius:0;background:none;color:var(--fg);font:inherit;width:auto;max-width:none;white-space:pre-wrap;word-break:break-word}
#rp .term .cl.sy{color:var(--mut)}
#rp .term .cl.me{margin-left:0}#rp .term .cl.me::before{content:"> ";opacity:.55}
#rp .term .cl.er{color:#ff6b62}
#rp .term .cl.er::before{content:"\2715";display:inline-flex;align-items:center;justify-content:center;width:15px;height:15px;margin-right:8px;border-radius:50%;background:#ff453a;color:#fff;font-size:9px;vertical-align:1px}
#rp .term .cl.rt{cursor:pointer}
#rp .term .pr{display:flex;align-items:center;height:18px}
#rp .term .pr b{font-weight:400;color:var(--mut);margin-right:6px}
#rp .term .pr input{flex:none;width:133.33%;margin-right:-33.33%;min-width:0;height:22px;padding:0;border:0;border-radius:0;background:none;box-shadow:none;outline:0;color:var(--fg);font:16px ui-monospace,Menlo,monospace;caret-color:var(--acc);transform:scale(.75);transform-origin:0 50%}
#rp .term .pr input:disabled{opacity:.5}
#cfg.tkb #rp .rhd{display:none}
#ov:has(#cfg.tmode) #ovh{display:none}
#ov:has(#cfg.tmode) #ovc{padding:0;overflow:hidden}
#rp .tmb{display:flex;align-items:center;gap:8px;padding:8px 10px 8px}
#rp .tmb .rpc{margin:0;flex:1;gap:6px;justify-content:flex-start}
#rp .tmb .rpc button{padding:0 13px;height:34px;font-size:14px}
#rp .tmx{flex:none;width:36px;height:36px;padding:0;border:0;border-radius:50%;background:rgba(120,120,128,.24);color:var(--fg);display:flex;align-items:center;justify-content:center;cursor:pointer}
#cfg.tmode #rp .term{border-radius:0;margin:0}
@keyframes rpin{from{opacity:0}to{opacity:1}}
@keyframes cmin{from{opacity:0;transform:scale(.96)}to{opacity:1;transform:none}}
#rp>*{animation:rpin .16s ease-out}
#rp .rr,#rp .rch,#rp .pg,#rp .tmx,#rp .rpc button,#rp .sg,#cm button{transition:opacity .12s,background-color .15s}
#rp .rr:active,#rp .rch:active,#rp .pg:active,#rp .tmx:active{opacity:.6}
#cm{animation:cmin .12s ease-out;transform-origin:top left}
@media(prefers-reduced-motion:reduce){#rp>*,#cm{animation:none}}
#cm{position:fixed;z-index:60;min-width:190px;padding:6px;border-radius:14px;background:var(--gc);border:1px solid var(--ln);box-shadow:0 10px 32px rgba(0,0,0,.4)}
#cm button{display:block;width:100%;text-align:left;padding:10px 12px;border:0;border-radius:9px;background:none;color:var(--fg);font-size:15px;font-family:inherit;cursor:pointer}
#cm button:hover{background:rgba(120,120,128,.24)}
#rp{overflow-x:hidden}
#rp .ri input,#rp .ri textarea{background:none;border:0;outline:0;color:var(--fg);font:inherit;text-align:right;min-width:0;width:34%;padding:0;box-shadow:none}
#rp .ri textarea{width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:10px;padding:8px 10px;resize:none;font-size:15px;box-sizing:border-box}
#rp .ri input:disabled,#rp .ri textarea:disabled{opacity:.5}
#rp .sgw{display:flex;gap:6px;flex-wrap:wrap;justify-content:flex-end}
#rp .sg{border:0;border-radius:14px;padding:6px 12px;font-size:14px;background:rgba(120,120,128,.24);color:var(--fg);cursor:pointer}#rp .sg.on{background:var(--btn);color:#fff}
#rp .rmsg{font-size:13px;color:var(--mut);min-width:0}
#rp .rcd{overflow:hidden;margin-bottom:12px}
#rp .rch{display:flex;align-items:center;gap:12px;padding:15px 16px;cursor:pointer;font-size:17px}
#rp .rch b{flex:1;font-weight:600}
#rp .rcr{color:var(--mut);font-size:15px}
#rp .rcf{border:0;background:none;color:var(--acc);padding:2px;display:flex;cursor:pointer}
#rp .rcf:disabled{opacity:.4}#rp .rcf.sp:disabled{opacity:1}
#rp .rcf.sp svg{animation:rps 1s linear infinite}@keyframes rps{to{transform:rotate(360deg)}}
#rp .rcv{flex:none;color:var(--mut);transition:transform .2s}#rp .rcv.up{transform:rotate(180deg)}
#rp .rcb{border-top:1px solid var(--ln)}#rp .rcb[hidden]{display:none}
#rp .rcs{margin:-4px 22px 16px}
#rp .rcn{padding:10px 18px;font-size:12px;color:var(--mut);border-bottom:1px solid var(--ln)}
#rp .rcl{display:block;width:100%;border:0;border-top:1px solid var(--ln);background:none;color:var(--acc);font-size:16px;padding:14px;cursor:pointer}#rp .rcl:disabled{opacity:.4}
#rp .sb{display:inline-flex;gap:2px;align-items:flex-end;height:14px}#rp .sb i{display:block;width:4px;border-radius:1px;background:rgba(128,128,128,.35)}
#rp .nbv small{display:block;font-size:13px;color:var(--mut);margin-top:2px}
#rp .rlc{display:none}   /* the back arrow at the top left does this; the button stays for the code */
#rp .rlt{font-size:32px;font-weight:700;padding:6px 4px 4px}
#rp .rr{display:flex;align-items:center;gap:12px;padding:12px 16px;position:relative;min-height:64px;cursor:pointer}
#rp .rr+.rr::before{content:'';position:absolute;top:0;left:62px;right:0;height:1px;background:var(--ln)}
#rp .rb{flex:1;min-width:0}#rp .rb b{display:flex;align-items:center;font-size:16px;font-weight:600}
#rp .nm{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#rp .rb small{display:block;margin-top:2px;font-size:13px;color:var(--mut)}
#rp .tag{flex:none;font-size:11px;font-weight:700;letter-spacing:.04em;text-transform:uppercase;padding:2px 7px;border-radius:9px;margin-left:6px;background:rgba(128,128,128,.25);color:var(--mut)}
#rp .tag.ad{background:rgba(90,84,200,.28);color:var(--acc)}
#rp .rhd{padding:20px 18px 18px;background:var(--gc);border-radius:22px}
#rp .rhd .n{font-size:24px;font-weight:600}#rp .rhd .i{margin-top:6px;color:var(--mut);font-size:14px}
#rp .kv{display:flex;justify-content:space-between;align-items:center;gap:12px;min-height:46px;padding:0 18px;font-size:16px;position:relative}
#rp .kv+.kv::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#rp .kv>span:last-child{color:var(--mut);text-align:right}#rp .kv small{display:block;font-size:13px}
#rp .bar{height:6px;border-radius:3px;background:rgba(128,128,128,.3);width:70px;display:inline-block;vertical-align:middle;margin-right:8px;overflow:hidden}
#rp .bar i{display:block;height:100%;background:#34c759}
#rp .png{display:flex;align-items:center;gap:12px;padding:14px 18px}#rp .png small{color:var(--mut)}
#rp .pg{border:0;background:var(--sgb);color:var(--fg);border-radius:16px;padding:7px 12px;font-size:14px;font-weight:600;flex:none;cursor:pointer}
#rp .okc{color:#34c759;font-weight:600}
#rp .nbv{text-align:right;width:88px;flex:none}#rp .nbv b{font-size:14px}#rp .nbv i{display:block;height:5px;border-radius:3px;background:rgba(128,128,128,.3);margin-top:5px;overflow:hidden}#rp .nbv u{display:block;height:100%}#rp a.rpm{color:var(--acc);text-decoration:none;font-weight:600;white-space:nowrap}
#rp .rpf{margin:0 0 6px}#rp .rpf input{display:block;width:100%;box-sizing:border-box}
#rp .rpfc{display:flex;gap:8px;margin:10px 2px 12px;flex-wrap:wrap}#rp .rpfc button{border:0;background:var(--sgb);color:var(--fg);border-radius:16px;padding:7px 14px;font-size:14px;font-weight:600;cursor:pointer}#rp .rpfc button.on{background:var(--acc);color:#fff}
</style></head><body class="boot"><div id="splash" aria-hidden="true">MC<b>7580</b></div>
<div id="lgn" role="dialog" aria-label="Inloggen"><div class="bn">MC<b>7580</b></div><p>Deze node is vergrendeld</p><input type="password" id="lgp" placeholder="Wachtwoord" autocomplete="current-password" maxlength="32"><div class="er" id="lge" aria-live="polite"></div><button type="button" id="lgb">Ontgrendelen</button><button type="button" id="lgr" hidden>Wachtwoord resetten</button></div>
<header>
<div class="top">
<span id="brand" aria-hidden="true">MC<b>7580</b></span>
<button type="button" id="bk" aria-label="Groepenlijst"><svg class="bk1" width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg><svg class="bkx" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button>
<button type="button" class="sec" id="lkb" aria-label="Vergrendelen"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="5" y="11" width="14" height="9" rx="2.5"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/></svg></button>
<span id="seg"><span class="chip" id="chCh">groep</span>
<button type="button" class="chip" id="chDm" hidden>Berichten</button>
<button type="button" class="chip" id="chRg">regio ▾</button></span>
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
<div id="rb"><i></i><span></span><button type="button" aria-label="Reactie annuleren">✕</button></div>
<div id="ac" hidden></div>
<button type="button" class="sec" id="atb" title="Noem iemand">@</button>
<textarea id="txt" rows="1" placeholder="Bericht naar de groep..." enterkeyhint="send" autocapitalize="sentences" required></textarea>
<button type="submit" id="go" aria-label="Stuur"><svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M12 19V5M5 12l7-7 7 7"/></svg></button>
</form>
<div id="con" class="k-cli"><div id="conh"><button type="button" id="conx" aria-label="Terug"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg></button><span class="ctab" id="cstt">CLI</span><span class="crt"><span class="cact"><button type="button" id="conp">Pauze</button><button type="button" id="conc">Wis</button></span></span></div><pre id="log"></pre><input id="lgf" type="search" autocapitalize="off" autocorrect="off" spellcheck="false" placeholder="filter, bv. advert"><div id="rxl"></div><div id="stl"></div><div id="out"><div id="ol"></div><div class="pr"><b>&gt;</b><input id="cmd" type="text" autocapitalize="off" autocorrect="off" spellcheck="false" autocomplete="off" enterkeyhint="send" aria-label="opdracht"></div></div></div>
<div id="ov"><div id="ovh"><button type="button" id="ovx" aria-label="Sluiten"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><span id="ovt"></span><button type="button" id="ovi" aria-label="Uitleg" hidden><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M12 11v5"/><circle cx="12" cy="8" r=".6" fill="currentColor"/></svg></button></div><div id="ovc"></div></div>
<div id="cfgbox" hidden>
<form id="cfg">
<div id="rptabs" hidden><button type="button" class="on">Node</button><button type="button">Repeaters</button></div><div id="rp" hidden></div>
<div class="prof"><div class="pbd"><input name="name" id="f_name" maxlength="20" placeholder="Naam" aria-label="Naam" autocomplete="off"><button type="button" id="pid"><span id="pidt">Node-ID</span><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true" style="flex:none;margin-left:auto"><circle cx="8" cy="15" r="4"/><path d="M11 12l9-9M16 7l3 3M14 9l2 2"/></svg><span class="ch" style="margin-left:0">›</span></button></div></div>
<div class="cs" data-k="radio"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 18l0 -3"/><path d="M10 18l0 -6"/><path d="M14 18l0 -9"/><path d="M18 18l0 -12"/></svg><span>Radio</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp">
<label class="fl"><span>Frequentie (MHz)</span><input name="freq" id="f_freq" inputmode="decimal"></label>
<label class="fl"><span>Bandbreedte (kHz)</span><input name="bw" id="f_bw" inputmode="decimal"></label>
<label class="fl"><span>SF</span><input name="sf" id="f_sf" inputmode="numeric"></label>
<label class="fl"><span>CR</span><input name="cr" id="f_cr" inputmode="numeric"></label>
<label class="fl xi"><span>Zendvermogen (dBm)</span><input id="f_tx" inputmode="numeric" autocomplete="off"></label>
<div class="fl swrow xi"><span class="t">Kanaal controleren (CAD)</span><label class="sw"><input type="checkbox" id="f_cad"><span class="sl"></span></label></div>
</div>
<p class="cfh">Pas dit alleen aan als je netwerk een andere radio-instelling gebruikt. Alle nodes in een netwerk moeten dezelfde frequentie, bandbreedte, SF en CR hebben.</p>
<p class="cfh xi" id="xHr">Zendvermogen: een hoger vermogen verbruikt meer en is niet overal toegestaan (-9 tot 22). CAD wacht met zenden tot het kanaal vrij is.</p>
</div></div>
<div class="cs" data-k="berichten"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M3 20l1.3 -3.9a9 8 0 1 1 3.4 2.9l-4.7 1"/></svg><span>Berichten</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t">Auto herhalen</span><label class="sw"><input type="checkbox" id="f_ar"><span class="sl"></span></label></div>
<label class="fl xi"><span>Pad-hashgrootte</span><select id="f_ph"><option value="1">1 byte · 64 hops</option><option value="2">2 bytes · 32 hops</option><option value="3">3 bytes · 21 hops</option></select></label></div>
<p class="cfh">Auto herhalen stuurt je bericht opnieuw (na 5 seconden, maximaal 3 keer) als geen repeater het herhaalt.</p>
<p class="cfh xi">Pad-hashgrootte: hoeveel bytes van elke repeater in je bericht worden bijgehouden. 2 bytes is de standaard van nieuwere netwerken: minder verwarring tussen repeaters en maximaal 32 hops. Kies alleen 1 byte als repeaters bij jou in de buurt nog oud zijn.</p>
</div></div>
<div class="cs" data-k="meldingen"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M10 5a2 2 0 1 1 4 0a7 7 0 0 1 4 6v3a4 4 0 0 0 2 3h-16a4 4 0 0 0 2 -3v-3a7 7 0 0 1 4 -6"/><path d="M9 17v1a3 3 0 0 0 6 0v-1"/></svg><span>Meldingen</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t">Browsermeldingen</span><label class="sw"><input type="checkbox" id="f_ntf"><span class="sl"></span></label></div></div>
<p class="cfh" id="ntfH"></p>
<div class="grp" style="margin-top:14px"><div class="fl swrow"><span class="t">Push naar je telefoon</span><label class="sw"><input type="checkbox" id="f_push"><span class="sl"></span></label></div>
<label class="fl pf"><span>Server</span><input id="f_ps" type="text" inputmode="url" maxlength="60" placeholder="adres van de server" autocapitalize="off" autocorrect="off" autocomplete="off" spellcheck="false"></label>
<label class="fl pf"><span>Topic</span><input id="f_pt" type="text" maxlength="36" placeholder="eigen topicnaam" autocapitalize="off" autocorrect="off" autocomplete="off" spellcheck="false"></label>
<div class="fl pf"><span>Test</span><button type="button" id="pushTb">Stuur testmelding</button></div></div>
<p class="cfh" id="pushH"></p>
</div></div>
<div class="cs" data-k="weergave"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 21a9 9 0 0 1 0 -18c4.97 0 9 3.582 9 8c0 1.06 -.474 2.078 -1.318 2.828c-.844 .75 -1.989 1.172 -3.182 1.172h-2.5a2 2 0 0 0 -1 3.75a1.3 1.3 0 0 1 -1 2.25"/><path d="M8.5 10.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/><path d="M12.5 7.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/><path d="M16.5 10.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/></svg><span>Weergave</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t">Donkere modus</span><label class="sw"><input type="checkbox" id="f_dark"><span class="sl"></span></label></div></div>
<p class="cfh">Het uiterlijk verandert pas na Opslaan en herstarten.</p>
</div></div>
<div class="cs" data-k="wifi"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 18l.01 0"/><path d="M9.172 15.172a4 4 0 0 1 5.656 0"/><path d="M6.343 12.343a8 8 0 0 1 11.314 0"/><path d="M3.515 9.515c4.686 -4.687 12.284 -4.687 16.97 0"/></svg><span>Wifi</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp">
<label class="fl"><span>Netwerk</span><select id="f_net"></select></label>
<label class="fl"><span>Of typ de naam</span><input name="ssid" id="f_ssid" autocapitalize="off"></label>
<label class="fl"><span>Wachtwoord</span><input name="pass" id="f_pass" type="password" autocomplete="new-password" placeholder="leeg = ongewijzigd"></label>
</div>
<p class="cfh">Kies je netwerk in de lijst, of typ de naam als het niet verschijnt. Laat het wachtwoord leeg om het huidige te houden.</p>
</div></div>
<div class="cs" data-k="beveiliging"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5 13a2 2 0 0 1 2 -2h10a2 2 0 0 1 2 2v6a2 2 0 0 1 -2 2h-10a2 2 0 0 1 -2 -2l0 -6"/><path d="M11 16a1 1 0 1 0 2 0a1 1 0 0 0 -2 0"/><path d="M8 11v-4a4 4 0 1 1 8 0v4"/></svg><span>Beveiliging</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp">
<div class="fl swrow"><span class="t">Inlogwachtwoord</span><label class="sw"><input type="checkbox" id="f_li"><span class="sl"></span></label></div>
<div id="lip" class="xlp xlk" hidden></div>
<div class="fl swrow xi"><span class="t">Cross-site bescherming</span><label class="sw"><input type="checkbox" id="f_xs"><span class="sl"></span></label></div>
<div class="fl swrow xi"><span class="t">Instellingen vergrendelen</span><label class="sw"><input type="checkbox" id="f_lk"><span class="sl"></span></label></div>
<div id="lkp" class="xlp xlk xi" hidden></div>
</div>
<p class="cfh" id="xHs">Het inlogwachtwoord houdt de pagina dicht voor wie het niet kent. Wachtwoorden gaan onversleuteld over je wifi.</p>
<p class="cfh xi">Cross-site bescherming controleert ook het lezen van berichten; staat het aan, dan werkt de pagina niet meer via een naam met een punt, open de node dan via het IP-adres of mc7580.local. Het slot voor de instellingen vergrendelt alleen de instellingen.</p>
</div></div>
<div class="cs" data-k="expert"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M14 6m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 6l8 0"/><path d="M16 6l4 0"/><path d="M8 12m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 12l2 0"/><path d="M10 12l10 0"/><path d="M17 18m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 18l11 0"/><path d="M19 18l1 0"/></svg><span>Expert</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t">Expert instellingen</span><label class="sw"><input type="checkbox" id="f_xp"><span class="sl"></span></label></div>
<div class="fl swrow"><span class="t">Repeaterbeheer</span><label class="sw"><input type="checkbox" id="f_rpt"><span class="sl"></span></label></div></div>
<p class="cfh">Toont extra instellingen in de groepen hierboven (zendvermogen, CAD, pad-hashgrootte, beveiliging) en het gereedschap onder de groepen, voor wie weet wat hij doet.</p>
<p class="cfh">Repeaterbeheer toont het tabblad Repeaters bovenaan, waar je repeaters kunt bekijken en beheren.</p>
</div></div>
<button type="submit" class="pbtn">Opslaan en herstarten</button>
<div class="gl xi">Gereedschap</div>
<div class="xbt xi"><button type="button" data-t="cli">CLI</button><button type="button" data-t="rx">RX-log</button><button type="button" data-t="log">Log</button><button type="button" data-t="st">Stats</button><button type="button" id="x_up">Update</button></div>
<p class="cfh xi">De console laat zien wat de node doet en neemt opdrachten aan (typ <b>help</b>). Stats laat zien welke repeaters je hoort en welke je berichten herhalen. Met Update installeer je nieuwe firmware.</p>
<div id="infobox"><p><small id="info"></small></p>
<p><small id="sys" style="line-height:1.6"></small></p></div>
<div id="brandv"><div class="bn">MC<b>7580</b></div><small id="bver"></small></div>
</form>
</div>
<script>
const $=id=>document.getElementById(id);
const _fx=window.fetch.bind(window);
let liOn=false;
/* login: a 401 from the node (login is on and this phone has no cookie yet) shows the password screen */
window.fetch=async function(){const r=await _fx.apply(null,arguments);if(r.status===401)lgnShow();return r};
function lgnShow(){if(document.body.classList.contains('lgnon'))return;document.body.classList.add('lgnon');document.body.classList.remove('boot');setTimeout(()=>{try{$('lgp').focus()}catch(e){}},50)}
async function lgnGo(){
 const v=$('lgp').value.trim(),e=$('lge');e.textContent='';
 if(!v){e.textContent='Vul het wachtwoord in.';return}
 try{const r=await _fx('/api/login',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'pw='+encodeURIComponent(v)});
  if(r.ok){location.reload();return}
  e.textContent=r.status===403?'Onjuist wachtwoord.':r.status===429?'Even wachten, dan opnieuw proberen.':'Inloggen lukt niet.';
 }catch(x){e.textContent='Geen verbinding met de node.'}
}
$('lgb').onclick=lgnGo;
let lgrT=0;
$('lgr').onclick=async()=>{
 const b=$('lgr');
 if(!lgrT){b.textContent='Zeker weten? Tik nogmaals';lgrT=setTimeout(()=>{lgrT=0;b.textContent='Wachtwoord resetten'},4000);return}
 clearTimeout(lgrT);lgrT=0;
 try{const r=await _fx('/api/lreset',{method:'POST'});if(r.ok){location.reload();return}$('lge').textContent='Resetten kan alleen kort na het opstarten van de node.'}catch(e){$('lge').textContent='Geen verbinding met de node.'}
 b.textContent='Wachtwoord resetten';
};
$('lgp').onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();lgnGo()}};
$('lkb').onclick=async()=>{try{await _fx('/api/logout',{method:'POST'})}catch(e){}location.reload()};
(async()=>{try{const a=await (await _fx('/api/auth')).json();liOn=!!a.li;if(a.li&&!a.ok){lgnShow();$('lgr').hidden=!a.rs}if(typeof chips==='function')chips()}catch(e){}})();
const txt=$('txt'),ac=$('ac'),L=$('list');
let LIM=137;   // longest message in bytes: the node adds the sender name and ': ' to it
function chk(){const n=new TextEncoder().encode(txt.value).length;$('snd').classList.toggle('ht',txt.value.trim().length>0);txt.classList.toggle('w',n>=LIM-17&&n<LIM);txt.classList.toggle('f',n===LIM);txt.classList.toggle('o',n>LIM);$('go').disabled=n>LIM}
function grow(){chk();if(typeof rbSync==='function')rbSync();txt.style.height='auto';txt.style.height=Math.min(txt.scrollHeight,132)+'px';if(typeof stick!=='undefined'&&stick&&typeof bottom==='function')bottom()}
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
function statText(s,n,r,f){   // ✓ sent, ✓✓ a repeater passed it on; the text comes only when it took more than one go (sent again r times)
 const x=r>0?' '+r+'× herhaald':'';
 if(s>=2)return '✓✓'+x;
 if(f)return '✗ geen herhaling gehoord na '+r+'× opnieuw sturen';
 return s==1?'✓'+x:'wacht op zender';
}
function statDm(el,s,r,f){
 el.className='ms'+(s>=2?' ok':f?' bad':'');
 el.textContent='';
 if(s>=2){el.textContent='✓✓'+(r>0?' · na '+r+'× opnieuw':'');el.title='bezorgd';return}   // two ticks say it: delivered
 if(f){
  el.appendChild(document.createTextNode('✗ niet bezorgd · '));
  const b=document.createElement('button');b.type='button';b.className='rtry';b.textContent='Opnieuw proberen';
  b.onclick=e=>{e.stopPropagation();dmRetry(el,b)};el.appendChild(b);return;
 }
 const i=document.createElement('span');i.className='spin';i.textContent='↻';el.appendChild(i);
 el.appendChild(document.createTextNode(' ✓'+(r>0?' · poging '+(r+1)+'/3':'')));el.title='verstuurd';
}
function stat(el,s,n,r,f){
 if(isDm()){statDm(el,s,r,f);return}
 el.className='ms'+(s>=2?' ok':f?' bad':'');
 el.textContent='';
 if(s<2&&!f){const i=document.createElement('span');i.className='spin';i.textContent='↻';el.appendChild(i);el.appendChild(document.createTextNode(' '))}
 el.appendChild(document.createTextNode(s==0&&!f?'':statText(s,n,r,f)));   // no 'wacht op zender' in the bubble: it flashed by for a moment (the spinner says enough; the details screen still shows it)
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
const QRE=/^((?:@\[[^\]]+\]\s*)*)<(?:Re: ?)?([^<>\n]{1,24})>\s?/;   // optional @[name] mentions, then <Re: quote> (older messages: <quote>)
const QRE2=/^<(?:Re: ?)?([^<>\n]{1,24})>\s?/;   // older order: <quote> first
function qsplit(t){   // -> {m: leading @[names], q: quote, rest: the text after the quote} or null
 let m=QRE.exec(t);if(m)return{m:m[1],q:m[2],rest:t.slice(m[0].length)};
 m=QRE2.exec(t);if(m)return{m:'',q:m[1],rest:t.slice(m[0].length)};
 return null;
}
let rbWho='';
function rbSync(){
 const rb=document.getElementById('rb'),m=qsplit(txt.value);
 rb.classList.toggle('on',!!m&&!!rbWho);
 if(m&&rbWho)rb.querySelector('span').innerHTML='<b>Reactie op '+esc(rbWho)+'</b> · &lt;'+esc(m.q)+'&gt;';
}
function add(m){
 const g=gen;
 const row=document.createElement('div');row.className='row'+(m.k==1?' mine':m.k==2?' sys':'');
 const d=document.createElement('div');
 d.className='msg'+(m.k==1?' mine':m.k==2?' sys':'');
 if(m.k==2){d.textContent=m.x;row.appendChild(d);L.appendChild(row);prevWho=null;prevRow=null;return row}
 if(m.i&&!isDm())d.onclick=e=>{if(e.target.closest('a'))return;if(g===gen&&!String(getSelection()))showMsg(m.i)};   // older rows (before a node restart) have no details any more
 const i=m.x.indexOf(': ');
 let who='',txtp=m.x;
 if(i>0&&i<40){who=m.x.slice(0,i);txtp=m.x.slice(i+2);if(m.k==0)noteName(who)}
 row.style.setProperty('--h',hue(who||'?'));
 if(m.k==0&&who){row.dataset.who=who;row.dataset.q=txtp}
 if(m.i&&!isDm())row.dataset.mid=m.i;   // right-click menu: details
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
  if(!same&&!isDm()){   // in a private conversation the name is in the top bar
   const hd=document.createElement('div');hd.className='head';
   if(who){const w=document.createElement('span');w.className='who';w.textContent=who;hd.appendChild(w);const g=locLink(who);if(g)hd.appendChild(g)}
   d.appendChild(hd);
  }
 }
 const body=document.createElement('div');body.className='txt';
 const rawTxt=txtp;
 const qm=qsplit(txtp);   // a reply is: @[name] <first characters of the message you answer> your text
 if(qm){const q=document.createElement('div');q.className='qt';q.textContent=qm.q+'…';d.appendChild(q);txtp=qm.m+qm.rest}
 if(fill(body,txtp)&&m.k==0)d.classList.add('tome');
 d.appendChild(body);
 const meta=document.createElement('div');meta.className='mt';
 const tm=document.createElement('span');tm.className='tm';tm.textContent=hmT(m.t)+(m.k==0?(m.t>=1600000000?' · ':'')+hops:'');meta.appendChild(tm);
 if(m.k==1&&m.i){const sp=document.createElement('span');sp.dataset.x=rawTxt;sp.dataset.i=m.i;stat(sp,m.s,m.n,m.r,m.f);meta.appendChild(sp);els[m.i]=sp}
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
function readTick(force){   // the newest message that is fully in view counts as read (force: also when leaving, see readFlush)
 if(!shownCh||needNew||(!force&&(document.hidden||(ddType&&!wide()))))return;
 const lb=L.getBoundingClientRect().bottom;
 for(let r=L.lastElementChild;r;r=r.previousElementSibling){
  if(!r.dataset.t)continue;
  if(r.getBoundingClientRect().bottom<=lb+2){const t=+r.dataset.t;if(t>(rm[shownCh]||0)){rm[shownCh]=t;rmSave()}return}
 }
}
function readFlush(){readTick(true);clearTimeout(rmT);try{localStorage.setItem('dwst_rm',JSON.stringify(rm))}catch(e){}}   // leaving the group or the page: note what you saw at once
document.addEventListener('visibilitychange',()=>{if(document.hidden)readFlush();else renewMark()});
addEventListener('pagehide',readFlush);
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
function renewMark(){   // back from the lists or the app: the NIEUW line moves to the first message you have not seen yet (or goes away)
 if(!shownCh||needNew||(ddType&&!wide()))return;
 const d=L.scrollHeight-L.scrollTop;
 markNew();L.scrollTop=L.scrollHeight-d;nwUpdate();
}
function readAll(){   // you wrote something: everything that is here counts as read
 if(!shownCh)return;
 for(let r=L.lastElementChild;r;r=r.previousElementSibling)if(r.dataset.t){const t=+r.dataset.t;if(t>(rm[shownCh]||0)){rm[shownCh]=t;rmSave()}break}
 clearNew();
}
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
   {const g=locLink(fr.dataset.who);if(g)hd.appendChild(g)}
   d.insertBefore(hd,d.firstChild);
  }
 }
 L.insertBefore(newRow,fr);
}
/* the list shows ONE channel; the node keeps the messages of the favourite channels too */
let shownCh=null;
function resetView(){
 clearNew();needNew=true;   // what you saw is saved by showChannel, before the name changes
 L.innerHTML='';last=0;first=true;stick=true;prevWho=null;prevRow=null;prevDay='';
 for(const k in els)delete els[k];
 for(const k in archRows)delete archRows[k];
 gen++;
}
function showChannel(ch){
 if(shownCh===ch)return;
 const had=shownCh!==null;
 if(had)readFlush();   // the last message you saw counts for the channel you leave, not for the one you open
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
  if(!first&&!isDm()&&!ntAway()&&ntOn()&&!ntMuted(want)&&j.msgs.some(m=>m.k==0&&m.x.indexOf('@['+me+']')>=0))ntBeep();   // a mention of you always gives the tone, also while you are looking at this group
  (j.upd||[]).forEach(u=>{const e=els[u.i];if(e)stat(e,u.s,u.n,u.r,u.f)});
  prune();
  if(j.msgs.length&&(wide()||!ddType))refreshSeen();   // what you can see counts as read, right away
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
 $('vu').title='Drukte laatste minuut: '+(ld/10).toFixed(1)+'% (airtime van al het ontvangen verkeer, alle groepen)';
}
function dur(sec){
 const d=Math.floor(sec/86400),h=Math.floor(sec%86400/3600),m=Math.floor(sec%3600/60);
 return (d?d+'d ':'')+(d||h?h+'u ':'')+m+'m';
}
/* version, build time, uptime and memory use: bottom of the settings */
function sysInfo(s){
 const b=s.gb?new Date(s.gb*1000):null;
 const bt=b?String(b.getDate()).padStart(2,'0')+'-'+String(b.getMonth()+1).padStart(2,'0')+'-'+b.getFullYear()+' '+String(b.getHours()).padStart(2,'0')+':'+String(b.getMinutes()).padStart(2,'0'):'onbekend';
 const used=s.ht?Math.round((s.ht-s.hf)*100/s.ht):0,peak=s.ht&&s.hm?Math.round((s.ht-s.hm)*100/s.ht):0;   // peak: the node keeps the lowest free memory since the start, so opening the page does not hide it
 $('bver').textContent=s.gv?'versie '+String(s.gv).replace(/^MC7580 v/,''):'';
 $('sys').innerHTML='Commit <b>'+esc(s.gc||'onbekend')+'</b> · gebouwd '+bt+'<br>Uptime '+dur(s.up)+' · RAM geheugen '+used+'%'+(peak?' ('+Math.max(peak,used)+'%)':'')+'<br>CPU '+Math.round(s.c1/10)+'% (1 min) · '+Math.round(s.c5/10)+'% (5 min) · '+Math.round(s.c15/10)+'% (15 min)<br>Per kern: '+Math.round(s.k0/10)+'% · '+Math.round(s.k1/10)+'%<br>Flash: firmware '+Math.round(s.fw/10)+'% · opslag '+(s.fs/10).toFixed(1).replace('.',',')+'% ('+s.fsk+' KB)<br>IP-adres '+esc(s.ip||'');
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
  if(s.lk)$('sys').innerHTML+='<br>🔒 Vergrendeld: berichten versturen en wisselen tussen bekende groepen';
  lkOn=!!s.lk;
  privCh=new Set(s.pk||[]);
  const hold=swHold&&Date.now()<swHold.until&&s.channel!==swHold.n;   // we already show the new channel; the node is still switching
  if(swHold&&s.channel===swHold.n)swHold=null;
  cur.rg=s.scope;if(!hold)cur.ch=s.channel;chips();
  if(!hold&&!dmView)showChannel(s.channel);
  if(favsLoaded&&!hold){addWatch('ch',s.channel);if(s.scope)addWatch('rg',s.scope)}
  if(s.up<lastUp){sendWatch();for(const k in els)delete els[k];for(const k in archRows)delete archRows[k];gen++;last=0;poll()}   // node restarted: it forgot the names to listen for, and its message numbers start over
  lastUp=s.up;
  if(ddType||Date.now()-seenT>30000)refreshSeen();
  if(ovMode!=='cfg'&&ovMode!=='adv'&&ovMode!=='idn'){   // not while you are editing the settings (or looking at the adverts that came from them)
   $('f_ar').checked=s.ar;
   $('f_ph').value=s.ph||2;
   if(s.tx!=null){$('f_tx').value=s.tx;$('f_cad').checked=!!s.cad;$('f_xs').checked=!!s.xs;lkS={lo:!!s.lo,lk:!!s.lk,li:!!s.li};if(liOn!==!!s.li){liOn=!!s.li;chips()}if($('lip').hidden)$('f_li').checked=!!s.li;lkDraw()}
   $('f_name').value=s.name;
   $('f_freq').value=s.freq;$('f_bw').value=s.bw;$('f_sf').value=s.sf;$('f_cr').value=s.cr;$('f_ssid').value=s.ssid;
   const sel=$('f_net');sel.innerHTML='<option value="">- kies -</option>';
   [...new Set(s.nets)].forEach(n=>{const o=document.createElement('option');o.value=o.textContent=n;sel.appendChild(o)});
  }
  $('pidt').textContent='Node-ID '+s.id;
  nameBytes=new TextEncoder().encode(s.name).length;setLim();
  $('banner').style.display=(s.ap&&!s.ssid)?'block':'none';
 }catch(e){}
}

/* full-screen sheet with a close cross; the phone's back gesture closes it too */
let ovOpen=false,ovHome=null,ovNode=null,ovBack='';   // ovBack: the list that was open when you went to the settings
$('pid').onclick=()=>openIdentity();
function openOv(title,node,mode,home){
 if(mode!=='ngrp'&&mode!=='dmnew'&&mode!=='cfg'&&mode!=='adv'&&mode!=='idn')closeDD();   // new group / new message / settings: the list stays open underneath, the cross goes straight back to it (no flash)
 $('ov').classList.toggle('cfgs',mode==='cfg'||mode==='idn'||mode==='dminfo'||mode==='msg');   // the identity screen looks like the settings
 if(ovHome&&ovNode&&ovNode!==node)ovHome.appendChild(ovNode);   // another sheet was open (settings): put it back first
 $('ovt').textContent=title;
 const c=$('ovc');c.innerHTML='';c.appendChild(node);
 ovMode=mode||'';ovHome=home||null;ovNode=home?node:null;rpX();
 const hs=c.querySelectorAll('.cfh');hs.forEach(h=>h.style.display='none');$('ovi').hidden=!hs.length;$('ovi').classList.remove('on');
 $('ov').style.display='flex';
 if(!ovOpen){history.pushState({ov:1},'');ovOpen=true}
}
function csFold(){   // settings closed: every group folds shut again, the password panels are emptied
 csO={};try{localStorage.removeItem('dwst_cs')}catch(e){}
 document.querySelectorAll('#cfg .cs').forEach(c=>{c.classList.remove('o');const b=c.querySelector('.csh');if(b)b.setAttribute('aria-expanded','false')});
 ['lip','lkp'].forEach(i=>{const e=$(i);if(e){e.hidden=true;e.textContent=''}});
 if($('f_li'))$('f_li').checked=!!lkS.li;
}
function hideOv(){
 if(ovMode==='cfg')csFold();
 $('ov').style.display='none';$('ov').style.removeProperty('--ox');$('ov').style.removeProperty('--oy');
 if(ovHome&&ovNode)ovHome.appendChild(ovNode);
 ovHome=ovNode=null;ovMode='';ovOpen=false;rpX();
 const b=ovBack;ovBack='';if(b&&!wide()&&!ddType)setTimeout(()=>{if(!ddType&&!ovOpen)openDD(b)},60);   // settings (or the menus behind it) close: back to where you came from
}
$('ovi').onclick=()=>{const hs=$('ovc').querySelectorAll('.cfh'),show=hs.length&&hs[0].style.display==='none';hs.forEach(h=>h.style.display=show?'':'none');$('ovi').classList.toggle('on',!!show)};
const cfgBack=()=>openOv('Instellingen',$('cfg'),'cfg',$('cfgbox'));   // the identity screen came from the settings: the cross goes back there
$('ovx').onclick=()=>{
  if(ovMode==='idn'){cfgBack();return}
  if(ovMode==='cfg'&&rpCur&&!$('rp').hidden){if($('rlC')){$('rlC').click();$('ovc').scrollTop=0;return}rpList();$('ovc').scrollTop=0;return}   // inside a repeater: the cross goes back to the list
  if(ovOpen)history.back();else hideOv()};
addEventListener('popstate',()=>{if(ovMode==='idn'){history.pushState({ov:1},'');cfgBack();return}hideOv()});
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


$('cog').onclick=()=>{advCount();rpApply();if(!ovOpen)ovBack=ddType||'';openOv('Instellingen',$('cfg'),'cfg',$('cfgbox'))};
$('f_ph').onchange=()=>{fetch('/api/hash',{method:'POST',body:new URLSearchParams({v:$('f_ph').value})}).catch(()=>{})};
$('f_ar').onchange=()=>{fetch('/api/retry',{method:'POST',body:new URLSearchParams({on:$('f_ar').checked?1:0})}).catch(()=>{})};

/* expert: extra settings and tools, hidden until the switch is on. The switch is kept in this browser only. */
const xpOn=()=>{try{return localStorage.getItem('dwst_xp')==='1'}catch(e){return false}};
function xpApply(){const on=xpOn();$('f_xp').checked=on;$('cfg').classList.toggle('xon',on)}
$('f_xp').onchange=()=>{try{localStorage.setItem('dwst_xp',$('f_xp').checked?'1':'0')}catch(e){}xpApply();rpApply()};
xpApply();
/* settings groups fold open and shut, one at a time (opening one closes the others); all shut by default, the choice is remembered */
let csO={};try{csO=JSON.parse(localStorage.getItem('dwst_cs')||'{}')}catch(e){}
const csAll=[...document.querySelectorAll('#cfg .cs')],csSh=(c,o)=>{c.classList.toggle('o',o);c.querySelector('.csh').setAttribute('aria-expanded',o)};
{let first=true;csAll.forEach(c=>{const o=!!csO[c.dataset.k]&&first;if(o)first=false;csSh(c,o)})}
csAll.forEach(c=>{
 c.querySelector('.csh').onclick=()=>{
  const o=!c.classList.contains('o');
  csAll.forEach(x=>{csSh(x,x===c&&o);csO[x.dataset.k]=x===c&&o?1:0});
  try{localStorage.setItem('dwst_cs',JSON.stringify(csO))}catch(e){}
  if(o)requestAnimationFrame(()=>c.scrollIntoView({block:'nearest',behavior:'smooth'}));
 };
});
document.querySelectorAll('#cfg .xbt [data-t]').forEach(b=>b.onclick=()=>conOpen(b.dataset.t));
$('x_up').onclick=()=>{location.href='/update'};
const xmsg=(t,er,sec)=>{const p=$(sec?'xHs':'xHr');p.textContent=t;p.style.color=er?'#ff453a':''},xmsgS=(t,er)=>xmsg(t,er,1);
async function xcmd(c){try{const r=await fetch('/api/cmd',{method:'POST',body:new URLSearchParams({c})});return (await r.text()).trim()}catch(e){return 'Geen verbinding met de node'}}
$('f_tx').onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();e.target.blur()}};
$('f_tx').onchange=async()=>{
 const v=$('f_tx').value.trim();
 if(!/^-?\d+$/.test(v)||+v<-9||+v>22){xmsg('Zendvermogen: een heel getal van -9 tot 22 dBm.',1);return}
 const t=await xcmd('set tx '+v);xmsg(t,!/bewaard/.test(t))
};
$('f_cad').onchange=async()=>{const t=await xcmd('set cad '+($('f_cad').checked?'on':'off'));xmsg(t,!/bewaard/.test(t))};
$('f_xs').onchange=async()=>{const t=await xcmd('set crosssite '+($('f_xs').checked?'on':'off'));xmsgS(t,!/bewaard/.test(t))};
/* lock: a switch; the panel under it shows what fits the state (off / locked / unlocked) */
let lkS={lo:false,lk:false,li:false},lkOpen=false,lkKey='';
function lkDraw(){
 const sw=$('f_lk'),p=$('lkp'),show=lkS.lo||lkOpen;
 sw.checked=show;
 const key=(lkS.lo?1:0)+''+(lkS.lk?1:0)+(show?1:0);
 p.hidden=!show;
 if(key===lkKey&&p.childNodes.length)return;   // nothing changed: keep what the person is typing
 lkKey=key;p.textContent='';
 if(!show)return;
 const inp=ph=>{const i=document.createElement('input');i.type='password';i.placeholder=ph;i.autocomplete='off';i.maxLength=32;i.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();i.blur()}};p.appendChild(i);return i};
 const btn=(t,fn,cls)=>{const b=document.createElement('button');b.type='button';b.className='xb'+(cls?' '+cls:'');b.textContent=t;b.onclick=fn;p.appendChild(b);return b};
 const txt=t=>{const d=document.createElement('div');d.className='xlt';d.textContent=t;p.appendChild(d)};
 const pwOk=v=>v.length>=3&&v.length<=32&&!/^(on|off|pw)$/i.test(v);
 const go=async(c)=>{const t=await xcmd(c);xmsgS(t,/onjuist|eerst|wachten|kies|moet|al /.test(t));await lkGet()};
 if(!lkS.lo){
  txt('Kies een wachtwoord. Daarmee kun je de instellingen later weer ontgrendelen.');
  const i=inp('Kies een wachtwoord (3 tot 32 tekens)');
  btn('Vergrendeling aanzetten',()=>{if(!pwOk(i.value.trim()))return xmsgS('Wachtwoord: 3 tot 32 tekens, niet on, off of pw.',1);lkOpen=false;go('settings.lock on '+i.value.trim())})
 }else if(lkS.lk){
  txt('Vergrendeld. Vul je wachtwoord in om de instellingen 10 minuten te ontgrendelen.');
  const i=inp('Wachtwoord');btn('Ontgrendelen (10 minuten)',()=>{if(i.value.trim())go('unlock '+i.value.trim())})
 }else{
  txt('Ontgrendeld: je kunt de instellingen nu wijzigen. Zet de schuif uit om de vergrendeling te verwijderen.');
  btn('Nu vergrendelen',()=>go('settings.lock on'));
  const i=inp('Nieuw wachtwoord');btn('Wachtwoord wijzigen',()=>{if(!pwOk(i.value.trim()))return xmsgS('Wachtwoord: 3 tot 32 tekens, niet on, off of pw.',1);go('settings.lock pw '+i.value.trim())})
 }
}
$('f_lk').onchange=async()=>{
 const sw=$('f_lk');
 if(sw.checked){lkOpen=true;lkDraw();return}
 if(!lkS.lo){lkOpen=false;lkDraw();return}
 if(lkS.lk){sw.checked=true;xmsgS('Ontgrendel eerst met je wachtwoord om de vergrendeling uit te zetten.',1);return}
 const t=await xcmd('settings.lock off');xmsgS(t,/onjuist|eerst|wachten|kies|moet|al /.test(t));await lkGet()
};
async function lkGet(){try{const s=await (await fetch('/api/state')).json();lkS={lo:!!s.lo,lk:!!s.lk,li:!!s.li};if(liOn!==!!s.li){liOn=!!s.li;chips()}}catch(e){}lkDraw()}
function liPanel(){
 const p=$('lip');p.textContent='';
 const t=document.createElement('div');t.className='xlt';t.textContent='Kies een wachtwoord voor deze pagina. Elke nieuwe telefoon moet het één keer invullen.';p.appendChild(t);
 const inp=ph=>{const i=document.createElement('input');i.type='password';i.placeholder=ph;i.autocomplete='new-password';i.maxLength=32;p.appendChild(i);return i};
 const a=inp('Kies een wachtwoord (3 tot 32 tekens)'),b=inp('Herhaal het wachtwoord');
 let busy=false;
 const go=async()=>{
  if(busy)return;
  const v=a.value.trim(),w=b.value.trim();
  if(v.length<3||v.length>32)return xmsgS('Wachtwoord: 3 tot 32 tekens.',1);
  if(v!==w)return xmsgS('De twee wachtwoorden zijn niet gelijk.',1);
  busy=true;
  try{const r=await fetch('/api/loginset',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'on=1&pw='+encodeURIComponent(v)+'&pw2='+encodeURIComponent(w)});xmsgS(await r.text(),!r.ok);if(r.ok){p.hidden=true;p.textContent='';await lkGet()}}catch(e){xmsgS('Geen verbinding met de node.',1)}
  busy=false;
 };
 const bt=document.createElement('button');bt.type='button';bt.className='xb';bt.textContent='Inlogwachtwoord aanzetten';bt.onclick=go;p.appendChild(bt);
 a.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();b.focus()}};
 b.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();b.blur()}};
 p.hidden=false;p.scrollIntoView({block:'nearest',behavior:'smooth'});   // no focus() here: on the iPhone the keyboard popping up by itself makes the page jump
}
$('f_li').onchange=async()=>{
 if($('f_li').checked){liPanel();return}
 $('lip').hidden=true;$('lip').textContent='';
 if(lkS.li){try{const r=await fetch('/api/loginset',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'on=0'});xmsgS(await r.text(),!r.ok)}catch(e){xmsgS('Geen verbinding met de node.',1)}await lkGet()}
};
lkDraw();
/* donkere modus: alleen in deze browser bewaard */
$("f_dark").checked=document.documentElement.dataset.theme==="dark";
$('f_net').onchange=e=>{if(e.target.value)$('f_ssid').value=e.target.value};


/* console: tap the info block 4 times -> live log (top half) and a command line (below) */
let conOn=false,logPos=0,logTm=0,logPause=false;
/* the log keeps all lines; the filter box only decides which lines are shown (nothing is lost when you filter) */
let logRaw='';
function logShow(){
 const el=$('log'),near=el.scrollHeight-el.scrollTop-el.clientHeight<40,f=$('lgf').value.trim().toLowerCase();
 el.textContent=f?logRaw.split('\n').filter(l=>l.toLowerCase().includes(f)).join('\n'):logRaw;
 if(near)el.scrollTop=el.scrollHeight;
}
function logAdd(t){logRaw+=t;if(logRaw.length>20000)logRaw=logRaw.slice(-20000);logShow()}
$('lgf').oninput=logShow;
async function logPoll(){
 clearTimeout(logTm);
 if(!conOn)return;
 if(!logPause){
  try{
   const r=await fetch('/api/log?after='+logPos,{cache:'no-store'});
   if(r.ok){
    const p=+r.headers.get('X-Pos'),t=await r.text();
    if(p<logPos)logAdd('--- node herstart ---\n');
    logPos=p;
    if(t)logAdd(t);
   }
   if(conTab==='rx')await rxPoll();
   if(conTab==='st')await stPoll();
  }catch(e){}
 }
 logTm=setTimeout(logPoll,1000);
}

/* Stats tab: which repeaters we hear and which repeat our messages; the node counts, the phone works out the percentages */
function stRow(name,pct,sub,col){
 const r=document.createElement('div');r.className='str';
 const a=document.createElement('div');a.className='sth';
 const n=document.createElement('span');n.textContent=name;
 const p=document.createElement('span');p.className='stp';p.textContent=pct+'%'+(sub?' · '+sub:'');
 a.appendChild(n);a.appendChild(p);
 const b=document.createElement('div');b.className='stb';
 const f=document.createElement('div');f.style.width=pct+'%';f.style.background=col;b.appendChild(f);
 r.appendChild(a);r.appendChild(b);return r;
}
function stSec(el,title,total,rows,col,none){
 const h=document.createElement('div');h.className='sts';h.textContent=title+(total?' ('+total+')':'');el.appendChild(h);
 const g=document.createElement('div');g.className='stg';
 if(!total){const e=document.createElement('div');e.className='ste';e.textContent=none;g.appendChild(e)}
 rows.sort((a,b)=>b.n-a.n).forEach(x=>g.appendChild(stRow(x.name,Math.round(100*x.n/total),x.sub,x.col||col)));
 el.appendChild(g);
}
function stMerge(l){   // other nodes use another hash size: the same repeater arrives as 06, 0607 and 060712. Same key = one row
 const m={};
 l.forEach(x=>{
  const k=x.k?'k'+x.k:x.a?'h'+x.h:x.n?'n'+x.n:'h'+x.h,o=m[k];
  if(!o){m[k]=Object.assign({},x);return}
  if(x.r>o.r)o.s=x.s;
  o.r+=x.r;o.e+=x.e;
 });
 return Object.keys(m).map(k=>m[k]);
}
async function stPoll(){
 const r=await fetch('/api/hops',{cache:'no-store'});
 if(!r.ok)return;
 const j=await r.json(),el=$('stl'),keep=el.scrollTop;j.h=stMerge(j.h);
 const nm=x=>x.n?x.n+(x.a?' (of andere)':''):'Onbekend ('+x.h+')';
 let E=0,R=j.d;j.h.forEach(x=>{E+=x.e;R+=x.r});
 el.innerHTML='';
 stSec(el,'Herhaalt mijn berichten',E,j.h.filter(x=>x.e).map(x=>({name:nm(x),n:x.e})),'#534AB7','Nog geen herhalingen gehoord. Stuur een bericht.');
 const rows=j.h.filter(x=>x.r).map(x=>({name:nm(x),n:x.r,sub:'SNR '+(x.s/4).toFixed(1).replace(/\.0$/,'')}));
 if(j.d)rows.push({name:'Direct (geen repeater)',n:j.d,col:'#878787'});
 stSec(el,'Ik hoor via',R,rows,'#0F6E56','Nog niets gehoord.');
 const n=document.createElement('div');n.className='stn';n.textContent='Geteld sinds de laatste herstart. Een naam staat er alleen als je het advert van die repeater hoorde.';el.appendChild(n);
 el.scrollTop=keep;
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
 if(p.y==5||p.y==6)d+=row('Groepshash',hx(p.a));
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
 $('con').className='k-'+t;$('cstt').textContent={cli:'CLI',log:'Log',rx:'RX-log',st:'Ontvangst statistieken'}[t]||'';
 if(t==='rx')rxPoll().catch(()=>{});
 if(t==='st')stPoll().catch(()=>{});
}
let conBack=false;   // opened from the settings: the cross goes back there
function conOpen(t){
 const fromCfg=$('ov').style.display==='flex';if(wide()||!fromCfg)closeDD();   // from the settings on a phone the list stays open underneath: closing the settings later then shows no flash of the chat
 conTabSet(t||"cli");conBack=fromCfg;
 if(wide()){   // laptop: the console takes the place of the settings window instead of opening on top of it
  const o=$('ov'),c=$('con');
  if(o.style.display==='flex'){c.style.setProperty('--ox',o.style.getPropertyValue('--ox')||'0px');c.style.setProperty('--oy',o.style.getPropertyValue('--oy')||'0px');hideOv()}
 }
 $('con').style.display='flex';conOn=true;logPause=false;$('conp').textContent='Pauze';
 logPoll();
}
function conClose(){
 conOn=false;clearTimeout(logTm);$('con').style.display='none';$('con').style.removeProperty('--ox');$('con').style.removeProperty('--oy');$('con').style.removeProperty('--cw');$('con').style.removeProperty('--chh');$('cmd').blur();
 if(conBack&&$('ov').style.display!=='flex')$('cog').onclick();   // back to the settings it was opened from (on a laptop they were hidden)
 conBack=false;
}
$('conx').onclick=conClose;
$('conc').onclick=()=>{if(conTab==='st'){fetch('/api/hops',{method:'POST'}).then(()=>stPoll()).catch(()=>{});return}if(conTab==='rx')$('rxl').innerHTML='';else if(conTab==='cli')$('ol').innerHTML='';else{logRaw='';logShow()}};
$('conp').onclick=()=>{logPause=!logPause;$('conp').textContent=logPause?'Verder':'Pauze'};
function cliAdd(k,t){
 const o=$('out'),l=$('ol'),d=document.createElement('div');
 d.className='cl '+k;d.textContent=t.replace(/\s+$/,'');l.appendChild(d);
 while(l.children.length>60)l.removeChild(l.firstChild);
 o.scrollTop=o.scrollHeight;
}
cliAdd('re','Typ help voor de opdrachten. Met update open je de firmware-update.');
$('cmd').addEventListener('keydown',async e=>{
 if(e.key!=='Enter')return;
 e.preventDefault();
 const c=$('cmd').value.trim();$('cmd').value='';
 if(!c)return;
 if(c.toLowerCase()==='clear'){$('ol').innerHTML='';return}
 if(c.toLowerCase()==='update'){location.href='/update';return}
 cliAdd('me',c);
 try{
  const r=await fetch('/api/cmd',{method:'POST',body:new URLSearchParams({c})});
  cliAdd('re',await r.text());
 }catch(err){cliAdd('er','geen verbinding met de node')}
});
$('out').addEventListener('click',()=>{if(!getSelection().toString())$('cmd').focus()});

/* identity: back up / restore the private key (same 128-hex format as the MeshCore apps' prv.key) */
function openIdentity(){
 const box=document.createElement('div');box.id='idb';
 const mk=(t,c,x)=>{const e=document.createElement(t);if(c)e.className=c;if(x!=null)e.textContent=x;return e};
 const btn=(t,fn)=>{const b=mk('button','fl',t);b.type='button';b.onclick=fn;return b};
 box.appendChild(mk('p','idh','Je private sleutel is je identiteit. Wie hem heeft, kan onder jouw naam berichten sturen. Deel hem nooit en bewaar hem veilig.'));
 box.appendChild(mk('div','gl','Sleutel bewaren'));
 const g1=mk('div','grp');
 const out=mk('textarea');out.readOnly=true;out.rows=4;out.style.display='none';
 const msg=mk('p','idh');
 const pubi=mk('div','idp');pubi.style.display='none';
 const show=btn('Toon private sleutel');
 const cp=btn('Kopieer');cp.style.display='none';
 const dl=btn('Bewaar als prv.key');dl.style.display='none';
 show.onclick=async()=>{
  try{
   const r=await fetch('/api/id/export',{method:'POST'});if(!r.ok)throw 0;
   const j=await r.json();
   out.value=j.prv;out.style.display='block';cp.style.display=dl.style.display='';show.style.display='none';
   pubi.textContent='Publieke sleutel: '+j.pub;pubi.style.display='block';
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
 [show,out,cp,dl,pubi].forEach(e=>g1.appendChild(e));
 box.appendChild(g1);box.appendChild(msg);

 box.appendChild(mk('div','gl','Sleutel terugzetten'));
 const g2=mk('div','grp');
 const inp=mk('textarea');inp.rows=5;inp.placeholder='plak hier je private sleutel (128 tekens)';inp.autocapitalize='off';inp.spellcheck=false;
 g2.appendChild(inp);box.appendChild(g2);
 const imp=mk('button','pbtn','Terugzetten en herstarten');imp.type='button';
 const msg2=mk('p','idh');
 let armed=0;
 imp.onclick=async()=>{
  const k=inp.value.replace(/\s+/g,'');
  if(!/^[0-9a-fA-F]{128}$/.test(k)){msg2.textContent='Dat is geen private sleutel: 128 hex-tekens (0-9, a-f) verwacht.';return}
  if(Date.now()-armed>6000){armed=Date.now();imp.textContent='Zeker weten? Tik nogmaals';msg2.textContent='Je huidige identiteit wordt vervangen en gaat verloren als je hem niet hebt bewaard. De bewaarde berichten verdwijnen.';return}
  imp.disabled=true;
  try{
   const r=await fetch('/api/id/import',{method:'POST',body:new URLSearchParams({k})});
   if(!r.ok){msg2.textContent=await r.text();imp.disabled=false;imp.textContent='Terugzetten en herstarten';armed=0;return}
   rsScreen();
  }catch(e){msg2.textContent='Mislukt, probeer opnieuw.';imp.disabled=false}
 };
 box.appendChild(imp);box.appendChild(msg2);
 openOv('Identiteit',box,'idn');
}

/* message details: receive path through the repeaters */
function kv(box,k,v){
 let g=box.lastElementChild;if(!g||!g.classList.contains('kvg')){g=document.createElement('div');g.className='kvg';box.appendChild(g)}   // consecutive rows share one card
 const d=document.createElement('div');d.className='kv';
 const b=document.createElement('b');b.textContent=k;d.appendChild(b);const w=document.createElement('span');w.textContent=v;d.appendChild(w);g.appendChild(d);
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
function hvList(box,E,mk){   // 'Gehoord via': every repeater a copy came through, nearest first; a tap opens the path (mk gives its steps)
 head(box,'Gehoord via ('+E.length+')');
 const hs=E.map(e=>({e,hp:e.p.length,l:e.p[e.p.length-1]})).sort((x,y)=>x.hp-y.hp||y.e.snr-x.e.snr),g=document.createElement('div');g.className='hvg';
 hs.forEach(x=>{
  const r=document.createElement('div');r.className='hvr';r.tabIndex=0;r.setAttribute('role','button');
  const t=document.createElement('div');t.className='hvt';
  const nm=document.createElement('span');nm.className='nm';nm.textContent=x.l?(x.l.n?x.l.n+(x.l.a?' (mogelijk)':''):'Onbekende repeater '+x.l.h):'Direct (geen repeater)';
  const sp=document.createElement('span');sp.className='hvs';sp.textContent=(x.hp==0?'direct':x.hp==1?'1 sprong':x.hp+' sprongen')+' · SNR '+String(x.e.snr).replace('.',',');
  t.appendChild(nm);t.appendChild(sp);r.appendChild(t);
  const bar=document.createElement('div');bar.className='hvb';const f=document.createElement('div');
  f.style.width=Math.max(6,Math.min(100,(x.e.snr+10)*4))+'%';f.style.background=x.e.snr>=5?'#0F6E56':x.e.snr>=0?'#BA7517':'#E24B4A';bar.appendChild(f);r.appendChild(bar);
  const pb=pathBox(mk(x.e));pb.hidden=true;r.appendChild(pb);
  const tg=()=>{pb.hidden=!pb.hidden};r.onclick=tg;r.onkeydown=ev=>{if(ev.key==='Enter'||ev.key===' '){ev.preventDefault();tg()}};
  g.appendChild(r);
 });
 box.appendChild(g);
 const hn=document.createElement('p');hn.className='hvh cfh';hn.textContent='Tik op een repeater voor het volledige pad.';box.appendChild(hn);
}
async function showMsg(id){
 const box=document.createElement('div');box.className='msgd';box.textContent='laden...';
 openOv('Bericht',box,'msg');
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
   const snd=i>0?j.x.slice(0,i):'afzender';
   if(j.e.length)hvList(box,j.e,e=>[snd,...e.p.map(rname),self]);
   else{head(box,'Ontvangstpad');const w=document.createElement('div');w.className='hvg';w.appendChild(pathBox([snd,...j.p.map(rname),self]));box.appendChild(w)}
  }else{
   kv(box,'Status',statText(j.s,j.n,j.r,j.f));
   if(j.e.length){
    hvList(box,j.e,e=>[self,...e.p.map(rname),'terug bij deze node']);
    if(j.n>j.e.length)kv(box,'Let op','nog '+(j.n-j.e.length)+' kopie(ën) niet getoond');
   }else kv(box,'Herhaling','nog niet gehoord');
  }
  const n=document.createElement('p');n.className='cfh';n.innerHTML='<small>Repeaternamen komen uit adverts die deze node heeft opgevangen; onbekende repeaters tonen alleen hun id.</small>';box.appendChild(n);
  ovHints();   // the details came in after the screen opened: hide the explanations behind the i
 }catch(e){box.textContent='Details niet (meer) beschikbaar: het bericht staat niet meer in het geheugen.'}
}

async function save(fd){
 const r=await fetch('/api/settings',{method:'POST',body:new URLSearchParams(fd)});
 if(r.ok){try{localStorage.setItem("dwst_theme",$("f_dark").checked?"dark":"light")}catch(e){}rsScreen()}
 else alert('Opslaan mislukt: '+await r.text());
}
$('cfg').onsubmit=e=>{e.preventDefault();if(!$('rp').hidden)return;   // Enter inside the repeater screens must never save the node settings (that restarts the node)
 if(!lastUp)return;save(new FormData($('cfg')))};   // lastUp is only set once the node's status has arrived: never save an empty form

/* channel / region menu: favourites, what has been heard on the radio, and names you chose to listen for.
   The node can only recognise names it is told to try (CAND plus your own); it shows what it really hears. */
const CAND={ch:['public'],rg:[]};
let favs={ch:[],rg:[],wl:{ch:[],rg:[]},hd:{ch:[],rg:[]},off:[]},cur={ch:'',rg:''},seen={ch:[],rg:[],oc:0,ur:0,sr:0},ddType='',favT=0;
/* directe berichten: dmView = het gesprek dat open staat (8 hex-tekens van de sleutel), dm = de lijst van de node */
let dmView='',dm={max:6,c:[]},dmInfo='',dmArm=0,wideDm=false,nameBytes=0,dmr={};
try{dmr=JSON.parse(localStorage.getItem('dwst_dmr')||'{}')||{}}catch(e){dmr={}}
const isDm=()=>!!shownCh&&shownCh.charCodeAt(0)===64;   // een gesprek heet @<8 hex>

function normN(t,x){
 x=String(x).trim().toLowerCase().replace(/\s+/g,'-').replace(/^#+/,'').replace(/[^a-z0-9._-]/g,'');
 if(!x)return '';
 return t=='ch'?(x=='public'?'public':'#'+x):x;
}
function cleanList(a,max){return Array.isArray(a)?a.filter(x=>typeof x==='string'&&x.length<=24).slice(0,max):[]}
let favsLoaded=false,lkOn=false;   // lkOn: locked node, only switching between names it already knows
async function loadFavs(){
 let v=null,hdl=null;
 try{hdl=JSON.parse(localStorage.getItem('dwst_hd')||'null')}catch(e){}   // what was heard: only on this phone, never in the node's flash
 try{v=await (await fetch('/api/favs')).json()}catch(e){}
 if(!v||typeof v!=='object'||!Object.keys(v).length){try{v=JSON.parse(localStorage.getItem('dwst_favs')||'null')}catch(e){}}
 v=v||{};const wl=v.wl||{},hd=hdl&&typeof hdl==='object'?hdl:{};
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
let favSent='';
function saveHd(){try{localStorage.setItem('dwst_hd',JSON.stringify(favs.hd))}catch(e){}}
function saveFavs(watch){
 saveHd();   // the "heard" lists stay on the phone; the node only keeps the rest (flash wears out)
 if(lkOn)return;   // locked: the node refuses new names anyway
 const o={...favs};delete o.hd;
 const s=JSON.stringify(o);
 try{localStorage.setItem('dwst_favs',s)}catch(e){}
 clearTimeout(favT);
 if(s!==favSent)favT=setTimeout(()=>{favSent=s;fetch('/api/favs',{method:'POST',body:new URLSearchParams({v:s})}).catch(()=>{})},400);
 if(watch!==false)sendWatch();
}
/* every 15 s: fetch what the node hears and remember newly heard names (so the list survives a restart) */
let seenT=0,ddRank={};const hdT={};   // hdT: name -> when it was last heard (this session); the oldest of the 12 remembered names goes first
async function refreshSeen(){
 seenT=Date.now();
 try{
  const dp=dmLoad();
  seen=await (await fetch('/api/seen')).json();
  await dp;
  let ch=false;
  ['ch','rg'].forEach(t=>{
   (seen[t]||[]).forEach(x=>{
    if(x.c<=0)return;
    hdT[x.n]=Math.floor(Date.now()/1000)-Math.max(0,x.a||0);   // when it was last heard
    const L=favs.hd[t];
    if(L.includes(x.n))return;
    L.unshift(x.n);
    if(L.length>12){   // full: the name that was heard longest ago goes (that may be the new one itself: then nothing changes)
     let o=0;for(let i=1;i<L.length;i++)if((hdT[L[i]]||0)<(hdT[L[o]]||0))o=i;
     if(L.splice(o,1)[0]!==x.n)ch=true;
    }else ch=true;
   });
  });
  if(ch)saveHd();
  markSeen();ntCheck();
  if(ddType&&!infoOpen&&!(dmMode()&&dmInfo)&&!$('dd').contains(document.activeElement)&&!$('rgp').contains(document.activeElement))buildDD();   // do not wipe a name being typed
 }catch(e){}
}
/* "n messages heard" counts what is new since you last looked: per channel the node's counter at that moment.
   The channel you are in counts as read. The node's counter starts at 0 after a restart, so a lower number resets the mark. */
let rd={};try{rd=JSON.parse(localStorage.getItem('dwst_rd')||'{}')}catch(e){}
function cntOf(n){const x=(seen.ch||[]).find(y=>y.n===n);return x?x.c:0}
function markSeen(){
 let ch=false;
 (seen.ch||[]).forEach(x=>{if(rd[x.n]===undefined||x.c<rd[x.n]){rd[x.n]=x.c;ch=true}});   // first sight: nothing is new yet
 if(cur.ch&&!dmView&&(wide()||!ddType)&&!document.hidden&&(!ntOn()||document.hasFocus())&&rd[cur.ch]!==cntOf(cur.ch)){rd[cur.ch]=cntOf(cur.ch);ch=true}   // not while the phone list covers the chat or the page is hidden: you have not seen those
 if(ch)try{localStorage.setItem('dwst_rd',JSON.stringify(rd))}catch(e){}
}
function fresh(n){return rd[n]===undefined||isOff(n)?0:Math.max(0,cntOf(n)-rd[n])}
function chBadge(el,text,n,on){
 el.textContent=text;el.classList.toggle('on',!!on);
 if(n>0){const b=document.createElement('span');b.className='cb';b.textContent=n>99?'99+':n;el.appendChild(b)}
}
const dmFind=id=>dm.c.find(x=>x.id===id&&x.p===0);
let alias={};try{alias=JSON.parse(localStorage.getItem('dwst_alias')||'{}')||{}}catch(e){alias={}}   // names you gave people: only on this phone
const dmShow=c=>alias[c.id]||c.n;
const dmName=id=>{const c=dmFind(id);return c?dmShow(c):'gesprek'};
function dmUn(c){return c.ci===undefined||dmr[c.id]===undefined?0:Math.max(0,c.ci-dmr[c.id])}
function dmUnreadTotal(){return dm.c.reduce((a,c)=>a+(c.p===0?dmUn(c):0),0)}
function unreadElsewhere(){
 const g=groupsUnread()-(dmView?0:fresh(cur.ch));
 const d=dm.c.reduce((a,c)=>a+(c.p===0&&c.id!==dmView?dmUn(c):0),0);
 return g+d;
}
function groupsUnread(){return (seen.ch||[]).reduce((a,x)=>a+fresh(x.n),0)}
function chips(){
 const dt=wide()?'':ddType;
 const lkShow=liOn&&(dt==='ch'||dt==='dm'||wide());$('lkb').style.display=lkShow?'flex':'none';document.body.classList.toggle('lk',lkShow);   // the lock sits where the back button is while a list shows
 $('bk').style.display=dt==='ch'||dt==='dm'?'none':'';   // the two chips say where you are; no cross next to them (back: tap the chosen chip)
 $('seg').classList.toggle('sw',dt==='ch'||dt==='dm');
 $('seg').classList.toggle('sg',!dt);   // in a group: the name and its region share one capsule
 if(dt==='ch'||dt==='dm'){   // list open: two chips, the chosen one in colour, with what is new in each
  chBadge($('chCh'),'Groepen',groupsUnread(),dt==='ch');
  chBadge($('chDm'),'Berichten',dmUnreadTotal(),dt==='dm');
  $('chDm').hidden=false;
 }else{
  $('chDm').hidden=true;
  const nm=dt=='rg'?'Regio':dmView&&!dt?dmName(dmView):(favs.ch.includes(cur.ch)?'★ ':'')+(cur.ch||'groep');   // the channel or person you are in; "Regio" while that list is open
  chBadge($('chCh'),nm,0,false);
 }
 {   // the arrow button says how much is waiting elsewhere (all groups and conversations except the one you are in), like Messages
  const n=ddType?0:unreadElsewhere(),bb=$('bk'),old=bb.querySelector('.cb');
  if(n>0){const b=old||bb.appendChild(Object.assign(document.createElement('span'),{className:'cb'}));b.textContent=n>99?'99+':n}else if(old)old.remove();
  bb.classList.toggle('hn',n>0);bb.setAttribute('aria-label',n>0?'Terug, '+n+' ongelezen':'Groepenlijst');
 }
 $('chRg').textContent=(cur.rg||'geen scope')+' ▾';
 txt.placeholder='Naar '+(dmView?dmName(dmView):(cur.ch||'de groep'))+'...';   // where your message goes
}
function setLim(){LIM=dmView?150:Math.max(20,150-nameBytes);chk()}   // a private message has no sender name in front
function dmMark(){   // what you can see counts as read: the number of messages received at that moment
 let ch=false;
 dm.c.forEach(c=>{
  if(c.p!==0||c.ci===undefined)return;
  const watching=c.id===dmView&&(wide()||!ddType)&&!document.hidden;
  if(dmr[c.id]===undefined||c.ci<dmr[c.id]||(watching&&dmr[c.id]!==c.ci)){dmr[c.id]=c.ci;ch=true}   // the node starts at 0 after a restart: a lower number resets the mark
 });
 if(ch)try{localStorage.setItem('dwst_dmr',JSON.stringify(dmr))}catch(e){}
}
async function dmLoad(){
 try{
  const r=await fetch('/api/convs');if(!r.ok)return;
  const j=await r.json();if(!j||!Array.isArray(j.c))return;
  dm=j;dmMark();chips();
  if(Date.now()-advT>120000)advSync();   // at most every 2 minutes
  if(ddType&&dmMode()&&!dmInfo)buildDD();
  if(dmView&&!dm.c.some(x=>x.id===dmView))leaveDm();   // the conversation is gone
 }catch(e){}
}
/* the adverts the node has heard are also kept on this phone (the node forgets them after a restart or when its list is full) */
let adv={},advT=0;
try{adv=JSON.parse(localStorage.getItem('dwst_adv')||'{}')||{}}catch(e){adv={}}
let advx={},advz=0;   // advx: key -> when you deleted it; advz: when you deleted them all. An advert heard after that comes back.
try{advx=JSON.parse(localStorage.getItem('dwst_advx')||'{}')||{};advz=+localStorage.getItem('dwst_advz')||0}catch(e){advx={};advz=0}
function advxSave(){
 const lim=Math.floor(Date.now()/1000)-7*86400;
 for(const k in advx)if(advx[k]<lim||advx[k]<=advz)delete advx[k];
 try{localStorage.setItem('dwst_advx',JSON.stringify(advx));localStorage.setItem('dwst_advz',String(advz))}catch(e){}
}
function advSave(){
 const ks=Object.keys(adv);
 if(ks.length>200)ks.sort((a,b)=>(adv[a].t||0)-(adv[b].t||0)).slice(0,ks.length-200).forEach(k=>delete adv[k]);
 try{localStorage.setItem('dwst_adv',JSON.stringify(adv))}catch(e){}
}
async function advSync(){
 advT=Date.now();
 try{
  const r=await fetch('/api/adverts');if(!r.ok)return;
  const j=await r.json();if(!j||!Array.isArray(j.a))return;
  const now=Math.floor(Date.now()/1000);let ch=false;
  j.a.forEach(x=>{
   if(!x.k||!x.n)return;
   const t=now-(x.a||0),o=adv[x.k];
   if(t<=advz||(advx[x.k]&&t<=advx[x.k]))return;   // heard before you deleted it: leave it out
   if(advx[x.k]){delete advx[x.k];advxSave()}
   if(!o||o.n!==x.n||o.y!==x.y||t>(o.t||0)){adv[x.k]={n:x.n,y:x.y,h:x.h,t:Math.max(t,o&&o.t||0)};if(x.la!=null){adv[x.k].la=x.la;adv[x.k].lo=x.lo}else if(o&&o.la!=null){adv[x.k].la=o.la;adv[x.k].lo=o.lo}ch=true}   // la/lo: location from the advert, when the owner set one
  });
  if(ch)advSave();
 }catch(e){}
}
/* a globe behind a sender's name when an advert we heard carried their location: tap = map. Looked up on the phone in the stored adverts (no node memory) */
function locLink(n){
 let o=null;
 try{const q=String(n).trim().toLowerCase();for(const k in adv){const x=adv[k];if(x.y===1&&x.la!=null&&String(x.n).trim().toLowerCase()===q&&(!o||(x.t||0)>(o.t||0)))o=x}}catch(e){return null}
 if(!o)return null;
 const a=document.createElement('a');a.className='loc';a.target='_blank';a.rel='noopener noreferrer';a.title='Locatie op de kaart';a.setAttribute('aria-label','Locatie van '+n+' op de kaart');
 a.href='https://www.openstreetmap.org/?mlat='+o.la+'&mlon='+o.lo+'#map=14/'+o.la+'/'+o.lo;
 a.innerHTML='<svg viewBox="0 0 24 24" width="14" height="14" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><ellipse cx="12" cy="12" rx="4" ry="9"/><path d="M3 12h18"/></svg>';
 return a;
}
function advByName(n){
 const q=n.trim().toLowerCase();let bk='',bo=null;
 for(const k in adv){const o=adv[k];if(o.y===1&&String(o.n).trim().toLowerCase()===q&&(!bo||(o.t||0)>(bo.t||0))){bk=k;bo=o}}
 return bo?{k:bk,n:bo.n,t:bo.t}:null;
}
const hasConv=n=>dm.c.some(c=>String(c.n).trim().toLowerCase()===n.trim().toLowerCase());
function ovHints(){const on=$('ovi').classList.contains('on'),hs=$('ovc').querySelectorAll('.cfh');hs.forEach(h=>h.style.display=on?'':'none');$('ovi').hidden=!hs.length}   // for a screen that fills in after it opened
function closeOv(){if(ovOpen)history.back();else hideOv()}
function advCount(){document.querySelectorAll('.advcnt').forEach(e=>{e.textContent=Object.keys(adv).length||''})}
const AVT={1:'',2:'repeater',3:'room',4:'sensor'};
async function openAdv(){
 const root=document.createElement('div');root.id='av';
 const chips=document.createElement('div');chips.className='advch';
 const q=document.createElement('input');q.type='search';q.className='nbq';q.placeholder='Filter op naam…';q.autocomplete='off';q.autocapitalize='off';q.setAttribute('aria-label','Filter op naam');
 const body=document.createElement('div');
 root.appendChild(chips);root.appendChild(q);root.appendChild(body);
 openOv('Adverts',root,'adv');
 let tab='p',open=null,armed=0;
 const kind=o=>o.y===1?'p':o.y===2?'r':'o';
 const av=n=>{const d=document.createElement('div');d.className='dmav';d.style.setProperty('--h',hue(n));d.textContent=(Array.from(String(n).replace(/^[#@\s]+/,''))[0]||'?').toUpperCase();return d};
 const closeRow=()=>{if(open){open.style.transform='';open=null}};
 const delOne=k=>{advx[k]=Math.floor(Date.now()/1000);delete adv[k];advSave();advxSave();advCount();draw()};
 const swipe=(c,btn)=>{   // a row to the left shows a red Wis button
  let x0=0,y0=0,dx=0,on=false,id=-1;
  c.addEventListener('pointerdown',e=>{if(e.button||e.target.closest('button'))return;x0=e.clientX;y0=e.clientY;dx=0;on=false;id=e.pointerId;if(open&&open!==c)closeRow()});
  c.addEventListener('pointermove',e=>{
   if(e.pointerId!==id)return;
   const mx=e.clientX-x0,my=e.clientY-y0;
   if(!on){if(Math.abs(mx)>10&&Math.abs(mx)>Math.abs(my)*1.5){on=true;c.classList.add('drag');try{c.setPointerCapture(id)}catch(_){}}else return}
   dx=Math.max(-90,Math.min(0,(open===c?-90:0)+mx));c.style.transform='translateX('+dx+'px)';
  });
  const end=e=>{
   if(e.pointerId!==id)return;id=-1;
   if(!on)return;
   c.classList.remove('drag');
   if(dx<-45){c.style.transform='translateX(-90px)';open=c}else{c.style.transform='';if(open===c)open=null}
  };
  c.addEventListener('pointerup',end);c.addEventListener('pointercancel',end);
 };
 const draw=()=>{
  open=null;body.innerHTML='';chips.innerHTML='';
  const all=Object.keys(adv);
  const n={p:0,r:0,a:all.length};all.forEach(k=>{const t=kind(adv[k]);if(t==='p')n.p++;else if(t==='r')n.r++});
  [['p','Mensen',n.p],['r','Repeaters',n.r],['a','Alle',n.a]].forEach(([t,l,c])=>{
   const b=document.createElement('button');b.type='button';b.className='avf'+(tab===t?' on':'');b.textContent=l+' '+c;
   b.onclick=()=>{tab=t;draw()};chips.appendChild(b);
  });
  const f=q.value.trim().toLowerCase(),now=Math.floor(Date.now()/1000);
  const ks=all.filter(k=>(tab==='a'||kind(adv[k])===tab)&&(!f||String(adv[k].n).toLowerCase().includes(f))).sort((a,b)=>(adv[b].t||0)-(adv[a].t||0));
  if(ks.length){
   const g=document.createElement('div');g.className='avg';body.appendChild(g);
   ks.forEach(k=>{
    const o=adv[k];
    const r=document.createElement('div');r.className='avr';
    const d=document.createElement('button');d.type='button';d.className='avd';d.textContent='Wis';d.onclick=()=>delOne(k);r.appendChild(d);
    const c=document.createElement('div');c.className='avc';
    c.appendChild(av(o.n));
    const b=document.createElement('div');b.className='nbb';
    const a=document.createElement('div');a.className='nbn1';a.textContent=o.n;
    const st=document.createElement('div');st.className='nbs';st.textContent=(o.h===0?'direct':o.h+' hop'+(o.h>1?'s':''))+' · '+(ago(now-(o.t||0))||'zojuist');
    b.appendChild(a);b.appendChild(st);c.appendChild(b);
    if(o.y===1){
     const bt=document.createElement('button');bt.type='button';bt.className='nbk sc';bt.textContent='Chat';
     bt.onclick=async()=>{bt.disabled=true;await dmStart(o.n,k);bt.disabled=false};c.appendChild(bt);
    }else{const tg=document.createElement('span');tg.className='avt';tg.textContent=AVT[o.y]||'overig';c.appendChild(tg)}
    r.appendChild(c);g.appendChild(r);swipe(c,d);
   });
  }else{
   const e=document.createElement('div');e.className='nbt';
   e.textContent=all.length?'Niets gevonden met dit filter.':'Nog geen adverts. Zodra je node er een hoort, staat die hier.';body.appendChild(e);
  }
  const t=document.createElement('div');t.className='nbt';
  t.textContent='Deze adverts bewaart je telefoon (maximaal 200), ook als de node herstart. Veeg een regel naar links om hem te verwijderen. De node zelf onthoudt alleen de laatste adverts in het werkgeheugen.';
  body.appendChild(t);
  const w=document.createElement('button');w.type='button';w.className='avw';
  w.innerHTML='<b>Alle adverts wissen</b><small>alleen op deze telefoon</small>';
  w.onclick=()=>{
   if(Date.now()-armed>4000){armed=Date.now();w.classList.add('arm');w.querySelector('b').textContent='Tik nogmaals om alles te wissen';return}
   advz=Math.floor(Date.now()/1000);adv={};advSave();advxSave();advCount();draw();
  };
  body.appendChild(w);
 };
 q.oninput=draw;
 draw();
 await advSync();
 if($('av')===root&&!open)draw();
}
async function sendAdv(){try{const r=await fetch('/api/advert',{method:'POST'});return r.ok}catch(e){return false}}
let advAuto=0;
function advAutoSend(){if(Date.now()-advAuto<60000)return;advAuto=Date.now();sendAdv()}   // a new conversation: send ours along, so the other side can answer (at most once a minute: it costs airtime)
function openNewGrp(){   // a new group: type the name, the # comes by itself
 const root=document.createElement('div');root.id='ng';
 const f=document.createElement('form');f.className='ngf';
 const i=document.createElement('input');i.className='nbq';i.placeholder='Naam, bv. test';i.autocapitalize='off';i.autocomplete='off';i.setAttribute('aria-label','Naam van de groep');
 const g=document.createElement('button');g.type='submit';g.className='nbk';g.textContent='Ga';
 f.appendChild(i);f.appendChild(g);root.appendChild(f);
 const t=document.createElement('div');t.className='nbt';root.appendChild(t);
 const hint=()=>{const n=normN('ch',i.value);t.textContent=n?'De groep wordt: '+n:'Een groep is een naam waar je met je radio op meeluistert en in schrijft. Het # komt er vanzelf voor. Een geheime sleutel stel je daarna in via het pijltje achter de groep.'};
 i.oninput=hint;hint();
 f.onsubmit=e=>{e.preventDefault();const n=normN('ch',i.value);if(!n)return;closeOv();closeDD();doSwitch('ch',n,true)};
 openOv('Nieuwe groep',root,'ngrp');
 setTimeout(()=>i.focus(),50);
}
function pathText(c){   // the route to this person that the node has learned (hash bytes of the repeaters, in order)
 if(c.pl===undefined)return 'Onbekend (deze node geeft de route nog niet door)';
 if(c.pl===255)return 'Nog geen route bekend. Het eerste bericht gaat als flood; zodra de ander antwoordt, leert je node de route.';
 const hops=c.pl&63,hs=(c.pl>>6)+1;
 if(!hops)return 'Direct, zonder repeaters';
 const hx=String(c.pp||'').toLowerCase(),parts=[];
 for(let i=0;i<hops;i++){
  const h=hx.substr(i*hs*2,hs*2),m=Object.keys(adv).filter(k=>k.toLowerCase().startsWith(h)),rp=m.filter(k=>adv[k].y===2);
  const k=rp.length===1?rp[0]:m.length===1?m[0]:'';
  parts.push(k?adv[k].n+' ('+h+')':h);
 }
 return 'Via '+parts.join(' → ')+' · '+hops+(hops===1?' repeater':' repeaters');
}
async function copyTxt(t){   // true = copied. navigator.clipboard only works on https; this node is plain http, so the fallback is the normal way
 try{if(navigator.clipboard&&window.isSecureContext){await navigator.clipboard.writeText(t);return true}}catch(e){}
 const a=document.createElement('textarea');a.value=t;a.style.cssText='position:fixed;opacity:0';document.body.appendChild(a);a.select();a.setSelectionRange(0,t.length);
 let ok=false;try{ok=document.execCommand('copy')}catch(e){}
 a.remove();return ok;
}
async function openDmInfo(id){   // tap the name in a conversation: who is this, key, route, your own name for them
 await dmLoad();
 const c=dmFind(id);if(!c)return;
 const root=document.createElement('div');root.id='di';
 const hd=document.createElement('div');hd.className='dih';
 const av=document.createElement('div');av.className='dmav';av.style.setProperty('--h',hue(c.n));
 const h2=document.createElement('h2');
 const paint=()=>{h2.textContent=dmShow(c);av.textContent=(Array.from(dmShow(c).replace(/^[#@\s]+/,''))[0]||'?').toUpperCase();sub.textContent=alias[c.id]?'Naam in het mesh: '+c.n:''};
 const sub=document.createElement('div');sub.className='dis';
 hd.appendChild(av);hd.appendChild(h2);hd.appendChild(sub);root.appendChild(hd);paint();
 const lab=t=>{const d=document.createElement('div');d.className='gl2';d.textContent=t;root.appendChild(d)};
 lab('Naam voor jezelf');
 const row=document.createElement('div');row.className='dirow';
 const inp=document.createElement('input');inp.value=alias[c.id]||'';inp.placeholder=c.n;inp.maxLength=32;inp.autocomplete='off';inp.setAttribute('aria-label','Naam voor jezelf');
 const sv=document.createElement('button');sv.type='button';sv.className='nbk';sv.textContent='Bewaar';
 sv.onclick=()=>{
  const v=inp.value.trim();
  if(v)alias[c.id]=v.slice(0,32);else delete alias[c.id];
  try{localStorage.setItem('dwst_alias',JSON.stringify(alias))}catch(e){}
  paint();chips();if(ddType)buildDD();sv.textContent='Bewaard ✓';setTimeout(()=>{sv.textContent='Bewaar'},1800);
 };
 row.appendChild(inp);row.appendChild(sv);root.appendChild(row);
 const nt=document.createElement('div');nt.className='nbt cfh';nt.textContent='Alleen op deze telefoon; de ander ziet niets. Leeg laten zet de oorspronkelijke naam terug.';root.appendChild(nt);
 lab('Publieke sleutel');
 const kc=document.createElement('div');kc.className='dic';
 const kt=document.createElement('div');kt.className='dik';kt.textContent=c.k||'';kc.appendChild(kt);root.appendChild(kc);
 const cp=document.createElement('button');cp.type='button';cp.className='dibtn';cp.textContent='Kopieer sleutel';
 cp.onclick=async()=>{cp.textContent=(await copyTxt(c.k||''))?'Gekopieerd ✓':'Kopiëren lukt niet; houd de tekst ingedrukt';setTimeout(()=>{cp.textContent='Kopieer sleutel'},2200)};
 root.appendChild(cp);
 lab('Route');
 const rc=document.createElement('div');rc.className='dic';rc.textContent=pathText(c);root.appendChild(rc);
 lab('Gesprek');
 const gc=document.createElement('div');gc.className='dic';gc.textContent=(c.c||0)+((c.c||0)===1?' bericht':' berichten')+' in het geheugen van je node.';root.appendChild(gc);
 const gh=document.createElement('div');gh.className='nbt cfh';gh.textContent='Op deze telefoon blijven ze bewaard.';root.appendChild(gh);
 const dl=document.createElement('button');dl.type='button';dl.className='dibtn red';dl.textContent='Gesprek verwijderen';
 let armed=false;
 dl.onclick=()=>{if(!armed){armed=true;dl.textContent='Tik nogmaals om te verwijderen';setTimeout(()=>{armed=false;dl.textContent='Gesprek verwijderen'},3000);return}closeOv();dmDel(c)};
 root.appendChild(dl);
 openOv('Contact',root,'dminfo');
}
async function dmStart(name,key){   // a person whose key we have: make the conversation and open it
 let id='';
 try{
  const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams({op:'add',n:name,k:key})});
  const t=await r.text();if(!r.ok){alert(t);return}id=t.trim();advAutoSend();
 }catch(e){alert('Geen verbinding met de node');return}
 for(let i=0;i<10;i++){await dmLoad();if(dmFind(id))break;await new Promise(r=>setTimeout(r,350))}   // the node takes it up in its next round
 closeOv();
 if(dmFind(id)){closeDD();openDm(id)}else if(ddType!=='dm')openDD('dm');
}
async function dmCatch(name){   // no key yet: the node waits for an advert with this name
 try{
  const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams({op:'add',n:name})});
  if(!r.ok){alert(await r.text());return}
  advAutoSend();
 }catch(e){alert('Geen verbinding met de node');return}
 closeOv();if(ddType!=='dm')openDD('dm');setTimeout(dmLoad,600);setTimeout(dmLoad,1800);
}
async function openNew(){
 const root=document.createElement('div');root.id='nb';
 const q=document.createElement('input');q.type='search';q.className='nbq';q.placeholder='Zoek een naam…';q.autocomplete='off';q.autocapitalize='off';q.setAttribute('aria-label','Zoek een naam');
 const body=document.createElement('div');
 root.appendChild(q);root.appendChild(body);
 openOv('Nieuw bericht',root,'dmnew');
 const av=n=>{const d=document.createElement('div');d.className='dmav';d.style.setProperty('--h',hue(n));d.textContent=(Array.from(n.replace(/^[#@\s]+/,''))[0]||'?').toUpperCase();return d};
 const rowOf=(g,n,key,sub)=>{
  const r=document.createElement('div');r.className='nbr';
  r.appendChild(av(n));
  const b=document.createElement('div');b.className='nbb';
  const a=document.createElement('div');a.className='nbn1';a.textContent=n;
  const st=document.createElement('div');st.className='nbs '+(key?'ok':'no');st.textContent=(key?'● ':'○ ')+(sub||(key?'advert bekend':'nog geen advert'));
  b.appendChild(a);b.appendChild(st);r.appendChild(b);
  const k=document.createElement('button');k.type='button';k.className='nbk'+(key?'':' sc');k.textContent='Chat';
  k.onclick=async()=>{k.disabled=true;if(key)await dmStart(n,key);else await dmCatch(n);k.disabled=false};
  r.appendChild(k);g.appendChild(r);
 };
 const sec=(title,list)=>{
  if(!list.length)return;
  const h=document.createElement('div');h.className='nbh';h.textContent=title;body.appendChild(h);
  const g=document.createElement('div');g.className='nbg';body.appendChild(g);
  list.forEach(f=>f(g));
 };
 const man=document.createElement('div');man.className='nbman';   // name + public key by hand: for when an advert never arrives (filters, or it only travels a few hops)
 const mh=document.createElement('button');mh.type='button';mh.innerHTML='<span><b>Naam en sleutel invoeren</b><small>als een advert niet aankomt</small></span><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="m9 6 6 6-6 6"/></svg>';
 const mb=document.createElement('div');mb.className='mb';mb.hidden=true;
 const mn=document.createElement('input');mn.type='text';mn.placeholder='Naam';mn.maxLength=31;mn.autocomplete='off';mn.autocapitalize='off';mn.setAttribute('aria-label','Naam');
 const mk=document.createElement('textarea');mk.placeholder='Publieke sleutel (64 tekens: 0-9 en a-f)';mk.autocomplete='off';mk.autocapitalize='off';mk.spellcheck=false;mk.setAttribute('aria-label','Publieke sleutel');
 const mi=document.createElement('div');mi.className='nbt';
 const mg=document.createElement('button');mg.type='button';mg.className='nbk';mg.textContent='Chat';
 mb.appendChild(mn);mb.appendChild(mk);mb.appendChild(mi);mb.appendChild(mg);man.appendChild(mh);man.appendChild(mb);
 const mkv=()=>mk.value.replace(/\s+/g,'').toLowerCase();
 const mup=()=>{
  const k=mkv(),n=mn.value.trim(),bad=k&&!/^[0-9a-f]*$/.test(k);
  mi.textContent=bad?'De sleutel mag alleen 0-9 en a-f bevatten.':k.length+' van 64 tekens. Vraag de ander om zijn publieke sleutel: die staat bij hem onder Instellingen, bij het sleutel-icoon naast de naam.';
  mg.disabled=!(n&&new TextEncoder().encode(n).length<=31&&/^[0-9a-f]{64}$/.test(k));
 };
 mn.oninput=mk.oninput=mup;mup();
 mh.onclick=()=>{mb.hidden=!mb.hidden;mh.classList.toggle('up',!mb.hidden);if(!mb.hidden)setTimeout(()=>mn.focus(),50)};
 mg.onclick=async()=>{mg.disabled=true;await dmStart(mn.value.trim(),mkv());mup()};
 const draw=()=>{
  body.innerHTML='';
  body.appendChild(man);
  const f=q.value.trim().toLowerCase(),now=Math.floor(Date.now()/1000);
  const seenN=new Set(),have=[],none=[];
  names.filter(n=>n&&n!==me&&!hasConv(n)&&(!f||n.toLowerCase().includes(f))).forEach(n=>{
   seenN.add(n.toLowerCase());const a=advByName(n);
   if(a)have.push(g=>rowOf(g,n,a.k,'advert bekend · '+ago(now-a.t)));else none.push(g=>rowOf(g,n,'',''));
  });
  const ads=Object.keys(adv).filter(k=>{const o=adv[k];return o.y===1&&o.n!==me&&!seenN.has(String(o.n).toLowerCase())&&!hasConv(o.n)&&(!f||String(o.n).toLowerCase().includes(f))}).sort((a,b)=>(adv[b].t||0)-(adv[a].t||0));
  const dedup=[],dn=new Set();ads.forEach(k=>{const n=String(adv[k].n).toLowerCase();if(!dn.has(n)){dn.add(n);dedup.push(k)}});
  dedup.slice(0,20).forEach(k=>have.push(g=>rowOf(g,adv[k].n,k,'advert bekend · '+ago(now-adv[k].t))));
  sec('Advert ontvangen',have);
  sec('Nog geen advert',none);
  const typed=q.value.trim();
  if(typed&&typed.length<=31&&!have.length&&!none.length&&!hasConv(typed)){
   const h=document.createElement('div');h.className='nbh';h.textContent='Niet gevonden';body.appendChild(h);
   const g=document.createElement('div');g.className='nbg';body.appendChild(g);
   rowOf(g,typed,'','');
  }
  if(!have.length&&!none.length&&!typed){
   const e=document.createElement('div');e.className='nbt';e.textContent='Er zijn nog geen namen om uit te kiezen. Zodra je node iemand in een groep of via een advert hoort, staat die hier. Je kunt ook hierboven een naam typen.';body.appendChild(e);
  }
  const t=document.createElement('div');t.className='nbt';
  t.innerHTML='<b>Zo werkt het:</b> je kunt pas schrijven als jullie allebei elkaars advert hebben. Staat er nog geen advert bij, dan kun je toch op Chat tikken: je node wacht dan tot die persoon een advert stuurt. Jouw advert sturen we automatisch mee. Komt een advert niet aan, bijvoorbeeld door filters of omdat hij maar een paar hops ver komt, voer dan hierboven naam en sleutel zelf in.';
  body.appendChild(t);
 };
 q.oninput=draw;
 draw();
 await Promise.all([advSync(),dmLoad()]);
 if($('nb')===root)draw();
}
function dmWhen(t){
 if(!t||t<1600000000)return '';
 const d=new Date(t*1000),n=new Date(),y=new Date(n),k=x=>x.getFullYear()*400+x.getMonth()*32+x.getDate();
 y.setDate(n.getDate()-1);
 if(k(d)===k(n))return hmT(t);
 if(k(d)===k(y))return 'gisteren';
 return n-d<6*864e5?d.toLocaleDateString('nl-NL',{weekday:'short'}):d.toLocaleDateString('nl-NL',{day:'numeric',month:'short'});
}
function setDmView(id){
 dmView=id;document.body.classList.toggle('dmv',!!id);setLim();chips();
}
function openDm(id){
 if(!dmFind(id))return;
 readFlush();setDmView(id);closeDD();showChannel('@'+id);dmMark();stick=true;
}
function leaveDm(){
 if(!dmView)return;
 setDmView('');showChannel(cur.ch||'');
}
async function dmDel(c){
 try{const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams(c.id?{op:'del',id:c.id}:{op:'del',n:c.n})});if(!r.ok)throw new Error(await r.text())}
 catch(e){alert(e.message||'Verwijderen mislukt');return}
 dm.c=dm.c.filter(x=>x!==c);delete dmr[c.id];if(alias[c.id]){delete alias[c.id];try{localStorage.setItem('dwst_alias',JSON.stringify(alias))}catch(e){}}delete rm['@'+c.id];delete hist['@'+c.id];
 try{localStorage.removeItem('dwst.h.@'+c.id)}catch(e){}   // the copy on this phone goes too
 try{localStorage.setItem('dwst_dmr',JSON.stringify(dmr))}catch(e){}
 dmInfo='';if(dmView===c.id)leaveDm();
 chips();if(ddType)buildDD();setTimeout(dmLoad,700);   // from the contact card the list is closed: nothing to redraw
}
async function dmRetry(el,b){
 const x=el.dataset.x;if(!x||!dmView)return;
 b.disabled=true;
 try{
  const r=await fetch('/api/dm',{method:'POST',body:new URLSearchParams({id:dmView,text:x,mid:el.dataset.i||'',t:Math.floor(Date.now()/1000)})});
  if(!r.ok){b.disabled=false;alert(await r.text());return}
  b.textContent='Opnieuw verstuurd';stick=true;fast=Date.now()+30000;poll();setTimeout(poll,150);setTimeout(poll,400);setTimeout(poll,900);
 }catch(e){b.disabled=false}
}
const dmMode=()=>wide()?wideDm:ddType==='dm';
function dmTabs(dd){   // laptop: the two lists share the left column, so the choice sits at the top of it
 const bar=document.createElement('div');bar.className='dmtabs';
 const mk=(txt,n,on,f)=>{const b=document.createElement('button');b.type='button';b.className='dmtab'+(on?' on':'');chBadge(b,txt,n,false);b.classList.toggle('on',on);b.onclick=f;return b};
 bar.appendChild(mk('Groepen',groupsUnread(),!wideDm,()=>{if(wideDm){wideDm=false;infoOpen=null;dmInfo='';buildDD()}}));
 bar.appendChild(mk('Berichten',dmUnreadTotal(),wideDm,()=>{if(!wideDm){wideDm=true;infoOpen=null;dmInfo='';buildDD();refreshSeen()}}));
 dd.insertBefore(bar,dd.firstChild);
}
function switchDD(t){   // phone: from the group list to the message list and back, without closing the sheet
 if(wide()||ddType===t||(ddType!=='ch'&&ddType!=='dm'))return;
 ddType=t;infoOpen=null;dmInfo='';
 if(t==='ch'){ddRank={};(seen.ch||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})}
 ddTouched=false;chips();buildDD();$('dd').scrollTop=0;ddCurve();refreshSeen();
}
function advRows(dd){   // adverts live under the conversations: send yours, look at the ones this phone has heard
 const h=document.createElement('div');h.className='ddh glh';h.appendChild(document.createElement('span')).textContent='Adverts';dd.appendChild(h);
 const g=document.createElement('div');g.className='ddg';dd.appendChild(g);
 const row=(label,fn,cnt)=>{
  const r=document.createElement('div');r.className='ddr';
  const b=document.createElement('button');b.type='button';b.className='ddp';b.style.cssText='display:flex;align-items:center;gap:10px';
  const t=document.createElement('span');t.textContent=label;b.appendChild(t);
  const s=document.createElement('span');s.style.cssText='margin-left:auto;color:var(--mut);font-size:15px';if(cnt)s.className='advcnt';b.appendChild(s);
  if(cnt){const c=document.createElement('span');c.innerHTML=CHEV_IC;c.style.cssText='color:var(--mut);display:flex;transform:rotate(-90deg)';b.appendChild(c)}
  b.onclick=()=>fn(b,s);r.appendChild(b);g.appendChild(r);
 };
 row('Mijn advert versturen',async(b,s)=>{b.disabled=true;s.textContent=(await sendAdv())?'Verstuurd ✓':'Mislukt';setTimeout(()=>{s.textContent='';b.disabled=false},3000)},false);
 row('Adverts bekijken',()=>{if(!ovOpen)ovBack=ddType||'';openAdv()},true);
 advCount();
 const n=document.createElement('div');n.className='ddf';n.textContent='Met een advert kunnen anderen jouw naam en sleutel vinden, en alleen dan kunnen ze je een privébericht sturen. Bij een nieuw gesprek sturen we hem automatisch mee.';dd.appendChild(n);n.style.display='none';return n;   // shown with the (i) at the top of the list
}
function buildDm(dd){
 const keep=dd.scrollTop;
 dd.innerHTML='';
 const h=document.createElement('div');h.className='ddh glh';h.appendChild(document.createElement('span')).textContent='Gesprekken';
 const nb=document.createElement('button');nb.type='button';nb.className='dmnew';nb.textContent='+ Nieuw bericht';nb.onclick=openNew;const hr=document.createElement('span');hr.className='hr';hr.appendChild(nb);h.appendChild(hr);dd.appendChild(h);
 const cs=dm.c.filter(c=>c.p===0).sort((a,b)=>(b.t||0)-(a.t||0));
 if(cs.length){
  const g=document.createElement('div');g.className='ddg';dd.appendChild(g);
  cs.forEach(c=>{
   const r=document.createElement('div');r.className='ddr dmrow'+(c.id===dmView?' cur':'');r.style.setProperty('--h',hue(c.n));
   const b=document.createElement('button');b.type='button';b.className='ddp dmp';
   const av=document.createElement('div');av.className='dmav';av.textContent=(Array.from(dmShow(c).replace(/^[#@\s]+/,''))[0]||'?').toUpperCase();
   const bd=document.createElement('div');bd.className='dmb';
   const nm=document.createElement('div');nm.className='dmn';nm.textContent=dmShow(c);
   const px=document.createElement('div');px.className='dmx';
   px.textContent=c.lx!==undefined&&(c.lx||c.l)?(c.lk===1?(c.lf?'✗ ':c.ls>=2?'✓✓ ':'✓ '):'')+c.lx:(c.c?'':'Nog geen berichten');
   bd.appendChild(nm);bd.appendChild(px);
   const mt=document.createElement('div');mt.className='dmt';
   mt.appendChild(document.createElement('span')).textContent=dmWhen(c.t);
   const u=dmUn(c);
   if(u>0){const bb=document.createElement('span');bb.className='cb';bb.textContent=u>99?'99+':u;mt.appendChild(bb)}
   b.appendChild(av);b.appendChild(bd);b.appendChild(mt);
   b.onclick=()=>openDm(c.id);
   r.appendChild(b);
   const x=document.createElement('button');x.type='button';x.className='dds chev'+(dmInfo===c.id?' open':'');x.setAttribute('aria-label','Instellingen van dit gesprek');x.innerHTML=CHEV_IC;x.style.color='var(--mut)';
   x.onclick=()=>{dmInfo=dmInfo===c.id?'':c.id;dmArm=0;buildDD()};
   r.appendChild(x);
   g.appendChild(r);
   if(dmInfo===c.id){
    const ex=document.createElement('div');ex.className='ddx';const ei=document.createElement('div');ei.className='ddxi';ex.appendChild(ei);
    const d=document.createElement('button');d.type='button';d.className='dmdel';d.textContent='Gesprek verwijderen';
    d.onclick=()=>{
     if(Date.now()-dmArm>4000){dmArm=Date.now();d.classList.add('arm');d.textContent='Tik nogmaals om te verwijderen';return}
     dmDel(c);
    };
    if(push.on){   // same place and look as the group menu: push for this conversation on or off
     const pg=document.createElement('div');pg.className='grp';const pr=document.createElement('div');pr.className='shr';
     pr.appendChild(document.createElement('span')).textContent='Push';
     const pl=document.createElement('label');pl.className='sw';const pi=document.createElement('input');pi.type='checkbox';pi.checked=!!push.g['@'+c.id];pl.appendChild(pi);pl.appendChild(document.createElement('span')).className='sl';
     pr.appendChild(pl);pg.appendChild(pr);ei.appendChild(pg);
     pi.onchange=async()=>{const v=pi.checked?1:0;try{const r=await fetch('/api/pushmode',{method:'POST',body:new URLSearchParams({k:'@'+c.id,m:String(v)})});if(!r.ok)throw 0;if(v)push.g['@'+c.id]=1;else delete push.g['@'+c.id]}catch(e){pi.checked=!v}};
    }
    ei.appendChild(d);
    const nt=document.createElement('div');nt.className='dmnote';nt.textContent='De berichten van dit gesprek verdwijnen uit de node en van deze telefoon. Je kunt later opnieuw een gesprek met deze persoon beginnen.';ei.appendChild(nt);
    g.appendChild(ex);
   }
  });
 }else if(!dm.c.some(c=>c.p===1)){
  const e=document.createElement('div');e.className='ddf';e.textContent='Nog geen gesprekken. Tik op + Nieuw bericht om er een te beginnen.';dd.appendChild(e);
 }
 dm.c.filter(c=>c.p===1).forEach(c=>{   // waiting for the advert of this person
  const w=document.createElement('div');w.className='dmwait';
  const r=document.createElement('div');r.className='ddr dmrow';r.style.setProperty('--h',hue(c.n));
  const b=document.createElement('div');b.className='ddp dmp';
  const av=document.createElement('div');av.className='dmav gr';av.textContent=(Array.from(c.n.replace(/^[#@\s]+/,''))[0]||'?').toUpperCase();
  const bd=document.createElement('div');bd.className='dmb';
  const nm=document.createElement('div');nm.className='dmn';nm.textContent=c.n;
  const px=document.createElement('div');px.className='dmx wt';px.textContent='Wacht op advert van '+c.n+'…';
  bd.appendChild(nm);bd.appendChild(px);b.appendChild(av);b.appendChild(bd);r.appendChild(b);
  const key='w:'+c.n;
  const x=document.createElement('button');x.type='button';x.className='dds chev'+(dmInfo===key?' open':'');x.setAttribute('aria-label','Instellingen van dit gesprek');x.innerHTML=CHEV_IC;x.style.color='var(--mut)';
  x.onclick=()=>{dmInfo=dmInfo===key?'':key;dmArm=0;buildDD()};
  r.appendChild(x);w.appendChild(r);
  if(dmInfo===key){
   const ex=document.createElement('div');ex.className='ddx';const ei=document.createElement('div');ei.className='ddxi';ex.appendChild(ei);
   const d=document.createElement('button');d.type='button';d.className='dmdel';d.textContent='Niet meer wachten';
   d.onclick=()=>{
    if(Date.now()-dmArm>4000){dmArm=Date.now();d.classList.add('arm');d.textContent='Tik nogmaals om te stoppen';return}
    dmDel(c);
   };
   ei.appendChild(d);
   const nt=document.createElement('div');nt.className='dmnote';nt.textContent='De node luistert naar een advert van '+c.n+'. Zodra die binnenkomt wordt dit een gewoon gesprek.';ei.appendChild(nt);
   w.appendChild(ex);
  }
  dd.appendChild(w);
 });
 const advNote=advRows(dd);
 const note=document.createElement('div');note.className='ddf';
 note.textContent='De node houdt berichten alleen in het werkgeheugen (weg na een herstart); deze telefoon bewaart een kopie van je gesprekken. De gesprekken zelf (naam en sleutel) blijven op de node bewaard. Maximaal '+(dm.max||6)+' gesprekken.';
note.style.display='none';h.after(note);hr.appendChild(hbtn(note,advNote));
 dd.scrollTop=keep;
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
  if(dmView)setDmView('');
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
function hbtn(target,...more){   // small (i) that shows or hides a help text
 const b=document.createElement('button');b.type='button';b.className='hib';b.innerHTML=INFO_IC;b.setAttribute('aria-label','Uitleg');
 b.onclick=()=>{const show=target.style.display==='none';[target,...more].forEach(x=>{x.style.display=show?'':'none'});b.style.color=show?'var(--acc)':'';ddCurve()};
 return b;
}
const IC=d=>'<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round">'+d+'</svg>';
const COPY_IC=IC('<rect x="9" y="9" width="11" height="11" rx="2.5"/><path d="M5 15V6.5A2.5 2.5 0 0 1 7.5 4H15"/>');
const TRASH_IC=IC('<path d="M4 7h16M10 11v6M14 11v6"/><path d="M6 7l1 12.2A1.8 1.8 0 0 0 8.8 21h6.4a1.8 1.8 0 0 0 1.8-1.8L18 7M9 7V4.6c0-.3.3-.6.6-.6h4.8c.3 0 .6.3.6.6V7"/>');
const PASTE_IC=IC('<rect x="5.5" y="5" width="13" height="16" rx="2.5"/><path d="M9 5v-.6A1.4 1.4 0 0 1 10.4 3h3.2A1.4 1.4 0 0 1 15 4.4V5M9 12h6M9 16h4"/>');
const REF_IC=IC('<path d="M20 11a8 8 0 0 0-14.6-3M4.5 4.5V8H8"/><path d="M4 13a8 8 0 0 0 14.6 3M19.5 19.5V16H16"/>');
const CHECK_HAND='<svg width="23" height="23" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-5px;margin-left:8px;color:var(--acc)"><path d="M4.2 13.2c1.7 1.3 3.2 3 4.4 5 2-4.8 6-10.2 11.6-14.4"/></svg>';
const CHECK_IC='<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-3px;margin-left:8px"><path d="M5 12.5l4.5 4.5L19 7"/></svg>';
let privCh=new Set(),infoOpen=null,ddxAnim=false;
function mk(tag,cls,txt){const e=document.createElement(tag);if(cls)e.className=cls;if(txt!=null)e.textContent=txt;return e}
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
  const pushRow=g=>{   // groups: push only when someone mentions you (@name), also while this group is open
   if(!push.on)return;
   const lb=mk('label','sw'),c=document.createElement('input');c.type='checkbox';c.checked=(n in push.g?push.g[n]:2)!==0;lb.appendChild(c);lb.appendChild(mk('span','sl'));
   row(g,'Push bij @naam',lb);
   c.onchange=async()=>{const v=c.checked?2:0;try{const r=await fetch('/api/pushmode',{method:'POST',body:new URLSearchParams({k:n,m:String(v)})});if(!r.ok)throw 0;push.g[n]=v}catch(e){c.checked=!c.checked}};
  };
  const ntRow=g=>{const lb=mk('label','sw'),c=document.createElement('input');c.type='checkbox';c.checked=!ntMuted(n);lb.appendChild(c);lb.appendChild(mk('span','sl'));row(g,'Meldingen',lb);c.onchange=()=>{ntMute(n,!c.checked);ntInit=false;ntCheck()}};   // only for groups; regions have no messages of their own
  if(t==='ch'&&n==='public'){   // fixed key: nothing to set, only on or off
   const g1=grp(),here=cur.ch==='public';
   const lb=mk('label','sw'),cb=document.createElement('input');cb.type='checkbox';cb.checked=!favs.off.includes('public')||here;cb.disabled=here;lb.appendChild(cb);lb.appendChild(mk('span','sl'));
   row(g1,'Ingeschakeld',lb);
   ntRow(g1);pushRow(g1);
   cb.onchange=()=>{
    favs.off=favs.off.filter(x=>x!=='public');
    if(!cb.checked)favs.off.push('public');
    saveFavs();buildDD();
   };
   body.appendChild(mk('p','shf',here?'Je zit nu in deze groep. Kies eerst een andere groep om het uit te schakelen.':'Uitgeschakeld: berichten van public worden niet meer bewaard of geteld. De groep blijft in de lijst staan om het weer aan te zetten.'));
  }else if(t==='ch'){
   const g1=grp();
   const lb=mk('label','sw'),cb=document.createElement('input');cb.type='checkbox';cb.checked=priv;lb.appendChild(cb);lb.appendChild(mk('span','sl'));
   row(g1,'Privégroep',lb);
   ntRow(g1);pushRow(g1);
   cb.onchange=async()=>{
    cb.disabled=true;
    try{await keyCall(n,cb.checked?'new':'');if(cb.checked)privCh.add(n);else privCh.delete(n);if(keyChanged(n))return;note=''}catch(e){note=e.message}
    draw();
   };
   if(!priv&&note)body.appendChild(mk('p','shf',note));
   if(priv){   // key, copy and wipe only show while the switch is on
   const glk=mk('div','gl glh');glk.appendChild(mk('span',null,'Sleutel'));
   const help=mk('p','shf hlp',priv?'Wie deze sleutel heeft, kan meelezen en schrijven in deze groep. Tik op de sleutel om een andere in te voeren. Met de prullenbak wis je hem; daarna kun je een sleutel plakken of een nieuwe maken.':'Plak een sleutel van iemand anders, of maak met de cirkelpijlen zelf een sleutel.');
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
     if(Date.now()-armKey>4000){armKey=Date.now();del.classList.add('arm');say('Tik nogmaals om de sleutel te wissen. Zonder sleutel kun je deze groep niet meer lezen, tenzij je de sleutel opnieuw invoert.');setTimeout(()=>del.classList.remove('arm'),4000);return}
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
   {
    const g3=grp();
    const d=row(g3,t==='ch'?'Groep verwijderen':'Regio verwijderen',null,'shd');
    d.onclick=async()=>{
     if(Date.now()-armDel>4000){armDel=Date.now();d.firstChild.textContent='Tik nogmaals om te wissen';return}
     const here=n===cur[t];   // you are in it: step out first (a group goes to another group you have, or public if there is none; a region to no scope), afterwards the list opens so you can pick another
     if(here){
      closeInfo();
      const alt=t==='ch'?([...favs.ch,...favs.wl.ch].find(x=>x!==n&&!isOff(x))||'public'):'';   // another group you have; public only when there is none (public switched off stays off as long as another group exists)
      if(t==='ch'&&dmView){cur.ch=alt;try{await fetch('/api/switch',{method:'POST',body:new URLSearchParams({channel:alt})})}catch(e){}}
      else await doSwitch(t,alt);
     }
     forget(t,n);
     if(t==='ch'){delete hist[n];try{localStorage.removeItem('dwst.h.'+n)}catch(e){}if(privCh.has(n)){privCh.delete(n);try{await keyCall(n,'')}catch(e){}}}
     closeInfo();
     if(here&&!(t==='ch'&&dmView))openDD(t);else buildDD();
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
function ddCurve(){   // a purple line along the foot of the sheet (phone) or round the bottom-right corner of the list (wide); only where the list leaves room
 const d=$('dd'),l=d.lastElementChild;
 const room=l?d.clientHeight-(l.getBoundingClientRect().bottom-d.getBoundingClientRect().top+d.scrollTop):0;   // measured against the list itself: in the wide layout it is not the offset parent of its rows
 d.classList.toggle('cv',!!l&&room>(wide()?100:130));   // the wide curve is 110 px high and fades out at the top, so a little less room is enough
}
function buildDD(){if(dmMode())buildDm($('dd'));else buildInto(ddType,$('dd'));if(wide())dmTabs($('dd'));if(wrg)buildInto('rg',$('rgp'));ddCurve()}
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
  if(t==='rg'&&n===cur[t]){const ck=document.createElement('span');ck.innerHTML=CHECK_HAND;b.appendChild(ck)}   // regions: the tick shows which one is active
  if(t==='ch'&&privCh.has(n)){const lk=document.createElement('span');lk.innerHTML=LOCK_IC;lk.style.color='var(--mut)';b.appendChild(lk)}
  const nw=t=='ch'?fresh(n):cnt[n];
  if(n&&nw>0&&t=='ch'){   // regions only limit how far a message goes: nothing to count there. Groups: the count as a purple badge, like on the Groepen | Berichten chips; underneath only when it was heard
   const bd=document.createElement('span');bd.className='cb';bd.textContent=nw>99?'99+':nw;
   bd.setAttribute('aria-label',nw+(t=='ch'?(nw==1?' bericht':' berichten'):(nw==1?' pakket':' pakketten'))+' gehoord');
   b.appendChild(bd);
   const ag=ago(age[n]);if(ag){const m=document.createElement('small');m.textContent=ag;b.appendChild(m)}
  }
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
  sec('Groepen',[...(cur[t]&&!shown.has(cur[t])&&!offP?[cur[t]]:[]),...fav,...heard,...before,...wl,...(offP?['public']:[])]);
 }else{
  if(cur[t]&&!shown.has(cur[t]))sec('Huidig',[cur[t]]);
  sec('Favorieten',fav);
  sec('Gehoord op de radio',heard);
  sec('Eerder gehoord',before);
  sec('Eerder gebruikt',wl);
 }
 if(!fav.length&&!heard.length&&!before.length&&!wl.length){
  const e=document.createElement('div');e.className='ddf';e.textContent='Nog niets gehoord. Zodra er pakketten van een '+(t=='ch'?'groep':'regio')+' binnenkomen, verschijnt die hier vanzelf.';dd.appendChild(e);
 }
 const f=document.createElement('form');f.className='ddn';
 const i=document.createElement('input');i.placeholder=t=='ch'?'naam, bv. test':'regio, bv. nl-ut';i.autocapitalize='off';
 const g=document.createElement('button');g.type='submit';g.textContent='Ga';
 f.appendChild(i);f.appendChild(g);
 f.onsubmit=e=>{e.preventDefault();const n=normN(t,i.value);if(n)doSwitch(t,n,true)};
 if(!lkOn&&t!=='ch')dd.appendChild(f);   // groups: the + Nieuwe groep button in the heading; regions keep the field
 const nbg=document.createElement('button');nbg.type='button';nbg.className='dmnew';nbg.textContent='+ Nieuwe groep';nbg.onclick=openNewGrp;
 const note=document.createElement('div');note.className='ddf';
 note.textContent=t=='ch'?'Je groepen blijven ook op de achtergrond bewaard (max. 8, samen 200 berichten). Is het vol, dan gaan eerst de oudste berichten van gewone groepen weg, dan van favorieten. Onbekend verkeer: '+seen.oc+'.'
  :'Zonder scope: '+seen.ur+' · andere scope: '+seen.sr+'.';
 if(lkOn)note.textContent='🔒 Vergrendeld: je kunt wisselen tussen de bekende '+(t=='ch'?'favoriete groepen':'regio\'s')+'. Nieuwe toevoegen kan pas na unlock.';
 if(firstH&&!lkOn){   // the explanation sits behind a small (i) in the first heading
  firstH.className+=' glh';firstH.textContent='';firstH.appendChild(document.createElement('span')).textContent=firstH.dataset.t||'';
  note.style.display='none';firstH.after(note);
  if(t==='ch'){const rt=document.createElement('span');rt.className='hr';rt.appendChild(nbg);rt.appendChild(hbtn(note));firstH.appendChild(rt)}
  else firstH.appendChild(hbtn(note));
 }else{
  if(t==='ch'&&!lkOn){const w=document.createElement('div');w.className='ddh glh';w.appendChild(document.createElement('span')).textContent='Groepen';w.appendChild(nbg);dd.insertBefore(w,dd.firstChild)}
  dd.appendChild(note);
 }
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
 readFlush();markSeen();ddType=t;document.body.classList.add('ddopen');chips();
 const rank=()=>{ddRank={};(seen[t]||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})};
 rank();buildDD();ddTouched=false;
 const hh=document.querySelector('header').offsetHeight;
 $('dd').style.top=(hh+10)+'px';$('ddb').style.top=hh+'px';
 if($('dd').style.display!=='block'||$('dd').classList.contains('out')){   // not open yet, or still sliding out
  $('dd').classList.remove('out');$('ddb').classList.remove('out');
  $('dd').style.display='block';$('ddb').style.display='block';
 }
 ddCurve();   // only now the sheet has a height to measure
 await refreshSeen();
 if(ddType===t&&!ddTouched){rank();buildDD()}
}
['touchstart','pointerdown','focusin'].forEach(ev=>$('dd').addEventListener(ev,()=>{ddTouched=true},{passive:true}));
function closeDD(){
 if(wide()){closeRg();ddType='ch';infoOpen=null;chips();buildDD();return}
 const was=$('dd').style.display==='block';
 ddType='';infoOpen=null;document.body.classList.remove('ddopen');chips();refreshSeen();renewMark();   // an unfolded channel is folded again for the next time
 clearTimeout(ddOut);
 if(!was){$('dd').style.display='none';$('ddb').style.display='none';return}
 $('dd').classList.add('out');$('ddb').classList.add('out');
 ddOut=setTimeout(()=>{$('dd').style.display='none';$('ddb').style.display='none';$('dd').classList.remove('out');$('ddb').classList.remove('out')},170);
}
$('bk').onclick=()=>{if(ddType)closeDD();else openDD(dmView?'dm':'ch')};   // in the chat: the list; in a list: back to the chat
$('chRg').onclick=()=>openDD('rg');
$('chCh').onclick=()=>{
 if(dmView&&(wide()||!ddType)){if(!ovOpen)openDmInfo(dmView);return}
 if(ddType==='dm')switchDD('ch');else if(ddType==='ch'&&!wide())closeDD();
};   // in a conversation: the name opens the contact card   // the chosen chip again: back to the chat
$('chDm').onclick=()=>{if(ddType==='ch')switchDD('dm');else if(ddType==='dm')closeDD()};
$('ddb').onclick=closeDD;

/* sending */
$('go').onpointerdown=e=>e.preventDefault();   // keep the keyboard open
$('snd').onsubmit=async e=>{
 e.preventDefault();const t=txt.value.trim();if(!t||$('go').disabled)return;
 const g=$('go');g.classList.remove('fly');void g.offsetWidth;g.classList.add('fly');setTimeout(()=>g.classList.remove('fly'),520);   // the arrow flies off and a new one comes in
 const r=await fetch(dmView?'/api/dm':'/api/send',{method:'POST',body:new URLSearchParams(dmView?{id:dmView,text:t,t:Math.floor(Date.now()/1000)}:{text:t,t:Math.floor(Date.now()/1000)})});
 if(r.ok){readAll();txt.value='';grow();ac.hidden=true;stick=true;fast=Date.now()+30000;txt.focus();poll();setTimeout(poll,150);setTimeout(poll,400);setTimeout(poll,900)}
 else alert(await r.text());
};

/* @name suggestions: recently seen senders, the newest at the bottom (next to the keyboard) */
function acUpdate(){
 if(isDm()){ac.hidden=true;return}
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
   - in the chat to the right: out of the chat, to the list (Groepen, or Berichten when you are in a conversation)
   - in the list (phone): Groepen to the left = Berichten, Berichten to the right = Groepen
   The first 24 px of the screen are left to iOS (its own back swipe). */
(function(){
 let x0=0,y0=0,mode='',row=null,hint=null,dx=0,ok=false;
 const TH=64,MAX=96;
 const done=()=>{if(row){row.classList.add('swr');const d=row.querySelector('.msg');if(d){d.style.transform='';setTimeout(()=>{d.style.willChange=''},260)}if(hint){hint.style.opacity=0;const h=hint,r=row;setTimeout(()=>{h.remove();r.classList.remove('swr')},260)}}row=null;hint=null;mode=''};
 const QN=8;   // characters of the original that go in <Re: …>
 document.querySelector('#rb button').onclick=()=>{const m=qsplit(txt.value);if(m)txt.value=m.m+m.rest;rbWho='';grow();txt.focus()};
 txt.addEventListener('input',rbSync);
 function reply(n,body){
  const o=qsplit(String(body||'')),plain=o?o.m+o.rest:String(body||'');
  const orig=Array.from(plain.replace(/^(@\[[^\]]+\]\s*)+/,'').replace(/[<>\s]+/g,' ').trim()).slice(0,QN).join('').trim();
  let v=txt.value;const m=qsplit(v);if(m)v=m.m+m.rest;   // a new swipe replaces the earlier quote
  const lm=/^(?:@\[[^\]]+\]\s*)*/.exec(v)[0];let lead=lm,rest=v.slice(lm.length);
  if(isDm()){lead=''}   // one person: no @name
  else if(lead.indexOf('@['+n+']')<0)lead+='@['+n+'] ';
  else if(lead&&!/\s$/.test(lead))lead+=' ';
  txt.value=lead+(orig?'<Re: '+orig+'> ':'')+rest;rbWho=orig?n:'';grow();   // @name first, then <quote>, then your text
  const q=txt.value.length;txt.setSelectionRange(q,q);txt.focus();
 }
 window.ctxReply=reply;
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
   if(mode==='h'&&row&&dx<0){hint=document.createElement('div');hint.className='swh';hint.textContent='↩';row.appendChild(hint)}
  }
  if(mode!=='h'||!row||!hint)return;
  const m=Math.min(-dx,MAX),pull=m>TH?TH+(m-TH)*.25:m;   // a little resistance past the threshold
  row.classList.remove('swr');const d=row.querySelector('.msg');if(d){d.style.willChange='transform';d.style.transform='translateX('+(-Math.max(0,pull))+'px)'}   // its own layer only while it moves
  hint.style.opacity=Math.min(1,m/TH);hint.style.transform='scale('+(.5+Math.min(1,m/TH)*(m>=TH?.6:.5))+')';hint.classList.toggle('on',m>=TH);
 },{passive:true});
 document.addEventListener('touchend',()=>{
  if(!ok||mode!=='h'){done();return}
  const r=row,go=hint&&-dx>=TH;
  if(go&&r&&r.dataset.who){reply(r.dataset.who,r.dataset.q)}
  else if(!wide()&&!ddType&&dx>=TH)openDD(dmView?'dm':'ch');
  else if(!wide()&&ddType==='ch'&&-dx>=TH)switchDD('dm');   // in the lists: Groepen -> Berichten to the left, back to the right
  else if(!wide()&&ddType==='dm'&&dx>=TH)switchDD('ch');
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
  if(ddType)requestAnimationFrame(ddCurve);   // the keyboard or a turn of the phone changes the room
 const h=vv?vv.height:innerHeight,top=vv?vv.offsetTop:0;
 document.body.style.height=h+'px';document.body.style.top=top+'px';
 window.scrollTo(0,0);
 follow(450);
}
addEventListener('scroll',()=>window.scrollTo(0,0));
// after "Opslaan en herstarten": a calm screen; the page reloads by itself as soon as the node answers again
function rsScreen(){
 document.body.style.cssText='height:100%;top:0';
 document.body.innerHTML='<div class="rs"><div class="rsc"><div class="rsp"></div><h2>Opgeslagen</h2><p>De node herstart. Deze pagina laadt vanzelf opnieuw zodra hij weer klaar is.</p><small>Bij nieuw wifi: zoek het nieuwe adres of ga naar mc7580.local</small></div></div>';
 const go=async()=>{try{const c=new AbortController();setTimeout(()=>c.abort(),2000);const r=await fetch('/api/state',{cache:'no-store',signal:c.signal});if(r.ok){location.reload();return}}catch(e){}setTimeout(go,1500)};
 setTimeout(go,5000);
}
$('ovc').addEventListener('focusin',e=>{   // the sheet is shorter while the keyboard is up: bring the field into view once it has settled
 const t=e.target;if(!t.matches||!t.matches('input,textarea,select'))return;
 [350,800].forEach(ms=>setTimeout(()=>{if(document.activeElement===t)t.scrollIntoView({block:'center',behavior:'smooth'})},ms));
});
if(vv){vv.addEventListener('resize',fit);vv.addEventListener('scroll',fit)}
else addEventListener('resize',fit);
addEventListener('orientationchange',()=>setTimeout(fit,300));
txt.addEventListener('focus',()=>{fit();setTimeout(fit,100);setTimeout(fit,400)});
txt.addEventListener('blur',()=>{ac.hidden=true;setTimeout(fit,100)});
L.addEventListener('scroll',()=>{if(anim)return;const d=L.scrollHeight-L.scrollTop-L.clientHeight;stick=d<80;$('dn').classList.toggle('show',d>240)});
L.addEventListener('scroll',()=>{if(rtq)return;rtq=true;requestAnimationFrame(()=>{rtq=false;readTick();nwUpdate()})},{passive:true});
setInterval(readTick,2000);

/* Meldingen: the number of unread messages in the tab title, a short tone, and (where the browser allows it) a pop-up when something new arrives while you are not looking at the page. */
const NT0=document.title;let ntLast=0,ntInit=false,ntAc=null;
const ntOn=()=>{try{return localStorage.getItem('dwst_ntf')==='1'}catch(e){return false}};
const ntPop=()=>window.isSecureContext&&'Notification' in window;
const ntAway=()=>document.hidden||!document.hasFocus();
/* iPhone: sound only works after a touch of the page, and 'playback' lets the tone through the silent switch; so the audio is prepared on every touch while notifications are on */
function ntUnlock(){if(!ntOn())return;try{if(navigator.audioSession)navigator.audioSession.type='playback';ntAc=ntAc||new (window.AudioContext||window.webkitAudioContext)();if(ntAc.state!=='running')ntAc.resume()}catch(e){}}
['touchend','pointerup','keydown'].forEach(ev=>addEventListener(ev,ntUnlock,{passive:true}));
function ntBeep(){try{ntAc=ntAc||new (window.AudioContext||window.webkitAudioContext)();if(ntAc.state==='suspended')ntAc.resume();const o=ntAc.createOscillator(),g=ntAc.createGain(),t=ntAc.currentTime;o.type='sine';o.frequency.value=880;g.gain.setValueAtTime(.0001,t);g.gain.exponentialRampToValueAtTime(.2,t+.02);g.gain.exponentialRampToValueAtTime(.0001,t+.35);o.connect(g);g.connect(ntAc.destination);o.start(t);o.stop(t+.4)}catch(e){}}
/* groups you turned notifications off for (the list is kept in this browser): they still show their badge, but add nothing to the title, tone or pop-up */
const ntM=()=>{try{return JSON.parse(localStorage.getItem('dwst_ntm')||'[]')}catch(e){return[]}};
const ntMuted=n=>ntM().includes(n);
function ntMute(n,m){const a=ntM().filter(x=>x!==n);if(m)a.push(n);try{localStorage.setItem('dwst_ntm',JSON.stringify(a.slice(-50)))}catch(e){}}
function ntCnt(){
 const away=ntAway();
 const g=(seen.ch||[]).reduce((a,x)=>a+(ntMuted(x.n)||(!away&&!dmView&&x.n===cur.ch)?0:fresh(x.n)),0);
 const d=dm.c.reduce((a,c)=>a+(c.p===0&&(away||c.id!==dmView)?dmUn(c):0),0);
 return g+d;
}
function ntCheck(){
 if(!ntOn()){if(document.title!==NT0)document.title=NT0;ntInit=false;return}
 const n=ntCnt();
 document.title=(n>0?'('+(n>99?'99+':n)+') ':'')+NT0;
 if(ntInit&&n>ntLast){
  ntBeep();
  if(ntPop()&&Notification.permission==='granted'){try{const x=new Notification('MC7580',{body:n===1?'1 nieuw bericht':n+' nieuwe berichten',tag:'mc7580'});x.onclick=()=>{window.focus();x.close()}}catch(e){}}
 }
 ntInit=true;ntLast=n;
}
function ntHint(){
 let t='Toont het aantal ongelezen berichten in de tabtitel en speelt een korte toon bij nieuwe berichten die je nog niet zag. Werkt alleen zolang deze pagina open staat. ';
 if(!ntPop())t+='Een pop-up kan op dit adres niet: de browser staat dat alleen toe op een beveiligd adres (https). Op een laptop met Chrome kun je dit adres toestaan via chrome://flags/#unsafely-treat-insecure-origin-as-secure. Op iPhone zijn pop-ups voor deze pagina niet mogelijk.';
 else t+=Notification.permission==='granted'?'Pop-ups staan aan.':Notification.permission==='denied'?'Pop-ups zijn in de browser geblokkeerd.':'Bij het aanzetten vraagt de browser toestemming voor pop-ups.';
 t+=' Een bericht waarin iemand jou met @naam noemt, geeft altijd de toon, ook als je die groep open hebt. Per groep kun je meldingen uitzetten: klap de groep open in de groepenlijst.';
 $('ntfH').textContent=t;
}
$('f_ntf').checked=ntOn();ntHint();
$('f_ntf').onchange=()=>{
 try{localStorage.setItem('dwst_ntf',$('f_ntf').checked?'1':'0')}catch(e){}
 if($('f_ntf').checked){ntBeep();if(ntPop()&&Notification.permission==='default')Notification.requestPermission().then(ntHint)}
 ntInit=false;ntCheck();ntHint();
};
/* push (ntfy): the node tells your phone that something arrived; only "Je bent genoemd in #groep", never the text. Off and empty until you fill it in. */
let push={on:0,s:'',t:'',g:{},r:''},pushReady=false,pushInit=false;
async function loadPush(){try{const r=await fetch('/api/push',{cache:'no-store'});if(!r.ok)return;push=await r.json();pushReady=true;pushUi()}catch(e){}}
function pushUi(){
 const sw=$('f_push');if(!sw)return;
 if(!pushInit){pushInit=true;sw.checked=!!push.on;$('f_ps').value=push.s||'';$('f_pt').value=push.t||''}   // what you type is never overwritten by an answer from the node
 else if(push.on)sw.checked=true;
 $('cfg').classList.toggle('pon',sw.checked);
 let t='Stuurt een melding naar de ntfy-app op je telefoon, ook als deze pagina dicht is. Er gaat alleen een korte tekst weg zoals "Je bent genoemd in #naam" of "Nieuw privébericht": nooit de tekst van het bericht of de naam van de afzender. Zonder server en topic doet de node niets met internet. ';
 t+='Vul de server in (bijvoorbeeld ntfy.sh, of je eigen server) en kies een eigen topic: iedereen die het topic kent kan de meldingen lezen, dus maak het lang en moeilijk te raden. Installeer de ntfy-app en abonneer je op hetzelfde topic. De verbinding is versleuteld, maar de node controleert het certificaat van de server niet. ';
 t+=push.on?'Bij een groep krijg je alleen een melding als iemand jou met @naam noemt, ook als je die groep open hebt; uitzetten kan in het uitklapmenu van de groep. Een privégesprek zet je aan in het uitklapmenu van het gesprek.':'Als het aan staat, verschijnt er per groep en per gesprek een schakelaar voor push.';
 $('pushH').textContent=t;
}
async function pgSave(){
 if(!pushReady){$('pushH').textContent='De node antwoordt nog niet; probeer het zo opnieuw.';loadPush();return}   // never send "off and empty" before the node has told what it has
 const on=$('f_push').checked&&$('f_ps').value.trim()&&$('f_pt').value.trim();
 if((on?1:0)===(push.on?1:0)&&$('f_ps').value.trim()===(push.s||'')&&$('f_pt').value.trim()===(push.t||''))return;   // nothing changed
 try{
  const r=await fetch('/api/push',{method:'POST',body:new URLSearchParams({on:on?'1':'0',s:$('f_ps').value.trim(),t:$('f_pt').value.trim()})});
  if(!r.ok){$('pushH').textContent=await r.text();return}
 }catch(e){$('pushH').textContent='Geen verbinding met de node.';return}
 await loadPush();
}
$('f_push').onchange=()=>{$('cfg').classList.toggle('pon',$('f_push').checked);pgSave()};
$('f_ps').onchange=$('f_pt').onchange=pgSave;
$('pushTb').onclick=async()=>{
 const b=$('pushTb');b.disabled=true;b.textContent='Bezig…';
 const done=t=>{b.textContent=t;setTimeout(()=>{b.textContent='Stuur testmelding';b.disabled=false},3500)};
 try{
  const r=await fetch('/api/pushtest',{method:'POST'});
  if(!r.ok){done(await r.text());return}
  for(let i=0;i<28;i++){
   await new Promise(f=>setTimeout(f,1000));
   const g=await fetch('/api/push',{cache:'no-store'});if(!g.ok)continue;push=await g.json();
   if(push.r){done(push.r==='ok'?'Verstuurd ✓':push.r==='geen verbinding'?'Geen verbinding met de server':'Server zegt: '+push.r);return}
  }
  done('Duurt te lang; kijk in de Log');
 }catch(e){done('Geen verbinding met de node')}
};
['focus','blur'].forEach(ev=>addEventListener(ev,()=>setTimeout(ntCheck,50)));
document.addEventListener('visibilitychange',()=>setTimeout(ntCheck,50));
setInterval(()=>{if(ntOn()&&document.hidden&&Date.now()-seenT>9000)refreshSeen()},5000);   // a hidden tab does not poll by itself

/* right-click on a message (mouse only): reply, details, copy */
(function(){
 if(!matchMedia('(pointer:fine)').matches)return;
 let cm=null;
 const close=()=>{if(cm){cm.remove();cm=null}};
 const copy=t=>{if(navigator.clipboard&&window.isSecureContext)return navigator.clipboard.writeText(t).catch(()=>{});const a=document.createElement('textarea');a.value=t;a.style.cssText='position:fixed;opacity:0';document.body.appendChild(a);a.select();try{document.execCommand('copy')}catch(e){}a.remove()};
 document.addEventListener('contextmenu',e=>{
  close();
  const r=e.target.closest&&e.target.closest('#list .row');
  if(!r||e.target.closest('a,input,textarea')||String(getSelection()))return;
  const it=[],tx=r.querySelector('.txt');
  if(r.dataset.who)it.push(['Reageren',()=>window.ctxReply&&ctxReply(r.dataset.who,r.dataset.q)]);
  if(r.dataset.mid)it.push(['Bericht details',()=>showMsg(+r.dataset.mid)]);
  if(tx)it.push(['Kopieer tekst',()=>copy(tx.innerText)]);
  if(!it.length)return;
  e.preventDefault();
  cm=document.createElement('div');cm.id='cm';
  it.forEach(x=>{const b=document.createElement('button');b.type='button';b.textContent=x[0];b.onclick=()=>{close();x[1]()};cm.appendChild(b)});
  document.body.appendChild(cm);
  cm.style.left=Math.max(6,Math.min(e.clientX,innerWidth-cm.offsetWidth-6))+'px';
  cm.style.top=Math.max(6,Math.min(e.clientY,innerHeight-cm.offsetHeight-6))+'px';
 });
 document.addEventListener('mousedown',e=>{if(cm&&!cm.contains(e.target))close()});
 document.addEventListener('keydown',e=>{if(e.key==='Escape')close()});
 addEventListener('blur',close);addEventListener('resize',close);document.addEventListener('scroll',close,true);
})();
$('nw').onpointerdown=e=>e.preventDefault();
$('nw').onclick=()=>{if(!newRow)return;newSeen=true;$('nw').classList.remove('show');stick=false;L.scrollTo({top:L.scrollTop+newRow.getBoundingClientRect().top-L.getBoundingClientRect().top-10,behavior:'smooth'})};
$('dn').onpointerdown=e=>e.preventDefault();   // keep the keyboard as it is
$('dn').onclick=()=>{stick=true;L.scrollTo({top:L.scrollHeight,behavior:'smooth'})};

function tick(){(document.hidden?Promise.resolve():poll()).finally(()=>setTimeout(tick,document.hidden?10000:Date.now()<fast?1000:3000))}
document.addEventListener('visibilitychange',()=>{if(!document.hidden){poll();state();
 if(ddType){   // the list stood open while the page slept: sort it again by the newest message (nobody is touching it now)
  ddTouched=false;
  refreshSeen().then(()=>{if(ddType&&!ddTouched){ddRank={};(seen[ddType]||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a});buildDD()}});
 }}});
async function bootList(){await refreshSeen();if(ddType||ovOpen)return;if((seen.ch||[]).some(x=>x.n!==cur.ch&&fresh(x.n)>0))openDD('ch')}
fit();loadPush();loadFavs().then(()=>{if(wide()){ddType='ch';chips();buildDD()}sendWatch();return state()}).then(tick).then(bootList);setInterval(()=>{if(!document.hidden)state()},5000);
MQ.onchange=()=>{closeRg();const d=$('dd');document.body.classList.remove('ddopen');d.classList.remove('out');$('ddb').classList.remove('out');$('ddb').style.display='none';infoOpen=null;if(wide()){ddType='ch';chips();buildDD()}else{ddType='';chips();d.style.display='none'}};   // window made wider or narrower
document.addEventListener('pointerdown',e=>{if(wrg&&!e.target.closest('#rgp,#chRg'))closeRg()});
addEventListener('keydown',e=>{if(e.key==='Escape'&&wrg)closeRg()});
setTimeout(()=>document.body.classList.remove('boot'),2500);   // slow node: show the page anyway

// ---- repeaters: talks to the node (/api/rpt). One request at a time; the node never waits, we ask again until it has the answer ----
const rpNbC={},rpStC={},rpPC={};   // last neighbour answer per repeater, kept while the page is open
function rpX(){   // top left: a cross, but inside one repeater (or its login / route screen) a back arrow
 const x=$('ovx'),inRp=ovMode==='cfg'&&rpCur&&!$('rp').hidden;
 $('rptabs').style.display=inRp?'none':'';   // inside one repeater the Node | Repeaters switch is not needed: more room
 if(x.dataset.b===(inRp?'1':'0'))return;x.dataset.b=inRp?'1':'0';
 x.setAttribute('aria-label',inRp?'Terug':'Sluiten');
 x.innerHTML='<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+(inRp?'M15 5l-7 7 7 7':'M6 6l12 12M18 6L6 18')+'"/></svg>';
}
let rpCur=null,rpTabN=0,rpTok=0,rpBusy=false;
const rpOn=()=>{try{return localStorage.getItem('dwst_rpt')==='1'}catch(e){return false}};   // Repeaterbeheer has its own switch in the Expert group, it works with Expert off too
let rpo={};try{rpo=JSON.parse(localStorage.getItem('dwst_rpo')||'{}')}catch(e){}   // your own repeaters: key (8 hex) -> {n} ; the password is never kept
let rpv={};try{rpv=JSON.parse(localStorage.getItem('dwst_rpv')||'{}')}catch(e){}   // route per repeater: key (8 hex) -> hash byte (2 hex) of the repeater in between
const rpvSave=()=>{try{localStorage.setItem('dwst_rpv',JSON.stringify(rpv))}catch(e){}};
const rpoSave=()=>{try{localStorage.setItem('dwst_rpo',JSON.stringify(rpo))}catch(e){}};
let rpSv={};   // repeaters whose admin password the node keeps (first 8 characters of the key); the password itself never comes back to the page
async function rpSvLoad(){try{const r=await fetch('/api/rptpw',{cache:'no-store'});if(r.ok){const l=await r.json();rpSv={};l.forEach(x=>{rpSv[x]=1})}}catch(e){}}
async function rpPwSave(kf,pw){try{await fetch('/api/rptpw',{method:'POST',body:new URLSearchParams({k:kf,pw:pw})})}catch(e){}await rpSvLoad()}
const rpN=n=>Number(n).toLocaleString('nl-NL');
const rpD=(x,d)=>Number(x).toFixed(d).replace('.',',');
function rpDur(s){const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return d?d+' d '+h+' u '+m+' m':h?h+' u '+m+' m':m?m+' m':Math.floor(s)+' s'}
function rpApply(){const on=rpOn();let st=false;try{st=localStorage.getItem('dwst_rpt')==='1'}catch(e){}$('f_rpt').checked=st;$('rptabs').hidden=!on;rpTab(0)}
function rpTab(n){rpTok++;$('cfg').classList.remove('tmode');$('cfg').classList.toggle('rpm',!!n);$('rp').hidden=!n;const b=$('rptabs').children;b[0].classList.toggle('on',!n);b[1].classList.toggle('on',!!n);if(n){rpCur=null;rpList()}rpX()}
const RPCH='<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" style="color:var(--mut);flex:none"><path d="m9 6 6 6-6 6"/></svg>';
function rpRow(l,name,sub,tag,key){return '<div class="rr" data-k="'+esc(key)+'"><div class="rb"><b><span class="nm">'+esc(name)+'</span>'+tag+'</b><small>'+esc(sub)+'</small></div>'+RPCH+'</div>'}
// ask the node and wait for the answer; null = could not ask (message in rpErr)
let rpErr='';
async function rpReq(op,kf,a,sv){
 let j=await rpReq0(op,kf,a,sv);const k8=kf.slice(0,8);
 let m=j?(j.st===3?(j.err||''):''):rpErr;
 // the repeater forgot us (it restarted) and the node keeps the password: log in again by itself and ask once more
 if(op!=='login'&&/inloggen/i.test(m)&&rpSv[k8]){const l=await rpReq0('login',kf,'',true);if(l&&l.st===2&&l.role>=2){delete rpLost[k8];j=await rpReq0(op,kf,a);m=j?(j.st===3?(j.err||''):''):rpErr}}
 // the node forgot our login (it restarted): drop the "ingelogd" state and show Beheer again
 if(op!=='login'&&/inloggen/i.test(m)&&rpo[k8]&&!rpo[k8].g&&!rpLost[k8]){rpLost[k8]=true;delete rpStC[k8];if(rpCur===k8)setTimeout(()=>{if(rpCur===k8)rpDet(k8,0)},1800)}
 return j;
}
async function rpReq0(op,kf,a,sv){
 const k8=kf.slice(0,8);
 rpErr='';
 let r;
 try{r=await fetch('/api/rpt',{method:'POST',body:new URLSearchParams({op:op,k:kf,a:a||'',v:rpv[k8]||'',s:sv?'1':''})})}catch(e){rpErr='Geen verbinding met de node';return null}
 if(!r.ok){let m='Het lukte niet';try{m=(await r.json()).err||m}catch(e){}rpErr=m.trim();return null}
 const t0=Date.now();
 let w=350;   // first look quickly, then every half second (the node only reads a flag, this costs it nothing)
 while(Date.now()-t0<45000){
  await new Promise(z=>setTimeout(z,w));w=500;
  try{const g=await fetch('/api/rpt');if(!g.ok)continue;const j=await g.json();
   if(j.st===2||j.st===3){if(j.k!==k8)continue;return j}
  }catch(e){}
 }
 rpErr='De node gaf geen antwoord';return null;
}
let rpF={q:'',m:'all'};   // filter of the list: name search and all / direct / last hour
const RPOLD=8*86400;   // flood adverts go at most every 168 h (7 days): older than 8 days = gone
const rpH=o=>o.h==null?9:o.h,rpHs=h=>h==null?'':h===0?' · direct':' · '+h+(h===1?' hop':' hops');
function rpNear(){
 const now=Math.floor(Date.now()/1000),q=rpF.q.trim().toLowerCase();
 return Object.keys(adv).filter(k=>adv[k].y===2&&!rpo[k.slice(0,8)]&&now-(adv[k].t||0)<RPOLD).map(k=>Object.assign({k:k},adv[k])).filter(o=>
  rpH(o)<=3&&(!q||String(o.n||'').toLowerCase().includes(q))&&(rpF.m==='all'||(rpF.m==='dir'&&o.h===0)||(rpF.m==='hr'&&now-(o.t||0)<3600))).sort((a,b)=>rpH(a)-rpH(b)||(b.t||0)-(a.t||0));   // closest first: direct, then 1 hop, 2, 3
}
function rpFill(){
 const now=Math.floor(Date.now()/1000),l=rpNear(),all=Object.keys(adv).filter(k=>adv[k].y===2&&!rpo[k.slice(0,8)]&&rpH(adv[k])<=3&&now-(adv[k].t||0)<RPOLD).length;
 let h='';
 if(l.length){h='<div class="grp" style="padding:0">';l.slice(0,40).forEach(o=>{h+=rpRow(String(o.n||'?')[0],o.n||'?','advert '+ago(now-(o.t||0))+rpHs(o.h),'',o.k.slice(0,8))});h+='</div>';if(l.length>40)h+='<p class="cfh">De eerste 40 van '+l.length+'. Zoek op naam om verder te kijken.</p>'}
 else h=all?'<p class="cfh">Geen repeaters gevonden. Pas de zoekopdracht of het filter aan.</p>':'<p class="cfh">Nog geen repeaters gehoord. Wacht tot een repeater een advert stuurt.</p>';
 $('rpL').innerHTML=h;$('rpN').textContent=all?(l.length===all?all:l.length+' van '+all):'';
}
function rpList(){
 rpSvLoad();
 $('cfg').classList.remove('tmode');rpCur=null;rpTok++;rpBusy=false;rpX();
 const now=Math.floor(Date.now()/1000),heard={};
 Object.keys(adv).filter(k=>adv[k].y===2).forEach(k=>{heard[k.slice(0,8)]=Object.assign({k:k},adv[k])});
 const own=Object.keys(rpo).sort((a,b)=>(rpo[a].g?1:0)-(rpo[b].g?1:0));
 let h='';
 if(own.length){h+='<div class="gl">Jouw repeaters</div><div class="grp" style="padding:0">';own.forEach(k=>{const o=heard[k];h+=rpRow(String(rpo[k].n||'?')[0],rpo[k].n||'?',o?'gehoord '+ago(now-(o.t||0))+rpHs(o.h):'nu niet gehoord',rpo[k].g?'<span class="tag">Gast</span>':'<span class="tag ad">Beheer</span>',k)});h+='</div>'}
 h+='<div class="gl">Gehoord in de buurt <span id="rpN"></span></div><div class="rpf"><input type="search" id="rpQ" placeholder="Zoek op naam" aria-label="Zoek repeater" autocomplete="off" autocapitalize="off" value="'+esc(rpF.q)+'"><div class="rpfc">'
  +[['all','Alle'],['dir','Direct'],['hr','Laatste uur']].map(x=>'<button type="button" data-m="'+x[0]+'" class="'+(rpF.m===x[0]?'on':'')+'">'+x[1]+'</button>').join('')+'</div></div><div id="rpL"></div>'
  +'<p class="cfh">Tik op een repeater om de status te zien. Dat werkt voor elke repeater. Beheren kan alleen met het beheerderswachtwoord. De lijst begint met de repeaters die je direct hoort, daarna 1, 2 en 3 hops verder. Verder weg dan 3 hops staat er niet in, en repeaters die langer dan 8 dagen niets lieten horen ook niet.</p>';
 $('rp').innerHTML=h;
 $('rpQ').oninput=()=>{rpF.q=$('rpQ').value;rpFill()};
 $('rp').querySelectorAll('.rpfc button').forEach(b=>b.onclick=()=>{rpF.m=b.dataset.m;$('rp').querySelectorAll('.rpfc button').forEach(x=>x.classList.toggle('on',x===b));rpFill()});
 rpFill();
}
const rpEv=v=>[[1,'Geheugen vol'],[2,'Zond in drukte'],[4,'Radio even doof'],[256,'Interne melding']].filter(x=>v&x[0]).map(x=>x[1]).join(', ')||'Onbekend ('+v+')';
function rpStRows(j,p){
 const s=j.s,q=p&&p.s,up=s.up||1,tx=s.txa/up*100,rx=s.rxa/up*100;
 const dl=(a,b,u,d,hi)=>{if(b==null||a===b)return '';const x=a-b;return '<small style="color:'+((hi?x>0:x<0)?'#34c759':'#ff9f0a')+'">'+(x>0?'↑ ':'↓ ')+rpD(Math.abs(x),d)+' '+u+'</small>'};
 const air=(l,x,t)=>'<div class="kv" style="min-height:58px"><span>'+l+'</span><span class="ab2"><span>'+rpD(x,2)+'% · '+rpDur(t)+'</span><span class="abr"><i style="width:'+Math.min(100,x*10).toFixed(1)+'%"></i></span></span></div>';
 const kv=(a,b,c)=>'<div class="kv" style="min-height:'+(c?58:46)+'px"><span>'+a+'</span><span>'+b+(c||'')+'</span></div>',sm=t=>'<small>'+t+'</small>';
 const cl=(t,c)=>'<span style="color:'+c+';font-weight:600">'+t+'</span>',lv=(x,a,b,c,d)=>x>=a?'#34c759':x>=b?'#a3d65c':x>=c?'#ffcc00':x>=d?'#ff9500':'#ff453a';   // green ... red
 return kv('Voeding',s.mv?cl(rpD(s.mv/1000,2)+' V',lv(s.mv/1000,4.0,3.8,3.6,3.4)):'onbekend',s.mv&&q&&q.mv?dl(s.mv/1000,q.mv/1000,'V',3,true):'')+kv('Bedrijfstijd',rpDur(s.up))
  +air('Zendtijd',tx,s.txa)+air('Ontvangtijd',rx,s.rxa)
  +kv('Laatste RSSI',cl(s.rssi+' dBm',lv(s.rssi,-85,-100,-110,-118)),q?dl(s.rssi,q.rssi,'dBm',0,true):'')+kv('Laatste SNR',cl(rpD(s.snr,1)+' dB',lv(s.snr,5,0,-5,-7)),q?dl(s.snr,q.snr,'dB',1,true):'')+kv('Ruisvloer',cl(s.nf+' dBm',lv(-s.nf,105,100,95,85)),q?dl(s.nf,q.nf,'dBm',0,false):'')
  +kv('Verzonden',rpN(s.tx),sm('direct '+rpN(s.sd)+' · flood '+rpN(s.sf)))+kv('Ontvangen',rpN(s.rx),sm('direct '+rpN(s.rd)+' · flood '+rpN(s.rf)))+kv('Dubbel ontvangen',rpN(s.dd+s.df),sm('direct '+rpN(s.dd)+' · flood '+rpN(s.df)))+kv('Fouten',rpN(s.er))+(s.ev==null?'':s.ev?kv('Meldingen',cl(rpEv(s.ev),'#ff9f0a'),sm('Blijven staan tot de repeater herstart')):kv('Meldingen',cl('Geen','#34c759')))+kv('Uitgaande wachtrij',s.q)
  +'<div class="rcn" style="border:0;border-top:1px solid var(--ln)">Bijgewerkt '+rpHm(j.at)+'. De pijltjes tonen het verschil met de vorige meting.</div>';
}
const rpMap=o=>o&&o.la!=null?'<a class="rpm" href="https://www.openstreetmap.org/?mlat='+o.la+'&mlon='+o.lo+'#map=14/'+o.la+'/'+o.lo+'" target="_blank" rel="noopener noreferrer">Kaart ↗</a>':'';   // opens OpenStreetMap only when you tap it
const rpCol=x=>x>=5?'#34c759':x>=0?'#a3d65c':x>=-5?'#ffcc00':x>=-8?'#ff9500':'#ff453a';
const rpHm=t=>new Date(t).toLocaleTimeString('nl-NL',{hour:'2-digit',minute:'2-digit'});
const rpHelp=()=>{const on=$('ovi').classList.contains('on');$('rp').querySelectorAll('.cfh').forEach(h=>{if(h.id!=='rpLm'&&!h.closest('.rcb'))h.style.display=on?'':'none'})};
const rpVia=k=>{const v=rpv[k];if(!v)return rpPadAuto(k);const kk=Object.keys(adv).find(a=>a.startsWith(v)&&adv[a].y===2);return 'Via '+(kk?adv[kk].n:v.toUpperCase())+' ('+v+')'};
const rpPadAuto=k=>{const kk=Object.keys(adv).find(x=>x.startsWith(k)),o=kk?adv[kk]:null;return !o||o.h==null?'Onbekend':o.h===0?'Direct':o.h+(o.h===1?' hop':' hops')};
const rpPrevT={},rpCurT={};   // the tab you came from: the back button in the terminal goes one step back to it
const rpLost={},rpCli={},rpVer={};   // rpVer[k]={t:text,at:time}   // rpLost: our session at that repeater is gone (it restarted or only a guest login worked); rpCli: what was typed and answered per repeater
const rpOpen={},rpStP={};   // which cards are open and the previous status answer (for the up/down arrows), kept while the page is open
const rpSvg=(d,s,w)=>'<svg width="'+s+'" height="'+s+'" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="'+w+'" stroke-linecap="round" stroke-linejoin="round" style="flex:none">'+d+'</svg>';
const RPRF=rpSvg('<path d="M20 12a8 8 0 1 1-2.3-5.6M20 4v5h-5"/>',20,1.8),RPKEY=rpSvg('<circle cx="8" cy="15" r="4"/><path d="M11 12l9-9M16 7l3 3M14 9l2 2"/>',22,1.8);
function rpCard(id,title,o){
 return '<div class="grp rcd" id="rc_'+id+'" style="padding:0"><div class="rch" data-c="'+id+'"><b>'+title+'</b><span class="rcr">'+(o.right||'')+'</span>'+(o.rf?'<button type="button" class="rcf" data-f="'+id+'" aria-label="Ophalen">'+RPRF+'</button>':'')
  +'<svg class="rcv'+(o.open?' up':'')+'" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></svg></div><div class="rcb"'+(o.open?'':' hidden')+'>'+(o.body||'')+'</div></div>'+(o.sub?'<p class="cfh rcs">'+o.sub+'</p>':'');
}
const rpBeh=adm=>adm?'<div class="grp rcd" style="padding:0"><div class="rch" style="cursor:default"><span style="color:#34c759;display:flex">'+RPKEY+'</span><b>Beheerder</b><span class="rcr" style="color:#34c759">ingelogd</span></div></div>'
 :'<div class="grp rcd" style="padding:0"><div class="rch" id="rpBh"><span style="color:var(--acc);display:flex">'+RPKEY+'</span><b>Beheer</b>'+RPCH+'</div></div><p class="cfh rcs">Log één keer in als beheerder om te kunnen instellen. Het wachtwoord wordt niet bewaard.</p>';
function rpNb(j){
 const list=(j.nb||[]).slice().sort((a,b)=>b[2]-a[2]);
 return list.map(x=>{
  const id=x[0],kk=Object.keys(adv).find(a=>a.startsWith(id)),o=kk?adv[kk]:null,snr=x[2]/4,nm=o?o.n:id,n=snr>=5?4:snr>=0?3:snr>=-5?2:1,c=rpCol(snr);
  return '<div class="rr'+(o?'':' nk')+'"'+(o?' data-k="'+esc(id)+'"':'')+'><div class="rb"><b><span class="nm">'+esc(nm)+'</span></b><small>'+(o?esc(id.slice(0,4).toUpperCase())+' · gehoord '+ago(x[1])+(o.la!=null?' · '+rpMap(o):''):'niet bekend bij jouw node · '+ago(x[1]))+'</small></div><div class="nbv"><span class="sb">'+[0,1,2,3].map(i=>'<i style="height:'+(5+i*3)+'px'+(i<n?';background:'+c:'')+'"></i>').join('')+'</span><small>SNR '+rpD(snr,1)+' dB</small></div>'+(o?RPCH:'<span style="width:16px;flex:none"></span>')+'</div>'}).join('');
}
const rpRole=r=>r>=2?'beheerder':r===1?'alleen lezen':'gast';
function rpLogin(k,nm,kf){
 const my=++rpTok;rpBusy=false;rpCur=k;const k8=kf.slice(0,8),had=!!rpSv[k8];
 $('rp').innerHTML='<div class="rlg"><button type="button" class="rlc" id="rlC">Annuleren</button><div class="rlt">Beheer</div>'
  +'<div class="gl">Repeater</div><div class="grp" style="padding:0"><div class="kv"><span>Naam</span><span>'+esc(nm)+'</span></div><div class="kv"><span>Type</span><span>Repeater</span></div></div>'
  +'<div class="gl">Authenticatie</div><div class="grp" style="padding:12px 16px"><input type="password" id="rpPw" placeholder="Wachtwoord" autocomplete="off" autocapitalize="off" maxlength="60"></div>'
  +'<div class="grp" style="margin-top:12px"><div class="fl swrow"><span class="t">Bewaar op je node</span><label class="sw"><input type="checkbox" id="rpSv" checked><span class="sl"></span></label></div></div>'
  +'<p class="cfh" id="rpLm">'+(had?'Verbinden met het bewaarde wachtwoord…':'Eén keer invullen. Staat de schakelaar aan, dan bewaart je node het wachtwoord in zijn eigen geheugen (niet op je telefoon) en hoef je het nooit meer in te vullen, ook niet na een herstart van de repeater.')+'</p><button type="button" class="pbtn" id="rpLi">Verbinden</button></div>';
 rpX();$('rlC').onclick=()=>rpDet(k,0);
 $('rpPw').onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();$('rpLi').click()}};
 const run=async(useSaved)=>{
  const pw=useSaved?'':$('rpPw').value,li=$('rpLi');if((!useSaved&&!pw)||rpBusy)return;rpBusy=true;li.disabled=true;li.textContent='Verbinden…';$('rpLm').textContent='Inloggen…';
  const x=await rpReq('login',kf,pw,useSaved);if(my!==rpTok||!$('rpLi'))return;rpBusy=false;$('rpPw').value='';
  if(x&&x.st===2&&x.role>=2){
   if(!useSaved){if($('rpSv').checked)await rpPwSave(kf,pw);else if(rpSv[k8])await rpPwSave(kf,'')}
   delete rpLost[k];rpo[k]={n:nm};rpoSave();delete rpStC[k];rpDet(k,0)}
  else{li.disabled=false;li.textContent='Verbinden';$('rpLm').textContent=useSaved?'Het bewaarde wachtwoord werkt niet meer, of de repeater antwoordt niet. Vul het wachtwoord opnieuw in.':x&&x.st===2?'Ingelogd, maar niet als beheerder. Controleer het wachtwoord.':x?'Geen antwoord van de repeater. Probeer het opnieuw.':rpErr}
 };
 $('rpLi').onclick=()=>run(false);
 if(had)run(true);
}

// one command to the repeater (shared by the CLI terminal and the actions under Instellingen); the answer is added to the log of that repeater
async function rpCmdRun(k,kf,c){
 const log=rpCli[k]||(rpCli[k]=[]);let e;
 if(rpStC[k]&&rpStC[k].role<2)e={c:c,r:'Je bent als gast verbonden. Log in als beheerder via Beheer op het tabblad Status.',e:1};
 else{
  const j=await rpReq('cmd',kf,c);
  if(j&&j.st===2)e={c:c,r:j.txt||'(leeg antwoord)'};
  else{const m=j?(j.err||'Geen antwoord van de repeater.'):rpErr;e={c:c,r:/inloggen/i.test(m)?'De node is niet meer ingelogd. Log opnieuw in via Beheer.':m+(c==='reboot'||c==='advert'?' (sommige opdrachten geven geen antwoord)':''),e:1,rt:/inloggen/i.test(m)?0:1};if(/inloggen/i.test(m))rpLost[k]=true}
  if(c==='reboot'){rpLost[k]=true;delete rpStC[k]}
 }
 log.push(e);if(log.length>60)log.splice(0,log.length-60);
 return e;
}
// tab CLI: a terminal. Everything typed goes to the repeater, except help and clear.
function rpTermTab(k,kf,nm){
 const log=rpCli[k]||(rpCli[k]=[]),box=document.createElement('div');$('rp').appendChild(box);
 const hist=[];let hi=0,wait=false;
 const HELP="Terminal\n  help\n  clear\n\nAlgemeen\n  ver\n  board\n  role\n  power\n  public.key\n  clock\n  clock sync\n  time <epoch>\n  advert\n  advert.zerohop\n  reboot\n  poweroff\n  clkreboot\n  start ota\n  erase\n\nBuren en statistiek\n  neighbors\n  neighbor.remove <prefix>\n  discover.neighbors\n  stats-core\n  stats-radio\n  stats-packets\n  clear stats\n\nRadio\n  get/set radio <freq>,<bw>,<sf>,<cr>\n  get/set tx <dbm>\n  get/set freq\n  tempradio <freq>,<bw>,<sf>,<cr>,<min>\n  get/set radio.rxgain\n  get/set radio.fem.rxgain\n  get/set radio.fem.txgain\n\nIdentiteit\n  get/set name\n  get/set lat\n  get/set lon\n  get/set owner.info\n  get/set prv.key\n  get/set adc.multiplier\n  password <nieuw>  (beheerder)\n  get/set guest.password\n  get/set ro.password\n  powersaving [on|off]\n\nRouting\n  get/set repeat <on|off>\n  get/set path.hash.mode <0-2>\n  get/set loop.detect <off|minimal|moderate|strict>\n  get/set txdelay\n  get/set direct.txdelay\n  get/set rxdelay\n  get/set dutycycle\n  get/set af\n  get/set int.thresh\n  get/set cad\n  get/set agc.reset.interval\n  get/set multi.acks\n  get/set flood.advert.interval\n  get/set advert.interval\n  get/set flood.max\n  get/set flood.max.unscoped\n  get/set flood.max.advert\n\nToegang\n  setperm <pubkey> <rechten>\n  get acl\n  get/set allow.read.only\n\nRegio's\n  region\n  region list <allowed|denied>\n  region get|put|remove|allowf|denyf <naam>\n  region home [naam]\n  region default [naam]\n  region load\n  region def\n  region save\n\nAlleen als de repeater het ondersteunt\n  gps period|fix|sync|once|setloc|advert\n  get/set advert.loc\n  sensor list|get|set\n  room.post <tekst>\n  get/set bridge.enabled\n  get/set bridge.delay|source|baud|channel\n  eth.status\n\nTyp 'get <naam>' om een waarde te lezen, 'set <naam> <waarde>' om te wijzigen.";
 box.innerHTML='<div class="term" id="rcT"><div id="rcL"></div><div class="pr"><b>&gt;</b><input id="rcI" type="text" maxlength="78" enterkeyhint="send" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" aria-label="opdracht"></div></div>';
 const i=$('rcI'),T=$('rcT'),L=$('rcL');
 // the terminal takes the height that is left on the visible screen (also with the keyboard up); the log scrolls inside it
 const tm=$('cfg').classList.contains('tmode'),fit=()=>{
  if(!T.isConnected){if(window.visualViewport){visualViewport.removeEventListener('resize',fit);visualViewport.removeEventListener('scroll',fit)}$('cfg').classList.remove('tkb');return}
  const vv=window.visualViewport,vh=vv?vv.height:innerHeight,kb=vh<innerHeight-120;
  $('cfg').classList.toggle('tkb',kb);
  if(window.scrollY||(vv&&vv.offsetLeft))scrollTo(0,0);
  const top=T.getBoundingClientRect().top-(vv?vv.offsetTop:0);
  T.style.height=Math.max(120,Math.round(vh-top-(kb?(tm?0:8):(tm?0:8))))+'px';
  T.scrollTop=T.scrollHeight;
 };
 const draw=()=>{
  L.innerHTML='<div class="cl sy">Verbonden met '+esc(nm)+'. Typ help voor de opdrachten.</div>'
   +log.map((x,n)=>'<div class="cl me">'+esc(x.c)+'</div><div class="cl re'+(x.e?' er':'')+(x.rt?' rt" data-n="'+n:'')+'">'+esc(x.r)+(x.rt?' · tik om opnieuw te proberen':'')+'</div>').join('')
   +(wait?'<div class="cl sy">…</div>':'');
  i.disabled=wait;
  fit();
 };
 const up=()=>{if(!hist.length)return;hi=Math.max(0,hi-1);i.value=hist[hi]},down=()=>{hi=Math.min(hist.length,hi+1);i.value=hist[hi]||''};   // arrow up / down on a keyboard: earlier commands
 i.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();go(i.value)}else if(e.key==='ArrowUp'){e.preventDefault();up()}else if(e.key==='ArrowDown'){e.preventDefault();down()}};
 i.onfocus=()=>setTimeout(fit,250);i.onblur=()=>setTimeout(fit,250);
 T.onclick=e=>{   // a red line without an answer: tap it to send the command again; anywhere else: the prompt
  const r=e.target.closest&&e.target.closest('.cl.rt');
  if(r&&!wait&&!rpBusy){const x=log[+r.dataset.n];if(x){log.splice(+r.dataset.n,1);go(x.c)}return}
  if(!wait&&!(window.getSelection&&String(getSelection())))i.focus();
 };
 if(window.visualViewport){visualViewport.addEventListener('resize',fit);visualViewport.addEventListener('scroll',fit)}
 const go=async v=>{
  v=v.trim();if(!v||wait||rpBusy)return;hist.push(v);hi=hist.length;i.value='';
  if(v==='clear'){log.length=0;draw();i.focus();return}
  if(v==='help'){log.push({c:v,r:HELP});draw();i.focus();return}
  wait=true;rpBusy=true;draw();const my=rpTok;
  await rpCmdRun(k,kf,v);
  if(my!==rpTok||!$('rcT'))return;
  wait=false;rpBusy=false;draw();i.focus({preventScroll:true});
 };
 draw();
}
// tab Instellingen: read the settings of a repeater and change them, per card. The commands stay hidden; each card says whether it was applied.
const RPS={
 id:{t:'Identiteit en locatie',sub:'Naam en plaats van de repeater, zoals ze in de advertentie staan.',f:[
  {k:'name',l:'Naam',g:'get name',s:v=>'set name '+v,ty:'text',ck:v=>v.length>0&&v.length<=30,m:'De naam is 1 tot 30 tekens.'},
  {k:'lat',l:'Breedtegraad',g:'get lat',s:v=>'set lat '+v,ty:'num',ck:v=>v!==''&&+v>=-90&&+v<=90,m:'Breedtegraad: tussen -90 en 90.'},
  {k:'lon',l:'Lengtegraad',g:'get lon',s:v=>'set lon '+v,ty:'num',ck:v=>v!==''&&+v>=-180&&+v<=180,m:'Lengtegraad: tussen -180 en 180.'}]},
 rd:{t:'Radio',sub:'Let op: verkeerde radio-instellingen maken de repeater onbereikbaar. Radio-wijzigingen worden pas actief na herstarten.',f:[
  {k:'freq',l:'Frequentie (MHz)',g:'get radio',rg:0,ty:'num',ck:v=>+v>=300&&+v<=2500,m:'Frequentie: 300 tot 2500 MHz.'},
  {k:'bw',l:'Bandbreedte (kHz)',g:'get radio',rg:1,ty:'num',ck:v=>+v>=7.8&&+v<=500,m:'Bandbreedte: 7,8 tot 500 kHz.'},
  {k:'sf',l:'Spreading factor',g:'get radio',rg:2,ty:'num',ck:v=>+v>=5&&+v<=12&&Number.isInteger(+v),m:'Spreading factor: 5 tot 12.'},
  {k:'cr',l:'Coding rate',g:'get radio',rg:3,ty:'num',ck:v=>+v>=5&&+v<=8&&Number.isInteger(+v),m:'Coding rate: 5 tot 8.'},
  {k:'tx',l:'Zendvermogen (dBm)',g:'get tx',s:v=>'set tx '+v,ty:'num',ck:v=>+v>=1&&+v<=22&&Number.isInteger(+v),m:'Zendvermogen: 1 tot 22 dBm.'}]},
 gd:{t:'Gedrag',sub:'Of de repeater pakketten doorgeeft en hoe ver.',f:[
  {k:'repeat',l:'Herhalen',g:'get repeat',s:v=>'set repeat '+v,ty:'seg',o:[['on','Aan'],['off','Uit']]},
  {k:'loop',l:'Lusdetectie',g:'get loop.detect',s:v=>'set loop.detect '+v,ty:'seg',o:[['off','Uit'],['minimal','Minimaal'],['moderate','Matig'],['strict','Streng']]},
  {k:'fmax',l:'Maximaal aantal hops (flood)',g:'get flood.max',s:v=>'set flood.max '+v,ty:'num',ck:v=>+v>=0&&+v<=64&&Number.isInteger(+v),m:'Hops: 0 tot 64.'},
  {k:'fmaxa',l:'Maximaal aantal hops (advert)',g:'get flood.max.advert',s:v=>'set flood.max.advert '+v,ty:'num',ck:v=>+v>=0&&+v<=64&&Number.isInteger(+v),m:'Hops: 0 tot 64.'}]},
 ad:{t:'Advertenties',sub:'Hoe vaak de repeater zich laat horen.',f:[
  {k:'fi',l:'Flood-advertentie (uren)',g:'get flood.advert.interval',s:v=>'set flood.advert.interval '+v,ty:'num',ck:v=>+v>=3&&+v<=168&&Number.isInteger(+v),m:'Interval: 3 tot 168 uur.'},
  {k:'zi',l:'Zero-hop advertentie (min)',g:'get advert.interval',s:v=>'set advert.interval '+v,ty:'num',ck:v=>+v===0||(+v>=60&&+v<=240&&Number.isInteger(+v)),m:'Interval: 0 (uit) of 60 tot 240 minuten.'}]},
 ow:{t:'Contactgegevens',sub:'Tekst voor wie de repeater tegenkomt. Een nieuwe regel kan.',f:[
  {k:'owner',l:'Eigenaar',g:'get owner.info',s:v=>'set owner.info '+v.replace(/\n/g,'|'),ty:'area',ck:v=>v.length<=100,m:'Maximaal 100 tekens.'}]},
 ac:{t:'Toegang',arm:'Tik nogmaals om het beheerderswachtwoord te wijzigen.',sub:'Wachtwoorden van de repeater. Let op: een gastwachtwoord betekent dat gasten alleen nog met dat wachtwoord kunnen kijken, ook jij op het tabblad Status zonder beheer. Leegmaken kan via het tabblad CLI.',f:[
  {k:'adm',l:'Nieuw beheerderswachtwoord',w:1,s:v=>'password '+v,ok:/^password now/i,ty:'text',ck:v=>/^\S{1,15}$/.test(v),m:'Wachtwoord: 1 tot 15 tekens, zonder spaties.'},
  {k:'gp',l:'Gastwachtwoord',g:'get guest.password',s:v=>'set guest.password '+v,ty:'text',ck:v=>/^\S{1,15}$/.test(v),m:'Wachtwoord: 1 tot 15 tekens, zonder spaties.'},
  {k:'rp',l:'Alleen-lezen wachtwoord',g:'get ro.password',s:v=>'set ro.password '+v,ty:'text',ck:v=>/^\S{1,15}$/.test(v),m:'Wachtwoord: 1 tot 15 tekens, zonder spaties.'},
  {k:'ro',l:'Alleen-lezen aan',g:'get allow.read.only',s:v=>'set allow.read.only '+v,ty:'seg',o:[['on','Aan'],['off','Uit']]}]},
 rg:{t:"Regio's",sub:"Waar de repeater pakketten voor doorstuurt. Een regio die op Uit staat, wordt niet doorgestuurd.",f:[]}
};
const rpCfg={};   // per repeater: field -> value as the repeater has it; 'at' per card
function rpSetTab(k,kf,nm){
 const box=document.createElement('div');$('rp').appendChild(box);
 const cfg=rpCfg[k]||(rpCfg[k]={}),open={};let armed=0,aMsg='',aTok=0;
 const fld=(f,c)=>{
  const v=cfg[f.k];
  if(f.ty==='seg')return '<div class="kv ri"><span>'+f.l+'</span><span class="sgw" data-f="'+f.k+'">'+f.o.map(o=>'<button type="button" class="sg'+(v===o[0]?' on':'')+'" data-v="'+o[0]+'">'+o[1]+'</button>').join('')+'</span></div>';
  if(f.ty==='area')return '<div class="ri" style="padding:12px 16px"><div style="margin-bottom:6px">'+f.l+'</div><textarea data-f="'+f.k+'" rows="3" maxlength="100" '+(c?'':'disabled')+'>'+esc(v||'')+'</textarea></div>';
  const st=f.ty==='text';   // a text value can be long: label above, field over the full width
  return '<div class="kv ri"'+(st?' style="display:block;padding:12px 16px;height:auto"':'')+'><span'+(st?' style="display:block;margin-bottom:8px"':'')+'>'+f.l+'</span><input data-f="'+f.k+'" type="text" inputmode="'+(f.ty==='num'?'decimal':'text')+'" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" value="'+esc(v==null?'':v)+'" placeholder="—" '+(st?'style="width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:10px;padding:10px 12px;box-sizing:border-box" ':'')+(c?'':'disabled')+'></div>';
 };
 const body=id=>{
  if(id==='rg')return rgBody();
  const c=RPS[id],have=c.f.every(f=>cfg[f.k]!=null);
  return (have?'':'<p class="cfh" style="margin:14px 18px">Tik op het ververs-icoon om de instellingen uit te lezen.</p>')
   +(have?c.f.map(f=>fld(f,true)).join('')+'<div class="rcn rfoot" style="border:0;border-top:1px solid var(--ln);display:flex;gap:12px;align-items:center;justify-content:space-between"><span class="rmsg" data-m="'+id+'"></span><button type="button" class="pg" data-ap="'+id+'" disabled>Toepassen</button></div>':'');
 };
 const card=id=>rpCard('s_'+id,RPS[id].t,{rf:1,open:!!open[id],body:body(id),sub:RPS[id].sub});
 const draw=()=>{
  box.innerHTML=Object.keys(RPS).map(card).join('')
   +'<div class="gl">Acties</div><div class="grp rcd" style="padding:0">'
   +'<div class="rr" data-a="advert"><div class="rb"><b><span class="nm">Advertentie verzenden</span></b><small>De repeater laat zich horen</small></div>'+RPCH+'</div>'
   +'<div class="rr" data-a="clock sync"><div class="rb"><b><span class="nm">Tijd synchroniseren</span></b><small>Zet de klok van de repeater gelijk met deze node</small></div>'+RPCH+'</div>'
   +'<div class="rr" data-a="reboot"><div class="rb"><b><span class="nm" style="color:#ff453a">Apparaat herstarten</span></b><small id="rcRs">Daarna moet je opnieuw inloggen</small></div></div></div>'
   +'<p class="cfh rcs" id="rcAm" style="min-height:1em">'+aMsg+'</p>'
   +'<p class="cfh">Eigen opdrachten typ je op het tabblad CLI.</p>';
  rpHelp();wire();
 };
 const msg=(id,t,cls)=>{const e=box.querySelector('.rmsg[data-m="'+id+'"]');if(e){e.textContent=t;e.style.color=cls==='ok'?'#34c759':cls==='er'?'#ff9f0a':'var(--mut)'}};
 const cur=id=>{if(id==='rg')return rgCur();const o={};RPS[id].f.forEach(f=>{const e=box.querySelector('#rc_s_'+id+' [data-f="'+f.k+'"]');if(!e)return;o[f.k]=f.ty==='seg'?((e.querySelector('.sg.on')||{dataset:{}}).dataset.v):e.value.trim()});return o};
 const dirty=id=>{if(id==='rg')return rgDirty();const o=cur(id);return RPS[id].f.some(f=>o[f.k]!==undefined&&String(o[f.k])!==String(cfg[f.k]))};
 const upd=id=>{const b=box.querySelector('[data-ap="'+id+'"]');if(b){b.disabled=!dirty(id)||rpBusy;b.textContent='Toepassen';armed=0}msg(id,'')};
 const guest=()=>rpStC[k]&&rpStC[k].role<2;
 const run=async c=>{const j=await rpReq('cmd',kf,c);return j&&j.st===2?{ok:1,t:(j.txt||'').replace(/^>\s*/,'')}:{ok:0,t:j?(j.err||'Geen antwoord van de repeater.'):rpErr}};
 const lock=b=>{rpBusy=b;box.style.pointerEvents=b?'none':'';box.style.opacity=b?.6:''};
 // ---- Regio's: the list the repeater knows, per region forwarding on/off, home region, default scope, a new region ----
 const rgName=s=>/^[A-Za-z0-9_#*-]{1,30}$/.test(s);
 const rgTxt=(l,key,v,ph)=>'<div class="kv ri" style="display:block;padding:12px 16px;height:auto"><span style="display:block;margin-bottom:8px">'+l+'</span><input data-f="'+key+'" type="text" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" value="'+esc(v||'')+'" placeholder="'+ph+'" style="width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:10px;padding:10px 12px;box-sizing:border-box"></div>';
 function rgBody(){
  if(!cfg.rgL)return '<p class="cfh" style="margin:14px 18px">Tik op het ververs-icoon om de regio\'s uit te lezen.</p>';
  const rows=cfg.rgL.map(r=>'<div class="kv ri"><span style="padding-left:'+(r.d*14)+'px;min-width:0;overflow:hidden;text-overflow:ellipsis">'+esc(r.n)+(r.h?' <small style="color:var(--mut)">thuis</small>':'')+'</span><span class="sgw" data-f="r:'+esc(r.n)+'"><button type="button" class="sg'+(r.f?' on':'')+'" data-v="1">Aan</button><button type="button" class="sg'+(r.f?'':' on')+'" data-v="0">Uit</button></span></div>').join('');
  return rows+(cfg.rgCut?'<p class="cfh" style="margin:10px 18px 0">De lijst is te lang voor één antwoord van de repeater: een deel ontbreekt.</p>':'')
   +rgTxt('Thuisregio','home',cfg.rgHome,'naam van een bestaande regio')+rgTxt('Standaardscope','def',cfg.rgDef,'leeg = geen')+rgTxt('Nieuwe regio toevoegen','new','','bijvoorbeeld nl-ge')
   +'<div class="rcn rfoot" style="border:0;border-top:1px solid var(--ln);display:flex;gap:12px;align-items:center;justify-content:space-between"><span class="rmsg" data-m="rg"></span><button type="button" class="pg" data-ap="rg" disabled>Toepassen</button></div>';
 }
 function rgCur(){
  const e=$('rc_s_rg'),o={reg:{}};if(!e)return o;
  e.querySelectorAll('.sgw[data-f^="r:"]').forEach(s=>{const on=s.querySelector('.sg.on');o.reg[s.dataset.f.slice(2)]=on?on.dataset.v==='1':true});
  ['home','def','new'].forEach(k=>{const i=e.querySelector('input[data-f="'+k+'"]');o[k]=i?i.value.trim():''});
  return o;
 }
 function rgDirty(){
  if(!cfg.rgL)return false;const o=rgCur();
  return cfg.rgL.some(r=>o.reg[r.n]!==undefined&&o.reg[r.n]!==!!r.f)||o.home!==(cfg.rgHome||'')||o.def!==(cfg.rgDef||'')||o.new!=='';
 }
 async function rgFetch(){   // read everything; returns '' when it worked, else the message
  const a=await run('region');if(!a.ok)return a.t;
  const L=[];
  String(a.t).split('\n').forEach(s=>{const m=/^( *)(\S+?)(\^?)( F)?\s*$/.exec(s);if(m)L.push({d:m[1].length,n:m[2],h:!!m[3],f:!!m[4]})});
  if(!L.length)return 'De repeater gaf geen regio-lijst terug.';
  const h=await run('region home'),d=await run('region default');
  if(!h.ok)return h.t;if(!d.ok)return d.t;
  cfg.rgL=L;cfg.rgCut=String(a.t).length>=155;
  const hm=/home is (.*)$/.exec(h.t.trim()),dm=/default scope is (.*)$/.exec(d.t.trim());
  cfg.rgHome=hm&&hm[1]!=='*'?hm[1].trim():'';cfg.rgDef=dm&&dm[1].trim()!=='<null>'?dm[1].trim():'';
  return '';
 }
 async function rgRead(){
  if(rpBusy)return;const my=rpTok;
  if(guest()){msg('rg','Je bent als gast verbonden. Log in als beheerder via Beheer.','er');return}
  open.rg=1;const e=$('rc_s_rg');e.querySelector('.rcb').hidden=false;e.querySelector('.rcv').classList.add('up');rpOpen[k+'s_rg']=true;
  lock(true);const m=await rgFetch();if(my!==rpTok||!box.isConnected)return;lock(false);
  if(m){fail('rg',m);return}
  redraw('rg','Uitgelezen '+rpHm(Date.now()),'');
 }
 async function rgApply(){
  if(rpBusy)return;const my=rpTok;
  if(guest()){msg('rg','Je bent als gast verbonden.','er');return}
  const o=rgCur(),cmds=[];
  for(const n of [o.home,o.def,o.new])if(n&&!rgName(n)){msg('rg','Gebruik alleen letters, cijfers, - en _ in een regionaam.','er');return}
  if(o.new)cmds.push('region put '+o.new);
  cfg.rgL.forEach(r=>{if(o.reg[r.n]!==undefined&&o.reg[r.n]!==!!r.f)cmds.push((o.reg[r.n]?'region allowf ':'region denyf ')+r.n)});
  if(o.home!==(cfg.rgHome||'')&&o.home)cmds.push('region home '+o.home);
  if(o.def!==(cfg.rgDef||''))cmds.push('region default '+(o.def||'<null>'));
  cmds.push('region save');
  lock(true);msg('rg','Toepassen…');let bad='';
  for(const c of cmds){const r=await run(c);if(my!==rpTok||!box.isConnected)return;if(!r.ok||/^err/i.test(r.t)){bad=r.t||'Geen bevestiging van de repeater.';break}}
  if(!bad){const m=await rgFetch();if(my!==rpTok||!box.isConnected)return;if(m)bad=m}
  lock(false);
  if(bad){redraw('rg','✗ Niet toegepast: '+bad,'er');return}
  redraw('rg','✓ Toegepast en opgeslagen','ok');
 }
 async function read(id){
  if(id==='rg')return rgRead();
  if(rpBusy)return;const c=RPS[id],my=rpTok;
  if(guest()){msg(id,'Je bent als gast verbonden. Log in als beheerder via Beheer.','er');return}
  open[id]=1;const e=$('rc_s_'+id);e.querySelector('.rcb').hidden=false;e.querySelector('.rcv').classList.add('up');rpOpen[k+'s_'+id]=true;
  lock(true);const gets=[...new Set(c.f.filter(f=>!f.w).map(f=>f.g))];let n=0;c.f.forEach(f=>{if(f.w)cfg[f.k]=''});
  for(const g of gets){
   const r=await run(g);if(my!==rpTok||!box.isConnected)return;n++;
   if(!r.ok||/^(unknown|error|\?\?)/i.test(r.t)){lock(false);fail(id,r.t);return}
   c.f.filter(f=>f.g===g).forEach(f=>{cfg[f.k]=f.rg!=null?(r.t.split(',')[f.rg]||'').trim():r.t.trim()});
  }
  lock(false);cfg['at_'+id]=Date.now();redraw(id,'Uitgelezen '+rpHm(Date.now()),'');
 }
 const fail=(id,t)=>{const e=$('rc_s_'+id);if(!e.querySelector('.rmsg')){e.querySelector('.rcb').innerHTML='<p class="cfh" style="margin:14px 18px;color:#ff9f0a">'+esc(t)+'</p>';return}msg(id,t,'er')};
 const redraw=(id,t,cls)=>{const e=$('rc_s_'+id);e.querySelector('.rcb').innerHTML=body(id);e.querySelector('.rcb').hidden=false;bindCard(id);msg(id,t,cls)};
 async function apply(id){
  if(id==='rg')return rgApply();
  if(rpBusy)return;const c=RPS[id],o=cur(id),my=rpTok;
  if(guest()){msg(id,'Je bent als gast verbonden.','er');return}
  for(const f of c.f)if(f.ck&&String(o[f.k])!==String(cfg[f.k])&&!f.ck(o[f.k])){msg(id,f.m,'er');return}
  const radioCh=c.f.some(f=>f.rg!=null&&String(o[f.k])!==String(cfg[f.k]));
  const b=box.querySelector('[data-ap="'+id+'"]');
  const arm=radioCh||c.f.some(f=>f.w&&o[f.k]);
  if(arm&&!armed){armed=1;b.textContent='Zeker weten?';msg(id,c.arm||'Tik nogmaals om de radio te wijzigen.','er');setTimeout(()=>{if(armed&&box.isConnected){armed=0;b.textContent='Toepassen';msg(id,'')}},5000);return}
  armed=0;
  const cmds=[];
  if(radioCh)cmds.push(['radio','set radio '+c.f.filter(f=>f.rg!=null).map(f=>o[f.k]).join(',')]);
  c.f.forEach(f=>{if(f.s&&String(o[f.k])!==String(cfg[f.k]))cmds.push([f.k,f.s(o[f.k]),f.ok])});
  lock(true);msg(id,'Toepassen…');let bad='';
  for(const [key,cmd,okre] of cmds){
   const r=await run(cmd);if(my!==rpTok||!box.isConnected)return;
   if(!r.ok||!(okre||/^ok/i).test(r.t)){bad=r.t||'Geen bevestiging van de repeater.';break}
   if(key==='radio')c.f.filter(f=>f.rg!=null).forEach(f=>cfg[f.k]=o[f.k]);else cfg[key]=o[key];
  }
  lock(false);
  if(!bad)c.f.forEach(f=>{if(f.w){cfg[f.k]='';const e=box.querySelector('#rc_s_'+id+' [data-f="'+f.k+'"]');if(e)e.value=''}});
  upd(id);
  if(bad){msg(id,'✗ Niet toegepast: '+bad,'er');return}
  msg(id,'✓ Toegepast'+(radioCh?'. Actief na herstarten van de repeater.':''),'ok');
  const bb=box.querySelector('[data-ap="'+id+'"]');if(bb)bb.disabled=true;
  if(o.name!==undefined&&id==='id'&&rpo[k]){rpo[k].n=o.name;rpoSave()}
 }
 const bindCard=id=>{
  const e=$('rc_s_'+id);if(!e)return;
  e.querySelectorAll('input,textarea').forEach(i=>i.oninput=()=>upd(id));
  e.querySelectorAll('.sg').forEach(s=>s.onclick=()=>{s.parentNode.querySelectorAll('.sg').forEach(x=>x.classList.remove('on'));s.classList.add('on');upd(id)});
  const ap=e.querySelector('[data-ap]');if(ap)ap.onclick=()=>apply(id);
 };
 async function act(c){
  if(c==='reboot'){if(!armed){armed=1;$('rcRs').textContent='Tik nogmaals om te bevestigen';$('rcRs').style.color='#ff453a';setTimeout(()=>{armed=0;const s=$('rcRs');if(s){s.textContent='Daarna moet je opnieuw inloggen';s.style.color=''}},4000);return}armed=0}
  if(rpBusy)return;const my=rpTok;lock(true);$('rcAm').style.color='';$('rcAm').textContent='Bezig…';
  const r=await rpCmdRun(k,kf,c);if(my!==rpTok||!box.isConnected)return;lock(false);
  const A=$('rcAm');
  if(r.e&&r.r.indexOf('Geen antwoord')===0)A.textContent=(c==='reboot'?'De opdracht is verstuurd. De repeater herstart, log daarna opnieuw in.':'Geen bevestiging ontvangen. De opdracht kan toch zijn uitgevoerd.'),A.style.color='#ff9f0a';
  else if(r.e)A.textContent='✗ '+r.r,A.style.color='#ff9f0a';
  else A.textContent=c==='advert'?'✓ Advertentie verzonden':c==='clock sync'?'✓ Tijd gesynchroniseerd':'✓ Herstart opdracht verstuurd. Log daarna opnieuw in.',A.style.color='#34c759';
  aMsg=A.textContent;
 }
 const wire=()=>{
  Object.keys(RPS).forEach(id=>{
   const e=$('rc_s_'+id);
   e.querySelector('.rch').onclick=ev=>{if(ev.target.closest('.rcf'))return;const b=e.querySelector('.rcb');b.hidden=!b.hidden;e.querySelector('.rcv').classList.toggle('up',!b.hidden);open[id]=!b.hidden};
   e.querySelector('.rcf').onclick=ev=>{ev.stopPropagation();read(id)};
   bindCard(id);
  });
  box.querySelectorAll('.rr[data-a]').forEach(r=>r.onclick=()=>act(r.dataset.a));
 };
 draw();
}
function rpRoute(k,nm){
 ++rpTok;rpBusy=false;rpCur=k;
 const cur=rpv[k]||'',reps=Object.keys(adv).filter(x=>adv[x].y===2&&!x.startsWith(k)).sort((a,b)=>((rpo[b.slice(0,8)]?1:0)-(rpo[a.slice(0,8)]?1:0))||(adv[b].t||0)-(adv[a].t||0));
 const row=(v,t,s)=>'<div class="rr" data-v="'+v+'"><div class="rb"><b><span class="nm">'+esc(t)+'</span></b><small>'+esc(s)+'</small></div>'+(cur===v?'<span style="color:var(--acc);font-size:20px">✓</span>':'')+'</div>';
 $('rp').innerHTML='<div class="rlg"><button type="button" class="rlc" id="rlC">Annuleren</button><div class="rlt">Pad</div>'
  +'<div class="gl">Repeater</div><div class="grp" style="padding:0"><div class="kv"><span>Naam</span><span>'+esc(nm)+'</span></div></div>'
  +'<div class="gl">Route</div><div class="grp" style="padding:0">'+row('','Automatisch','Laat het mesh de route zoeken (flood)')+reps.map(x=>row(x.slice(0,2),adv[x].n,x.slice(0,8)+(adv[x].h===0?' · direct':adv[x].h?' · '+adv[x].h+' hop'+(adv[x].h>1?'s':''):'')+(rpo[x.slice(0,8)]?' · mijn repeater':''))).join('')+'</div>'
  +'<p class="cfh">Het verzoek gaat dan eerst naar de gekozen repeater en van daaruit naar '+esc(nm)+'. De keuze wordt op deze telefoon onthouden.</p></div>';
 rpX();$('rlC').onclick=()=>rpDet(k,0);
 $('rp').querySelectorAll('.rr[data-v]').forEach(e=>e.onclick=()=>{const v=e.dataset.v;if(v)rpv[k]=v;else delete rpv[k];rpvSave();delete rpStC[k];rpDet(k,0)});
}
function rpDet(k,tab,auto){
 rpCur=k;const my=++rpTok;rpBusy=false;tab=tab||0;
 const kf=Object.keys(adv).find(x=>x.startsWith(k))||k,o=adv[kf]||{},nm=(rpo[k]&&rpo[k].n)||o.n||'?',adm=()=>!!rpo[k]&&!rpo[k].g&&!rpLost[k],tm=tab===2&&adm();
 $('cfg').classList.toggle('tmode',tm);
 if(rpCurT[k]!==tab){if(rpCurT[k]!==undefined)rpPrevT[k]=rpCurT[k];rpCurT[k]=tab}
 let h='<div class="rhd"><div class="n">'+esc(nm)+'</div><div class="i">ID '+esc(k)+' · Repeater'+rpHs(o.h)+'</div></div>';
 h+='<div class="rpc">'+['Status','Instellingen','CLI'].map((t,i)=>'<button type="button" data-t="'+i+'" class="'+(i===tab?'on':'')+'">'+t+'</button>').join('')+'</div>';
 if(tm)h='<div class="tmb"><button type="button" class="tmx" id="tmX" aria-label="Terug"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>'+h.slice(h.indexOf('<div class="rpc">'))+'</div>';
 const chips=()=>$('rp').querySelectorAll('.rpc button').forEach(b=>b.onclick=()=>rpDet(k,+b.dataset.t));
 if(tab>=1&&adm()){$('rp').innerHTML=h;chips();if(tm)$('tmX').onclick=()=>rpDet(k,rpPrevT[k]===1?1:0);(tab===1?rpSetTab:rpTermTab)(k,kf,nm);rpX();return}
 if(tab>=1){h+='<div class="grp" style="padding:26px 22px;text-align:center"><div style="font-size:17px;font-weight:600">'+(tab===1?'Instellingen':'CLI')+'</div><div style="margin:8px 0 0;font-size:14px;color:var(--mut)">'+(adm()?'Volgt in een volgende versie.':'Log eerst in als beheerder via Beheer op het tabblad Status.')+'</div></div>';
  $('rp').innerHTML=h;chips();rpHelp();rpX();return}
 const sc=rpStC[k],nc=rpNbC[k],hm=t=>rpHm(t);
 const rw=(a,b)=>'<div class="kv"><span>'+a+'</span><span>'+b+'</span></div>',now=Math.floor(Date.now()/1000);
 const nbBody=()=>!nc?'<p class="cfh" style="margin:14px 18px">Nog niet opgehaald. Tik op het ververs-icoon voor de 6 sterkste buren.</p>':!nc.nb.length?'<p class="cfh" style="margin:14px 18px">Deze repeater heeft nog geen buren gehoord.</p>':'<div class="rcn">De '+nc.nb.length+' sterkste van '+nc.tot+' · bijgewerkt '+hm(nc.at)+'</div>'+rpNb(nc)+(nc.nb.length<nc.tot?'<button type="button" class="rcl" id="rpNbM">Toon meer ('+(nc.tot-nc.nb.length)+')</button>':'');
 const verBody=()=>rpVer[k]?'<div class="kv" style="min-height:58px"><span>Firmware</span><span style="text-align:right;word-break:break-word">'+esc(rpVer[k].t)+'<small>Bijgewerkt '+hm(rpVer[k].at)+'</small></span></div>':'<p class="cfh" style="margin:14px 18px">Nog niet opgehaald. Tik op het ververs-icoon.</p>';
 const ciBody=()=>rw('Naam',esc(nm))+rw('ID',esc(k))+rw('Rol','<span id="rpRo">'+(rpStC[k]?rpRole(rpStC[k].role):adm()?'beheerder':rpo[k]?'gast':'onbekend')+'</span>')+(o.t?rw('Laatst gehoord',ago(now-o.t)):'')+(o.la!=null?rw('Locatie',rpD(o.la,4)+', '+rpD(o.lo,4)+' '+rpMap(o)):'')+(rpStC[k]&&rpStC[k].fw?rw('Firmware-niveau',rpStC[k].fw):'')
  +'<div class="png"><div style="flex:1" id="rpPr"><div>Direct bereik</div><small>Test of de repeater jou direct hoort</small></div><button type="button" class="pg" id="rpPg">Ping</button></div>';
 h+='<div id="rpBhW">'+rpBeh(adm())+'</div>'
  +rpCard('st','Status',{rf:1,open:!!rpOpen[k+'st']&&!!sc,body:sc?rpStRows(sc,rpStP[k]):'<p class="cfh" style="margin:14px 18px">Nog niet opgehaald. Tik op het ververs-icoon.</p>',sub:'Wordt alleen op verzoek opgehaald, zodat het mesh rustig blijft.'})
  +rpCard('nb','Buren',{rf:1,right:nc?nc.tot:'',open:!!rpOpen[k+'nb']&&!!nc,body:nbBody(),sub:'Andere repeaters die deze repeater direct hoort.'})
  +rpCard('ci','Contactinfo',{open:!!rpOpen[k+'ci'],body:ciBody(),sub:'Naam, rol, locatie en een test van het directe bereik.'})
  +rpCard('vr','Versie',{rf:1,open:!!rpOpen[k+'vr']&&!!rpVer[k],body:verBody(),sub:'Vraagt de repeater om zijn firmwareversie (opdracht ver).'})
  +'<div class="gl">Pad</div><div class="grp rcd" style="padding:0"><div class="rch" id="rpPd"><div style="flex:1;min-width:0"><div style="font-size:17px;font-weight:600">'+esc(rpVia(k))+'</div><small style="color:var(--mut);font-size:13px">'+(rpv[k]?'Eigen route. Tik om te wijzigen of te herstellen.':'Automatisch. Tik om zelf een route te kiezen.')+'</small></div>'+RPCH+'</div></div>'
  +(rpSv[k]?'<button type="button" class="pbtn" id="rpFg" style="background:none;color:var(--mut)">Bewaard wachtwoord wissen</button>':'')
  +(rpo[k]&&rpo[k].g?'<button type="button" class="pbtn" id="rpRm" style="background:none;color:var(--mut)">Uit mijn lijst halen</button>':'');
 $('rp').innerHTML=h;chips();rpHelp();rpX();
 const alive=()=>my===rpTok&&$('rc_st'),cb=id=>$('rc_'+id).querySelector('.rcb');
 const setOpen=id=>{const e=$('rc_'+id);e.querySelector('.rcb').hidden=false;e.querySelector('.rcv').classList.add('up');rpOpen[k+id]=true};
 const busy=(b,id)=>{rpBusy=b;$('rp').querySelectorAll('.rcf,#rpPg,#rpNbM').forEach(x=>{x.disabled=b});const f=id&&$('rp').querySelector('.rcf[data-f="'+id+'"]');if(f)f.classList.toggle('sp',b)};
 const bind=()=>{
  const bh=$('rpBh');if(bh)bh.onclick=()=>rpLogin(k,nm,kf);
  const pd=$('rpPd');if(pd)pd.onclick=()=>rpRoute(k,nm);
  const m=$('rpNbM');if(m)m.onclick=()=>nbGo(true);
 };
 $('rp').querySelectorAll('.rch[data-c]').forEach(e=>e.onclick=ev=>{if(ev.target.closest('.rcf'))return;const b=e.parentNode.querySelector('.rcb');b.hidden=!b.hidden;e.querySelector('.rcv').classList.toggle('up',!b.hidden);rpOpen[k+e.dataset.c]=!b.hidden});
 $('rp').querySelectorAll('.rcf').forEach(e=>e.onclick=ev=>{ev.stopPropagation();if(e.dataset.f==='st')status();else if(e.dataset.f==='vr')verGo();else nbGo(false)});
 async function status(){
  if(rpBusy)return;busy(true,'st');setOpen('st');const old=rpStC[k]?rpStRows(rpStC[k],rpStP[k]):'';cb('st').innerHTML='<p class="cfh" style="margin:14px 18px">Status ophalen…</p>'+old;
  const j=await rpReq('status',kf,'');if(!alive())return;
  if(j&&j.st===2){if(rpStC[k])rpStP[k]=rpStC[k];j.at=Date.now();rpStC[k]=j;cb('st').innerHTML=rpStRows(j,rpStP[k]);role(j);
   busy(false,'st')}
  else{busy(false,'st');cb('st').innerHTML='<p class="cfh" style="margin:14px 18px">'+esc(j?'Geen antwoord van de repeater. Hij kan te ver weg zijn, of de klok van de node staat nog niet goed (de repeater weigert dan het inloggen). Probeer het opnieuw.':rpErr)+'</p>'+old}
 }
 function role(j){
  if(j.role>=2)delete rpLost[k];else if(rpo[k]&&!rpo[k].g)rpLost[k]=true;   // we thought we were admin, but the repeater sees a guest
  if(j.role>=2&&(!rpo[k]||rpo[k].g)){rpo[k]={n:nm};rpoSave()}
  else if(j.role<2&&!rpo[k]){rpo[k]={n:nm,g:1};rpoSave()}   // looked at as a guest: stays in your list
  $('rpBhW').innerHTML=rpBeh(adm());rpHelp();bind();const r=$('rpRo');if(r)r.textContent=rpRole(j.role);
 }
async function verGo(){
  if(rpBusy)return;busy(true,'vr');setOpen('vr');const old=rpVer[k]?verBody():'';cb('vr').innerHTML='<p class="cfh" style="margin:14px 18px">Versie ophalen…</p>';
  const fail=m=>{cb('vr').innerHTML='<p class="cfh" style="margin:14px 18px">'+esc(m)+'</p>'+old};
  if(!rpStC[k]&&!adm()){const l=await rpReq('login',kf,'');if(!alive())return;if(!l||l.st!==2){busy(false,'vr');fail(l?'Inloggen als gast lukte niet.':rpErr);return}}   // a guest login first (blank password)
  const v=await rpReq('cmd',kf,'ver');if(!alive())return;busy(false,'vr');
  if(v&&v.st===2&&v.txt){rpVer[k]={t:v.txt,at:Date.now()};cb('vr').innerHTML=verBody()}
  else{const m=v?(v.err||''):rpErr;fail(/inloggen/i.test(m)?'De node is niet meer ingelogd. Log opnieuw in via Beheer.':v?'Geen antwoord. Sommige repeaters geven de versie alleen aan beheerders.':m)}
 }
 async function nbGo(add){
  if(rpBusy)return;const c=rpNbC[k];busy(true,'nb');setOpen('nb');
  const j=await rpReq('nb',kf,add&&c?String(c.nb.length):'0');if(!alive())return;busy(false,'nb');
  if(j&&j.st===2){rpNbC[k]={tot:j.tot,nb:add&&c?c.nb.concat(j.nb):j.nb,at:Date.now()};nc2()}
  else{let m=$('rpNbE');if(!m){cb('nb').insertAdjacentHTML('afterbegin','<p class="cfh" id="rpNbE" style="margin:12px 18px"></p>');m=$('rpNbE')}m.textContent=j?'Geen antwoord van de repeater. Probeer het opnieuw.':rpErr}
 }
 function nc2(){const c=rpNbC[k];cb('nb').innerHTML=!c.nb.length?'<p class="cfh" style="margin:14px 18px">Deze repeater heeft nog geen buren gehoord.</p>':'<div class="rcn">De '+c.nb.length+' sterkste van '+c.tot+' · bijgewerkt '+hm(c.at)+'</div>'+rpNb(c)+(c.nb.length<c.tot?'<button type="button" class="rcl" id="rpNbM">Toon meer ('+(c.tot-c.nb.length)+')</button>':'');$('rc_nb').querySelector('.rcr').textContent=c.tot;bind()}
 async function ping(){
  if(rpBusy)return;busy(true);const pg=$('rpPg');pg.textContent='…';$('rpPr').innerHTML='<div>Bezig…</div><small>Even wachten, een ping kan tot ongeveer 10 s duren</small>';
  const j=await rpReq('ping',kf);if(!alive())return;pg.textContent='Ping';busy(false);
  if(j&&j.st===2)$('rpPr').innerHTML='<div class="okc">Direct bereik</div><small>SNR heen '+rpD(j.so,1)+' dB · terug '+rpD(j.sb,1)+' dB · '+rpD(j.ms/1000,1)+' s</small>';
  else $('rpPr').innerHTML='<div>Geen direct antwoord</div><small>'+esc(j?'De repeater antwoordde niet direct. Hij kan te ver weg zijn of alleen via andere repeaters bereikbaar.':rpErr)+'</small>';
  rpPC[k]=$('rpPr').innerHTML;
 }
 $('rpPg').onclick=ping;if(rpPC[k])$('rpPr').innerHTML=rpPC[k];
 const rm=$('rpRm');if(rm)rm.onclick=async()=>{if(rpSv[k])await rpPwSave(kf,'');delete rpo[k];rpoSave();rpList()};
 const fg=$('rpFg');if(fg)fg.onclick=async()=>{await rpPwSave(kf,'');rpLost[k]=true;delete rpStC[k];rpDet(k,0)};
 bind();
 if(auto&&!sc)status();
}
$('rp').addEventListener('click',e=>{if(e.target.closest('a'))return;const r=e.target.closest('.rr');if(r&&r.dataset.k)rpDet(r.dataset.k,0)});
$('rptabs').children[0].onclick=()=>rpTab(0);$('rptabs').children[1].onclick=()=>rpTab(1);
$('f_rpt').onchange=()=>{try{localStorage.setItem('dwst_rpt',$('f_rpt').checked?'1':'0')}catch(e){}rpApply()};
rpApply();
</script></body></html>
)rawliteral";
