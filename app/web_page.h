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
:root{--red:#d9372b;--gb:#f2f2f7;--gc:#fff;--gec:#fff;--gi:#f2f2f7;--bg:#fff;--fg:#1b1b1b;--mut:#6b6b6b;--card:#f2f2f4;--acc:#4a46b0;--btn:#5b57c4;--mine:#5b57c4;--bd:#d9d9de;--bub:#f2f2f4;--lst:#fff;--warn:#fff3cd;--ok:#1a8f3c}
:root:not([data-theme=dark]) .row{--nl:36%}
:root[data-theme=dark]{--red:#ff6b61;--gb:#000;--gc:#1c1c1e;--gec:#2c2c2e;--gi:#2c2c2e;--bg:#111214;--fg:#eee;--mut:#9a9aa2;--card:#1d1e22;--acc:#9a97f2;--btn:#5b57c4;--bd:#33343a;--bub:#2c2c2e;--lst:#000;--mine:#5b57c4;--warn:#4a3c10;--ok:#4cc46f}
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
#ddb{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:14;background:rgba(0,0,0,.94)}:root:not([data-theme=dark]) #ddb{background:rgba(255,255,255,.96)}
#dd{display:none;position:absolute;z-index:15;overflow-y:auto;border:0}
.ddh{font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.ddg{margin:0 12px;background:var(--gc);border-radius:12px;overflow:hidden}
.ddr{display:flex;align-items:center;position:relative}
.ddr+.ddr::before{content:'';position:absolute;top:0;left:14px;right:0;height:1px;background:var(--bd)}
.ddp{flex:1;min-width:0;text-align:left;background:none;color:var(--fg);border:0;border-radius:0}
.ddp small{display:block}
.dds{background:none;border:0;font-size:20px;line-height:1;padding:0 14px;min-width:50px;display:inline-flex;align-items:center;justify-content:center;color:var(--fg)}
.dds svg{display:block}
.ddn{display:flex;gap:8px;margin:20px 12px 0;background:var(--gc);border-radius:12px}
.ddn input{flex:1;min-width:0;background:none;border:0;border-radius:0;padding:10px 8px}
.ddf{font-size:12px;line-height:1.4;color:var(--mut)}
@keyframes ddin{from{opacity:0;transform:translateX(-26px)}}
@keyframes ddout{to{opacity:0;transform:translateX(-16px)}}
@keyframes ddbin{from{opacity:0}}
@keyframes ddbout{to{opacity:0}}
#dd{animation:ddin .25s cubic-bezier(.2,.9,.25,1)}
#dd{scrollbar-width:none}#dd::-webkit-scrollbar{display:none}   /* the list scrolls, but without a bar */
#ddb{animation:ddbin .2s ease-out}
#dd.out{animation:ddout .16s ease-in forwards;pointer-events:none}
#ddb.out{animation:ddbout .16s ease-in forwards;pointer-events:none}
@keyframes ddxo{from{grid-template-rows:0fr;opacity:0}to{grid-template-rows:1fr}}
.ddx{display:grid;grid-template-rows:1fr;position:relative}
.ddx.ani{animation:ddxo .25s ease-out}.ddx.shut{animation:ddxc .16s ease-in forwards;pointer-events:none}
@keyframes ddxc{from{grid-template-rows:1fr}to{grid-template-rows:0fr;opacity:0}}
.ddr:has(+.ddx.ani) .chev.open svg{animation:chv .25s ease-out}@keyframes chv{from{transform:none}}
.ddxi{min-height:0;overflow:hidden}
.ddxi>*:last-child{margin-bottom:12px}
.ddxi .grp{background:var(--gi)}
.ddxi .gl{margin:14px 4px 6px}
.ddx::before,.ddx+.ddr::before{content:'';position:absolute;top:0;left:14px;right:0;height:1px;background:var(--bd)}
.ddp:active{background:rgba(128,128,128,.22)}.swp .ddp:active{background:none}.ddgh{pointer-events:none}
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
:is(#dd,#rgp) .kin::placeholder{color:var(--mut);font-family:inherit}
:is(#dd,#rgp) .kic{display:flex;flex:0 0 auto}
:is(#dd,#rgp) .kb{background:none;border:0;border-radius:0;padding:0;width:42px;height:44px;display:flex;align-items:center;justify-content:center;color:var(--acc)}
:is(#dd,#rgp) .kb:active{opacity:.45}
:is(#dd,#rgp) .kb.arm{color:#ff9f0a}
:is(#dd,#rgp) .shf.err{color:var(--red)}
:is(#dd,#rgp) .shr{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:48px;padding:0 16px;font-size:15px;color:var(--fg);border-bottom:1px solid var(--bd)}
:is(#dd,#rgp) .shr:last-child{border-bottom:0}
:is(#dd,#rgp) .shr input[type=text]{flex:1;min-width:0;background:none;border:0;border-radius:0;padding:12px 0;color:var(--fg);font-size:16px}
:is(#dd,#rgp) .shm{color:var(--mut)}
:is(#dd,#rgp) .shd{color:var(--red);cursor:pointer}
:is(#dd,#rgp) .shf{font-size:12px;line-height:1.4;color:var(--mut);margin:7px 8px 0}
input,select,button,textarea{font:inherit;color:var(--fg);background:var(--bg);border:1px solid var(--bd);border-radius:8px;padding:8px}
textarea{width:100%;font-family:ui-monospace,Menlo,monospace;overflow-wrap:anywhere}
/* 16px keeps iOS from zooming in when a field is tapped; no coloured focus outline, same calm look as the message field */
input,select,textarea{font-size:16px}
input:focus,select:focus,textarea:focus,button:focus{outline:0}
button{background:var(--btn);color:#fff;border:0;cursor:pointer}
button.sec{background:var(--card);color:var(--fg);border:1px solid var(--bd)}
#lkb{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:none;align-items:center;justify-content:center;color:var(--fg)}
#lgn{position:fixed;top:0;left:0;right:0;bottom:0;z-index:300;display:none;flex-direction:column;align-items:center;justify-content:flex-start;padding:max(48px,16vh) 16px 24px;overflow-y:auto;background:var(--gb);color:var(--fg)}:root[data-theme=dark] #lgn{background:var(--gc)}
body.lgnon #lgn{display:flex}
#lgn .bn{font:700 34px/1 system-ui,sans-serif;letter-spacing:.5px}#lgn .bn b{color:var(--acc)}
#lgn p{color:var(--mut);font-size:14px;margin:8px 0 28px}
#lgn input{width:100%;max-width:400px;box-sizing:border-box;height:56px;border-radius:22px;border:0;padding:0 18px;font-size:17px;background:var(--gc);color:var(--fg)}:root[data-theme=dark] #lgn input{background:var(--gec)}
#lgn .er{min-height:20px;color:var(--red);font-size:14px;margin:10px 0 4px}
.eyw{position:relative;display:block;width:100%}.eyw>input{padding-right:50px!important}
.eyb,#lgn .eyb{display:flex;align-items:center;justify-content:center;flex:none;width:44px;height:44px;padding:0;margin:0;border:0;border-radius:0;background:none;box-shadow:none;color:var(--mut);cursor:pointer}
.eyb.on,#lgn .eyb.on{color:var(--acc)}
.eyw .eyb{position:absolute;right:3px;top:0}#lgn .eyw{max-width:400px}#lgn .eyw .eyb{top:6px;right:7px}
#cfg .fl .eyb{margin:0 -11px 0 -6px}
#wfm{display:flex;gap:12px;margin:8px 12px 6px;padding:14px;border-radius:22px;background:rgba(255,97,90,.14)}#wfm[hidden],#r_net[hidden]{display:none!important}#r_net[hidden]+.fl::before,#r_net[hidden]+.fl::after{display:none}
#wfm svg{flex:none;color:var(--red)}#wfm b{display:block;font-size:16px;font-weight:600;margin-bottom:3px;overflow-wrap:anywhere}#wfm small{display:block;font-size:14px;line-height:1.4;color:var(--mut)}
:root:not([data-theme=dark]) #wfm svg{color:#d93025}
#lgn #lgr{background:none;color:var(--mut);height:40px;margin-top:14px;font-size:15px}
#lgn #lgr[hidden]{display:none}
#lgn #lgb:active{opacity:.6}
#lgn button{width:100%;max-width:400px;height:50px;border-radius:25px;border:0;background:#5a55c3;color:#fff;font-size:17px;cursor:pointer}
#cog{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1)}
#cog svg{display:block}
#ovt{flex:1;text-align:center}
#ovi[hidden]{visibility:hidden}   /* keeps its place, so the title stays in the middle */
#r_fe[hidden]{display:none!important}
#ovi.on{color:var(--acc)}
#cfg .cfh{font-size:12px;line-height:1.4;color:var(--mut)}
#st{display:flex;font-size:11.5px;color:var(--mut);margin-top:3px;white-space:nowrap;overflow:hidden}
#st>span{flex:none}
#st>.stw{flex:0 1 auto;min-width:5ch;overflow:hidden;text-overflow:ellipsis}   /* a long wifi name gives way first, the rest of the line stays in view */
#vu{height:3px;margin-top:5px;border-radius:2px;background:var(--bd);overflow:hidden}
#vu i{display:block;height:100%;width:1%;border-radius:2px;background:#34c759;transition:width .8s ease-out,background-color .8s}
#banner{display:none;background:var(--warn);padding:8px 12px;font-size:14px;flex:none}
#list{flex:1;min-height:0;background:var(--lst);border-top:13px solid transparent;overflow-y:auto;padding:10px 12px;-webkit-overflow-scrolling:touch;overscroll-behavior:contain}
.row{align-items:flex-end;margin:0 0 10px;--nl:70%}
.row.mine{justify-content:flex-end}
.row{position:relative}
.row.swr .msg{transition:transform .42s cubic-bezier(.2,1.15,.3,1)}
.swh{position:absolute;right:6px;top:50%;width:30px;height:30px;margin-top:-15px;border-radius:50%;background:rgba(120,120,128,.36);color:var(--fg);font:600 16px/30px -apple-system,system-ui,sans-serif;text-align:center;opacity:0;transform:scale(.5);pointer-events:none}
.swh.on{background:var(--acc);color:#fff}
.row.sys{justify-content:center}
.row.gn{margin-bottom:2px}
.row.in{animation:pop .34s cubic-bezier(.2,.9,.25,1);transform-origin:0 100%}
.row.in:not(.mine){animation:popl .5s cubic-bezier(.3,.55,.3,1) .18s backwards}   /* received: the list makes room first (glide), then the message grows from the left */
.row.in.mine{transform-origin:100% 100%}
@keyframes popl{from{opacity:0;transform:scale(.5)}55%{opacity:1}to{opacity:1;transform:none}}
@keyframes pop{from{opacity:0;transform:translateY(16px) scale(.94)}to{opacity:1;transform:none}}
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
#dnb{position:absolute;left:50%;top:-11px;transform:translateX(-50%);min-width:20px;height:20px;padding:0 6px;border-radius:10px;background:#7b78e8;color:#fff;font:600 12px/20px Inter,system-ui,sans-serif;text-align:center}
#dnb[hidden]{display:none}
#fd{position:absolute;left:50%;transform:translateX(-50%);z-index:5;padding:4px 12px;border-radius:14px;font-size:12px;color:var(--mut);white-space:nowrap;pointer-events:none;opacity:0;transition:opacity .25s;background:var(--gl-bg);border:1px solid var(--gl-bd);box-shadow:var(--gl-sh),0 4px 14px rgba(0,0,0,.25);-webkit-backdrop-filter:blur(18px) saturate(1.6);backdrop-filter:blur(18px) saturate(1.6)}
#fd.show{opacity:1}
.msg{display:flow-root;background:var(--bub);border-radius:20px;padding:8px 13px 6px;max-width:88%;word-wrap:break-word;overflow-wrap:anywhere;cursor:pointer}
.msg.mine{background:var(--mine);color:#fff;max-width:88%}
.msg.mine .meta,.msg.mine .ms{color:rgba(255,255,255,.72)}
.msg.mine .ms.ok{color:#fff}
.mt.mtx{float:none;clear:both;margin:6px 0 -1px}
.msg.mine .ms.bad{display:inline-flex;align-items:center;gap:6px;background:#d32f2f;color:#fff;font-weight:700;border-radius:99px;padding:3px 11px;font-size:12px}.ms.bad.tap{cursor:pointer;-webkit-tap-highlight-color:transparent}.ms.bad.tap:active{filter:brightness(.88)}
.ms.bad .rpt{background:none;color:#fff;padding:0;margin:0;font-size:15px;pointer-events:none}
.dmx.bad{color:var(--red);font-weight:600}
:root[data-theme=dark] .dmx.bad{color:#ff7b73}
.msg.tome{box-shadow:inset 3px 0 0 var(--acc)}
.msg.sys{background:none;color:var(--mut);font-size:13px;text-align:center;max-width:100%;cursor:default;padding:4px}
.head{display:flex;align-items:center;gap:7px;margin-bottom:2px;min-width:0}
.who{font-weight:600;font-size:13px;color:hsl(var(--h),70%,var(--nl));white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.loc{display:inline-flex;flex:none;color:var(--mut);opacity:.75;padding:4px 6px;margin:-4px -2px;text-decoration:none}
.loc:active{opacity:1;color:var(--acc)}
.txt{display:inline;white-space:pre-line;font-size:16px;line-height:1.4}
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
#ac{position:absolute;left:12px;right:12px;bottom:calc(100% + 6px);max-height:40vh;overflow-y:auto;overscroll-behavior:contain;background:var(--gec);border-radius:14px;box-shadow:0 8px 28px rgba(0,0,0,.35),0 0 0 .5px rgba(128,128,128,.3);z-index:5}
#ac[hidden]{display:none}
#ac button{display:block;width:100%;text-align:left;background:linear-gradient(rgba(120,120,128,.4),rgba(120,120,128,.4)) 16px 100%/calc(100% - 16px) 1px no-repeat;color:var(--fg);border:0;border-radius:0;padding:13px 16px;font:17px -apple-system,system-ui,sans-serif;-webkit-tap-highlight-color:transparent}
#ac button:active{background-color:rgba(120,120,128,.24)}
#ac button:last-child{background-image:none}
/* full-screen sheet for settings and message details */
#con,#ov{--ln:rgba(255,255,255,.16)}
#con{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:30;color:var(--fg);flex-direction:column;font:12px/1.45 ui-monospace,Menlo,monospace}
:root:not([data-theme=dark]) #con,:root:not([data-theme=dark]) #ov{--ln:var(--bd)}
#conh{display:flex;gap:8px;justify-content:space-between;align-items:center;padding:6px 10px;background:var(--card);border-bottom:1px solid var(--ln);font:600 14px -apple-system,system-ui,sans-serif;flex:none}
#conh button{background:none;border:0;color:var(--fg);font-size:14px;padding:6px 8px}
.ctab,.cact{display:flex;gap:2px;padding:3px;border-radius:20px;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1)}
.crt{display:flex;align-items:center;gap:8px;margin-left:auto}
.ctab button{padding:6px 10px !important;border-radius:16px !important}
.cact button{width:38px;height:34px;padding:0 !important;display:flex;align-items:center;justify-content:center;border-radius:17px !important}.cact :is(#conq,#cono).on{color:var(--acc)}
#cono{position:relative}#cono.raw::after{content:"";position:absolute;top:5px;right:5px;width:7px;height:7px;border-radius:50%;background:#34c759}   /* raw packets are being kept */
.ctab button.on{background:var(--mine) !important;color:#fff !important}
#con.k-cli #conp,#con.k-st #conp,#con:not(.k-st) #conq,#con:not(.k-rx) #cono{display:none}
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
#con{background:var(--gb)}:root[data-theme=dark] #con{background:var(--gc)}
#con #conh{position:relative;background:transparent;border-bottom:0;padding:10px 16px 6px}
#con #cstt{position:absolute;left:0;right:0;pointer-events:none;justify-content:center;background:none;border:0;box-shadow:none;padding:0;font:600 17px -apple-system,system-ui,sans-serif}
#con.k-log #log{flex:1;margin:8px 16px 0;padding:14px 18px;border-radius:22px;background:var(--gc);font-size:12px}
:root[data-theme=dark] #con.k-log #log{background:var(--gec)}
#con.k-st #stl{padding:8px 16px calc(28px + env(safe-area-inset-bottom,0px))}
#con.k-st .sts{font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;margin:26px 20px 8px}#con.k-st .sts:first-child{margin-top:12px}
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
#con.k-cli .cl.er{color:var(--red)}
#con.k-cli .cl.er::before{content:"\2715";display:inline-flex;align-items:center;justify-content:center;width:15px;height:15px;margin-right:8px;border-radius:50%;background:#ff453a;color:#fff;font-size:9px;vertical-align:1px}
#con.k-cli .cl{width:auto;max-width:none;margin:0 0 6px;padding:0;border-radius:0;background:none;color:var(--fg);font:inherit}
#con.k-cli .cl.me::before{content:"> ";opacity:.55}
#con.k-cli .cl.me{margin-left:0;color:var(--fg);background:none}
#logb{display:none;flex:none;gap:10px;margin:12px 16px calc(14px + env(safe-area-inset-bottom,0px))}#con.k-log #logb{display:flex}
#lgf,#lgc{height:48px;box-sizing:border-box;border-radius:24px;border:0;background:var(--gc);font:16px -apple-system,system-ui,sans-serif;outline:none}:root[data-theme=dark] :is(#lgf,#lgc){background:var(--gec)}
#lgf{flex:1;min-width:0;padding:0 18px;color:var(--fg)}#lgc{flex:none;padding:0 18px;color:var(--acc);cursor:pointer}
#conrz{display:none}
#log{margin:0;padding:8px 12px;overflow-y:auto;white-space:pre-wrap;overflow-wrap:anywhere;-webkit-overflow-scrolling:touch;color:var(--fg)}
#rxt{display:none;flex:none;padding:8px 16px 4px;font:16px -apple-system,system-ui,sans-serif}#con.k-rx.opt #rxt{display:block}
.rxg{background:var(--gc);border-radius:22px;overflow:hidden}:root[data-theme=dark] .rxg{background:var(--gec)}
.rxo{position:relative;display:flex;align-items:center;justify-content:space-between;gap:12px;width:100%;min-height:50px;box-sizing:border-box;padding:0 18px;border:0;border-radius:0;background:none;color:var(--fg);font:inherit;text-align:left}.rxo[hidden]{display:none}
.rxo+.rxo::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#rxsv{color:var(--acc);cursor:pointer}#rxsv:disabled{opacity:.45}
#rxhint{margin:8px 20px 0;font-size:12px;line-height:1.5;color:var(--mut)}
#rxl{overflow-y:auto;-webkit-overflow-scrolling:touch;-webkit-mask-image:linear-gradient(transparent,#000 14px);mask-image:linear-gradient(transparent,#000 14px);padding:12px 16px calc(16px + env(safe-area-inset-bottom,0px));font:14px/1.45 -apple-system,system-ui,sans-serif}
#out{padding:10px 12px 4px;overflow-y:auto;-webkit-overflow-scrolling:touch}
.cl{width:fit-content;max-width:88%;margin:0 0 8px;padding:8px 12px;border-radius:16px;white-space:pre-wrap;overflow-wrap:anywhere;font:12.5px/1.5 ui-monospace,Menlo,monospace}
.cl.me{margin-left:auto;background:var(--mine);color:#fff;border-bottom-right-radius:4px}
.cl.re{background:var(--bub);color:var(--fg);border-bottom-left-radius:4px}
.rxc{display:flex;gap:10px;padding:13px 14px;margin:0 0 12px;border-radius:22px;background:var(--gc);cursor:pointer}:root[data-theme=dark] .rxc{background:var(--gec)}
.rxb{flex:none;width:24px;height:24px;box-sizing:border-box;border-radius:8px;border:1.5px solid var(--acc);color:var(--acc);font:600 13px/21px system-ui,sans-serif;text-align:center}
.rxb.t{background:var(--mine);border-color:var(--mine);color:#fff}
.rxt{flex:1;min-width:0}
.rxh{display:flex;justify-content:space-between;align-items:flex-start;gap:8px}
.rxh>span:first-child{min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.rxh b{font-weight:600;color:var(--fg)}
.rxh i{font-style:normal;font-size:10.5px;color:var(--acc);margin-left:6px}
.rxs{flex:none;display:flex;align-items:center;gap:5px;font-size:12px;color:var(--mut)}
.rxs svg{width:22px;height:17px}
.rxm{color:var(--mut);font-size:13px;margin:2px 0 0}
.rxx{display:none;margin-top:8px}.rxc.o .rxx,#rxl.all .rxx{display:block}   /* the details: a tap on the card, or always with the switch */
.rxr{display:flex;gap:8px;font:12px/1.5 ui-monospace,Menlo,monospace}
.rxr>span:first-child{flex:none;width:106px;color:var(--mut)}
.rxr>span:last-child{flex:1;min-width:0;color:var(--fg);overflow-wrap:anywhere}
.rh{display:inline-block;margin-right:5px}
.rs{position:fixed;inset:0;display:flex;align-items:center;justify-content:center;padding:24px;background:var(--bg);color:var(--fg)}
.rsc{background:var(--card);border-radius:22px;padding:30px 24px;max-width:340px;text-align:center}
.rsc h2{font-size:19px;font-weight:600;margin:16px 0 6px}
.rsc p{margin:0;font-size:15px;line-height:1.45}
.rsc small{display:block;margin-top:14px;font-size:12px;line-height:1.4;color:var(--mut)}
.rsp{width:34px;height:34px;margin:0 auto;border-radius:50%;border:3px solid var(--ln,rgba(128,128,128,.3));border-top-color:var(--acc);animation:rsr .9s linear infinite}
@keyframes rsr{to{transform:rotate(360deg)}}
/* a screen slides in from the right and leaves the same way (the lists come from the left); on a laptop the windows only fade */
@keyframes ovin{from{opacity:0;transform:translateX(26px)}}
@keyframes ovout{to{opacity:0;transform:translateX(16px)}}
#ov,#con{animation:ovin .25s cubic-bezier(.2,.9,.25,1)}
#ov.out,#con.out{display:flex!important;pointer-events:none;animation:ovout .16s ease-in forwards}   /* closed already for the code, only still on its way out */
#ov{display:none;position:absolute;top:0;left:0;right:0;bottom:0;z-index:20;background:var(--lst);flex-direction:column}
#ovh{display:flex;justify-content:space-between;gap:8px;align-items:center;padding:6px 12px;border-bottom:1px solid var(--ln);background:var(--lst);font-weight:600;flex:none}
#conh #conx,#ovx,#ovi{flex:none;width:40px;height:40px;padding:0;border-radius:50%;display:flex;align-items:center;justify-content:center;background:rgba(120,120,128,.28);border:1px solid rgba(255,255,255,.1);color:var(--fg);font-size:0}
#ovc{flex:1;min-height:0;overflow-y:auto;padding:12px}
.quote{background:var(--card);border-radius:10px;padding:8px 10px;margin-bottom:10px;overflow-wrap:anywhere}
.kv{margin:4px 0}
#ovc h4{margin:16px 0 6px}
/* iOS pushes the whole page up when a field gets the focus, except when that field is invisible at that very moment: one blink of 10 ms, too short to see */
@keyframes kbo{0%{opacity:0}100%{opacity:1}}
@media(max-width:899px){#ovc input:not([type=checkbox]):focus,#ovc textarea:focus{animation:kbo .01s}}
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
.rpt{background:none;border:0;color:inherit;font:inherit;line-height:1;padding:7px 9px;margin:-7px -5px -7px -9px;cursor:pointer;-webkit-tap-highlight-color:transparent}.rpt:disabled{opacity:.35}
@keyframes sp{to{transform:rotate(360deg)}}
.ms.bad{color:var(--red);font-weight:600}
#st svg{height:11px;width:14px;vertical-align:-1px;margin-right:3px}
#st .ok{color:#34c759;font-weight:600}
#st .dim{opacity:.45}
.gl{margin:20px 4px 6px;font-size:12px;letter-spacing:.06em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.gl:first-child{margin-top:6px}
.grp{background:var(--card);border-radius:14px;overflow:hidden}
#cfg .fl{display:flex;align-items:center;justify-content:space-between;gap:12px;margin:0;color:var(--fg)}
#cfg .fl:last-child{border-bottom:0}
#cfg .fl>span{flex:none}
#cfg .fl input,#cfg .fl select{flex:1;min-width:0;width:auto;text-align:right;text-align-last:right;background:none;border:0;border-radius:0;padding:12px 0;color:var(--mut);font-size:16px;-webkit-appearance:none;appearance:none}
#cfg .fl input::placeholder{color:var(--mut)}
.swrow{padding-top:10px !important;padding-bottom:10px !important}
#cfg:not(.pon) .pf{display:none}
#pushTb{flex:1;text-align:right;background:none;border:0;color:var(--acc);font-size:16px;padding:12px 0;cursor:pointer}#pushTb:disabled{opacity:.5}
#cfg:not(.xon) .xi{display:none}
.xbt{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px;margin:0 0 8px}
.xbt button{padding:14px 10px;border-radius:22px;font-size:16px;background:var(--gc);color:var(--fg);border:0;cursor:pointer;transition:opacity .16s}:root[data-theme=dark] .xbt button{background:var(--gec)}
.xbt button:active{opacity:.6}
#x_up{grid-column:1/-1}
.xlp{margin:0;border-top:1px solid var(--ln)}.xlp .xlt{margin:0 0 10px;color:var(--mut);font-size:14px;line-height:1.4}.xlp+.fl{border-top:1px solid var(--ln)}
.xlk{padding:12px 16px;margin-top:8px}.xlk input{display:block;width:100%;box-sizing:border-box;height:44px;border:0;border-radius:12px;background:rgba(120,120,128,.18);padding:0 12px;font-size:16px;color:var(--fg);margin:0 0 10px}
.xlk .xb{display:block;width:100%;padding:12px;border-radius:12px;border:0;background:rgba(120,120,128,.24);color:var(--fg);font-size:16px;margin:0 0 10px;cursor:pointer}.xlk .xb:last-child{margin-bottom:0}
.swrow .t{flex:1;min-width:0;font-size:15px;color:var(--fg)}
.wm{display:block;font-style:normal;font-size:12px;color:var(--mut,#8e8e93);font-weight:400;margin-top:1px}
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
#dd{left:0;right:0;bottom:0;max-height:none;border-radius:28px 28px 0 0;background:var(--gb);padding:6px 0 calc(28px + env(safe-area-inset-bottom,0px));box-shadow:0 -1px 0 rgba(0,0,0,.06)}
:root[data-theme=dark] #dd{background:var(--gc);box-shadow:0 -1px 0 rgba(255,255,255,.1)}
.ddg,.ddn{border-radius:22px;margin-left:16px;margin-right:16px}
:root[data-theme=dark] .ddg,:root[data-theme=dark] .ddn{background:var(--gec)}
.ddn{margin-top:30px;padding:6px 6px 6px 10px}.ddn button{border-radius:16px;padding:0 14px}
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
#idb textarea{display:block;width:100%;box-sizing:border-box;border:0;border-radius:0;background:none;color:var(--fg);font:16px/1.45 ui-monospace,Menlo,monospace;padding:14px 18px;resize:none;outline:none}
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
/* new message, new group, adverts, contact link: the same cards, fields and headings as the settings */
#ov.cfgs :is(.nbq,.nbg,.nbman,.avg,.avw,.avc,.ngf){background:var(--gc)}:root[data-theme=dark] #ov.cfgs :is(.nbq,.nbg,.nbman,.avg,.avw,.avc,.ngf){background:var(--gec)}
#ov.cfgs :is(.nbg,.nbman,.avg,.avw){border-radius:22px}
#ov.cfgs .nbq{height:52px;border-radius:22px;padding:0 18px;margin:4px 0 0}
#ov.cfgs .nbman{margin-top:12px}#ov.cfgs .nbman>button{min-height:56px;padding:12px 18px;font-size:17px}#ov.cfgs .nbman>button b{font-weight:400}#ov.cfgs .nbman>button small{font-size:13px}#ov.cfgs .nbman .mb{padding:0 18px 18px}
#ov.cfgs .nbh{padding:0;margin:26px 20px 8px}
#ov.cfgs .nbr,#ov.cfgs .avc{padding:12px 18px 12px 14px}
#ov.cfgs .nbn1{font-weight:400;font-size:17px}
#ov.cfgs .nbr+.nbr::before,#ov.cfgs .avr+.avr::before{content:'';position:absolute;z-index:2;top:0;left:70px;right:0;height:1px;background:var(--ln)}#ov.cfgs .avr+.avr{border-top:0}
#ov.cfgs .nbt{font-size:12px;line-height:1.5;padding:10px 20px 0}
#ov.cfgs .ngf{border-radius:22px;padding:6px 6px 6px 10px;margin-top:4px}#ov.cfgs .ngf .nbq{background:none!important;height:44px;margin:0;padding:0 8px}#ov.cfgs .ngf .nbk{border-radius:16px;padding:0 14px;font-weight:400;font-size:16px}
#ov.cfgs .avw{padding:14px 18px;margin-top:26px}#ov.cfgs .avw b{font-weight:400}
#ov.cfgs .avg{margin-top:12px}#ov.cfgs #av .nbq{margin-top:12px}
#ov.cfgs .avw.arm{background:#ff453a}
#ov.cfgs .advch{display:flex;gap:0;flex-wrap:nowrap;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px;margin:4px 0 0}
#ov.cfgs .avf{flex:1;height:34px;padding:0 6px;border:0;background:none;color:var(--mut);border-radius:19px;font-size:15px;font-weight:500}#ov.cfgs .avf.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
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
#cfg .cs.o .csb{border-top:1.5px solid rgba(91,87,196,.55);padding:4px 0 14px}
:root[data-theme=dark] #cfg .cs.o .csb{border-top-color:rgba(154,151,242,.6)}
#cfg .cs.o .csh{background:rgba(0,0,0,.05)}
:root[data-theme=dark] #cfg .cs.o .csh{background:rgba(255,255,255,.07)}
#cfg .cs.o .csh .ic,#cfg .cs.o .csh svg{color:var(--acc)}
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
#pnm{padding:2px 0;font-size:24px;font-weight:600;color:var(--fg);overflow:hidden;text-overflow:ellipsis;white-space:nowrap}#pnm.em{color:var(--mut)}.prof{cursor:pointer;-webkit-tap-highlight-color:transparent}.prof:active{filter:brightness(.94)}
#pid{display:flex;align-items:center;gap:6px;width:100%;padding:4px 0 0;border:0;background:none;border-radius:0;text-align:left;font-size:14px;color:var(--mut)}
#pid span:first-child{min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#pid .ch{margin-left:auto;flex:none}
/* calm start: the page fades in once the first messages are in, instead of filling up piece by piece */
:root{background:var(--bg)}
body{transition:opacity .35s ease-out}
#brandv{text-align:center;padding:14px 0 30px}
#brandv .bn{font-size:22px;font-weight:700;letter-spacing:.3px;color:var(--fg)}
#brandv .bn b{font-weight:700;color:#7b78e8}
#helpa{display:inline-flex;align-items:center;justify-content:center;gap:9px;min-height:40px;padding:0 14px;color:var(--acc);background:none;border:0;font:inherit;cursor:pointer}
.rpop .rpb.hlb{padding:18px 0 6px;overflow:hidden;background:var(--gb);animation:hlbin .16s ease-out}:root[data-theme=dark] .rpop .rpb.hlb{background:var(--gec)}@keyframes hlbin{from{opacity:0;transform:scale(.96)}}
.rpop .hlb>b{text-align:center;margin-bottom:12px}
.hlb a{position:relative;display:flex;align-items:center;gap:14px;min-height:64px;padding:0 20px;color:var(--fg);text-decoration:none}.hlb a:active{opacity:.6}
.hlb a::before{content:'';position:absolute;top:0;left:20px;right:0;height:1px;background:rgba(120,120,128,.28)}
.hlb a>span{flex:1;min-width:0;font-size:17px}.hlb a small{display:block;margin-top:2px;color:var(--mut);font-size:13px}.hlb a svg{flex:none;color:var(--acc)}
#brandv small{color:var(--mut);font-size:13px}
body>*{transition:opacity .35s ease-out}
body.boot>*:not(#splash){opacity:0}body.boot #lgn{transition:none}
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
 #dd{display:flex!important;flex-direction:column;position:static;grid-column:1;grid-row:2/5;top:auto;left:auto;right:auto;bottom:auto;max-height:none;border-radius:0 0 22px 0;margin-bottom:8px;box-shadow:none;animation:none!important;transform:none;opacity:1!important;border-right:1px solid var(--bd);border-bottom:1px solid var(--bd);background:var(--gb);overflow-y:auto;padding:0}
 #dd>*{flex:none}
 #dd>.ddg.fill{flex:1 0 auto;margin-bottom:12px}   /* the last tile block runs down to the foot of the column (round at its own end); while scrolling the rows slide under the round corner of the column, like the chat under the composer */   /* the last tile block runs down to the foot of the column, so the grey goes up along both sides of the tiles */
 :root[data-theme=dark] #dd{background:var(--gc)}
 #dd::after{content:'';display:block;position:sticky;bottom:0;height:34px;margin:-34px 0 0;flex:none;pointer-events:none;--cc:var(--gb);background:radial-gradient(circle 22px at 34px 0,transparent 21px,var(--cc) 22px) left top/34px 22px no-repeat,radial-gradient(circle 22px at 0 0,transparent 21px,var(--cc) 22px) right top/34px 22px no-repeat,linear-gradient(var(--cc),var(--cc)) left bottom/100% 12px no-repeat}   /* the bar at the foot of the column stays: the rows slide under it and the block keeps its round corners above it (22 px like .ddg, 12 px side margin) */
 :root[data-theme=dark] #dd::after{--cc:var(--gc)}
 #ddb{display:none!important}
 #rgp{display:none;position:absolute;top:60px;left:16px;width:340px;max-height:min(70vh,560px);overflow-y:auto;z-index:16;background:var(--gc);border-radius:22px;padding:0 0 10px;box-shadow:0 0 0 1px rgba(128,128,128,.25),0 16px 48px rgba(0,0,0,.45)}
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
 #nw,#fd{left:calc(var(--lw) + (100% - var(--lw))/2)}
 #ov,#con{animation:ddbin .2s ease-out}#ov.out,#con.out{animation:ddbout .16s ease-in forwards}
 #ov{left:50%;top:50%;right:auto;bottom:auto;transform:translate(calc(-50% + var(--ox,0px)),calc(-50% + var(--oy,0px)));width:min(560px,92vw);height:min(780px,90vh);border-radius:26px;overflow:hidden;box-shadow:0 0 0 1px rgba(128,128,128,.3),0 20px 60px rgba(0,0,0,.5)}
 #con{left:50%;top:50%;right:auto;bottom:auto;transform:translate(calc(-50% + var(--ox,0px)),calc(-50% + var(--oy,0px)));width:var(--cw,min(900px,94vw));height:var(--chh,min(760px,90vh));border-radius:26px;overflow:hidden;box-shadow:0 0 0 1px rgba(128,128,128,.3),0 20px 60px rgba(0,0,0,.5)}
}
/* directe berichten: twee chips in de kop, tellers, gesprekkenlijst */
#chDm{display:none;flex:0 1 auto;max-width:46%;padding:0 18px;line-height:38px;white-space:nowrap}
body.ddopen #chDm{display:block}
body.ddopen #chDm[hidden]{display:none}
body.ddopen #chCh,body.ddopen #chDm{cursor:pointer;padding:0 14px;min-width:0;overflow:hidden;text-overflow:ellipsis}
#chCh.on,#chDm.on{background:var(--btn);border-color:rgba(255,255,255,.28);color:#fff;font-weight:600}
.cat{display:inline-flex;align-items:center;justify-content:center;width:20px;height:20px;margin-left:4px;border-radius:50%;background:#7b78e8;color:#fff;font-size:13px;line-height:20px;font-weight:600;vertical-align:1px}.cat::before{content:'\200b'}   /* the empty character gives it the same baseline as the count */
.cb{display:inline-block;margin-left:7px;min-width:20px;padding:0 6px;border-radius:10px;background:#7b78e8;color:#fff;font-size:13px;line-height:20px;text-align:center;font-weight:600;vertical-align:1px}
#bk{position:relative}
#bk.hn{width:auto;min-width:40px;padding:0 9px 0 10px;border-radius:20px;gap:3px}
.cb.ls{background:#d9372b}   /* red: some of these messages are gone, the node was full */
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
.dmdel{display:block;width:100%;text-align:left;background:var(--gi);color:var(--red);border:0;border-radius:12px;padding:13px 16px;font:17px -apple-system,system-ui,sans-serif}
.dmdel.arm{background:#ff453a;color:#fff}
.dmnote{font-size:12px;line-height:1.4;color:var(--mut);padding:8px 4px 0}
.dmtabs{display:none}
.dmtab{flex:1;height:38px;text-align:center;padding:0 10px;border-radius:19px;color:var(--fg);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}   /* the glass look comes from the shared rule above */
.dmtab.on{background:var(--btn);border-color:rgba(255,255,255,.28);color:#fff;font-weight:600}
@media(min-width:900px){#chDm{display:none!important}.dmtabs{display:flex}}
@media(min-width:900px){.dmtw{position:sticky;top:0;z-index:3;background:var(--gb);padding:6px 0 8px}:root[data-theme=dark] .dmtw{background:var(--gc)}}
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
#di .dibtn{display:block;width:100%;margin-top:10px;height:56px;border-radius:22px;border:0;color:var(--acc);font-size:17px}
#di .dibtn.red{color:var(--red);margin-top:28px}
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
.nbman>button{display:flex;width:100%;align-items:center;justify-content:space-between;gap:12px;background:none;border:0;padding:12px 14px;color:var(--fg);font:inherit;text-align:left;cursor:pointer;transition:opacity .16s}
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
.avw{display:block;width:100%;text-align:left;background:var(--card);border:0;border-radius:14px;padding:13px 16px;margin-top:14px;font:17px -apple-system,system-ui,sans-serif;color:var(--red)}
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
#seg.sw #chCh,#seg.sw #chDm{display:flex;align-items:center;justify-content:center}
#seg.sw .cn{min-width:0;overflow:hidden;text-overflow:ellipsis}
#seg.sw .cb{flex:none}
@media(max-width:429px){#seg.sw #chCh,#seg.sw #chDm{padding:0 9px;font-size:15px}#seg.sw .cb{margin-left:5px;padding:0 5px;font-size:12px}}
#seg.sw .chip.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
.dmtabs{margin:12px 14px 2px;padding:3px;gap:0;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px}
.dmtabs .dmtab{height:34px;background:none;border:0;box-shadow:none;color:var(--mut);border-radius:19px}
.dmtabs .dmtab.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
:root[data-theme=light]{color-scheme:light}
select option{background:var(--gc);color:var(--fg)}
#cfg.rpm>:not(#rptabs):not(#rp){display:none!important}
#rptabs{display:flex;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px;margin:4px 0 10px}
.rpc,#rp .rpfc{display:flex;background:var(--sgb);border:1px solid var(--gl-bd);border-radius:22px;padding:3px;margin:12px 0}
#rptabs[hidden],#rp[hidden]{display:none}
#rptabs button,.rpc button,#rp .rpfc button{flex:1;height:34px;padding:0 6px;border:0;background:none;color:var(--mut);border-radius:19px;font-size:15px;font-weight:500;cursor:pointer}
#rptabs button.on,.rpc button.on,#rp .rpfc button.on{background:var(--sgp);color:var(--sgt);font-weight:600;box-shadow:0 1px 3px rgba(0,0,0,.35)}
#rp .rr.nk{cursor:default}
#rp .ab2{display:flex;flex-direction:column;align-items:flex-end;gap:6px}#rp .abr{width:130px;height:6px;border-radius:3px;background:rgba(128,128,128,.3);overflow:hidden;flex:none}#rp .abr i{display:block;height:100%;border-radius:3px;background:#34c759}
#rp .term{box-sizing:border-box;max-width:100%;overflow-y:auto;overflow-x:hidden;-webkit-overflow-scrolling:touch;background:var(--lst);border-radius:16px;margin:0 0 8px;font-family:ui-monospace,Menlo,monospace}
#rp .term{font-size:12px;line-height:1.45;cursor:text;padding:12px 16px calc(12px + env(safe-area-inset-bottom,0px))}
#rp .term .cl a{color:var(--acc);display:inline-block;padding:6px 0}
#rp .term .cl{margin:0 0 6px;padding:0;border-radius:0;background:none;color:var(--fg);font:inherit;width:auto;max-width:none;white-space:pre-wrap;word-break:break-word}
#rp .term .cl.sy{color:var(--mut)}
#rp .term .cl.me{margin-left:0}#rp .term .cl.me::before{content:"> ";opacity:.55}
#rp .term .cl.er{color:var(--red)}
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
#rp .tmb .rpc{margin:0;flex:1}
#rp .tmx{flex:none;width:36px;height:36px;padding:0;border:0;border-radius:50%;background:rgba(120,120,128,.24);color:var(--fg);display:flex;align-items:center;justify-content:center;cursor:pointer}
#cfg.tmode #rp .term{border-radius:0;margin:0}
@keyframes rpin{from{opacity:0}to{opacity:1}}
@keyframes cmin{from{opacity:0;transform:scale(.96)}to{opacity:1;transform:none}}
#rp>*{animation:rpin .16s ease-out}
#rp .rr,#rp .rch,#rp .pg,#rp .tmx,#rp .rpc button,#rp .sg,#cm button{transition:opacity .12s,background-color .16s}
#rp .rr:active,#rp .rch:active,#rp .pg:active,#rp .tmx:active{opacity:.6}
#cm{animation:cmin .12s ease-out;transform-origin:top left}
@media(prefers-reduced-motion:reduce){*,*::before,*::after{animation-duration:.01s!important;animation-delay:0s!important;animation-iteration-count:1!important;transition-duration:.01s!important;transition-delay:0s!important}.rsp{animation-duration:2.4s!important;animation-iteration-count:infinite!important}}   /* Verminder beweging on the phone: everything stands still, only the waiting ring at a restart turns (slowly) */
#cm{position:fixed;z-index:60;min-width:190px;padding:6px;border-radius:14px;background:var(--gc);border:1px solid var(--ln);box-shadow:0 10px 32px rgba(0,0,0,.4)}
#cm button{display:block;width:100%;text-align:left;padding:10px 12px;border:0;border-radius:9px;background:none;color:var(--fg);font-size:15px;font-family:inherit;cursor:pointer}
#cm button:hover{background:rgba(120,120,128,.24)}
#rp{overflow-x:hidden}
#rp .ri input,#rp .ri textarea{background:none;border:0;outline:0;color:var(--fg);font:inherit;text-align:right;min-width:0;width:34%;padding:0;box-shadow:none}
#rp .ri textarea{width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:12px;padding:8px 10px;resize:none;font-size:16px;box-sizing:border-box}
#rp .ri input:disabled,#rp .ri textarea:disabled{opacity:.5}
#rp .sgw{display:flex;gap:6px;flex-wrap:wrap;justify-content:flex-end}
#rp .sg{border:0;border-radius:14px;padding:6px 12px;font-size:14px;background:rgba(120,120,128,.24);color:var(--fg);cursor:pointer}#rp .sg.on{background:var(--btn);color:#fff}
#rp .rmsg{font-size:13px;color:var(--mut);min-width:0}
#rp .rcd{overflow:hidden;margin-top:12px}
#rp .rch{display:flex;align-items:center;gap:12px;min-height:56px;padding:0 18px;cursor:pointer;font-size:17px}
#rp .rch b{flex:1 0 auto;font-weight:600}
#rp .rch .ic{flex:none;color:var(--mut);margin-right:2px}
#rp .rcd:has(.rcb:not([hidden])) .rch{background:rgba(0,0,0,.05)}:root[data-theme=dark] #rp .rcd:has(.rcb:not([hidden])) .rch{background:rgba(255,255,255,.07)}   /* an open group looks like one in Instellingen */
#rp .rcd:has(.rcb:not([hidden])) :is(.ic,.rcv){color:var(--acc)}
#rp .rcr{color:var(--mut);font-size:15px;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.rpop{position:fixed;inset:0;z-index:400;background:rgba(0,0,0,.45);display:flex;align-items:center;justify-content:center;padding:24px}.rpop .rpb{background:var(--gc);color:var(--fg);border-radius:22px;padding:20px 20px 14px;max-width:340px;width:100%;border:1px solid var(--bd);box-shadow:0 12px 40px rgba(0,0,0,.35)}.rpop b{display:block;font-size:17px;margin-bottom:8px}.rpop p{margin:0 0 14px;font-size:14px;line-height:1.45;color:var(--mut)}.rpop button{width:100%;border:0;border-radius:12px;padding:12px;background:var(--btn);color:#fff;font:inherit;font-weight:600;cursor:pointer}
#rp .rcf{border:0;background:none;color:var(--acc);padding:2px;display:flex;cursor:pointer}
#rp .rcf:disabled{opacity:.4}#rp .rcf.sp:disabled{opacity:1}
#rp .rcf.sp svg{animation:rps 1s linear infinite}@keyframes rps{to{transform:rotate(360deg)}}
#rp .rcv{flex:none;color:var(--mut);transition:transform .2s}#rp .rcv.up{transform:rotate(180deg)}
#rp .rcb{border-top:1.5px solid rgba(91,87,196,.55)}:root[data-theme=dark] #rp .rcb{border-top-color:rgba(154,151,242,.6)}#rp .rcb[hidden]{display:none}
#rp .rcs{margin:8px 20px 4px}
#rp .cfm{margin:14px 18px;font-size:14px;line-height:1.45;color:var(--mut)}#rp .cfm.er{color:var(--red)}#rp .cfm:empty{display:none}   /* a message: always visible. An explanation is .cfh and sits behind the ? */
#rp .rcn{padding:10px 18px;font-size:12px;color:var(--mut);border-bottom:1px solid var(--ln)}
#rp .rcl{display:block;width:100%;border:0;border-radius:0;border-top:1px solid var(--ln);background:none;color:var(--acc);font-size:16px;padding:14px;cursor:pointer}#rp .rcl:disabled{opacity:.4}
#rp .sb{display:inline-flex;gap:2px;align-items:flex-end;height:14px}#rp .sb i{display:block;width:4px;border-radius:1px;background:rgba(128,128,128,.35)}
#rp .nbv small{display:block;font-size:13px;color:var(--mut);margin-top:2px}
#rp .rr{display:flex;align-items:center;gap:12px;padding:12px 18px;position:relative;min-height:56px;box-sizing:border-box;cursor:pointer}
#rp .rr+.rr::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#rp .rb{flex:1;min-width:0}#rp .rb b{display:flex;align-items:center;font-size:17px;font-weight:400}
#rp .nm{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#rp .rb small{display:block;margin:2px 0 0;font-size:13px;color:var(--mut)}
#rp .tag{flex:none;font-size:11px;font-weight:700;letter-spacing:.04em;text-transform:uppercase;padding:2px 7px;border-radius:9px;margin-left:6px;background:rgba(128,128,128,.25);color:var(--mut)}
#rp .tag.ad{background:rgba(90,84,200,.28);color:var(--acc)}
#rp .rhd{padding:16px 18px;background:var(--gc);border-radius:22px;margin-top:4px}
:root[data-theme=dark] #rp .rhd{background:var(--gec)}
#rp .rhd .n{font-size:24px;font-weight:600;overflow-wrap:anywhere}#rp .rhd .i{margin-top:4px;color:var(--mut);font-size:14px}
#rp .kv{display:flex;justify-content:space-between;align-items:center;gap:12px;min-height:50px;box-sizing:border-box;padding:7px 18px;font-size:16px;position:relative}
#rp .kv+.kv::before{content:'';position:absolute;top:0;left:18px;right:0;height:1px;background:var(--ln)}
#rp .kv>span:last-child{color:var(--mut);text-align:right}#rp .kv small{display:block;font-size:13px}
#rp .bar{height:6px;border-radius:3px;background:rgba(128,128,128,.3);width:70px;display:inline-block;vertical-align:middle;margin-right:8px;overflow:hidden}
#rp .bar i{display:block;height:100%;background:#34c759}
#rp .nbv{text-align:right;width:88px;flex:none}#rp .nbv b{font-size:14px}#rp .nbv i{display:block;height:5px;border-radius:3px;background:rgba(128,128,128,.3);margin-top:5px;overflow:hidden}#rp .nbv u{display:block;height:100%}#rp a.rpm{color:var(--acc);text-decoration:none;font-weight:600;white-space:nowrap}
#rp .rpf{margin:0 0 6px}#rp .rpf input{display:block;width:100%;height:52px;box-sizing:border-box;border:0;border-radius:22px;background:var(--gc);padding:0 18px;font-size:17px}:root[data-theme=dark] #rp .rpf input{background:var(--gec)}
#cfg #rp #rpPw{flex:1;width:auto;min-width:0;max-width:none;padding:0;border:0;background:none;box-shadow:none;text-align:left;text-align-last:left;font-size:17px;color:var(--fg)}
</style></head><body class="boot"><div id="splash" aria-hidden="true">MC<b>7580</b></div>
<div id="lgn" role="dialog" aria-label="Inloggen" data-ia="m.login"><div class="bn">MC<b>7580</b></div><p data-i="m.lgn">Deze node is vergrendeld</p><input type="password" id="lgp" placeholder="Wachtwoord" data-ip="m.lgp" autocomplete="current-password" maxlength="32"><div class="er" id="lge" aria-live="polite"></div><button type="button" id="lgb" data-i="m.unlock">Ontgrendelen</button><button type="button" id="lgr" hidden data-i="m.lgr">Wachtwoord resetten</button></div>
<header>
<div class="top">
<span id="brand" aria-hidden="true">MC<b>7580</b></span>
<button type="button" id="bk" aria-label="Groepenlijst"><svg class="bk1" width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg><svg class="bkx" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button>
<button type="button" class="sec" id="lkb" aria-label="Vergrendelen" data-ia="m.lock"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="5" y="11" width="14" height="9" rx="2.5"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/></svg></button>
<span id="seg"><span class="chip" id="chCh">groep</span>
<button type="button" class="chip" id="chDm" hidden>Berichten</button>
<button type="button" class="chip" id="chRg">regio ▾</button></span>
<button type="button" class="sec" id="cog" aria-label="Instellingen" data-ia="s.title"><svg width="25" height="25" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" aria-hidden="true"><circle cx="12" cy="12" r="9.9" stroke-width="1.7" stroke-linecap="butt" pathLength="44" stroke-dasharray="1 1"/><circle cx="12" cy="12" r="8.3" stroke-width="1.6"/><path stroke-width="1.5" d="M12 12V4M12 12l6.9 4M12 12l-6.9 4"/><circle cx="12" cy="12" r="1.3" fill="currentColor" stroke="none"/></svg></button>
</div>
<div id="st">laden...</div><div id="vu"><i id="vui"></i></div>
</header>
<button type="button" id="nw"></button><div id="fd" aria-hidden="true"></div>
<div id="ddb"></div><div id="dd"></div><div id="rgp"></div>
<div id="banner" data-i="m.banner">Nog geen wifi ingesteld. Tik op ⚙ rechtsboven, kies je netwerk en voer het wachtwoord in.</div>
<div id="list"></div>
<form id="snd" autocomplete="off">
<button type="button" id="dn" aria-label="Naar het laatste bericht" data-ia="m.last"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg><b id="dnb" hidden></b></button>
<div id="rb"><i></i><span></span><button type="button" aria-label="Reactie annuleren" data-ia="m.rcancel">✕</button></div>
<div id="ac" hidden></div>
<button type="button" class="sec" id="atb" title="Noem iemand" data-it="m.at">@</button>
<textarea id="txt" rows="1" placeholder="Bericht naar de groep..." enterkeyhint="send" autocapitalize="sentences" required></textarea>
<button type="submit" id="go" aria-label="Stuur" data-ia="m.send"><svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M12 19V5M5 12l7-7 7 7"/></svg></button>
</form>
<div id="con" class="k-cli"><div id="conh"><button type="button" id="conx" aria-label="Terug" data-ia="m.back"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg></button><span class="ctab" id="cstt">CLI</span><span class="crt"><span class="cact"><button type="button" id="conp"></button><button type="button" id="conc" aria-label="Wis" data-ia="m.clear"><svg width="21" height="21" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M4 7h16M10 11v6M14 11v6M5 7l1 12a2 2 0 0 0 2 2h8a2 2 0 0 0 2 -2l1 -12M9 7v-3h6v3"/></svg></button><button type="button" id="cono" aria-expanded="false"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="14" cy="6" r="2"/><circle cx="8" cy="12" r="2"/><circle cx="17" cy="18" r="2"/><path d="M4 6h8M16 6h4M4 12h2M10 12h10M4 18h11M19 18h1"/></svg></button><button type="button" id="conq" aria-label="Uitleg" data-ia="m.expl"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M9.6 9.6a2.45 2.45 0 1 1 3.6 2.15c-.8 .45 -1.2 .95 -1.2 1.85"/><circle cx="12" cy="16.6" r=".65" fill="currentColor"/></svg></button></span></span></div><pre id="log"></pre><div id="logb"><input id="lgf" type="search" autocapitalize="off" autocorrect="off" spellcheck="false" placeholder="filter, bv. advert" data-ip="m.filter"><button type="button" id="lgc"></button></div><div id="rxt"><div class="rxg"><div class="rxo"><span id="rxdl"></span><label class="sw"><input type="checkbox" id="rxd"><span class="sl"></span></label></div><div class="rxo"><span id="rxol"></span><label class="sw"><input type="checkbox" id="rxon"><span class="sl"></span></label></div><button type="button" class="rxo" id="rxsv" hidden></button></div><p id="rxhint"></p></div><div id="rxl"></div><div id="stl"></div><div id="out"><div id="ol"></div><div class="pr"><b>&gt;</b><input id="cmd" type="text" autocapitalize="off" autocorrect="off" spellcheck="false" autocomplete="off" enterkeyhint="send" aria-label="opdracht"></div></div></div>
<div id="ov"><div id="ovh"><button type="button" id="ovx" aria-label="Sluiten" data-ia="m.close"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><span id="ovt"></span><button type="button" id="ovi" aria-label="Uitleg" data-ia="m.expl" hidden><svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M9.6 9.6a2.45 2.45 0 1 1 3.6 2.15c-.8 .45 -1.2 .95 -1.2 1.85"/><circle cx="12" cy="16.6" r=".65" fill="currentColor"/></svg></button></div><div id="ovc"></div></div>
<div id="cfgbox" hidden>
<form id="cfg">
<div id="rptabs" hidden><button type="button" class="on">Node</button><button type="button" data-i="m.reps">Repeaters</button></div><div id="rp" hidden></div>
<div class="prof"><div class="pbd"><input type="hidden" name="name" id="f_name"><div id="pnm"></div><button type="button" id="pid"><span id="pidt">Node-ID</span><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true" style="flex:none;margin-left:auto"><circle cx="8" cy="15" r="4"/><path d="M11 12l9-9M16 7l3 3M14 9l2 2"/></svg><span class="ch" style="margin-left:0">›</span></button></div></div>
<div class="cs" data-k="radio"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 18l0 -3"/><path d="M10 18l0 -6"/><path d="M14 18l0 -9"/><path d="M18 18l0 -12"/></svg><span data-i="s.g.radio">Radio</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp">
<label class="fl"><span data-i="s.freq">Frequentie (MHz)</span><input name="freq" id="f_freq" inputmode="decimal"></label>
<label class="fl"><span data-i="s.bw">Bandbreedte (kHz)</span><input name="bw" id="f_bw" inputmode="decimal"></label>
<label class="fl"><span>SF</span><input name="sf" id="f_sf" inputmode="numeric"></label>
<label class="fl"><span>CR</span><input name="cr" id="f_cr" inputmode="numeric"></label>
<label class="fl xi"><span data-i="s.tx">Zendvermogen (dBm)</span><input id="f_tx" inputmode="numeric" autocomplete="off"></label>
<div class="fl swrow xi"><span class="t" data-i="s.cad">Kanaal controleren (CAD)</span><label class="sw"><input type="checkbox" id="f_cad"><span class="sl"></span></label></div>
<div class="fl swrow xi" id="r_fe" hidden><span class="t" data-i="s.fe">Ontvangstversterker (V4.3)<i class="wm" data-i="s.untested">Niet getest</i></span><label class="sw"><input type="checkbox" id="f_fe"><span class="sl"></span></label></div>
</div>
<p class="cfh" data-i="s.h.radio">Pas dit alleen aan als je netwerk een andere radio-instelling gebruikt. Alle nodes in een netwerk moeten dezelfde frequentie, bandbreedte, SF en CR hebben.</p>
<p class="cfh xi" id="xHr" data-i="s.h.tx">Zendvermogen: een hoger vermogen verbruikt meer en is niet overal toegestaan (-9 tot 22). CAD wacht met zenden tot het kanaal vrij is.</p>
</div></div>
<div class="cs" data-k="berichten"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M3 20l1.3 -3.9a9 8 0 1 1 3.4 2.9l-4.7 1"/></svg><span data-i="s.g.msgs">Berichten</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t" data-i="s.ar">Auto herhalen</span><label class="sw"><input type="checkbox" id="f_ar"><span class="sl"></span></label></div>
<div class="fl swrow"><span class="t" data-i="s.ent">Enter verstuurt<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_ent"><span class="sl"></span></label></div>
<label class="fl"><span data-i="s.scope">Standaardregio</span><input name="scope" id="f_scope" autocapitalize="off" autocomplete="off" spellcheck="false" placeholder="geen" data-ip="s.ph.none"></label><input type="hidden" name="scopeset" value="1">
<label class="fl xi"><span data-i="s.ph">Pad-hashgrootte</span><select id="f_ph"><option value="1" data-i="s.ph1">1 byte · 64 hops</option><option value="2" data-i="s.ph2">2 bytes · 32 hops</option><option value="3" data-i="s.ph3">3 bytes · 21 hops</option></select></label></div>
<p class="cfh" data-i="s.h.scope">Standaardregio: de regio voor privéberichten en voor nieuwe groepen. Elke groep kan zijn eigen regio hebben (tik op de pijl bij de groep).</p>
<p class="cfh" data-i="s.h.ent">Enter verstuurt: aan is Enter meteen versturen, uit is Enter een nieuwe regel. Je kiest dit per apparaat.</p>
<p class="cfh" data-i="s.h.ar">Auto herhalen stuurt je bericht opnieuw (na 5 seconden, maximaal 3 keer) als geen repeater het herhaalt.</p>
<p class="cfh xi" data-i="s.h.ph">Pad-hashgrootte: hoeveel bytes van elke repeater in je bericht worden bijgehouden. 2 bytes is de standaard van nieuwere netwerken: minder verwarring tussen repeaters en maximaal 32 hops. Kies alleen 1 byte als repeaters bij jou in de buurt nog oud zijn.</p>
</div></div>
<div class="cs" data-k="meldingen"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M10 5a2 2 0 1 1 4 0a7 7 0 0 1 4 6v3a4 4 0 0 0 2 3h-16a4 4 0 0 0 2 -3v-3a7 7 0 0 1 4 -6"/><path d="M9 17v1a3 3 0 0 0 6 0v-1"/></svg><span data-i="s.g.notif">Meldingen</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t" data-i="s.browser">Browsermeldingen<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_ntf"><span class="sl"></span></label></div></div>
<p class="cfh" id="ntfH"></p>
<div class="grp" style="margin-top:14px"><div class="fl swrow"><span class="t" data-i="s.push">Push naar je telefoon</span><label class="sw"><input type="checkbox" id="f_push"><span class="sl"></span></label></div>
<label class="fl pf"><span data-i="s.server">Server</span><input id="f_ps" type="text" inputmode="url" maxlength="60" placeholder="adres van de server" autocapitalize="off" autocorrect="off" autocomplete="off" spellcheck="false" data-ip="s.ph.server"></label>
<label class="fl pf"><span data-i="s.topic">Topic</span><input id="f_pt" type="text" maxlength="36" placeholder="eigen topicnaam" autocapitalize="off" autocorrect="off" autocomplete="off" spellcheck="false" data-ip="s.ph.topic"></label>
<div class="fl pf"><span data-i="s.test">Test</span><button type="button" id="pushTb" data-i="s.pushtest">Stuur testmelding</button></div></div>
<p class="cfh" id="pushH"></p>
</div></div>
<div class="cs" data-k="weergave"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 21a9 9 0 0 1 0 -18c4.97 0 9 3.582 9 8c0 1.06 -.474 2.078 -1.318 2.828c-.844 .75 -1.989 1.172 -3.182 1.172h-2.5a2 2 0 0 0 -1 3.75a1.3 1.3 0 0 1 -1 2.25"/><path d="M8.5 10.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/><path d="M12.5 7.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/><path d="M16.5 10.5m-1 0a1 1 0 1 0 2 0a1 1 0 1 0 -2 0"/></svg><span data-i="s.g.view">Weergave</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><label class="fl"><span data-i="s.lang">Taal</span><select id="f_lang"><option value="auto" data-i="s.lang.auto">Automatisch</option><option value="nl">Nederlands</option><option value="en">English</option><option value="de">Deutsch</option></select></label><label class="fl"><span data-i="s.oled">Schermpje van de node</span><select id="f_os"><option value="10" data-i="s.oled.10">10 seconden</option><option value="30" selected data-i="s.oled.30">30 seconden</option><option value="60" data-i="s.oled.60">1 minuut</option><option value="300" data-i="s.oled.300">5 minuten</option><option value="0" data-i="s.oled.0">Altijd aan</option></select></label><div class="fl swrow"><span class="t" data-i="s.dark">Donkere modus</span><label class="sw"><input type="checkbox" id="f_dark"><span class="sl"></span></label></div></div>
<p class="cfh" data-i="s.h.lang">De taal wisselt meteen en wordt alleen op dit apparaat bewaard.</p>
<p class="cfh" data-i="s.h.dark">Het thema wisselt meteen op het scherm. Het wordt bewaard (en de balk bovenin je telefoon volgt) na Opslaan en herstarten.</p>
<p class="cfh" data-i="s.h.oled">Schermpje van de node: hoe lang het aan blijft na het starten of na een druk op de PRG-knop. Altijd aan verbruikt meer stroom en kan het schermpje op den duur laten inbranden.</p>
</div></div>
<div class="cs" data-k="wifi"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 18l.01 0"/><path d="M9.172 15.172a4 4 0 0 1 5.656 0"/><path d="M6.343 12.343a8 8 0 0 1 11.314 0"/><path d="M3.515 9.515c4.686 -4.687 12.284 -4.687 16.97 0"/></svg><span data-i="s.g.wifi">Wifi</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div id="wfm" hidden></div>
<div class="grp">
<label class="fl" id="r_net"><span data-i="s.net">Netwerk</span><select id="f_net"></select></label>
<label class="fl"><span data-i="s.ssid" id="t_ssid">Of typ de naam</span><input name="ssid" id="f_ssid" autocapitalize="off"></label>
<label class="fl"><span data-i="s.pass">Wachtwoord</span><input name="pass" id="f_pass" type="password" autocomplete="new-password" placeholder="leeg = ongewijzigd" data-ip="s.ph.pass"></label>
<label class="fl xi"><span data-i="s.host">Hostnaam</span><input name="host" id="f_host" autocapitalize="off" autocomplete="off" spellcheck="false" maxlength="31" placeholder="mc7580"></label>
</div>
<p class="cfh" data-ih="s.h.wifi">Kies je netwerk in de lijst, of typ de naam als het niet verschijnt. Laat het wachtwoord leeg om het huidige te houden. Met Expert kun je de hostnaam wijzigen (het adres wordt <i>naam</i>.local), handig met twee nodes op één netwerk.</p>
</div></div>
<div class="cs" data-k="beveiliging"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5 13a2 2 0 0 1 2 -2h10a2 2 0 0 1 2 2v6a2 2 0 0 1 -2 2h-10a2 2 0 0 1 -2 -2l0 -6"/><path d="M11 16a1 1 0 1 0 2 0a1 1 0 0 0 -2 0"/><path d="M8 11v-4a4 4 0 1 1 8 0v4"/></svg><span data-i="s.g.sec">Beveiliging</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp">
<div class="fl swrow"><span class="t" data-i="s.login">Inlogwachtwoord<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_li"><span class="sl"></span></label></div>
<div id="lip" class="xlp xlk" hidden></div>
<div class="fl swrow xi"><span class="t" data-i="s.xs">Cross-site bescherming<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_xs"><span class="sl"></span></label></div>
<div class="fl swrow xi"><span class="t" data-i="s.lock">Instellingen vergrendelen<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_lk"><span class="sl"></span></label></div>
<div id="lkp" class="xlp xlk xi" hidden></div>
</div>
<p class="cfh" id="xHs" data-i="s.h.login">Het inlogwachtwoord houdt de pagina dicht voor wie het niet kent. Wachtwoorden gaan onversleuteld over je wifi.</p>
<p class="cfh xi" data-i="s.h.xs">Cross-site bescherming controleert ook het lezen van berichten; staat het aan, dan werkt de pagina niet meer via een naam met een punt, open de node dan via het IP-adres of mc7580.local. Het slot voor de instellingen vergrendelt alleen de instellingen.</p>
</div></div>
<div class="cs" data-k="expert"><button type="button" class="csh" aria-expanded="false"><svg class="ic" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M14 6m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 6l8 0"/><path d="M16 6l4 0"/><path d="M8 12m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 12l2 0"/><path d="M10 12l10 0"/><path d="M17 18m-2 0a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M4 18l11 0"/><path d="M19 18l1 0"/></svg><span data-i="s.g.expert">Expert</span><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 9l6 6 6-6"/></svg></button><div class="csb">
<div class="grp"><div class="fl swrow"><span class="t" data-i="s.expert">Expert instellingen<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_xp"><span class="sl"></span></label></div>
<div class="fl swrow"><span class="t" data-i="s.rptmgr">Repeaterbeheer<i class="wm" data-i="s.direct">Werkt direct</i></span><label class="sw"><input type="checkbox" id="f_rpt"><span class="sl"></span></label></div></div>
<p class="cfh" data-i="s.h.expert">Toont extra instellingen in de groepen hierboven (zendvermogen, CAD, pad-hashgrootte, beveiliging) en het gereedschap onder de groepen, voor wie weet wat hij doet.</p>
<p class="cfh" data-i="s.h.rpt">Repeaterbeheer toont het tabblad Repeaters bovenaan, waar je repeaters kunt bekijken en beheren.</p>
</div></div>
<button type="submit" class="pbtn" data-i="s.save">Opslaan en herstarten</button>
<div class="gl xi" data-i="s.tools">Gereedschap</div>
<div class="xbt xi"><button type="button" data-t="cli">CLI</button><button type="button" data-t="rx">RX-log</button><button type="button" data-t="log">Log</button><button type="button" data-t="st">Stats</button><button type="button" id="x_up">Update</button></div>
<p class="cfh xi" data-ih="s.h.tools">De console laat zien wat de node doet en neemt opdrachten aan (typ <b>help</b>). Stats laat zien welke repeaters je hoort en welke je berichten herhalen. Met Update installeer je nieuwe firmware.</p>
<div id="infobox"><p><small id="info"></small></p>
<p><small id="sys" style="line-height:1.6"></small></p></div>
<div id="brandv"><div class="bn">MC<b>7580</b></div><button type="button" id="helpa" aria-haspopup="dialog"><small id="bver"></small><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M18 13v5a2 2 0 0 1 -2 2h-10a2 2 0 0 1 -2 -2v-10a2 2 0 0 1 2 -2h5M14 4h6v6M20 4l-9 9"/></svg></button></div>
</form>
</div>
<script>
const $=id=>document.getElementById(id);
/* languages: every text of the page lives in LNG[lang]. Fixed text in the markup carries data-i (text), data-ih (html), data-ip (placeholder) or data-ia (aria-label); nl is the fallback. The choice is kept on this device only. */
const LNG={nl:{"s.oled": "Schermpje van de node","s.oled.10": "10 seconden","s.oled.30": "30 seconden","s.oled.60": "1 minuut","s.oled.300": "5 minuten","s.oled.0": "Altijd aan","s.h.oled": "Schermpje van de node: hoe lang het aan blijft na het starten of na een druk op de PRG-knop. Altijd aan verbruikt meer stroom en kan het schermpje op den duur laten inbranden.","s.ent": "Enter verstuurt","s.h.ent": "Enter verstuurt: aan is Enter meteen versturen, uit is Enter een nieuwe regel. Je kiest dit per apparaat.","s.g.radio": "Radio","s.g.msgs": "Berichten","s.g.notif": "Meldingen","s.g.view": "Weergave","s.g.wifi": "Wifi","s.g.sec": "Beveiliging","s.g.expert": "Expert","s.freq": "Frequentie (MHz)","s.bw": "Bandbreedte (kHz)","s.tx": "Zendvermogen (dBm)","s.cad": "Kanaal controleren (CAD)","s.fe": "Ontvangstversterker (V4.3)","s.untested": "Niet getest","s.direct": "Werkt direct","s.h.radio": "Pas dit alleen aan als je netwerk een andere radio-instelling gebruikt. Alle nodes in een netwerk moeten dezelfde frequentie, bandbreedte, SF en CR hebben.","s.h.tx": "Zendvermogen: een hoger vermogen verbruikt meer en is niet overal toegestaan (-9 tot 22). CAD wacht met zenden tot het kanaal vrij is.","s.ar": "Auto herhalen","s.scope": "Standaardregio","s.ph.none": "geen","s.ph": "Pad-hashgrootte","s.ph1": "1 byte · 64 hops","s.ph2": "2 bytes · 32 hops","s.ph3": "3 bytes · 21 hops","s.h.scope": "Standaardregio: de regio voor privéberichten en voor nieuwe groepen. Elke groep kan zijn eigen regio hebben (tik op de pijl bij de groep).","s.h.ar": "Auto herhalen stuurt je bericht opnieuw (na 5 seconden, maximaal 3 keer) als geen repeater het herhaalt.","s.h.ph": "Pad-hashgrootte: hoeveel bytes van elke repeater in je bericht worden bijgehouden. 2 bytes is de standaard van nieuwere netwerken: minder verwarring tussen repeaters en maximaal 32 hops. Kies alleen 1 byte als repeaters bij jou in de buurt nog oud zijn.","s.browser": "Browsermeldingen","s.push": "Push naar je telefoon","s.server": "Server","s.ph.server": "adres van de server","s.topic": "Topic","s.ph.topic": "eigen topicnaam","s.test": "Test","s.pushtest": "Stuur testmelding","s.dark": "Donkere modus","s.h.dark": "Het thema wisselt meteen op het scherm. Het wordt bewaard (en de balk bovenin je telefoon volgt) na Opslaan en herstarten.","s.net": "Netwerk","s.ssid": "Of typ de naam","s.pass": "Wachtwoord","s.ph.pass": "leeg = ongewijzigd","s.host": "Hostnaam","s.h.wifi": "Kies je netwerk in de lijst, of typ de naam als het niet verschijnt. Laat het wachtwoord leeg om het huidige te houden. Met Expert kun je de hostnaam wijzigen (het adres wordt <i>naam</i>.local), handig met twee nodes op één netwerk.","s.login": "Inlogwachtwoord","s.xs": "Cross-site bescherming","s.lock": "Instellingen vergrendelen","s.h.login": "Het inlogwachtwoord houdt de pagina dicht voor wie het niet kent. Wachtwoorden gaan onversleuteld over je wifi.","s.h.xs": "Cross-site bescherming controleert ook het lezen van berichten; staat het aan, dan werkt de pagina niet meer via een naam met een punt, open de node dan via het IP-adres of mc7580.local. Het slot voor de instellingen vergrendelt alleen de instellingen.","s.expert": "Expert instellingen","s.rptmgr": "Repeaterbeheer","s.h.expert": "Toont extra instellingen in de groepen hierboven (zendvermogen, CAD, pad-hashgrootte, beveiliging) en het gereedschap onder de groepen, voor wie weet wat hij doet.","s.h.rpt": "Repeaterbeheer toont het tabblad Repeaters bovenaan, waar je repeaters kunt bekijken en beheren.","s.save": "Opslaan en herstarten","s.tools": "Gereedschap","s.h.tools": "De console laat zien wat de node doet en neemt opdrachten aan (typ <b>help</b>). Stats laat zien welke repeaters je hoort en welke je berichten herhalen. Met Update installeer je nieuwe firmware.","s.ph.name": "Naam","s.lang": "Taal","s.lang.auto": "Automatisch","s.h.lang": "De taal wisselt meteen en wordt alleen op dit apparaat bewaard.","s.title": "Instellingen","u.h": "u","dec": ",","s.unknown": "onbekend","s.version": "versie","s.untestedboard": "niet getest op dit bord","s.commit": "Commit","s.built": "gebouwd","s.uptime": "Uptime","s.batt": "Accu","s.low": "laag","s.ram": "RAM geheugen","s.peak": "piek","s.flash": "Flash: firmware {0}% · opslag {1}% ({2} KB)","s.ip": "IP-adres","s.locked": "🔒 Vergrendeld: berichten versturen en wisselen tussen bekende groepen","s.nodeid": "Node-ID {0}","s.pick": "- kies -","s.n1": "Toont het aantal ongelezen berichten in de tabtitel en speelt een korte toon bij nieuwe berichten die je nog niet zag. Muziek van andere apps speelt gewoon door; staat je telefoon op stil, dan hoor je de toon niet. Werkt alleen zolang deze pagina open staat. ","s.n2": "Een pop-up kan op dit adres niet: de browser staat dat alleen toe op een beveiligd adres (https). Op een laptop met Chrome kun je dit adres toestaan via chrome://flags/#unsafely-treat-insecure-origin-as-secure. Op iPhone zijn pop-ups voor deze pagina niet mogelijk.","s.n3": "Pop-ups staan aan.","s.n4": "Pop-ups zijn in de browser geblokkeerd.","s.n5": "Bij het aanzetten vraagt de browser toestemming voor pop-ups.","s.n6": " Een bericht waarin iemand jou met @naam noemt, geeft altijd de toon, ook als je die groep open hebt. Per groep kun je meldingen uitzetten: klap de groep open in de groepenlijst.","s.p1": "Stuurt een melding naar de ntfy-app op je telefoon, ook als deze pagina dicht is. Er gaat alleen een korte tekst weg zoals \"Je bent genoemd in #naam\" of \"Nieuw privébericht\": nooit de tekst van het bericht of de naam van de afzender. Zonder server en topic doet de node niets met internet. ","s.p2": "Vul de server in (bijvoorbeeld ntfy.sh, of je eigen server) en kies een eigen topic: iedereen die het topic kent kan de meldingen lezen, dus maak het lang en moeilijk te raden. Installeer de ntfy-app en abonneer je op hetzelfde topic. De verbinding is versleuteld, maar de node controleert het certificaat van de server niet. ","s.p3": "Bij een groep krijg je alleen een melding als iemand jou met @naam noemt, ook als je die groep open hebt; uitzetten kan in het uitklapmenu van de groep. Een privégesprek geeft bij elk bericht een melding; ook dat zet je uit in het uitklapmenu van het gesprek.","s.p4": "Als het aan staat, verschijnt er per groep en per gesprek een schakelaar voor push.","e.noconn": "Geen verbinding met de node.","s.notready": "De node antwoordt nog niet; probeer het zo opnieuw.","s.busy": "Bezig…","s.sent": "Verstuurd ✓","s.nosrv": "Geen verbinding met de server","s.srvsays": "Server zegt: ","s.toolong": "Duurt te lang; kijk in de Log","e.noconn2": "Geen verbinding met de node","s.txbad": "Zendvermogen: een heel getal van -9 tot 22 dBm.","s.savefail": "Opslaan mislukt","s.savefail2": ". Controleer de instellingen en probeer het opnieuw.","s.l1": "Kies een wachtwoord. Daarmee kun je de instellingen later weer ontgrendelen.","s.l2": "Kies een wachtwoord (3 tot 32 tekens)","s.l3": "Vergrendeling aanzetten","s.l4": "Wachtwoord: 3 tot 32 tekens, niet on, off of pw.","s.l5": "Vergrendeld. Vul je wachtwoord in om de instellingen 10 minuten te ontgrendelen.","s.l6": "Wachtwoord","s.l7": "Ontgrendelen (10 minuten)","s.l8": "Ontgrendeld: je kunt de instellingen nu wijzigen. Zet de schuif uit om de vergrendeling te verwijderen.","s.l9": "Nu vergrendelen","s.l10": "Nieuw wachtwoord","s.l11": "Wachtwoord wijzigen","s.l12": "Ontgrendel eerst met je wachtwoord om de vergrendeling uit te zetten.","s.l13": "Kies een wachtwoord voor deze pagina. Elke nieuwe telefoon moet het één keer invullen.","s.l14": "Herhaal het wachtwoord","s.l15": "Wachtwoord: 3 tot 32 tekens.","s.l16": "De twee wachtwoorden zijn niet gelijk.","s.l17": "Inlogwachtwoord aanzetten","m.last": "Naar het laatste bericht","m.send": "Stuur","m.at": "Noem iemand","m.rcancel": "Reactie annuleren","m.lock": "Vergrendelen","m.login": "Inloggen","m.lgn": "Deze node is vergrendeld","m.lgp": "Wachtwoord","m.unlock": "Ontgrendelen","m.lgr": "Wachtwoord resetten","m.banner": "Nog geen wifi ingesteld. Tik op ⚙ rechtsboven, kies je netwerk en voer het wachtwoord in.","m.close": "Sluiten","m.back": "Terug","m.reps": "Repeaters","m.expl": "Uitleg","m.clear": "Wis","m.filter": "filter, bv. advert"},
 en:{"s.oled": "Screen of the node","s.oled.10": "10 seconds","s.oled.30": "30 seconds","s.oled.60": "1 minute","s.oled.300": "5 minutes","s.oled.0": "Always on","s.h.oled": "Screen of the node: how long it stays on after starting or after a press on the PRG button. Always on uses more power and can burn in the screen over time.","s.ent": "Enter sends","s.h.ent": "Enter sends: on, Enter sends right away; off, Enter starts a new line. You choose this per device.","s.g.radio": "Radio","s.g.msgs": "Messages","s.g.notif": "Notifications","s.g.view": "Display","s.g.wifi": "Wi-Fi","s.g.sec": "Security","s.g.expert": "Expert","s.freq": "Frequency (MHz)","s.bw": "Bandwidth (kHz)","s.tx": "Transmit power (dBm)","s.cad": "Check channel (CAD)","s.fe": "Receive amplifier (V4.3)","s.untested": "Not tested","s.direct": "Takes effect immediately","s.h.radio": "Only change this if your network uses a different radio setting. All nodes in a network must use the same frequency, bandwidth, SF and CR.","s.h.tx": "Transmit power: a higher power uses more energy and is not allowed everywhere (-9 to 22). CAD waits to transmit until the channel is free.","s.ar": "Auto repeat","s.scope": "Default region","s.ph.none": "none","s.ph": "Path hash size","s.ph1": "1 byte · 64 hops","s.ph2": "2 bytes · 32 hops","s.ph3": "3 bytes · 21 hops","s.h.scope": "Default region: the region for private messages and for new groups. Each group can have its own region (tap the arrow next to the group).","s.h.ar": "Auto repeat sends your message again (after 5 seconds, at most 3 times) if no repeater repeats it.","s.h.ph": "Path hash size: how many bytes of each repeater are kept in your message. 2 bytes is the default of newer networks: less confusion between repeaters and a maximum of 32 hops. Only choose 1 byte if repeaters near you are still old.","s.browser": "Browser notifications","s.push": "Push to your phone","s.server": "Server","s.ph.server": "address of the server","s.topic": "Topic","s.ph.topic": "your own topic name","s.test": "Test","s.pushtest": "Send test notification","s.dark": "Dark mode","s.h.dark": "The theme changes right away on screen. It is kept (and the bar at the top of your phone follows) after Save and restart.","s.net": "Network","s.ssid": "Or type the name","s.pass": "Password","s.ph.pass": "empty = unchanged","s.host": "Host name","s.h.wifi": "Choose your network from the list, or type the name if it does not appear. Leave the password empty to keep the current one. With Expert on you can change the host name (the address becomes <i>name</i>.local), handy with two nodes on one network.","s.login": "Login password","s.xs": "Cross-site protection","s.lock": "Lock settings","s.h.login": "The login password keeps the page closed for anyone who does not know it. Passwords travel unencrypted over your wifi.","s.h.xs": "Cross-site protection also checks the reading of messages; when it is on, the page no longer works through a name with a dot, so open the node through the IP address or mc7580.local. The lock for the settings only locks the settings.","s.expert": "Expert settings","s.rptmgr": "Repeater management","s.h.expert": "Shows extra settings in the groups above (transmit power, CAD, path hash size, security) and the tools below the groups, for those who know what they are doing.","s.h.rpt": "Repeater management shows the Repeaters tab at the top, where you can view and manage repeaters.","s.save": "Save and restart","s.tools": "Tools","s.h.tools": "The console shows what the node is doing and accepts commands (type <b>help</b>). Stats shows which repeaters you hear and which ones repeat your messages. With Update you install new firmware.","s.ph.name": "Name","s.lang": "Language","s.lang.auto": "Automatic","s.h.lang": "The language changes right away and is kept on this device only.","s.title": "Settings","u.h": "h","dec": ".","s.unknown": "unknown","s.version": "version","s.untestedboard": "not tested on this board","s.commit": "Commit","s.built": "built","s.uptime": "Uptime","s.batt": "Battery","s.low": "low","s.ram": "RAM usage","s.peak": "peak","s.flash": "Flash: firmware {0}% · storage {1}% ({2} KB)","s.ip": "IP address","s.locked": "🔒 Locked: you can only send messages and switch between known groups","s.nodeid": "Node ID {0}","s.pick": "- choose -","s.n1": "Shows the number of unread messages in the tab title and plays a short tone for new messages you have not seen yet. Music from other apps keeps playing; with your phone on silent you do not hear the tone. Only works while this page is open. ","s.n2": "A pop-up is not possible at this address: the browser only allows it on a secure address (https). On a laptop with Chrome you can allow this address via chrome://flags/#unsafely-treat-insecure-origin-as-secure. On iPhone, pop-ups are not possible for this page.","s.n3": "Pop-ups are on.","s.n4": "Pop-ups are blocked in the browser.","s.n5": "When you turn this on, the browser asks for permission for pop-ups.","s.n6": " A message in which someone mentions you with @name always plays the tone, even if you have that group open. You can turn off notifications per group: unfold the group in the group list.","s.p1": "Sends a notification to the ntfy app on your phone, even when this page is closed. Only a short text leaves the node, such as \"You were mentioned in #name\" or \"New private message\": never the text of the message or the name of the sender. Without a server and topic the node does nothing with the internet. ","s.p2": "Enter the server (for example ntfy.sh, or your own server) and choose your own topic: anyone who knows the topic can read the notifications, so make it long and hard to guess. Install the ntfy app and subscribe to the same topic. The connection is encrypted, but the node does not check the certificate of the server. ","s.p3": "For a group you only get a notification when someone mentions you with @name, even if you have that group open; you can turn it off in the unfold menu of the group. A private conversation notifies you of every message; you can turn that off too, in the unfold menu of the conversation.","s.p4": "When it is on, a push switch appears for each group and each conversation.","e.noconn": "No connection to the node.","s.notready": "The node is not answering yet; try again in a moment.","s.busy": "Working…","s.sent": "Sent ✓","s.nosrv": "No connection to the server","s.srvsays": "Server says: ","s.toolong": "Takes too long; check the Log","e.noconn2": "No connection to the node","s.txbad": "Transmit power: a whole number from -9 to 22 dBm.","s.savefail": "Saving failed","s.savefail2": ". Check the settings and try again.","s.l1": "Choose a password. You use it to unlock the settings later.","s.l2": "Choose a password (3 to 32 characters)","s.l3": "Turn on lock","s.l4": "Password: 3 to 32 characters, not on, off or pw.","s.l5": "Locked. Enter your password to unlock the settings for 10 minutes.","s.l6": "Password","s.l7": "Unlock (10 minutes)","s.l8": "Unlocked: you can change the settings now. Turn the switch off to remove the lock.","s.l9": "Lock now","s.l10": "New password","s.l11": "Change password","s.l12": "First unlock with your password to turn the lock off.","s.l13": "Choose a password for this page. Every new phone has to enter it once.","s.l14": "Repeat the password","s.l15": "Password: 3 to 32 characters.","s.l16": "The two passwords are not the same.","s.l17": "Turn on login password","m.last": "To the latest message","m.send": "Send","m.at": "Mention someone","m.rcancel": "Cancel reply","m.lock": "Lock","m.login": "Log in","m.lgn": "This node is locked","m.lgp": "Password","m.unlock": "Unlock","m.lgr": "Reset password","m.banner": "No wifi set up yet. Tap ⚙ at the top right, choose your network and enter the password.","m.close": "Close","m.back": "Back","m.reps": "Repeaters","m.expl": "Explanation","m.clear": "Clear","m.filter": "filter, e.g. advert"},
 de:{"s.oled": "Display des Nodes","s.oled.10": "10 Sekunden","s.oled.30": "30 Sekunden","s.oled.60": "1 Minute","s.oled.300": "5 Minuten","s.oled.0": "Immer an","s.h.oled": "Display des Nodes: wie lange es nach dem Start oder nach einem Druck auf die PRG-Taste an bleibt. Immer an verbraucht mehr Strom und kann das Display mit der Zeit einbrennen.","s.ent": "Enter sendet","s.h.ent": "Enter sendet: an, Enter sendet sofort; aus, Enter beginnt eine neue Zeile. Das stellst du pro Gerät ein.","dec": ",","e.noconn": "Keine Verbindung zum Node.","e.noconn2": "Keine Verbindung zum Node","s.ar": "Automatisch wiederholen","s.batt": "Akku","s.browser": "Browser-Benachrichtigungen","s.built": "erstellt","s.busy": "Wird gesendet…","s.bw": "Bandbreite (kHz)","s.cad": "Kanal prüfen (CAD)","s.commit": "Commit","s.dark": "Dunkelmodus","s.direct": "Wirkt sofort","s.expert": "Experteneinstellungen","s.fe": "Empfangsverstärker (V4.3)","s.flash": "Flash: Firmware {0}% · Speicher {1}% ({2} KB)","s.freq": "Frequenz (MHz)","s.g.expert": "Experte","s.g.msgs": "Nachrichten","s.g.notif": "Benachrichtigungen","s.g.radio": "Funk","s.g.sec": "Sicherheit","s.g.view": "Anzeige","s.g.wifi": "WLAN","s.h.ar": "Automatisch wiederholen sendet deine Nachricht erneut (nach 5 Sekunden, höchstens 3-mal), wenn sie kein Repeater wiederholt.","s.h.dark": "Das Design wechselt sofort auf dem Bildschirm. Es wird gespeichert (und die Leiste oben an deinem Telefon folgt) nach Speichern und Neustart.","s.h.expert": "Zeigt zusätzliche Einstellungen in den Gruppen oben (Sendeleistung, CAD, Pfad-Hash-Größe, Sicherheit) und die Werkzeuge unter den Gruppen, für alle, die wissen, was sie tun.","s.h.lang": "Die Sprache wechselt sofort und wird nur auf diesem Gerät gespeichert.","s.h.login": "Das Login-Passwort hält die Seite für alle geschlossen, die es nicht kennen. Passwörter werden unverschlüsselt über dein WLAN gesendet.","s.h.ph": "Pfad-Hash-Größe: wie viele Bytes jedes Repeaters in deiner Nachricht festgehalten werden. 2 Bytes ist der Standard neuerer Netzwerke: weniger Verwechslungen zwischen Repeatern und höchstens 32 Hops. Wähle nur 1 Byte, wenn Repeater in deiner Nähe noch alt sind.","s.h.radio": "Ändere dies nur, wenn dein Netzwerk eine andere Funkeinstellung verwendet. Alle Nodes in einem Netzwerk müssen dieselbe Frequenz, Bandbreite, SF und CR haben.","s.h.rpt": "Die Repeater-Verwaltung zeigt oben den Tab Repeater, in dem du Repeater ansehen und verwalten kannst.","s.h.scope": "Standardregion: die Region für private Nachrichten und für neue Gruppen. Jede Gruppe kann ihre eigene Region haben (tippe auf den Pfeil bei der Gruppe).","s.h.tools": "Die Konsole zeigt, was der Node tut, und nimmt Befehle an (tippe <b>help</b>). Stats zeigt, welche Repeater du hörst und welche deine Nachrichten wiederholen. Mit Update installierst du neue Firmware.","s.h.tx": "Sendeleistung: eine höhere Leistung verbraucht mehr Strom und ist nicht überall erlaubt (-9 bis 22). CAD wartet mit dem Senden, bis der Kanal frei ist.","s.h.wifi": "Wähle dein Netzwerk aus der Liste oder tippe den Namen ein, falls es nicht erscheint. Lass das Passwort leer, um das aktuelle zu behalten. Mit Experte kannst du den Hostnamen ändern (die Adresse lautet dann <i>name</i>.local), praktisch bei zwei Nodes in einem Netzwerk.","s.h.xs": "Cross-Site-Schutz prüft auch das Lesen von Nachrichten; ist er an, funktioniert die Seite nicht mehr über einen Namen mit Punkt, öffne den Node dann über die IP-Adresse oder mc7580.local. Die Sperre für die Einstellungen sperrt nur die Einstellungen.","s.host": "Hostname","s.ip": "IP-Adresse","s.l1": "Wähle ein Passwort. Damit kannst du die Einstellungen später wieder entsperren.","s.l10": "Neues Passwort","s.l11": "Passwort ändern","s.l12": "Entsperre zuerst mit deinem Passwort, um die Sperre auszuschalten.","s.l13": "Wähle ein Passwort für diese Seite. Jedes neue Telefon muss es einmal eingeben.","s.l14": "Passwort wiederholen","s.l15": "Passwort: 3 bis 32 Zeichen.","s.l16": "Die beiden Passwörter sind nicht gleich.","s.l17": "Login-Passwort einschalten","s.l2": "Wähle ein Passwort (3 bis 32 Zeichen)","s.l3": "Sperre einschalten","s.l4": "Passwort: 3 bis 32 Zeichen, nicht on, off oder pw.","s.l5": "Gesperrt. Gib dein Passwort ein, um die Einstellungen 10 Minuten zu entsperren.","s.l6": "Passwort","s.l7": "Entsperren (10 Minuten)","s.l8": "Entsperrt: du kannst die Einstellungen jetzt ändern. Schalte den Schalter aus, um die Sperre zu entfernen.","s.l9": "Jetzt sperren","s.lang": "Sprache","s.lang.auto": "Automatisch","s.lock": "Einstellungen sperren","s.locked": "🔒 Gesperrt: du kannst nur Nachrichten senden und zwischen bekannten Gruppen wechseln","s.login": "Login-Passwort","s.low": "niedrig","s.n1": "Zeigt die Anzahl ungelesener Nachrichten im Tab-Titel und spielt einen kurzen Ton bei neuen Nachrichten, die du noch nicht gesehen hast. Musik aus anderen Apps läuft weiter; ist dein Handy stummgeschaltet, hörst du den Ton nicht. Funktioniert nur, solange diese Seite geöffnet ist. ","s.n2": "Ein Pop-up ist unter dieser Adresse nicht möglich: Der Browser erlaubt das nur auf einer gesicherten Adresse (https). Auf einem Laptop mit Chrome kannst du diese Adresse über chrome://flags/#unsafely-treat-insecure-origin-as-secure erlauben. Auf dem iPhone sind Pop-ups für diese Seite nicht möglich.","s.n3": "Pop-ups sind eingeschaltet.","s.n4": "Pop-ups sind im Browser blockiert.","s.n5": "Beim Einschalten fragt der Browser nach der Erlaubnis für Pop-ups.","s.n6": " Eine Nachricht, in der dich jemand mit @name erwähnt, spielt immer den Ton, auch wenn du diese Gruppe geöffnet hast. Du kannst Benachrichtigungen pro Gruppe ausschalten: Klappe die Gruppe in der Gruppenliste auf.","s.net": "Netzwerk","s.nodeid": "Node-ID {0}","s.nosrv": "Keine Verbindung zum Server","s.notready": "Der Node antwortet noch nicht; versuche es gleich noch einmal.","s.p1": "Sendet eine Benachrichtigung an die ntfy-App auf deinem Telefon, auch wenn diese Seite geschlossen ist. Es wird nur ein kurzer Text gesendet, etwa „Du wurdest in #name erwähnt“ oder „Neue private Nachricht“: nie der Text der Nachricht oder der Name des Absenders. Ohne Server und Topic macht der Node nichts mit dem Internet. ","s.p2": "Gib den Server ein (zum Beispiel ntfy.sh oder deinen eigenen Server) und wähle ein eigenes Topic: Jeder, der das Topic kennt, kann die Benachrichtigungen lesen, also wähle es lang und schwer zu erraten. Installiere die ntfy-App und abonniere dasselbe Topic. Die Verbindung ist verschlüsselt, aber der Node prüft das Zertifikat des Servers nicht. ","s.p3": "Bei einer Gruppe bekommst du nur eine Benachrichtigung, wenn dich jemand mit @name erwähnt, auch wenn du diese Gruppe geöffnet hast; ausschalten kannst du das im Aufklappmenü der Gruppe. Eine private Unterhaltung meldet jede Nachricht; auch das schaltest du im Aufklappmenü der Unterhaltung aus.","s.p4": "Wenn es eingeschaltet ist, erscheint für jede Gruppe und jede Unterhaltung ein Schalter für Push.","s.pass": "Passwort","s.peak": "Spitze","s.ph": "Pfad-Hash-Größe","s.ph.name": "Name","s.ph.none": "keine","s.ph.pass": "leer = unverändert","s.ph.server": "Adresse des Servers","s.ph.topic": "eigener Topic-Name","s.ph1": "1 Byte · 64 Hops","s.ph2": "2 Bytes · 32 Hops","s.ph3": "3 Bytes · 21 Hops","s.pick": "- wählen -","s.push": "Push auf dein Telefon","s.pushtest": "Testbenachrichtigung senden","s.ram": "RAM-Nutzung","s.rptmgr": "Repeater-Verwaltung","s.save": "Speichern und neu starten","s.savefail": "Speichern fehlgeschlagen","s.savefail2": ". Prüfe die Einstellungen und versuche es erneut.","s.scope": "Standardregion","s.sent": "Gesendet ✓","s.server": "Server","s.srvsays": "Server meldet: ","s.ssid": "Oder Namen eingeben","s.test": "Test","s.title": "Einstellungen","s.toolong": "Dauert zu lange; sieh im Log nach","s.tools": "Werkzeuge","s.topic": "Topic","s.tx": "Sendeleistung (dBm)","s.txbad": "Sendeleistung: eine ganze Zahl von -9 bis 22 dBm.","s.unknown": "unbekannt","s.untested": "Nicht getestet","s.untestedboard": "auf diesem Board nicht getestet","s.uptime": "Laufzeit","s.version": "Version","s.xs": "Cross-Site-Schutz","u.h": "h","m.last": "Zur letzten Nachricht","m.send": "Senden","m.at": "Jemanden erwähnen","m.rcancel": "Antwort abbrechen","m.lock": "Sperren","m.login": "Anmelden","m.lgn": "Dieser Node ist gesperrt","m.lgp": "Passwort","m.unlock": "Entsperren","m.lgr": "Passwort zurücksetzen","m.banner": "WLAN ist noch nicht eingerichtet. Tippe oben rechts auf ⚙, wähle dein Netzwerk und gib das Passwort ein.","m.close": "Schließen","m.back": "Zurück","m.reps": "Repeater","m.expl": "Erklärung","m.clear": "Leeren","m.filter": "Filter, z. B. advert"}};
/* _d('Dutch text',args): the Dutch text is its own key (nl needs no table); en and de come from DEN and DDE; {0} {1} are filled with the arguments */
const DEN={'Nog niet getest. Tik op het ververs-icoon.':'Not tested yet. Tap the refresh icon.','Test of de repeater jou direct hoort, zonder andere repeaters ertussen.':'Tests whether the repeater hears you directly, without other repeaters in between.','Naam, rol en locatie.':'Name, role and location.','De repeater hoort jou':'The repeater hears you','Jij hoort de repeater':'You hear the repeater','Tijd heen en terug':'Time there and back','ja':'yes','de oudste zijn gewist':'the oldest were deleted','Geen info beschikbaar':'No info available','Tik op een van de eerste {0} voor het pad. Van de andere is alleen de laatste repeater bewaard.':'Tap one of the first {0} for the path. Of the others only the last repeater is kept.','Geen verbinding. De node is nog niet vergrendeld, dit wordt opnieuw geprobeerd.':'No connection. The node is not locked yet, trying again.','Opdrachten van MeshCore':'MeshCore commands','Opdrachten van MCRS':'MCRS commands','Sommige opdrachten werken alleen via de USB-kabel. Typ clear om dit scherm leeg te maken.':'Some commands only work over the USB cable. Type clear to empty this screen.','Het project en nieuwe versies':'The project and new versions','Wat elk onderdeel doet en waarom':'What each part does and why','Hoe alles werkt, tot in detail':'How everything works, in depth','Wat je kunt doen als iets niet werkt':'What to do when something fails','De code':'The code','Technische uitleg':'Technical details','Hulp en documenten':'Help and documents','Problemen oplossen':'Solving problems','laagst':'lowest','vrij':'free','Geheugen':'Memory','niet via NTP':'not from NTP','gelijk':'in sync','klok':'clock','Aan sinds':'Up for','Opties':'Options','Ruwe pakketten bewaren: de node houdt ze dan vast, zodat je ze kunt opslaan als JSON.':'Keep raw packets: the node then holds on to them, so that you can save them as JSON.','Tik op een pakket voor de details.':'Tap a packet for the details.','Ruwe pakketten bewaren':'Keep raw packets','Details altijd tonen':'Always show details','Statistieken':'Statistics','De pijltjes tonen het verschil met de vorige meting.':'The arrows show the difference with the previous reading.','Log eerst in als beheerder.':'Log in as admin first.','direct gehoord':'heard directly','Beheerderswachtwoord':'Admin password','wachtwoord bewaard':'password saved','Nog niet ingelogd':'Not logged in yet','Ingelogd':'Logged in','je bent vermeld':'you were mentioned','{0} d geleden':'{0} d ago','Wachtwoord tonen':'Show password','Wachtwoord verbergen':'Hide password','Geen verbinding met {0}. Kijk bij Instellingen → Wifi.':'No connection to {0}. See Settings → Wi-Fi.','Netwerk ‘{0}’ niet gevonden':'Network ‘{0}’ not found','Verbinden met ‘{0}’ is niet gelukt':'Could not connect to ‘{0}’','Controleer de naam, of zet de node dichter bij je router. De node kan alleen 2,4 GHz.':'Check the name, or move the node closer to your router. The node only supports 2.4 GHz.','Waarschijnlijk klopt het wachtwoord niet. Typ het opnieuw, met het oogje kun je meelezen.':'The password is probably wrong. Type it again; tap the eye to see it.','Controleer het wachtwoord en kijk of je router werkt.':'Check the password and whether your router is working.','via pad':'via path','via een bekend pad, aantal hops niet te zien':'via a known path, number of hops not visible','Jij: ':'You: ','eigen netwerk':'own network','De naam wordt bewaard met Opslaan en herstarten.':'The name is saved with Save and restart.','Naam bewaren':'Keep name','Naam wijzigen':'Edit name','Ik begrijp het, toon sleutel':'I understand, show key','Let op: dit is je private sleutel, het geheim van je identiteit. Wie hem ziet, kan zich voordoen als jou. Toon hem alleen om hem te bewaren, en zorg dat niemand meekijkt.':'Note: this is your private key, the secret of your identity. Whoever sees it can pose as you. Only show it to back it up, and make sure nobody is looking over your shoulder.','Private sleutel':'Private key','Je publieke sleutel is je adres in het mesh. Anderen mogen hem gerust kennen.':'Your public key is your address in the mesh. It is fine for others to know it.',' (of andere)':' (or others)',' (sommige opdrachten geven geen antwoord)':' (some commands give no answer)',' Uitloggen vergeet alleen de sessie: het bewaarde wachtwoord blijft staan.':' Logging out only forgets the session: the saved password stays.','(deze node)':'(this node)','(leeg antwoord)':'(empty answer)','(mogelijk)':'(possibly)','+ Nieuw bericht':'+ New message','+ Nieuwe groep':'+ New group',', of de klok van de node staat nog niet goed (de repeater weigert dan het inloggen)':', or the clock of the node is not right yet (the repeater then refuses the login)','. Actief na herstarten van de repeater.':'. Active after the repeater restarts.','. Probeer het opnieuw.':'. Try again.','1 nieuw bericht':'1 new message','Aan':'On','Acties':'Actions','Advert ontvangen':'Advert received','Advertentie verzenden':'Send advert','Advertenties':'Adverts','Adverts':'Adverts','Adverts bekijken':'View adverts','Alle':'All','Alle adverts wissen':'Delete all adverts','Alleen op deze telefoon; de ander ziet niets. Leeg laten zet de oorspronkelijke naam terug.':'Only on this phone; the other person sees nothing. Leaving it empty restores the original name.','Alleen-lezen aan':'Read-only on','Alleen-lezen wachtwoord':'Read-only password','Andere repeaters die deze repeater direct hoort.':'Other repeaters this repeater hears directly.','Apparaat herstarten':'Restart device','Automatisch':'Automatic','Automatisch. Tik om zelf een route te kiezen.':'Automatic. Tap to choose a route yourself.','Bandbreedte (kHz)':'Bandwidth (kHz)','Bandbreedte: 7,8 tot 500 kHz.':'Bandwidth: 7.8 to 500 kHz.','Bedrijfstijd':'Uptime','Beheer':'Manage','Beheerder':'Admin','Bericht':'Message','Bericht details':'Message details','Berichten':'Messages','Bewaar':'Save','Bewaar als prv.key':'Save as prv.key','Bewaar op je node':'Keep on your node','Bewaard wachtwoord wissen':'Delete saved password','Bewaard ✓':'Saved ✓','Bezig…':'Working…','Bij nieuw wifi: zoek het nieuwe adres of ga naar mc7580.local':'With new wifi: look up the new address or go to mc7580.local','Bijgewerkt {0}':'Updated {0}','Blijven staan tot de repeater herstart':'Stay until the repeater restarts','Breedtegraad':'Latitude','Breedtegraad: tussen -90 en 90.':'Latitude: between -90 and 90.','Buren':'Neighbours','Chat':'Chat','Coding rate':'Coding rate','Coding rate: 5 tot 8.':'Coding rate: 5 to 8.','Contact':'Contact','Contactgegevens':'Contact details','Contactinfo':'Contact info','Daarna moet je opnieuw inloggen':'Afterwards you have to log in again','Dat is geen private sleutel: 128 hex-tekens (0-9, a-f) verwacht.':'That is not a private key: 128 hex characters (0-9, a-f) expected.','De andere kopieën van dit bericht zijn niet meer beschikbaar: alleen de eerste is bewaard.':'The other copies of this message are no longer available: only the first was kept.','De berichten van dit gesprek verdwijnen uit de node en van deze telefoon. Je kunt later opnieuw een gesprek met deze persoon beginnen.':'The messages of this conversation disappear from the node and from this phone. You can start a conversation with this person again later.','De groep wordt: {0}':'The group will be: {0}','De lijst is te lang voor één antwoord van de repeater: een deel ontbreekt.':'The list is too long for one answer from the repeater: part of it is missing.','De lijst is vol (20 regio\'s). Haal er eerst een weg.':'The list is full (20 regions). Remove one first.','De naam is 1 tot 30 tekens.':'The name is 1 to 30 characters.','De node bewaart de ruwe pakketten (ongeveer 16 kB geheugen) tot je dit uitzet of de node herstart. Laat dit scherm open voor een langere lijst.':'The node keeps the raw packets (about 16 kB of memory) until you turn this off or the node restarts. Keep this screen open for a longer list.','De node gaf geen antwoord':'The node did not answer','De node herstart. Deze pagina laadt vanzelf opnieuw zodra hij weer klaar is.':'The node is restarting. This page reloads by itself as soon as it is ready again.','De node houdt berichten alleen in het werkgeheugen (weg na een herstart); deze telefoon bewaart een kopie van je gesprekken. De gesprekken zelf (naam en sleutel) blijven op de node bewaard. Maximaal {0} gesprekken.':'The node only keeps messages in working memory (gone after a restart); this phone keeps a copy of your conversations. The conversations themselves (name and key) stay stored on the node. Maximum {0} conversations.','De node is niet (meer) ingelogd bij deze repeater. Tik op Beheerder om opnieuw in te loggen.':'The node is not (or no longer) logged in at this repeater. Tap Admin to log in again.','De node is niet meer ingelogd. Log opnieuw in via Beheer.':'The node is no longer logged in. Log in again via Manage.','De node logt zelf in met het bewaarde wachtwoord.':'The node logs in by itself with the saved password.','De node luistert naar een advert van {0}. Zodra die binnenkomt wordt dit een gewoon gesprek.':'The node is listening for an advert from {0}. As soon as it arrives this becomes a normal conversation.','De opdracht is verstuurd. De repeater herstart, log daarna opnieuw in.':'The command was sent. The repeater is restarting, log in again afterwards.','De repeater antwoordde niet direct. Hij kan te ver weg zijn of alleen via andere repeaters bereikbaar.':'The repeater did not answer directly. It may be too far away or only reachable via other repeaters.','De repeater antwoordde twee keer niet, daarom ben je uitgelogd. ':'The repeater did not answer twice, so you were logged out. ','De repeater gaf geen regio-lijst terug.':'The repeater returned no region list.','De repeater laat zich horen':'The repeater makes itself heard','De sleutel mag alleen 0-9 en a-f bevatten.':'The key may only contain 0-9 and a-f.','De {0} sterkste van {1} · bijgewerkt {2}':'The {0} strongest of {1} · updated {2}','Details niet (meer) beschikbaar: het bericht staat niet meer in het geheugen.':'Details not (or no longer) available: the message is no longer in memory.','Deze adverts bewaart je telefoon (maximaal 200), ook als de node herstart. Veeg een regel naar links om hem te verwijderen. De node zelf onthoudt alleen de laatste adverts in het werkgeheugen.':'Your phone keeps these adverts (at most 200), even if the node restarts. Swipe a row to the left to delete it. The node itself only remembers the latest adverts in its working memory.','Deze groep':'This group','Deze repeater heeft nog geen buren gehoord.':'This repeater has not heard any neighbours yet.','Direct':'Direct','Direct (geen repeater)':'Direct (no repeater)','Direct bereik':'Direct range','Direct, zonder repeaters':'Direct, without repeaters','Dit bericht staat {0} keer onder elkaar':'This message appears {0} times in a row','Drukte laatste minuut: {0}% (airtime van al het ontvangen verkeer, alle groepen)':'Busyness last minute: {0}% (airtime of all received traffic, all groups)','Dubbel ontvangen':'Received twice','Een groep is een naam waar je met je radio op meeluistert en in schrijft. Het # komt er vanzelf voor. Een geheime sleutel stel je daarna in via het pijltje achter de groep.':'A group is a name you listen to and write in with your radio. The # is added automatically. You set a secret key afterwards via the arrow next to the group.','Een sleutel heeft 32 tekens: cijfers 0-9 en letters a-f.':'A key has 32 characters: digits 0-9 and letters a-f.','Eigen opdrachten typ je op het tabblad CLI.':'You type your own commands on the CLI tab.','Eigen route. Tik om te wijzigen of te herstellen.':'Own route. Tap to change or reset.','Eigenaar':'Owner','Er is nu te weinig geheugen vrij om dit aan te zetten.':'There is too little free memory right now to turn this on.','Er zijn nog geen namen om uit te kiezen. Zodra je node iemand in een groep of via een advert hoort, staat die hier. Je kunt ook hierboven een naam typen.':'There are no names to choose from yet. As soon as your node hears someone in a group or through an advert, they appear here. You can also type a name above.','Even wachten, dan opnieuw proberen.':'Wait a moment, then try again.','Even wachten, een ping kan tot ongeveer 10 s duren':'Please wait, a ping can take up to about 10 s','Eén keer invullen. Staat de schakelaar aan, dan bewaart je node het wachtwoord in zijn eigen geheugen (niet op je telefoon) en hoef je het nooit meer in te vullen, ook niet na een herstart van de repeater.':'Fill it in once. If the switch is on, your node keeps the password in its own memory (not on your phone) and you never have to enter it again, not even after the repeater restarts.','Favoriet':'Favourite','Filter op naam':'Filter by name','Filter op naam…':'Filter by name…','Firmware':'Firmware','Firmware-niveau':'Firmware level','Flood-advertentie (uren)':'Flood advert (hours)','Formaat aanpassen':'Resize','Fouten':'Errors','Frequentie (MHz)':'Frequency (MHz)','Frequentie: 300 tot 2500 MHz.':'Frequency: 300 to 2500 MHz.','Ga':'Go','Gast':'Guest','Gastwachtwoord':'Guest password','Gebruik alleen letters, cijfers, - en _ in een regionaam.':'Use only letters, digits, - and _ in a region name.','Gedrag':'Behaviour','Geen':'None','Geen antwoord met het bewaarde wachtwoord. Het blijft bewaard: de repeater kan te ver weg zijn. Vul een nieuw wachtwoord in als het veranderd is.':'No answer with the saved password. It stays saved: the repeater may be too far away. Enter a new password if it has changed.','Geen antwoord van de repeater.':'No answer from the repeater.','Geen antwoord van de repeater. Probeer het opnieuw.':'No answer from the repeater. Try again.','Geen antwoord. Sommige repeaters geven de versie alleen aan beheerders.':'No answer. Some repeaters only give the version to admins.','Geen bevestiging ontvangen. De opdracht kan toch zijn uitgevoerd.':'No confirmation received. The command may have been carried out anyway.','Geen bevestiging van de repeater.':'No confirmation from the repeater.','Geen favoriet meer':'No longer a favourite','Geen repeaters gevonden. Pas de zoekopdracht of het filter aan.':'No repeaters found. Change the search or the filter.','Geen verbinding met de node':'No connection to the node','Geheugen vol':'Memory full','Gehoord in de buurt ':'Heard nearby ','Gehoord via':'Heard via','Gehoord via ({0})':'Heard via ({0})','Gekopieerd ✓':'Copied ✓','Gesprek':'Conversation','Gesprek verwijderen':'Delete conversation','Gesprekken':'Conversations','Geteld sinds de laatste herstart. Een naam staat er alleen als je het advert van die repeater hoorde.':'Counted since the last restart. A name only appears if you heard the advert of that repeater.','Gisteren':'Yesterday','Groep verwijderen':'Delete group','Groepen':'Groups','Groepenlijst':'Group list','Groepshash':'Group hash','Hash-grootte':'Hash size','Herhaald door':'Repeated by','Herhalen':'Repeat','Herhaling':'Repeat','Het lukte niet':'That did not work','Het verzoek gaat dan eerst naar de gekozen repeater en van daaruit naar {0}. De keuze wordt op deze telefoon onthouden.':'The request then goes first to the chosen repeater and from there to {0}. The choice is remembered on this phone.','Het wachtwoord blijft bewaard: bij de volgende keer verversen logt je node zelf weer in.':'The password stays saved: the next time you refresh, your node logs in again by itself.','Hij kan te ver weg zijn':'It may be too far away','Hoe vaak de repeater zich laat horen.':'How often the repeater makes itself heard.','Hops: 0 tot 64.':'Hops: 0 to 64.','Houd je vinger in het veld, kies Selecteer alles en dan Kopieer. Plak de link in de MeshCore-app, of bij Nieuw bericht hier.':'Hold your finger in the field, choose Select all and then Copy. Paste the link in the MeshCore app, or under New message here.','Identiteit':'Identity','Identiteit en locatie':'Identity and location','Ingelogd, maar niet als beheerder. Controleer het wachtwoord.':'Logged in, but not as admin. Check the password.','Ingeschakeld':'Enabled','Inloggen':'Log in','Inloggen als gast lukte niet.':'Logging in as guest did not work.','Inloggen lukt niet.':'Logging in does not work.','Inloggen…':'Logging in…','Instellingen':'Settings','Instellingen van dit gesprek':'Settings of this conversation','Interne melding':'Internal notice','Interval: 0 (uit) of 60 tot 240 minuten.':'Interval: 0 (off) or 60 to 240 minutes.','Interval: 3 tot 168 uur.':'Interval: 3 to 168 hours.','Je bent als gast verbonden.':'You are connected as a guest.','Je bent als gast verbonden. Log in als beheerder via Beheer op het tabblad Status.':'You are connected as a guest. Log in as admin via Manage on the Status tab.','Je bent als gast verbonden. Log in als beheerder via Beheer.':'You are connected as a guest. Log in as admin via Manage.','Je bent ingelogd. Vul een nieuw wachtwoord in om het bewaarde wachtwoord te vervangen. Het oude blijft staan tot een nieuw wachtwoord werkt.':'You are logged in. Enter a new password to replace the saved password. The old one stays until a new password works.','Je eigen lijst met regio\'s, voor alle groepen dezelfde. Tik op een regio om hem voor deze groep te kiezen; het kruisje haalt hem uit de lijst. Zonder regio: {0} · andere regio: {1}.':'Your own list of regions, the same for all groups. Tap a region to choose it for this group; the cross removes it from the list. Without region: {0} · other region: {1}.','Je groepen blijven ook op de achtergrond bewaard (max. 8, samen 200 berichten). Is het vol, dan gaat eerst weg wat een telefoon al heeft opgehaald, daarna het oudste van de groep die boven zijn deel zit. Een groep met een ster mag anderhalf keer zoveel berichten houden. Een rood aantal: er zijn ongelezen berichten gewist. Onbekend verkeer: {0}.':'Your groups are also kept in the background (max. 8, 200 messages in total). When it is full, what a phone has already fetched goes first, then the oldest of the group that is above its share. A group with a star may keep one and a half times as many messages. A red number: unread messages were deleted. Unknown traffic: {0}.','Je huidige identiteit wordt vervangen en gaat verloren als je hem niet hebt bewaard. De bewaarde berichten verdwijnen.':'Your current identity will be replaced and lost if you have not backed it up. The stored messages disappear.','Je private sleutel is je identiteit. Wie hem heeft, kan onder jouw naam berichten sturen. Deel hem nooit en bewaar hem veilig.':'Your private key is your identity. Anyone who has it can send messages under your name. Never share it and keep it safe.','Je zit nu in deze groep. Kies eerst een andere groep om het uit te schakelen.':'You are in this group now. First choose another group to turn it off.','Jouw repeaters':'Your repeaters','Kaart ↗':'Map ↗','Kopieer':'Copy','Kopieer sleutel':'Copy key','Kopieer tekst':'Copy text','Kopiëren lukt niet; houd de tekst ingedrukt':'Copying does not work; press and hold the text','Laat het mesh de route zoeken (flood)':'Let the mesh find the route (flood)','Laatst gehoord':'Last heard','Laatste RSSI':'Last RSSI','Laatste SNR':'Last SNR','Dichtbij':'Nearby','Lengtegraad':'Longitude','Lengtegraad: tussen -180 en 180.':'Longitude: between -180 and 180.','Let op':'Note','Let op: verkeerde radio-instellingen maken de repeater onbereikbaar. Radio-wijzigingen worden pas actief na herstarten.':'Note: wrong radio settings make the repeater unreachable. Radio changes only take effect after a restart.','Locatie':'Location','Locatie op de kaart':'Location on the map','Locatie van {0} op de kaart':'Location of {0} on the map','Log opnieuw in via Beheer.':'Log in again via Manage.','Log één keer in als beheerder om te kunnen instellen. Staat de schakelaar Bewaar op je node aan, dan bewaart je node het wachtwoord.':'Log in once as admin to be able to change settings. If the switch Keep on your node is on, your node keeps the password.','Lusdetectie':'Loop detection','Matig':'Moderate','Maximaal 100 tekens.':'At most 100 characters.','Maximaal aantal hops (advert)':'Maximum hops (advert)','Maximaal aantal hops (flood)':'Maximum hops (flood)','Meldingen':'Notices','Mensen':'People','Met een advert kunnen anderen jouw naam en sleutel vinden, en alleen dan kunnen ze je een privébericht sturen. Bij een nieuw gesprek sturen we hem automatisch mee.':'With an advert others can find your name and key, and only then can they send you a private message. With a new conversation we send it along automatically.','Mijn advert versturen':'Send my advert','Mijn contactlink':'My contact link','Mijn contactlink kopiëren':'Copy my contact link','Minimaal':'Minimal','Mislukt':'Failed','Mislukt ':'Failed ','Mislukt, probeer opnieuw.':'Failed, try again.','Mislukt: ':'Failed: ','NIEUW':'NEW','Naam':'Name','Naam en plaats van de repeater, zoals ze in de advertentie staan.':'Name and place of the repeater, as they appear in the advert.','Naam en sleutel invoeren':'Enter name and key','Naam in het mesh: {0}':'Name in the mesh: {0}','Naam van de groep':'Name of the group','Naam voor jezelf':'Name for yourself','Naam, bv. test':'Name, e.g. test','Naar {0}...':'To {0}...','Niet gevonden':'Not found','Niet meer wachten':'Stop waiting','Niets gevonden met dit filter.':'Nothing found with this filter.','Nieuw beheerderswachtwoord':'New admin password','Nieuw bericht':'New message','Nieuw wachtwoord':'New password','Nieuwe groep':'New group','Nieuwe regio toevoegen':'Add new region','Nog geen advert':'No advert yet','Nog geen adverts. Zodra je node er een hoort, staat die hier.':'No adverts yet. As soon as your node hears one, it appears here.','Nog geen berichten':'No messages yet','Nog geen gesprekken. Tik op + Nieuw bericht om er een te beginnen.':'No conversations yet. Tap + New message to start one.','Nog geen herhalingen gehoord. Stuur een bericht.':'No repeats heard yet. Send a message.','Nog geen repeaters gehoord. Wacht tot een repeater een advert stuurt.':'No repeaters heard yet. Wait until a repeater sends an advert.','Nog geen route bekend. Het eerste bericht gaat als flood; zodra de ander antwoordt, leert je node de route.':'No route known yet. The first message goes out as a flood; as soon as the other person replies, your node learns the route.','Nog niet opgehaald. Tik op het ververs-icoon voor de 6 sterkste buren.':'Not fetched yet. Tap the refresh icon for the 6 strongest neighbours.','Nog niet opgehaald. Tik op het ververs-icoon.':'Not fetched yet. Tap the refresh icon.','Nog niets gehoord.':'Nothing heard yet.','Nog niets gehoord. Zodra er pakketten van een groep binnenkomen, verschijnt die hier vanzelf.':'Nothing heard yet. As soon as packets of a group come in, it appears here by itself.','Of de repeater pakketten doorgeeft en hoe ver.':'Whether the repeater passes on packets and how far.','Onbekend':'Unknown','Onbekend (deze node geeft de route nog niet door)':'Unknown (this node does not report the route yet)','Onbekend ({0})':'Unknown ({0})','Onbekende repeater':'Unknown repeater','Onbekende repeater {0}':'Unknown repeater {0}','Onjuist wachtwoord.':'Wrong password.','Ontvangen':'Received','Ontvangtijd':'Airtime RX','Op deze telefoon blijven ze bewaard.':'They are kept on this phone.','Opgeslagen':'Saved','Ophalen':'Fetch','Ophalen mislukt.':'Fetching failed.','Opnieuw sturen':'Send again','Opslaan als JSON':'Save as JSON','Pad':'Path','Pauze':'Pause','Ping':'Ping','Publieke sleutel':'Public key','Publieke sleutel (64 tekens), of plak een meshcore://-link':'Public key (64 characters), or paste a meshcore:// link','Push bij @naam':'Push on @name','Radio':'Radio','Radio even doof':'Radio briefly deaf','Reactie op {0}':'Reply to {0}','Reageren':'Reply','Regio':'Region','Regio verwijderen':'Delete region','Regio\'s':'Regions','Repeater':'Repeater','Repeaternamen komen uit adverts die deze node of deze telefoon kent; onbekende repeaters tonen alleen hun id.':'Repeater names come from adverts this node or this phone knows; unknown repeaters only show their id.','Resetten kan alleen kort nadat de stroom van de node eraf is geweest, en niet via het noodnetwerk.':'Resetting is only possible shortly after the node has been without power, and not on the emergency network.','Rol':'Role','Route':'Route','Ruisvloer':'Noise floor','Selecteer de tekst en kopieer hem zelf.':'Select the text and copy it yourself.','Signaal laatste schakel':'Signal last link','Sleutel':'Key','Sleutel opgeslagen.':'Key saved.','Sleutel plakken…':'Paste key…','Sleutel terugzetten':'Restore key','Sleutel wissen':'Delete key','Sluiten':'Close','Spreading factor':'Spreading factor','Spreading factor: 5 tot 12.':'Spreading factor: 5 to 12.','Standaardregio':'Default region','Standaardscope':'Default scope','Status':'Status','Status ophalen…':'Fetching status…','Streng':'Strict','Tekst voor wie de repeater tegenkomt. Een nieuwe regel kan.':'Text for whoever comes across the repeater. A new line is allowed.','Terug':'Back','Terug, {0} ongelezen':'Back, {0} unread','Terugzetten en herstarten':'Restore and restart','Thuisregio':'Home region','Tijd':'Time','Tijd synchroniseren':'Synchronise time','Tik nogmaals om alles te wissen':'Tap again to delete everything','Tik nogmaals om de radio te wijzigen.':'Tap again to change the radio.','Tik nogmaals om de sleutel te wissen. Zonder sleutel kun je deze groep niet meer lezen, tenzij je de sleutel opnieuw invoert.':'Tap again to delete the key. Without a key you can no longer read this group, unless you enter the key again.','Tik nogmaals om het beheerderswachtwoord te wijzigen.':'Tap again to change the admin password.','Tik nogmaals om te bevestigen':'Tap again to confirm','Tik nogmaals om te stoppen':'Tap again to stop','Tik nogmaals om te verwijderen':'Tap again to delete','Tik nogmaals om te wissen':'Tap again to delete','Tik op Beheerder om het wachtwoord te wijzigen.':'Tap Admin to change the password.','Tik op een repeater om de status te zien. Dat werkt voor elke repeater. Beheren kan alleen met het beheerderswachtwoord. De lijst begint met de dichtstbijzijnde repeaters. Direct zijn repeaters die je zelf hoort, Dichtbij is 1 tot 4 hops. Repeaters verder weg antwoorden vaak niet. Repeaters die langer dan 8 dagen niets lieten horen staan er niet in.':'Tap a repeater to see its status. That works for every repeater. Managing is only possible with the admin password. The list starts with the closest repeaters. Direct are repeaters you hear yourself, Nearby is 1 to 4 hops. Repeaters further away often do not answer. Repeaters that have not been heard for more than 8 days are not listed.','Tik op een repeater voor het volledige pad.':'Tap a repeater for the full path.','Tik op het ververs-icoon om de instellingen uit te lezen.':'Tap the refresh icon to read the settings.','Tik op het ververs-icoon om de regio\'s uit te lezen.':'Tap the refresh icon to read the regions.','Toegang':'Access','Toepassen':'Apply','Toepassen…':'Applying…','Toon meer ({0})':'Show more ({0})','Toon private sleutel':'Show private key','Transportcodes':'Transport codes','Typ help voor de opdrachten. Met update open je de firmware-update.':'Type help for the commands. Type update to open the firmware update.','Uit':'Off','Uit de lijst halen':'Remove from list','Uit mijn lijst halen':'Remove from my list','Uitgaande wachtrij':'Outgoing queue','Uitgelezen {0}':'Read at {0}','Uitgelogd':'Logged out','Uitgeschakeld: berichten van public worden niet meer bewaard of geteld. De groep blijft in de lijst staan om het weer aan te zetten.':'Turned off: messages from public are no longer kept or counted. The group stays in the list so you can turn it on again.','Uitleg':'Explanation','Uitloggen':'Log out','Uitloggen lukte niet: er loopt nog een verzoek. Probeer het zo opnieuw.':'Logging out did not work: a request is still running. Try again in a moment.','Van → naar':'From → to','Vandaag':'Today','Verbinden met het bewaarde wachtwoord…':'Connecting with the saved password…','Verbonden met {0}. Typ help voor de opdrachten.':'Connected to {0}. Type help for the commands.','Verder':'Resume','Versie':'Version','Versie ophalen…':'Fetching version…','Verstuurd ✓':'Sent ✓','Verwijderen mislukt':'Deleting failed','Verzonden':'Sent','Via {0}':'Via {0}','Voeding':'Power','Voeg toe':'Add','Voor privéberichten, adverts en groepen zonder eigen regio.':'For private messages, adverts and groups without their own region.','Vraagt de repeater om zijn firmwareversie (opdracht ver).':'Asks the repeater for its firmware version (command ver).','Vul het wachtwoord in.':'Enter the password.','Waar de repeater pakketten voor doorstuurt. Een regio die op Uit staat, wordt niet doorgestuurd.':'Which regions the repeater forwards packets for. A region that is Off is not forwarded.','Wacht op advert van {0}…':'Waiting for advert from {0}…','Wachtwoord':'Password','Wachtwoord resetten':'Reset password','Wachtwoord: 1 tot 15 tekens, zonder spaties.':'Password: 1 to 15 characters, no spaces.','Wachtwoorden van de repeater. Let op: een gastwachtwoord betekent dat gasten alleen nog met dat wachtwoord kunnen kijken, ook jij op het tabblad Status zonder beheer. Leegmaken kan via het tabblad CLI.':'Passwords of the repeater. Note: a guest password means that guests can only look with that password, including you on the Status tab without admin. You can clear it via the CLI tab.','Wie deze sleutel heeft, kan meelezen en schrijven in deze groep. Tik op de sleutel om een andere in te voeren. Met de prullenbak wis je hem; daarna is de groep niet meer privé.':'Anyone who has this key can read along and write in this group. Tap the key to enter another one. The trash can deletes it; after that the group is no longer private.','Wis':'Clear','Wordt alleen op verzoek opgehaald, zodat het mesh rustig blijft.':'Only fetched on request, so the mesh stays quiet.','Zeker weten?':'Are you sure?','Zeker weten? Tik nogmaals':'Are you sure? Tap again','Zendtijd':'Airtime TX','Zendvermogen (dBm)':'Transmit power (dBm)','Zendvermogen: 1 tot 22 dBm.':'Transmit power: 1 to 22 dBm.','Zero-hop advertentie (min)':'Zero-hop advert (min)','Zet de klok van de repeater gelijk met deze node':'Set the clock of the repeater to this node','Zo werkt het:':'How it works:','Zoek een naam':'Search for a name','Zoek een naam…':'Search for a name…','Zoek op naam':'Search by name','Zoek repeater':'Search repeater','Zond in drukte':'Transmitted while busy','advert bekend':'advert known','advert bekend · {0}':'advert known · {0}','advert {0}':'advert {0}','afzender':'sender','alleen lezen':'read only','alleen op deze telefoon':'only on this phone','als een advert niet aankomt':'if an advert does not arrive','beheerder':'admin','bezig met inloggen…':'logging in…','bezorgd':'delivered','bijvoorbeeld nl-ge':'for example nl-ge','de groep':'the group','direct':'direct','direct ontvangen, geen repeater ertussen':'received directly, no repeater in between','eigen route':'own route','favoriete groepen':'favourite groups','gast':'guest','geen ontvangst':'no reception','geen regio':'no region','geen verbinding met de node':'no connection to the node','gehoord {0}':'heard {0}','gesprek':'conversation','gisteren':'yesterday','groep':'group','ingelogd':'logged in','je kunt pas schrijven als jullie allebei elkaars advert hebben. Staat er nog geen advert bij, dan kun je toch op Chat tikken: je node wacht dan tot die persoon een advert stuurt. Jouw advert sturen we automatisch mee. Komt een advert niet aan, bijvoorbeeld door filters of omdat hij maar een paar hops ver komt, voer dan hierboven naam en sleutel zelf in.':'you can only write once you both have each other\'s advert. If there is no advert yet, you can still tap Chat: your node then waits until that person sends an advert. We send your advert along automatically. If an advert does not arrive, for example because of filters or because it only travels a few hops, enter the name and key yourself above.','laatste LoRa-pakket {0} s geleden, SNR {1} dB':'last LoRa packet {0} s ago, SNR {1} dB','laden...':'loading...','leeg = geen':'empty = none','mijn repeater':'my repeater','na {0}× opnieuw':'after {0}× again','naam van een bestaande regio':'name of an existing region','niet bekend bij jouw node · {0}':'not known to your node · {0}','niet bezorgd':'not delivered','nog geen advert':'no advert yet','nog niet gehoord':'not heard yet','nog {0} kopie(ën) niet getoond':'{0} more copy(ies) not shown','nu niet gehoord':'not heard now','onbekend':'unknown','onbekend (klok nog niet gesynchroniseerd)':'unknown (clock not synchronised yet)','onbekende regio':'unknown region','onbekende repeater':'unknown repeater','opdracht':'command','per hop':'per hop','plak hier je private sleutel (128 tekens)':'paste your private key here (128 characters)','poging {0}':'attempt {0}','regio toevoegen, bv. nl-ut':'add region, e.g. nl-ut','regio\'s':'regions','terug bij deze node':'back at this node','thuis':'home','tijd van je browser, nog niet via NTP':'time from your browser, not via NTP yet','tijd via NTP':'time via NTP','tik om opnieuw te proberen':'tap to try again','uitgelogd':'logged out','verstuurd':'sent','wacht op zender':'waiting for sender','zojuist':'just now','{0} bericht gehoord':'{0} message heard','{0} bericht gehoord via':'{0} message heard via','{0} bericht in het geheugen van je node.':'{0} message in the memory of your node.','{0} berichten gehoord':'{0} messages heard','{0} berichten gehoord via':'{0} messages heard via','{0} berichten in het geheugen van je node.':'{0} messages in the memory of your node.','{0} gebruikt {1}, dat niet in je lijst staat.':'{0} uses {1}, which is not in your list.','{0} hop':'{0} hop','{0} hops':'{0} hops','{0} keer gehoord, details niet meer beschikbaar':'heard {0} times, details no longer available','{0} keer herhaald door':'repeated {0} times by','{0} min geleden':'{0} min ago','{0} nieuwe berichten':'{0} new messages','{0} repeater tussen deze node en de ander.':'{0} repeater between this node and the other.','{0} repeaters tussen deze node en de ander.':'{0} repeaters between this node and the other.','{0} u geleden':'{0} h ago','{0} van 64 tekens. Plak de meshcore://-link van de ander (Delen in de MeshCore-app), of de losse sleutel: die staat bij hem onder Instellingen, bij het sleutel-icoon naast de naam.':'{0} of 64 characters. Paste the meshcore:// link of the other person (Share in the MeshCore app), or the bare key: it is in their Settings, at the key icon next to the name.','{0} van {1}':'{0} of {1}','{0}× herhaald':'repeated {0}×','✓ Advertentie verzonden':'✓ Advert sent','✓ Herstart opdracht verstuurd. Log daarna opnieuw in.':'✓ Restart command sent. Log in again afterwards.','✓ Tijd gesynchroniseerd':'✓ Time synchronised','✓ Toegepast':'✓ Applied','✓ Toegepast en opgeslagen':'✓ Applied and saved','✗ Niet toegepast: {0}':'✗ Not applied: {0}','✗ geen herhaling gehoord na {0}× opnieuw sturen':'✗ no repeat heard after sending again {0}×','🔒 Vergrendeld: je kunt wisselen tussen de bekende {0}. Nieuwe toevoegen kan pas na unlock.':'🔒 Locked: you can switch between the known {0}. Adding new ones is only possible after unlock.'};
const DDE={'Nog niet getest. Tik op het ververs-icoon.':'Noch nicht getestet. Tippe auf das Aktualisieren-Symbol.','Test of de repeater jou direct hoort, zonder andere repeaters ertussen.':'Testet, ob der Repeater dich direkt hört, ohne andere Repeater dazwischen.','Naam, rol en locatie.':'Name, Rolle und Standort.','De repeater hoort jou':'Der Repeater hört dich','Jij hoort de repeater':'Du hörst den Repeater','Tijd heen en terug':'Zeit hin und zurück','ja':'ja','de oudste zijn gewist':'die ältesten wurden gelöscht','Geen info beschikbaar':'Keine Info verfügbar','Tik op een van de eerste {0} voor het pad. Van de andere is alleen de laatste repeater bewaard.':'Tippe auf einen der ersten {0} für den Pfad. Von den anderen ist nur der letzte Repeater gespeichert.','Geen verbinding. De node is nog niet vergrendeld, dit wordt opnieuw geprobeerd.':'Keine Verbindung. Der Node ist noch nicht gesperrt, es wird erneut versucht.','Opdrachten van MeshCore':'MeshCore-Befehle','Opdrachten van MCRS':'MCRS-Befehle','Sommige opdrachten werken alleen via de USB-kabel. Typ clear om dit scherm leeg te maken.':'Manche Befehle funktionieren nur über das USB-Kabel. Tippe clear, um diesen Bildschirm zu leeren.','Het project en nieuwe versies':'Das Projekt und neue Versionen','Wat elk onderdeel doet en waarom':'Was jeder Teil tut und warum','Hoe alles werkt, tot in detail':'Wie alles im Detail funktioniert','Wat je kunt doen als iets niet werkt':'Hilfe, wenn etwas nicht geht','De code':'Der Code','Technische uitleg':'Technische Details','Hulp en documenten':'Hilfe und Dokumente','Problemen oplossen':'Probleme lösen','laagst':'Minimum','vrij':'frei','Geheugen':'Speicher','niet via NTP':'nicht über NTP','gelijk':'synchron','klok':'Uhr','Aan sinds':'Läuft seit','Opties':'Optionen','Ruwe pakketten bewaren: de node houdt ze dan vast, zodat je ze kunt opslaan als JSON.':'Rohpakete behalten: Der Node hält sie dann fest, damit du sie als JSON speichern kannst.','Tik op een pakket voor de details.':'Tippe auf ein Paket für die Details.','Ruwe pakketten bewaren':'Rohpakete behalten','Details altijd tonen':'Details immer zeigen','Statistieken':'Statistik','De pijltjes tonen het verschil met de vorige meting.':'Die Pfeile zeigen den Unterschied zur vorigen Messung.','Log eerst in als beheerder.':'Zuerst als Admin anmelden.','direct gehoord':'direkt gehört','Beheerderswachtwoord':'Admin-Passwort','wachtwoord bewaard':'Passwort gespeichert','Nog niet ingelogd':'Noch nicht angemeldet','Ingelogd':'Angemeldet','je bent vermeld':'du wurdest erwähnt','{0} d geleden':'vor {0} T.','Wachtwoord tonen':'Passwort anzeigen','Wachtwoord verbergen':'Passwort verbergen','Geen verbinding met {0}. Kijk bij Instellingen → Wifi.':'Keine Verbindung mit {0}. Siehe Einstellungen → WLAN.','Netwerk ‘{0}’ niet gevonden':'Netzwerk ‘{0}’ nicht gefunden','Verbinden met ‘{0}’ is niet gelukt':'Verbindung mit ‘{0}’ fehlgeschlagen','Controleer de naam, of zet de node dichter bij je router. De node kan alleen 2,4 GHz.':'Prüfe den Namen oder stelle den Node näher an den Router. Der Node kann nur 2,4 GHz.','Waarschijnlijk klopt het wachtwoord niet. Typ het opnieuw, met het oogje kun je meelezen.':'Wahrscheinlich stimmt das Passwort nicht. Gib es neu ein; mit dem Auge kannst du mitlesen.','Controleer het wachtwoord en kijk of je router werkt.':'Prüfe das Passwort und ob dein Router läuft.','via pad':'via Pfad','via een bekend pad, aantal hops niet te zien':'über einen bekannten Pfad, Anzahl der Hops nicht sichtbar','Jij: ':'Du: ','eigen netwerk':'eigenes Netz','De naam wordt bewaard met Opslaan en herstarten.':'Der Name wird mit Speichern und Neustart übernommen.','Naam bewaren':'Name übernehmen','Naam wijzigen':'Name ändern','Ik begrijp het, toon sleutel':'Verstanden, Schlüssel anzeigen','Let op: dit is je private sleutel, het geheim van je identiteit. Wie hem ziet, kan zich voordoen als jou. Toon hem alleen om hem te bewaren, en zorg dat niemand meekijkt.':'Achtung: Das ist dein privater Schlüssel, das Geheimnis deiner Identität. Wer ihn sieht, kann sich als du ausgeben. Zeige ihn nur, um ihn zu sichern, und achte darauf, dass niemand mitschaut.','Private sleutel':'Privater Schlüssel','Je publieke sleutel is je adres in het mesh. Anderen mogen hem gerust kennen.':'Dein öffentlicher Schlüssel ist deine Adresse im Mesh. Andere dürfen ihn ruhig kennen.',' (of andere)':' (oder andere)',' (sommige opdrachten geven geen antwoord)':' (manche Befehle geben keine Antwort)',' Uitloggen vergeet alleen de sessie: het bewaarde wachtwoord blijft staan.':' Abmelden vergisst nur die Sitzung: Das gespeicherte Passwort bleibt.','(deze node)':'(dieser Node)','(leeg antwoord)':'(leere Antwort)','(mogelijk)':'(möglich)','+ Nieuw bericht':'+ Neue Nachricht','+ Nieuwe groep':'+ Neue Gruppe',', of de klok van de node staat nog niet goed (de repeater weigert dan het inloggen)':', oder die Uhr des Nodes stimmt noch nicht (der Repeater verweigert dann die Anmeldung)','. Actief na herstarten van de repeater.':'. Aktiv nach dem Neustart des Repeaters.','. Probeer het opnieuw.':'. Versuche es erneut.','1 nieuw bericht':'1 neue Nachricht','Aan':'An','Acties':'Aktionen','Advert ontvangen':'Advert empfangen','Advertentie verzenden':'Advert senden','Advertenties':'Adverts','Adverts':'Adverts','Adverts bekijken':'Adverts ansehen','Alle':'Alle','Alle adverts wissen':'Alle Adverts löschen','Alleen op deze telefoon; de ander ziet niets. Leeg laten zet de oorspronkelijke naam terug.':'Nur auf diesem Telefon; die andere Person sieht nichts. Leer lassen stellt den ursprünglichen Namen wieder her.','Alleen-lezen aan':'Nur Lesen an','Alleen-lezen wachtwoord':'Nur-Lesen-Passwort','Andere repeaters die deze repeater direct hoort.':'Andere Repeater, die dieser Repeater direkt hört.','Apparaat herstarten':'Gerät neu starten','Automatisch':'Automatisch','Automatisch. Tik om zelf een route te kiezen.':'Automatisch. Tippe, um selbst eine Route zu wählen.','Bandbreedte (kHz)':'Bandbreite (kHz)','Bandbreedte: 7,8 tot 500 kHz.':'Bandbreite: 7,8 bis 500 kHz.','Bedrijfstijd':'Laufzeit','Beheer':'Verwalten','Beheerder':'Administrator','Bericht':'Nachricht','Bericht details':'Nachrichtendetails','Berichten':'Nachrichten','Bewaar':'Speichern','Bewaar als prv.key':'Als prv.key speichern','Bewaar op je node':'Auf deinem Node speichern','Bewaard wachtwoord wissen':'Gespeichertes Passwort löschen','Bewaard ✓':'Gespeichert ✓','Bezig…':'Wird bearbeitet…','Bij nieuw wifi: zoek het nieuwe adres of ga naar mc7580.local':'Bei neuem WLAN: suche die neue Adresse oder gehe zu mc7580.local','Bijgewerkt {0}':'Aktualisiert {0}','Blijven staan tot de repeater herstart':'Bleiben bis zum Neustart des Repeaters','Breedtegraad':'Breitengrad','Breedtegraad: tussen -90 en 90.':'Breitengrad: zwischen -90 und 90.','Buren':'Nachbarn','Chat':'Chat','Coding rate':'Coderate','Coding rate: 5 tot 8.':'Coderate: 5 bis 8.','Contact':'Kontakt','Contactgegevens':'Kontaktdaten','Contactinfo':'Kontaktinfo','Daarna moet je opnieuw inloggen':'Danach musst du dich erneut anmelden','Dat is geen private sleutel: 128 hex-tekens (0-9, a-f) verwacht.':'Das ist kein privater Schlüssel: 128 Hex-Zeichen (0-9, a-f) erwartet.','De andere kopieën van dit bericht zijn niet meer beschikbaar: alleen de eerste is bewaard.':'Die anderen Kopien dieser Nachricht sind nicht mehr verfügbar: nur die erste wurde gespeichert.','De berichten van dit gesprek verdwijnen uit de node en van deze telefoon. Je kunt later opnieuw een gesprek met deze persoon beginnen.':'Die Nachrichten dieser Unterhaltung verschwinden vom Node und von diesem Telefon. Du kannst später erneut eine Unterhaltung mit dieser Person beginnen.','De groep wordt: {0}':'Die Gruppe heißt: {0}','De lijst is te lang voor één antwoord van de repeater: een deel ontbreekt.':'Die Liste ist zu lang für eine Antwort des Repeaters: Ein Teil fehlt.','De lijst is vol (20 regio\'s). Haal er eerst een weg.':'Die Liste ist voll (20 Regionen). Entferne zuerst eine.','De naam is 1 tot 30 tekens.':'Der Name hat 1 bis 30 Zeichen.','De node bewaart de ruwe pakketten (ongeveer 16 kB geheugen) tot je dit uitzet of de node herstart. Laat dit scherm open voor een langere lijst.':'Der Node speichert die Rohpakete (etwa 16 kB Speicher), bis du dies ausschaltest oder der Node neu startet. Lass diesen Bildschirm für eine längere Liste geöffnet.','De node gaf geen antwoord':'Der Node hat nicht geantwortet','De node herstart. Deze pagina laadt vanzelf opnieuw zodra hij weer klaar is.':'Der Node startet neu. Diese Seite lädt sich von selbst neu, sobald er wieder bereit ist.','De node houdt berichten alleen in het werkgeheugen (weg na een herstart); deze telefoon bewaart een kopie van je gesprekken. De gesprekken zelf (naam en sleutel) blijven op de node bewaard. Maximaal {0} gesprekken.':'Der Node hält Nachrichten nur im Arbeitsspeicher (nach einem Neustart weg); dieses Telefon speichert eine Kopie deiner Unterhaltungen. Die Unterhaltungen selbst (Name und Schlüssel) bleiben auf dem Node gespeichert. Höchstens {0} Unterhaltungen.','De node is niet (meer) ingelogd bij deze repeater. Tik op Beheerder om opnieuw in te loggen.':'Der Node ist bei diesem Repeater nicht (mehr) angemeldet. Tippe auf Administrator, um dich erneut anzumelden.','De node is niet meer ingelogd. Log opnieuw in via Beheer.':'Der Node ist nicht mehr angemeldet. Melde dich erneut über Verwalten an.','De node logt zelf in met het bewaarde wachtwoord.':'Der Node meldet sich selbst mit dem gespeicherten Passwort an.','De node luistert naar een advert van {0}. Zodra die binnenkomt wordt dit een gewoon gesprek.':'Der Node wartet auf einen Advert von {0}. Sobald er eintrifft, wird dies eine normale Unterhaltung.','De opdracht is verstuurd. De repeater herstart, log daarna opnieuw in.':'Der Befehl wurde gesendet. Der Repeater startet neu, melde dich danach erneut an.','De repeater antwoordde niet direct. Hij kan te ver weg zijn of alleen via andere repeaters bereikbaar.':'Der Repeater hat nicht direkt geantwortet. Er ist möglicherweise zu weit weg oder nur über andere Repeater erreichbar.','De repeater antwoordde twee keer niet, daarom ben je uitgelogd. ':'Der Repeater hat zweimal nicht geantwortet, deshalb wurdest du abgemeldet. ','De repeater gaf geen regio-lijst terug.':'Der Repeater hat keine Regionsliste zurückgegeben.','De repeater laat zich horen':'Der Repeater lässt sich hören','De sleutel mag alleen 0-9 en a-f bevatten.':'Der Schlüssel darf nur 0-9 und a-f enthalten.','De {0} sterkste van {1} · bijgewerkt {2}':'Die {0} stärksten von {1} · aktualisiert {2}','Details niet (meer) beschikbaar: het bericht staat niet meer in het geheugen.':'Details nicht (mehr) verfügbar: Die Nachricht ist nicht mehr im Speicher.','Deze adverts bewaart je telefoon (maximaal 200), ook als de node herstart. Veeg een regel naar links om hem te verwijderen. De node zelf onthoudt alleen de laatste adverts in het werkgeheugen.':'Dein Telefon speichert diese Adverts (höchstens 200), auch wenn der Node neu startet. Wische eine Zeile nach links, um sie zu löschen. Der Node selbst merkt sich nur die letzten Adverts im Arbeitsspeicher.','Deze groep':'Diese Gruppe','Deze repeater heeft nog geen buren gehoord.':'Dieser Repeater hat noch keine Nachbarn gehört.','Direct':'Direkt','Direct (geen repeater)':'Direkt (kein Repeater)','Direct bereik':'Direkte Reichweite','Direct, zonder repeaters':'Direkt, ohne Repeater','Dit bericht staat {0} keer onder elkaar':'Diese Nachricht steht {0}-mal hintereinander','Drukte laatste minuut: {0}% (airtime van al het ontvangen verkeer, alle groepen)':'Auslastung letzte Minute: {0}% (Sendezeit des gesamten empfangenen Verkehrs, alle Gruppen)','Dubbel ontvangen':'Doppelt empfangen','Een groep is een naam waar je met je radio op meeluistert en in schrijft. Het # komt er vanzelf voor. Een geheime sleutel stel je daarna in via het pijltje achter de groep.':'Eine Gruppe ist ein Name, auf dem du mit deinem Funkgerät mithörst und schreibst. Das # kommt von selbst davor. Einen geheimen Schlüssel stellst du danach über den Pfeil hinter der Gruppe ein.','Een sleutel heeft 32 tekens: cijfers 0-9 en letters a-f.':'Ein Schlüssel hat 32 Zeichen: Ziffern 0-9 und Buchstaben a-f.','Eigen opdrachten typ je op het tabblad CLI.':'Eigene Befehle tippst du auf dem Tab CLI.','Eigen route. Tik om te wijzigen of te herstellen.':'Eigene Route. Tippe zum Ändern oder Zurücksetzen.','Eigenaar':'Eigentümer','Er is nu te weinig geheugen vrij om dit aan te zetten.':'Zurzeit ist zu wenig Speicher frei, um das einzuschalten.','Er zijn nog geen namen om uit te kiezen. Zodra je node iemand in een groep of via een advert hoort, staat die hier. Je kunt ook hierboven een naam typen.':'Es gibt noch keine Namen zur Auswahl. Sobald dein Node jemanden in einer Gruppe oder über einen Advert hört, erscheint er hier. Du kannst oben auch einen Namen eingeben.','Even wachten, dan opnieuw proberen.':'Warte kurz und versuche es dann erneut.','Even wachten, een ping kan tot ongeveer 10 s duren':'Bitte warten, ein Ping kann bis zu etwa 10 s dauern','Eén keer invullen. Staat de schakelaar aan, dan bewaart je node het wachtwoord in zijn eigen geheugen (niet op je telefoon) en hoef je het nooit meer in te vullen, ook niet na een herstart van de repeater.':'Einmal eingeben. Ist der Schalter an, speichert dein Node das Passwort in seinem eigenen Speicher (nicht auf deinem Telefon), und du musst es nie wieder eingeben, auch nicht nach einem Neustart des Repeaters.','Favoriet':'Favorit','Filter op naam':'Nach Namen filtern','Filter op naam…':'Nach Namen filtern…','Firmware':'Firmware','Firmware-niveau':'Firmware-Stufe','Flood-advertentie (uren)':'Flood-Advert (Stunden)','Formaat aanpassen':'Größe ändern','Fouten':'Fehler','Frequentie (MHz)':'Frequenz (MHz)','Frequentie: 300 tot 2500 MHz.':'Frequenz: 300 bis 2500 MHz.','Ga':'Los','Gast':'Gast','Gastwachtwoord':'Gastpasswort','Gebruik alleen letters, cijfers, - en _ in een regionaam.':'Verwende in einem Regionsnamen nur Buchstaben, Ziffern, - und _.','Gedrag':'Verhalten','Geen':'Keine','Geen antwoord met het bewaarde wachtwoord. Het blijft bewaard: de repeater kan te ver weg zijn. Vul een nieuw wachtwoord in als het veranderd is.':'Keine Antwort mit dem gespeicherten Passwort. Es bleibt gespeichert: Der Repeater ist möglicherweise zu weit weg. Gib ein neues Passwort ein, falls es sich geändert hat.','Geen antwoord van de repeater.':'Keine Antwort vom Repeater.','Geen antwoord van de repeater. Probeer het opnieuw.':'Keine Antwort vom Repeater. Versuche es erneut.','Geen antwoord. Sommige repeaters geven de versie alleen aan beheerders.':'Keine Antwort. Manche Repeater geben die Version nur an Administratoren.','Geen bevestiging ontvangen. De opdracht kan toch zijn uitgevoerd.':'Keine Bestätigung erhalten. Der Befehl wurde möglicherweise trotzdem ausgeführt.','Geen bevestiging van de repeater.':'Keine Bestätigung vom Repeater.','Geen favoriet meer':'Kein Favorit mehr','Geen repeaters gevonden. Pas de zoekopdracht of het filter aan.':'Keine Repeater gefunden. Ändere die Suche oder den Filter.','Geen verbinding met de node':'Keine Verbindung zum Node','Geheugen vol':'Speicher voll','Gehoord in de buurt ':'In der Nähe gehört ','Gehoord via':'Gehört über','Gehoord via ({0})':'Gehört über ({0})','Gekopieerd ✓':'Kopiert ✓','Gesprek':'Unterhaltung','Gesprek verwijderen':'Unterhaltung löschen','Gesprekken':'Unterhaltungen','Geteld sinds de laatste herstart. Een naam staat er alleen als je het advert van die repeater hoorde.':'Gezählt seit dem letzten Neustart. Ein Name steht nur da, wenn du den Advert dieses Repeaters gehört hast.','Gisteren':'Gestern','Groep verwijderen':'Gruppe löschen','Groepen':'Gruppen','Groepenlijst':'Gruppenliste','Groepshash':'Gruppen-Hash','Hash-grootte':'Hash-Größe','Herhaald door':'Wiederholt von','Herhalen':'Wiederholen','Herhaling':'Wiederholung','Het lukte niet':'Das hat nicht geklappt','Het verzoek gaat dan eerst naar de gekozen repeater en van daaruit naar {0}. De keuze wordt op deze telefoon onthouden.':'Die Anfrage geht dann zuerst an den gewählten Repeater und von dort an {0}. Die Wahl wird auf diesem Telefon gespeichert.','Het wachtwoord blijft bewaard: bij de volgende keer verversen logt je node zelf weer in.':'Das Passwort bleibt gespeichert: Beim nächsten Aktualisieren meldet sich dein Node selbst wieder an.','Hij kan te ver weg zijn':'Er ist möglicherweise zu weit entfernt','Hoe vaak de repeater zich laat horen.':'Wie oft sich der Repeater hören lässt.','Hops: 0 tot 64.':'Hops: 0 bis 64.','Houd je vinger in het veld, kies Selecteer alles en dan Kopieer. Plak de link in de MeshCore-app, of bij Nieuw bericht hier.':'Halte den Finger im Feld, wähle Alles auswählen und dann Kopieren. Füge den Link in der MeshCore-App ein oder hier unter Neue Nachricht.','Identiteit':'Identität','Identiteit en locatie':'Identität und Standort','Ingelogd, maar niet als beheerder. Controleer het wachtwoord.':'Angemeldet, aber nicht als Administrator. Prüfe das Passwort.','Ingeschakeld':'Eingeschaltet','Inloggen':'Anmelden','Inloggen als gast lukte niet.':'Anmelden als Gast hat nicht geklappt.','Inloggen lukt niet.':'Anmelden funktioniert nicht.','Inloggen…':'Anmeldung läuft…','Instellingen':'Einstellungen','Instellingen van dit gesprek':'Einstellungen dieser Unterhaltung','Interne melding':'Interne Meldung','Interval: 0 (uit) of 60 tot 240 minuten.':'Intervall: 0 (aus) oder 60 bis 240 Minuten.','Interval: 3 tot 168 uur.':'Intervall: 3 bis 168 Stunden.','Je bent als gast verbonden.':'Du bist als Gast verbunden.','Je bent als gast verbonden. Log in als beheerder via Beheer op het tabblad Status.':'Du bist als Gast verbunden. Melde dich als Administrator über Verwalten auf dem Tab Status an.','Je bent als gast verbonden. Log in als beheerder via Beheer.':'Du bist als Gast verbunden. Melde dich als Administrator über Verwalten an.','Je bent ingelogd. Vul een nieuw wachtwoord in om het bewaarde wachtwoord te vervangen. Het oude blijft staan tot een nieuw wachtwoord werkt.':'Du bist angemeldet. Gib ein neues Passwort ein, um das gespeicherte zu ersetzen. Das alte bleibt, bis ein neues Passwort funktioniert.','Je eigen lijst met regio\'s, voor alle groepen dezelfde. Tik op een regio om hem voor deze groep te kiezen; het kruisje haalt hem uit de lijst. Zonder regio: {0} · andere regio: {1}.':'Deine eigene Liste von Regionen, für alle Gruppen dieselbe. Tippe auf eine Region, um sie für diese Gruppe zu wählen; das Kreuz entfernt sie aus der Liste. Ohne Region: {0} · andere Region: {1}.','Je groepen blijven ook op de achtergrond bewaard (max. 8, samen 200 berichten). Is het vol, dan gaat eerst weg wat een telefoon al heeft opgehaald, daarna het oudste van de groep die boven zijn deel zit. Een groep met een ster mag anderhalf keer zoveel berichten houden. Een rood aantal: er zijn ongelezen berichten gewist. Onbekend verkeer: {0}.':'Deine Gruppen werden auch im Hintergrund gespeichert (max. 8, zusammen 200 Nachrichten). Ist der Speicher voll, geht zuerst weg, was ein Telefon schon abgeholt hat, danach das Älteste der Gruppe, die über ihrem Anteil liegt. Eine Gruppe mit Stern darf anderthalbmal so viele Nachrichten behalten. Eine rote Zahl: Ungelesene Nachrichten wurden gelöscht. Unbekannter Verkehr: {0}.','Je huidige identiteit wordt vervangen en gaat verloren als je hem niet hebt bewaard. De bewaarde berichten verdwijnen.':'Deine aktuelle Identität wird ersetzt und geht verloren, wenn du sie nicht gesichert hast. Die gespeicherten Nachrichten verschwinden.','Je private sleutel is je identiteit. Wie hem heeft, kan onder jouw naam berichten sturen. Deel hem nooit en bewaar hem veilig.':'Dein privater Schlüssel ist deine Identität. Wer ihn hat, kann unter deinem Namen Nachrichten senden. Gib ihn nie weiter und bewahre ihn sicher auf.','Je zit nu in deze groep. Kies eerst een andere groep om het uit te schakelen.':'Du bist gerade in dieser Gruppe. Wähle zuerst eine andere Gruppe, um sie auszuschalten.','Jouw repeaters':'Deine Repeater','Kaart ↗':'Karte ↗','Kopieer':'Kopieren','Kopieer sleutel':'Schlüssel kopieren','Kopieer tekst':'Text kopieren','Kopiëren lukt niet; houd de tekst ingedrukt':'Kopieren funktioniert nicht; halte den Text gedrückt','Laat het mesh de route zoeken (flood)':'Das Mesh die Route suchen lassen (Flood)','Laatst gehoord':'Zuletzt gehört','Laatste RSSI':'Letzter RSSI','Laatste SNR':'Letzter SNR','Dichtbij':'In der Nähe','Lengtegraad':'Längengrad','Lengtegraad: tussen -180 en 180.':'Längengrad: zwischen -180 und 180.','Let op':'Hinweis','Let op: verkeerde radio-instellingen maken de repeater onbereikbaar. Radio-wijzigingen worden pas actief na herstarten.':'Achtung: Falsche Funkeinstellungen machen den Repeater unerreichbar. Funkänderungen werden erst nach einem Neustart wirksam.','Locatie':'Standort','Locatie op de kaart':'Standort auf der Karte','Locatie van {0} op de kaart':'Standort von {0} auf der Karte','Log opnieuw in via Beheer.':'Melde dich erneut über Verwalten an.','Log één keer in als beheerder om te kunnen instellen. Staat de schakelaar Bewaar op je node aan, dan bewaart je node het wachtwoord.':'Melde dich einmal als Administrator an, um Einstellungen ändern zu können. Ist der Schalter Auf deinem Node speichern an, speichert dein Node das Passwort.','Lusdetectie':'Schleifenerkennung','Matig':'Mäßig','Maximaal 100 tekens.':'Höchstens 100 Zeichen.','Maximaal aantal hops (advert)':'Maximale Hops (Advert)','Maximaal aantal hops (flood)':'Maximale Hops (Flood)','Meldingen':'Meldungen','Mensen':'Personen','Met een advert kunnen anderen jouw naam en sleutel vinden, en alleen dan kunnen ze je een privébericht sturen. Bij een nieuw gesprek sturen we hem automatisch mee.':'Mit einem Advert können andere deinen Namen und Schlüssel finden, und nur dann können sie dir eine private Nachricht senden. Bei einer neuen Unterhaltung senden wir ihn automatisch mit.','Mijn advert versturen':'Meinen Advert senden','Mijn contactlink':'Mein Kontaktlink','Mijn contactlink kopiëren':'Meinen Kontaktlink kopieren','Minimaal':'Minimal','Mislukt':'Fehlgeschlagen','Mislukt ':'Fehlgeschlagen ','Mislukt, probeer opnieuw.':'Fehlgeschlagen, versuche es erneut.','Mislukt: ':'Fehlgeschlagen: ','NIEUW':'NEU','Naam':'Name','Naam en plaats van de repeater, zoals ze in de advertentie staan.':'Name und Ort des Repeaters, wie sie im Advert stehen.','Naam en sleutel invoeren':'Name und Schlüssel eingeben','Naam in het mesh: {0}':'Name im Mesh: {0}','Naam van de groep':'Name der Gruppe','Naam voor jezelf':'Name für dich selbst','Naam, bv. test':'Name, z. B. test','Naar {0}...':'An {0}...','Niet gevonden':'Nicht gefunden','Niet meer wachten':'Nicht mehr warten','Niets gevonden met dit filter.':'Mit diesem Filter nichts gefunden.','Nieuw beheerderswachtwoord':'Neues Administratorpasswort','Nieuw bericht':'Neue Nachricht','Nieuw wachtwoord':'Neues Passwort','Nieuwe groep':'Neue Gruppe','Nieuwe regio toevoegen':'Neue Region hinzufügen','Nog geen advert':'Noch kein Advert','Nog geen adverts. Zodra je node er een hoort, staat die hier.':'Noch keine Adverts. Sobald dein Node einen hört, erscheint er hier.','Nog geen berichten':'Noch keine Nachrichten','Nog geen gesprekken. Tik op + Nieuw bericht om er een te beginnen.':'Noch keine Unterhaltungen. Tippe auf + Neue Nachricht, um eine zu beginnen.','Nog geen herhalingen gehoord. Stuur een bericht.':'Noch keine Wiederholungen gehört. Sende eine Nachricht.','Nog geen repeaters gehoord. Wacht tot een repeater een advert stuurt.':'Noch keine Repeater gehört. Warte, bis ein Repeater einen Advert sendet.','Nog geen route bekend. Het eerste bericht gaat als flood; zodra de ander antwoordt, leert je node de route.':'Noch keine Route bekannt. Die erste Nachricht geht als Flood; sobald die andere Person antwortet, lernt dein Node die Route.','Nog niet opgehaald. Tik op het ververs-icoon voor de 6 sterkste buren.':'Noch nicht abgerufen. Tippe auf das Aktualisieren-Symbol für die 6 stärksten Nachbarn.','Nog niet opgehaald. Tik op het ververs-icoon.':'Noch nicht abgerufen. Tippe auf das Aktualisieren-Symbol.','Nog niets gehoord.':'Noch nichts gehört.','Nog niets gehoord. Zodra er pakketten van een groep binnenkomen, verschijnt die hier vanzelf.':'Noch nichts gehört. Sobald Pakete einer Gruppe eintreffen, erscheint sie hier von selbst.','Of de repeater pakketten doorgeeft en hoe ver.':'Ob der Repeater Pakete weitergibt und wie weit.','Onbekend':'Unbekannt','Onbekend (deze node geeft de route nog niet door)':'Unbekannt (dieser Node meldet die Route noch nicht)','Onbekend ({0})':'Unbekannt ({0})','Onbekende repeater':'Unbekannter Repeater','Onbekende repeater {0}':'Unbekannter Repeater {0}','Onjuist wachtwoord.':'Falsches Passwort.','Ontvangen':'Empfangen','Ontvangtijd':'Empfangszeit','Op deze telefoon blijven ze bewaard.':'Auf diesem Telefon bleiben sie gespeichert.','Opgeslagen':'Gespeichert','Ophalen':'Abrufen','Ophalen mislukt.':'Abrufen fehlgeschlagen.','Opnieuw sturen':'Erneut senden','Opslaan als JSON':'Als JSON speichern','Pad':'Pfad','Pauze':'Pause','Ping':'Ping','Publieke sleutel':'Öffentlicher Schlüssel','Publieke sleutel (64 tekens), of plak een meshcore://-link':'Öffentlicher Schlüssel (64 Zeichen) oder meshcore://-Link einfügen','Push bij @naam':'Push bei @name','Radio':'Funk','Radio even doof':'Funk kurz taub','Reactie op {0}':'Antwort an {0}','Reageren':'Antworten','Regio':'Region','Regio verwijderen':'Region löschen','Regio\'s':'Regionen','Repeater':'Repeater','Repeaternamen komen uit adverts die deze node of deze telefoon kent; onbekende repeaters tonen alleen hun id.':'Repeater-Namen stammen aus Adverts, die dieser Node oder dieses Handy kennt; unbekannte Repeater zeigen nur ihre ID.','Resetten kan alleen kort nadat de stroom van de node eraf is geweest, en niet via het noodnetwerk.':'Zurücksetzen ist nur möglich, kurz nachdem der Node stromlos war, und nicht über das Notnetz.','Rol':'Rolle','Route':'Route','Ruisvloer':'Rauschteppich','Selecteer de tekst en kopieer hem zelf.':'Markiere den Text und kopiere ihn selbst.','Signaal laatste schakel':'Signal letztes Glied','Sleutel':'Schlüssel','Sleutel opgeslagen.':'Schlüssel gespeichert.','Sleutel plakken…':'Schlüssel einfügen…','Sleutel terugzetten':'Schlüssel wiederherstellen','Sleutel wissen':'Schlüssel löschen','Sluiten':'Schließen','Spreading factor':'Spreizfaktor','Spreading factor: 5 tot 12.':'Spreizfaktor: 5 bis 12.','Standaardregio':'Standardregion','Standaardscope':'Standard-Scope','Status':'Status','Status ophalen…':'Status wird abgerufen…','Streng':'Streng','Tekst voor wie de repeater tegenkomt. Een nieuwe regel kan.':'Text für alle, die auf den Repeater stoßen. Ein Zeilenumbruch ist erlaubt.','Terug':'Zurück','Terug, {0} ongelezen':'Zurück, {0} ungelesen','Terugzetten en herstarten':'Wiederherstellen und neu starten','Thuisregio':'Heimatregion','Tijd':'Zeit','Tijd synchroniseren':'Zeit synchronisieren','Tik nogmaals om alles te wissen':'Tippe noch einmal, um alles zu löschen','Tik nogmaals om de radio te wijzigen.':'Tippe noch einmal, um den Funk zu ändern.','Tik nogmaals om de sleutel te wissen. Zonder sleutel kun je deze groep niet meer lezen, tenzij je de sleutel opnieuw invoert.':'Tippe noch einmal, um den Schlüssel zu löschen. Ohne Schlüssel kannst du diese Gruppe nicht mehr lesen, es sei denn, du gibst den Schlüssel erneut ein.','Tik nogmaals om het beheerderswachtwoord te wijzigen.':'Tippe noch einmal, um das Administratorpasswort zu ändern.','Tik nogmaals om te bevestigen':'Tippe noch einmal zum Bestätigen','Tik nogmaals om te stoppen':'Tippe noch einmal zum Stoppen','Tik nogmaals om te verwijderen':'Tippe noch einmal zum Löschen','Tik nogmaals om te wissen':'Tippe noch einmal zum Löschen','Tik op Beheerder om het wachtwoord te wijzigen.':'Tippe auf Administrator, um das Passwort zu ändern.','Tik op een repeater om de status te zien. Dat werkt voor elke repeater. Beheren kan alleen met het beheerderswachtwoord. De lijst begint met de dichtstbijzijnde repeaters. Direct zijn repeaters die je zelf hoort, Dichtbij is 1 tot 4 hops. Repeaters verder weg antwoorden vaak niet. Repeaters die langer dan 8 dagen niets lieten horen staan er niet in.':'Tippe auf einen Repeater, um seinen Status zu sehen. Das funktioniert bei jedem Repeater. Verwalten geht nur mit dem Administratorpasswort. Die Liste beginnt mit den nächsten Repeatern. Direct sind Repeater, die du selbst hörst, In der Nähe sind 1 bis 4 Hops. Weiter entfernte Repeater antworten oft nicht. Repeater, die länger als 8 Tage nichts hören ließen, stehen nicht darin.','Tik op een repeater voor het volledige pad.':'Tippe auf einen Repeater für den vollständigen Pfad.','Tik op het ververs-icoon om de instellingen uit te lezen.':'Tippe auf das Aktualisieren-Symbol, um die Einstellungen auszulesen.','Tik op het ververs-icoon om de regio\'s uit te lezen.':'Tippe auf das Aktualisieren-Symbol, um die Regionen auszulesen.','Toegang':'Zugriff','Toepassen':'Anwenden','Toepassen…':'Wird angewendet…','Toon meer ({0})':'Mehr anzeigen ({0})','Toon private sleutel':'Privaten Schlüssel anzeigen','Transportcodes':'Transportcodes','Typ help voor de opdrachten. Met update open je de firmware-update.':'Tippe help für die Befehle. Mit update öffnest du das Firmware-Update.','Uit':'Aus','Uit de lijst halen':'Aus der Liste entfernen','Uit mijn lijst halen':'Aus meiner Liste entfernen','Uitgaande wachtrij':'Ausgangswarteschlange','Uitgelezen {0}':'Ausgelesen {0}','Uitgelogd':'Abgemeldet','Uitgeschakeld: berichten van public worden niet meer bewaard of geteld. De groep blijft in de lijst staan om het weer aan te zetten.':'Ausgeschaltet: Nachrichten von public werden nicht mehr gespeichert oder gezählt. Die Gruppe bleibt in der Liste, damit du sie wieder einschalten kannst.','Uitleg':'Erklärung','Uitloggen':'Abmelden','Uitloggen lukte niet: er loopt nog een verzoek. Probeer het zo opnieuw.':'Abmelden hat nicht geklappt: Es läuft noch eine Anfrage. Versuche es gleich noch einmal.','Van → naar':'Von → an','Vandaag':'Heute','Verbinden met het bewaarde wachtwoord…':'Verbinden mit dem gespeicherten Passwort…','Verbonden met {0}. Typ help voor de opdrachten.':'Verbunden mit {0}. Tippe help für die Befehle.','Verder':'Weiter','Versie':'Version','Versie ophalen…':'Version wird abgerufen…','Verstuurd ✓':'Gesendet ✓','Verwijderen mislukt':'Löschen fehlgeschlagen','Verzonden':'Gesendet','Via {0}':'Über {0}','Voeding':'Versorgung','Voeg toe':'Hinzufügen','Voor privéberichten, adverts en groepen zonder eigen regio.':'Für private Nachrichten, Adverts und Gruppen ohne eigene Region.','Vraagt de repeater om zijn firmwareversie (opdracht ver).':'Fragt den Repeater nach seiner Firmware-Version (Befehl ver).','Vul het wachtwoord in.':'Gib das Passwort ein.','Waar de repeater pakketten voor doorstuurt. Een regio die op Uit staat, wordt niet doorgestuurd.':'Für welche Regionen der Repeater Pakete weiterleitet. Eine Region, die auf Aus steht, wird nicht weitergeleitet.','Wacht op advert van {0}…':'Warte auf Advert von {0}…','Wachtwoord':'Passwort','Wachtwoord resetten':'Passwort zurücksetzen','Wachtwoord: 1 tot 15 tekens, zonder spaties.':'Passwort: 1 bis 15 Zeichen, ohne Leerzeichen.','Wachtwoorden van de repeater. Let op: een gastwachtwoord betekent dat gasten alleen nog met dat wachtwoord kunnen kijken, ook jij op het tabblad Status zonder beheer. Leegmaken kan via het tabblad CLI.':'Passwörter des Repeaters. Achtung: Ein Gastpasswort bedeutet, dass Gäste nur noch mit diesem Passwort schauen können, auch du auf dem Tab Status ohne Verwaltung. Leeren geht über den Tab CLI.','Wie deze sleutel heeft, kan meelezen en schrijven in deze groep. Tik op de sleutel om een andere in te voeren. Met de prullenbak wis je hem; daarna is de groep niet meer privé.':'Wer diesen Schlüssel hat, kann in dieser Gruppe mitlesen und schreiben. Tippe auf den Schlüssel, um einen anderen einzugeben. Mit dem Papierkorb löschst du ihn; danach ist die Gruppe nicht mehr privat.','Wis':'Leeren','Wordt alleen op verzoek opgehaald, zodat het mesh rustig blijft.':'Wird nur auf Anfrage abgerufen, damit das Mesh ruhig bleibt.','Zeker weten?':'Sicher?','Zeker weten? Tik nogmaals':'Sicher? Tippe noch einmal','Zendtijd':'Sendezeit','Zendvermogen (dBm)':'Sendeleistung (dBm)','Zendvermogen: 1 tot 22 dBm.':'Sendeleistung: 1 bis 22 dBm.','Zero-hop advertentie (min)':'Zero-Hop-Advert (Min.)','Zet de klok van de repeater gelijk met deze node':'Stellt die Uhr des Repeaters passend zu diesem Node','Zo werkt het:':'So funktioniert es:','Zoek een naam':'Nach einem Namen suchen','Zoek een naam…':'Nach einem Namen suchen…','Zoek op naam':'Nach Namen suchen','Zoek repeater':'Repeater suchen','Zond in drukte':'Sendete bei Auslastung','advert bekend':'Advert bekannt','advert bekend · {0}':'Advert bekannt · {0}','advert {0}':'Advert {0}','afzender':'Absender','alleen lezen':'nur Lesen','alleen op deze telefoon':'nur auf diesem Telefon','als een advert niet aankomt':'wenn ein Advert nicht ankommt','beheerder':'Administrator','bezig met inloggen…':'Anmeldung läuft…','bezorgd':'zugestellt','bijvoorbeeld nl-ge':'zum Beispiel nl-ge','de groep':'die Gruppe','direct':'direkt','direct ontvangen, geen repeater ertussen':'direkt empfangen, kein Repeater dazwischen','eigen route':'eigene Route','favoriete groepen':'Favoritengruppen','gast':'Gast','geen ontvangst':'kein Empfang','geen regio':'keine Region','geen verbinding met de node':'keine Verbindung zum Node','gehoord {0}':'gehört {0}','gesprek':'Unterhaltung','gisteren':'gestern','groep':'Gruppe','ingelogd':'angemeldet','je kunt pas schrijven als jullie allebei elkaars advert hebben. Staat er nog geen advert bij, dan kun je toch op Chat tikken: je node wacht dan tot die persoon een advert stuurt. Jouw advert sturen we automatisch mee. Komt een advert niet aan, bijvoorbeeld door filters of omdat hij maar een paar hops ver komt, voer dan hierboven naam en sleutel zelf in.':'du kannst erst schreiben, wenn ihr beide den Advert des anderen habt. Ist noch kein Advert da, kannst du trotzdem auf Chat tippen: Dein Node wartet dann, bis diese Person einen Advert sendet. Deinen Advert senden wir automatisch mit. Kommt ein Advert nicht an, zum Beispiel wegen Filtern oder weil er nur wenige Hops weit kommt, gib oben Name und Schlüssel selbst ein.','laatste LoRa-pakket {0} s geleden, SNR {1} dB':'letztes LoRa-Paket vor {0} s, SNR {1} dB','laden...':'wird geladen...','leeg = geen':'leer = keine','mijn repeater':'mein Repeater','na {0}× opnieuw':'nach {0}× erneut','naam van een bestaande regio':'Name einer bestehenden Region','niet bekend bij jouw node · {0}':'deinem Node nicht bekannt · {0}','niet bezorgd':'nicht zugestellt','nog geen advert':'noch kein Advert','nog niet gehoord':'noch nicht gehört','nog {0} kopie(ën) niet getoond':'noch {0} Kopie(n) nicht angezeigt','nu niet gehoord':'jetzt nicht gehört','onbekend':'unbekannt','onbekend (klok nog niet gesynchroniseerd)':'unbekannt (Uhr noch nicht synchronisiert)','onbekende regio':'unbekannte Region','onbekende repeater':'unbekannter Repeater','opdracht':'Befehl','per hop':'pro Hop','plak hier je private sleutel (128 tekens)':'füge hier deinen privaten Schlüssel ein (128 Zeichen)','poging {0}':'Versuch {0}','regio toevoegen, bv. nl-ut':'Region hinzufügen, z. B. nl-ut','regio\'s':'Regionen','terug bij deze node':'zurück bei diesem Node','thuis':'Heimat','tijd van je browser, nog niet via NTP':'Zeit deines Browsers, noch nicht über NTP','tijd via NTP':'Zeit über NTP','tik om opnieuw te proberen':'tippe zum Wiederholen','uitgelogd':'abgemeldet','verstuurd':'gesendet','wacht op zender':'wartet auf Sender','zojuist':'gerade eben','{0} bericht gehoord':'{0} Nachricht gehört','{0} bericht gehoord via':'{0} Nachricht gehört über','{0} bericht in het geheugen van je node.':'{0} Nachricht im Speicher deines Nodes.','{0} berichten gehoord':'{0} Nachrichten gehört','{0} berichten gehoord via':'{0} Nachrichten gehört über','{0} berichten in het geheugen van je node.':'{0} Nachrichten im Speicher deines Nodes.','{0} gebruikt {1}, dat niet in je lijst staat.':'{0} verwendet {1}, das nicht in deiner Liste steht.','{0} hop':'{0} Hop','{0} hops':'{0} Hops','{0} keer gehoord, details niet meer beschikbaar':'{0}-mal gehört, Details nicht mehr verfügbar','{0} keer herhaald door':'{0}-mal wiederholt von','{0} min geleden':'vor {0} Min.','{0} nieuwe berichten':'{0} neue Nachrichten','{0} repeater tussen deze node en de ander.':'{0} Repeater zwischen diesem Node und dem anderen.','{0} repeaters tussen deze node en de ander.':'{0} Repeater zwischen diesem Node und dem anderen.','{0} u geleden':'vor {0} Std.','{0} van 64 tekens. Plak de meshcore://-link van de ander (Delen in de MeshCore-app), of de losse sleutel: die staat bij hem onder Instellingen, bij het sleutel-icoon naast de naam.':'{0} von 64 Zeichen. Füge den meshcore://-Link der anderen Person ein (Teilen in der MeshCore-App) oder den einzelnen Schlüssel: Er steht bei ihr unter Einstellungen, beim Schlüssel-Symbol neben dem Namen.','{0} van {1}':'{0} von {1}','{0}× herhaald':'{0}× wiederholt','✓ Advertentie verzonden':'✓ Advert gesendet','✓ Herstart opdracht verstuurd. Log daarna opnieuw in.':'✓ Neustartbefehl gesendet. Melde dich danach erneut an.','✓ Tijd gesynchroniseerd':'✓ Zeit synchronisiert','✓ Toegepast':'✓ Angewendet','✓ Toegepast en opgeslagen':'✓ Angewendet und gespeichert','✗ Niet toegepast: {0}':'✗ Nicht angewendet: {0}','✗ geen herhaling gehoord na {0}× opnieuw sturen':'✗ keine Wiederholung gehört nach {0}× erneutem Senden','🔒 Vergrendeld: je kunt wisselen tussen de bekende {0}. Nieuwe toevoegen kan pas na unlock.':'🔒 Gesperrt: du kannst zwischen den bekannten {0} wechseln. Neue hinzufügen geht erst nach dem Entsperren.'};
function _d(k,...a){const s=(lang==='en'?DEN[k]:lang==='de'?DDE[k]:0)||k;return s.replace(/\{(\d)\}/g,(m,i)=>a[i])}
const LOCALE=()=>lang==='en'?'en-GB':lang==='de'?'de-DE':'nl-NL';
function langPick(){
 let p='auto';try{p=localStorage.getItem('dwst_lang')||'auto'}catch(e){}
 if(!LNG[p]){const n=String(navigator.language||'nl').slice(0,2).toLowerCase();p=LNG[n]?n:'en'}   // automatic: the language of the phone if we have it, otherwise English
 return p;
}
let lang=langPick();
function _t(k,...a){const s=(LNG[lang]&&LNG[lang][k])||LNG.nl[k]||k;return s.replace(/\{(\d)\}/g,(m,i)=>a[i])}
function applyLang(){
 document.documentElement.lang=lang;
 document.querySelectorAll('[data-i]').forEach(e=>{const s=_t(e.dataset.i),n=[...e.childNodes].find(x=>x.nodeType===3&&x.nodeValue.trim());if(n)n.nodeValue=s;else if(!e.children.length)e.textContent=s});
 document.querySelectorAll('[data-ih]').forEach(e=>{e.innerHTML=_t(e.dataset.ih)});
 document.querySelectorAll('[data-ip]').forEach(e=>{e.placeholder=_t(e.dataset.ip)});
 document.querySelectorAll('[data-ia]').forEach(e=>{e.setAttribute('aria-label',_t(e.dataset.ia))});
 document.querySelectorAll('[data-it]').forEach(e=>{e.title=_t(e.dataset.it)});
}
const _fx=window.fetch.bind(window);
let liOn=false;
/* login: a 401 from the node (login is on and this phone has no cookie yet) shows the password screen */
window.fetch=async function(){const r=await _fx.apply(null,arguments);if(r.status===401)lgnShow();return r};
function lgnShow(noKb){if(document.body.classList.contains('lgnon'))return;document.body.classList.add('lgnon');document.body.classList.remove('boot');if(!noKb)setTimeout(()=>{try{$('lgp').focus()}catch(e){}},50)}
let lkRun=null,lkEnd=false;   // the lock button: the request that signs this phone out, and the sign to stop trying
async function lgnGo(){
 const v=$('lgp').value.trim(),e=$('lge');e.textContent='';
 if(!v){e.textContent=_d('Vul het wachtwoord in.');return}
 const b=$('lgb'),busy=on=>{b.disabled=on;document.body.classList.toggle('boot',on)};   // the logo comes at once, so you see that your tap was heard
 if(b.disabled)return;
 $('lgp').blur();
 busy(true);
 lkEnd=true;await lkRun;   // signing out clears the key of this phone: that has to be over before a new one comes
 const c=new AbortController(),ct=setTimeout(()=>c.abort(),8000);   // no answer: back to the password instead of a logo that stays
 try{const r=await _fx('/api/login',{method:'POST',signal:c.signal,headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'pw='+encodeURIComponent(v)});
  if(r.ok){
   if(!stS){location.reload();return}   // locked from the start: nothing was loaded yet
   $('lgp').value='';$('lgp').eye(false);document.body.classList.remove('lgnon');busy(false);actT=Date.now();wake();return   // locked with the button: the page is still here, carry on where you were
  }
  e.textContent=r.status===403?_d('Onjuist wachtwoord.'):r.status===429?_d('Even wachten, dan opnieuw proberen.'):_d('Inloggen lukt niet.');
 }catch(x){e.textContent=_t('e.noconn')}finally{clearTimeout(ct)}
 busy(false);
}
const RM=()=>matchMedia('(prefers-reduced-motion:reduce)').matches,SM=()=>RM()?'auto':'smooth';   // Verminder beweging on the phone
function fold(e,open,done){   // a part folds open or shut; e must be visible, done runs afterwards (also when nothing moves)
 if(e.getAnimations)e.getAnimations().forEach(x=>x.cancel());   // tapped again halfway: the running one stops
 e.style.overflow='';
 if(RM()||!e.animate||!e.offsetHeight){if(done)done();return}
 const c=getComputedStyle(e),a={height:e.offsetHeight+'px',paddingTop:c.paddingTop,paddingBottom:c.paddingBottom,boxSizing:'border-box',opacity:1},z={height:'0px',paddingTop:'0px',paddingBottom:'0px',boxSizing:'border-box',opacity:0};
 e.style.overflow='hidden';
 e.animate(open?[z,a]:[a,z],{duration:open?260:170,easing:open?'ease-out':'ease-in',fill:open?'none':'forwards'}).onfinish=v=>{e.style.overflow='';if(done)done();v.target.cancel()};
}
function foldH(b,v,open){   // a group of a repeater: b its body, v the arrow
 v.classList.toggle('up',open);
 if(open){b.hidden=false;fold(b,true)}else fold(b,false,()=>{if(!v.classList.contains('up'))b.hidden=true});
}
/* the eye in a password field: always starts hidden, a tap shows what you typed (a saved password never leaves the node) */
const eyI=d=>'<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">'+d+'</svg>';
const EYE_ON=eyI('<path d="M10 12a2 2 0 1 0 4 0a2 2 0 0 0 -4 0"/><path d="M21 12c-2.4 4 -5.4 6 -9 6c-3.6 0 -6.6 -2 -9 -6c2.4 -4 5.4 -6 9 -6c3.6 0 6.6 2 9 6"/>');
const EYE_OFF=eyI('<path d="M10.585 10.587a2 2 0 0 0 2.829 2.828"/><path d="M16.681 16.673a8.717 8.717 0 0 1 -4.681 1.327c-3.6 0 -6.6 -2 -9 -6c1.272 -2.12 2.712 -3.678 4.32 -4.674m2.86 -1.146a9.055 9.055 0 0 1 1.82 -.18c3.6 0 6.6 2 9 6c-.666 1.11 -1.379 2.067 -2.138 2.87"/><path d="M3 3l18 18"/>');
function eye(i){
 const b=document.createElement('button');b.type='button';
 i.eye=on=>{i.type=on?'text':'password';b.className='eyb'+(on?' on':'');b.innerHTML=on?EYE_OFF:EYE_ON;b.setAttribute('aria-label',on?_d('Wachtwoord verbergen'):_d('Wachtwoord tonen'))};
 b.onmousedown=e=>e.preventDefault();   // the field keeps the focus: the keyboard stays open
 b.onclick=()=>i.eye(i.type==='password');
 i.setAttribute('autocapitalize','off');i.setAttribute('autocorrect','off');i.spellcheck=false;
 if(i.closest('.fl'))i.after(b);
 else{const w=document.createElement('span');w.className='eyw';i.before(w);w.append(i,b)}
 i.eye(false);return i;
}
eye($('lgp'));eye($('f_pass'));
$('lgb').onclick=lgnGo;
let lgrT=0;
$('lgr').onclick=async()=>{
 const b=$('lgr');
 if(!lgrT){b.textContent=_d('Zeker weten? Tik nogmaals');lgrT=setTimeout(()=>{lgrT=0;b.textContent=_d('Wachtwoord resetten')},4000);return}
 clearTimeout(lgrT);lgrT=0;
 try{const r=await _fx('/api/lreset',{method:'POST'});if(r.ok){location.reload();return}$('lge').textContent=_d('Resetten kan alleen kort nadat de stroom van de node eraf is geweest, en niet via het noodnetwerk.')}catch(e){$('lge').textContent=_t('e.noconn')}
 b.textContent=_d('Wachtwoord resetten');
};
$('lgp').onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();lgnGo()}};
async function lkOut(){   // tell the node; without an answer it is not locked yet, so say that and keep trying
 for(;;){
  const c=new AbortController(),t=setTimeout(()=>c.abort(),5000);
  try{const r=await _fx('/api/logout',{method:'POST',signal:c.signal});if(r.ok){$('lge').textContent='';_fx('/api/auth').then(x=>x.json()).then(a=>{$('lgr').hidden=!a.rs}).catch(()=>{});return}}catch(e){}finally{clearTimeout(t)}
  if(lkEnd)return;
  $('lge').textContent=_d('Geen verbinding. De node is nog niet vergrendeld, dit wordt opnieuw geprobeerd.');
  await new Promise(f=>setTimeout(f,3000));if(lkEnd)return;
 }
}
$('lkb').onclick=()=>{readFlush();$('lgp').value='';$('lgp').eye(false);$('lge').textContent='';lgnShow(true);lkEnd=false;lkRun=lkOut()};   // the screen closes at once, the node follows
(async()=>{try{const a=await (await _fx('/api/auth')).json();liOn=!!a.li;if(a.li&&!a.ok){lgnShow();$('lgr').hidden=!a.rs}if(typeof chips==='function')chips()}catch(e){}})();
const txt=$('txt'),ac=$('ac'),L=$('list');
let LIM=137;   // longest message in bytes: the node adds the sender name and ': ' to it
function chk(){const n=new TextEncoder().encode(txt.value).length;$('snd').classList.toggle('ht',txt.value.trim().length>0);txt.classList.toggle('w',n>=LIM-17&&n<LIM);txt.classList.toggle('f',n===LIM);txt.classList.toggle('o',n>LIM);$('go').disabled=n>LIM}
function grow(){chk();if(typeof rbSync==='function')rbSync();txt.style.height='auto';txt.style.height=Math.min(txt.scrollHeight,132)+'px';if(typeof stick!=='undefined'&&stick&&typeof bottom==='function')bottom()}
const MQ=matchMedia('(min-width:900px)'),wide=()=>MQ.matches;   // laptop: the channel list stays open on the left, the chat is on the right
let last=0,first=true,me='',stick=true,fast=0,ovMode='';
/* what this phone remembers is written at most once a minute, all in one go, and at once when you leave the page
   (screen off, other app, page closed): that spares its battery and flash. f gives the text to store; undefined = nothing to store any more. */
const lsQ=new Map();let lsT=0;
function lsSave(k,f){lsQ.set(k,f);if(!lsT)lsT=setTimeout(lsFlush,60000)}
function lsFlush(){clearTimeout(lsT);lsT=0;lsQ.forEach((f,k)=>{try{const v=f();if(v!==undefined)localStorage.setItem(k,v)}catch(e){}});lsQ.clear()}
/* nothing touched and no new message for 2 minutes: ask the node less often. A touch, a key, the mouse or a new message makes it quick again. */
let actT=Date.now();
const quiet=()=>Date.now()-actT>120000;
function act(){const q=quiet();actT=Date.now();if(q&&typeof wake==='function')wake()}
['pointerdown','pointermove','touchstart','keydown','wheel'].forEach(e=>addEventListener(e,act,{passive:true,capture:true}));
const els={};
let names=[];
try{names=JSON.parse(localStorage.getItem('dwst_names')||'[]')}catch(e){}
function noteName(n){
 if(!n||n===me||names[0]===n)return;
 names=names.filter(x=>x!==n);names.unshift(n);
 if(names.length>30)names.length=30;
 lsSave('dwst_names',()=>JSON.stringify(names));
}
function fmtFull(t){return t<1600000000?_d('onbekend (klok nog niet gesynchroniseerd)'):new Date(t*1000).toLocaleString(LOCALE())}
function statText(s,n,r,f){   // ✓ sent, ✓✓ a repeater passed it on; the text comes only when it took more than one go (sent again r times)
 const x=r>0?' '+_d('{0}× herhaald',r):'';
 if(s>=2)return '✓✓'+x;
 if(f)return _d('✗ geen herhaling gehoord na {0}× opnieuw sturen',r);
 return s==1?'✓'+x:_d('wacht op zender');
}
function statDm(el,s,r,f){
 el.className='ms'+(s>=2?' ok':f?' bad':'');el.onclick=null;
 const mt=el.parentNode;if(mt&&mt.classList&&mt.classList.contains('mt'))mt.classList.toggle('mtx',!!(f||r>0));   // a status with words (tries, failed) goes under the text, never beside it
 el.textContent='';
 if(s>=2){el.textContent='✓✓'+(r>0?' · '+_d('na {0}× opnieuw',r):'');el.title=_d('bezorgd');return}   // two ticks say it: delivered
 if(f){
  el.appendChild(document.createTextNode(_d('Mislukt ')));el.title=_d('niet bezorgd')+(r>0?' '+_d('na {0}× opnieuw',r):'');
  const b=document.createElement('button');b.type='button';b.className='rpt';b.textContent='↻';b.title=_d('Opnieuw sturen');b.setAttribute('aria-label',_d('Opnieuw sturen'));b.disabled=Date.now()<rsLock;
  b.onclick=e=>{e.stopPropagation();dmRetry(el,b)};el.appendChild(b);el.classList.add('tap');el.onclick=e=>{e.stopPropagation();dmRetry(el,b)};return;
 }
 const i=document.createElement('span');i.className='spin';i.textContent='↻';el.appendChild(i);
 el.appendChild(document.createTextNode(' ✓'+(r>0?' · '+_d('poging {0}',(r+1)+(r<4?'/4':'')):'')));el.title=_d('verstuurd');
}
let arOn=true,rsLock=0;   // arOn: the node repeats by itself (3 times); rsLock: moment until which the repeat button waits (2 s between two taps)
function arSet(v){if(arOn===v)return;arOn=v;if(isDm())return;for(const k in els){const e=els[k];if(e._a)stat(e,...e._a)}}   // the setting changed: bubbles that are already there change with it
function stat(el,s,n,r,f){   // a message that came in several times is one bubble: it shows the best status of them all
 el._a=[s,n,r,f];
 const h=el.head||el;
 if(el.head||el.dups){const a=[h,...(h.dups||[])].map(x=>x._a).filter(Boolean).sort((p,q)=>q[0]-p[0]||p[3]-q[3]||q[2]-p[2])[0];draw(h,...a);return}
 draw(el,s,n,r,f);
}
function draw(el,s,n,r,f){
 if(isDm()){statDm(el,s,r,f);return}
 el.className='ms'+(s>=2?' ok':f?' bad':'');el.onclick=null;
 el.textContent='';
 if(s<2&&(f||!arOn)&&el.dataset.i){   // not repeated by itself (any more): the arrow is a button, one tap sends the message once more
  const b=document.createElement('button');b.type='button';b.className='rpt';b.textContent='↻';b.title=_d('Opnieuw sturen');b.setAttribute('aria-label',_d('Opnieuw sturen'));
  b.disabled=Date.now()<rsLock;b.onclick=e=>{e.stopPropagation();resend(el,b)};el.appendChild(b);el.appendChild(document.createTextNode(' '));if(f){el.classList.add('tap');el.onclick=e=>{e.stopPropagation();resend(el,b)}}
 }else if(s<2&&!f){const i=document.createElement('span');i.className='spin';i.textContent='↻';el.appendChild(i);el.appendChild(document.createTextNode(' '))}
 el.appendChild(document.createTextNode(s==0&&!f?'':statText(s,n,r,f)));   // no 'wacht op zender' in the bubble: it flashed by for a moment (the spinner says enough; the details screen still shows it)
}
function rsFree(){setTimeout(()=>{rsLock=0;document.querySelectorAll('.rpt').forEach(x=>{x.disabled=false})},2000)}   // all of them: a new status after the tap draws a new button
async function resend(el,b){
 if(Date.now()<rsLock)return;
 rsLock=Date.now()+2000;b.disabled=true;rsFree();
 try{await fetch('/api/resend',{method:'POST',body:new URLSearchParams({id:el.dataset.i})})}catch(e){}
 fast=Date.now()+15000;poll();setTimeout(poll,400);setTimeout(poll,1200);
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
const histDirty=ch=>lsSave('dwst.h.'+ch,()=>hist[ch]&&JSON.stringify(hist[ch]));   // only what changed, not every channel each time
const own={};   // number of an own message -> its saved copy, so its ticks are saved too
function ownStat(o,m){if(o.s===m.s&&o.n===m.n&&o.r===m.r&&o.f===m.f)return false;o.s=m.s;o.n=m.n;o.r=m.r;o.f=m.f;return true}
function remember(m){
 if(!shownCh||m.k==2)return;
 const a=histGet(shownCh);
 let o=a.find(o=>o.t===m.t&&o.x===m.x),ch=!o;
 if(!o){o={t:m.t,k:m.k,h:m.h,x:m.x};a.push(o);while(a.length>120)a.shift()}
 if(m.k==1&&m.i){own[m.i]=o;if(ownStat(o,m))ch=true}
 if(ch)histDirty(shownCh);
}
function renderArch(){
 if(!shownCh)return;
 histGet(shownCh).forEach(o=>{archRows[o.t+'|'+o.x]=add({i:0,t:o.t,k:o.k,h:o.h,x:o.x,s:o.s,n:o.n,r:o.r,f:o.f,a:1})});
 bottom();   // the saved messages start at the bottom, so nothing jumps when the real ones arrive
}
function hmT(t){return t<1600000000?'':new Date(t*1000).toLocaleTimeString(LOCALE(),{hour:'2-digit',minute:'2-digit'})}
function dayLabel(t){
 const d=new Date(t*1000),n=new Date(),y=new Date(n),k=x=>x.getFullYear()*400+x.getMonth()*32+x.getDate();
 y.setDate(n.getDate()-1);
 return k(d)===k(n)?_d('Vandaag'):k(d)===k(y)?_d('Gisteren'):d.toLocaleDateString(LOCALE(),{weekday:'short',day:'numeric',month:'short'});
}
function dayChip(t){const c=document.createElement('div'),s=document.createElement('span');c.className='row dchip';s.textContent=dayLabel(t);c.appendChild(s);return c}
let dayNow=new Date().toDateString();
function days(){   // check the day labels: one above each day, none without messages, and 'Vandaag' becomes 'Gisteren' after midnight
 let p='',c=null;
 for(let r=L.firstElementChild,nx;r;r=nx){
  nx=r.nextElementSibling;
  if(r.classList.contains('dchip')){if(c)c.remove();c=r;continue}
  if(!r.dataset.t)continue;
  const t=+r.dataset.t,d=new Date(t*1000).toDateString();
  if(d===p){if(c)c.remove()}
  else if(!c)L.insertBefore(dayChip(t),r);
  else{const s=c.firstChild,x=dayLabel(t);if(s.textContent!==x)s.textContent=x}
  c=null;p=d;
 }
 if(c)c.remove();
 const q=L.lastElementChild;prevDay=p;   // the next message goes below this row
 prevRow=q&&q._key?q:null;prevWho=prevRow?q._key:null;if(prevRow)q.classList.remove('gn');
}
function hue(n){let h=0;for(const c of n)h=(h*31+c.codePointAt(0))%360;return h}
function initial(n){return (Array.from(String(n).replace(/^[#@\s]+/,''))[0]||'?').toUpperCase()}   // the letter in a round avatar
function avatar(n){const d=document.createElement('div');d.className='dmav';d.style.setProperty('--h',hue(n));d.textContent=initial(n);return d}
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
 if(m&&rbWho)rb.querySelector('span').innerHTML='<b>'+_d('Reactie op {0}',esc(rbWho))+'</b> · &lt;'+esc(m.q)+'&gt;';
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
  if(dk!==prevDay){prevDay=dk;prevWho=null;prevRow=null;L.appendChild(dayChip(m.t))}
 }
 const key=m.k+'|'+who;
 if(prevRow&&prevRow===L.lastElementChild&&prevRow._key===key&&prevRow._raw===txtp&&txtp.length>=6&&m.t>=1600000000&&Math.abs(m.t-prevRow._t)<=600)return dupAdd(prevRow,m,txtp);   // the same message again, right below: no second bubble
 const same=prevWho===key&&prevRow;
 if(same){prevRow.classList.add('gn');row.classList.add('gp')}   // same sender in a row: one block
 prevWho=key;prevRow=row;row._key=key;row._raw=txtp;row._t=m.t;
 if(!first&&!m.a)row.classList.add('in');
 const hops=m.h==255?_d('via pad'):m.h==0?(m.a&&isDm()?'':_d('direct')):m.h+' hop'+(m.h>1?'s':'');   // 255: came over a known route, the node cannot see how many repeaters; older saved private messages have 0 for that, so they say nothing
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
 const tm=document.createElement('span');tm.className='tm';tm.textContent=hmT(m.t)+(m.k==0&&hops?(m.t>=1600000000?' · ':'')+hops:'');meta.appendChild(tm);
 if(m.k==1&&m.i){const sp=document.createElement('span');sp.dataset.x=rawTxt;sp.dataset.i=m.i;stat(sp,m.s,m.n,m.r,m.f);meta.appendChild(sp);els[m.i]=sp;row._sp=sp}
 else if(m.k==1&&m.a&&(m.s||m.f)){   // saved on this phone: the last known ticks, without the button to send again (the node no longer has it)
  const sp=document.createElement('span'),dmv=isDm();sp.className='ms'+(m.s>=2?' ok':m.f?' bad':'');
  sp.textContent=!dmv?statText(m.s,m.n,m.r,m.f):m.s>=2?'✓✓'+(m.r>0?' · '+_d('na {0}× opnieuw',m.r):''):m.f?_d('Mislukt '):'✓';
  if(dmv&&(m.f||m.r>0))meta.classList.add('mtx');meta.appendChild(sp)}
 d.appendChild(meta);
 row.appendChild(d);L.appendChild(row);
 if(!m.a)remember(m);
 return row;
}
function dupAdd(row,m,txtp){   // the same text from the same sender within 10 minutes, directly below: count it, keep one bubble
 row._n=(row._n||1)+1;row._t=m.t;
 if(row.dataset.t)row.dataset.t=m.t;   // reading counts the newest of them
 let b=row.querySelector('.dupn');
 if(!b){b=document.createElement('span');b.className='dupn';const tm=row.querySelector('.tm');tm.parentNode.insertBefore(b,tm.nextSibling)}
 b.textContent=' · '+row._n+'×';b.title=_d('Dit bericht staat {0} keer onder elkaar',row._n);
 if(m.k==1&&m.i&&row._sp){const sp=document.createElement('span');sp.dataset.x=txtp;sp.dataset.i=m.i;sp.head=row._sp;(row._sp.dups=row._sp.dups||[]).push(sp);stat(sp,m.s,m.n,m.r,m.f);els[m.i]=sp}
 return row;
}
function bottom(){sb++;anim=false;L.scrollTop=L.scrollHeight}
/* a new message: the list glides up (about a quarter of a second) instead of jumping; a touch stops it.
   Runs on the phone only: no extra traffic, and nothing for the node to do. */
var sb=0,anim=false;
function glide(){
 const from=L.scrollTop,gap=L.scrollHeight-L.clientHeight-from;
 if(gap<2)return;
 if(gap>700||RM()){bottom();return}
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
let rm={},newRow=null,newN=0,needNew=true,rtq=false,newSeen=false;
try{rm=JSON.parse(localStorage.getItem('dwst_rm')||'{}')||{}}catch(e){rm={}}
function rmSave(){lsSave('dwst_rm',()=>JSON.stringify(rm))}
function readTick(force){   // the newest message that is fully in view counts as read (force: also when leaving, see readFlush)
 if(!shownCh||needNew||booting||(ddType&&!wide())||(!force&&document.hidden))return;   // a list that covers the chat: you did not see those messages, also not when you leave
 const lb=L.getBoundingClientRect().bottom;
 for(let r=L.lastElementChild;r;r=r.previousElementSibling){
  if(!r.dataset.t)continue;
  if(r.getBoundingClientRect().bottom<=lb+2){const t=+r.dataset.t;if(t>(rm[shownCh]||0)){rm[shownCh]=t;rmSave()}return}
 }
}
function readFlush(){readTick(true)}   // leaving the group or the page: note what you saw at once
document.addEventListener('visibilitychange',()=>{if(document.hidden){readFlush();lsFlush()}else{actT=Date.now();renewMark()}});
addEventListener('pagehide',()=>{readFlush();lsFlush()});
function nwUpdate(){
 const b=$('nw');
 if(!newRow||!newRow.isConnected){b.classList.remove('show');return}
 const nr=newRow.getBoundingClientRect(),lr=L.getBoundingClientRect();
 if(nr.bottom>=lr.top+4&&nr.top<=lr.bottom)newSeen=true;   // the line has been in view: the pill has done its job and stays away
 if(!newSeen&&nr.bottom<lr.top+4){
  b.textContent='↑ '+(newN===1?_d('1 nieuw bericht'):_d('{0} nieuwe berichten',newN));
  b.style.top=(document.querySelector('header').offsetHeight+14)+'px';b.classList.add('show');
 }else b.classList.remove('show');
}
function dnUp(){   // the arrow to the last message, with the number of messages below that you have not seen yet
 const d=L.scrollHeight-L.scrollTop-L.clientHeight,mk=shownCh?rm[shownCh]:0,b=$('dnb');let n=0;
 if(d>=80&&mk&&!needNew)for(let r=L.lastElementChild;r;r=r.previousElementSibling){if(!r.dataset.t)continue;if(+r.dataset.t<=mk)break;if(r.dataset.k==='0')n++}
 const t=n>99?'99+':String(n);if(n&&b.textContent!==t)b.textContent=t;
 b.hidden=!n;$('dn').classList.toggle('show',d>240||n>0);
}
let fdT=0;
function fdUp(){   // while you scroll back: the day of the messages at the top. It goes away a second after the last movement
 const f=$('fd'),c=L.getElementsByClassName('dchip'),y=L.getBoundingClientRect().top,off=()=>f.classList.remove('show');
 if(anim||stick||$('nw').classList.contains('show')){off();return}
 let cur=null;
 for(const x of c){const q=x.getBoundingClientRect();if(q.top<y+8)cur=x;else{if(q.top<y+44)cur=null;break}}   // a label of the list itself is right there: one is enough
 if(!cur){off();return}
 const t=cur.textContent;if(f.textContent!==t)f.textContent=t;
 f.style.top=(document.querySelector('header').offsetHeight+10)+'px';f.classList.add('show');
 clearTimeout(fdT);fdT=setTimeout(off,1000);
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
 newRow.appendChild(document.createElement('span')).textContent=_d('NIEUW');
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
 L.innerHTML='';$('fd').classList.remove('show');last=0;first=true;stick=true;prevWho=null;prevRow=null;prevDay='';
 for(const k in els)delete els[k];
 for(const k in archRows)delete archRows[k];
 gen++;
}
function showChannel(ch,cov){   // cov: the chat you leave was covered by the list
 if(shownCh===ch)return;
 const had=shownCh!==null;
 if(had&&!cov)readFlush();   // the last message you saw counts for the channel you leave, not for the one you open
 shownCh=ch;
 if(had)resetView();
 renderArch();
 if(had)poll();
}
function nodeNew(){   // the node restarted: it forgot the names to listen for, and its message numbers start over. Draw the chat again from this phone, then ask for everything
 sendWatch();for(const k in own)delete own[k];
 readFlush();resetView();renderArch();poll();
}
function dmWho(m){   // the node leaves the name out of a private message (": text"): put it in front again
 if(isDm()&&m.k!=2&&m.x.startsWith(': '))m.x=((m.k==1?me:(dmFind(dmView)||{}).n)||'?').replace(/:/g,'')+m.x;
 return m;
}
let polling=false;
async function poll(){
 if(polling)return;   // never two requests for the same messages at once
 polling=true;
 const want=shownCh,g=gen;
 try{
  const j=await (await fetch('/api/messages?after='+last+'&ch='+encodeURIComponent(want||''))).json();
  if(want!==shownCh||g!==gen){polling=false;poll();return}   // switched channel (or started again) while waiting: drop this answer and ask again at once
  j.msgs.forEach(dmWho);
  const dn=new Date().toDateString();let mv=dn!==dayNow;dayNow=dn;
  j.msgs.forEach(m=>{const k=m.t+'|'+m.x,r=archRows[k];if(r){r.remove();delete archRows[k];mv=true}});   // this phone's copy makes room for the message of the node
  if(mv)days();
  j.msgs.forEach(add);last=j.last;
  if(!first&&!isDm()&&!ntAway()&&ntOn()&&!ntMuted(want)&&j.msgs.some(m=>m.k==0&&m.x.indexOf('@['+me+']')>=0))ntBeep();   // a mention of you always gives the tone, also while you are looking at this group
  (j.upd||[]).forEach(u=>{const e=els[u.i];if(e)stat(e,u.s,u.n,u.r,u.f);const o=own[u.i];if(o&&ownStat(o,u))histDirty(want)});
  if(j.msgs.length&&!first)act();
  if(stick&&(j.upd||[]).length&&!anim)bottom();   // a status line can make the last bubble taller: keep it in view
  prune();
  if(j.msgs.length&&(wide()||!ddType))refreshSeen();   // what you can see counts as read, right away
  if(needNew&&!j.more){needNew=false;markNew()}   // all messages are in: where did you stop reading?
  if(first){bottom();nwUpdate()}
  else if(stick){if(j.msgs.length>6)bottom();else if(j.msgs.length)glide()}
  if(j.msgs.length)dnUp();
  first=false;if(ddW&&!needNew)ddGo();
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
 $('vu').title=_d('Drukte laatste minuut: {0}% (airtime van al het ontvangen verkeer, alle groepen)',(ld/10).toFixed(1));
}
function dur(sec){
 const d=Math.floor(sec/86400),h=Math.floor(sec%86400/3600),m=Math.floor(sec%3600/60);
 return (d?d+'d ':'')+(d||h?h+_t('u.h')+' ':'')+m+'m';
}
/* version, build time, uptime and memory use: bottom of the settings */
// write a piece of the page only when it really changed: drawing the same thing again every few seconds costs battery
function setH(el,h,key){key=key||h;if(el._h===key)return false;el._h=key;el.innerHTML=h;return true}
/* the arrow behind the version: a small menu with the documents. They are on GitHub: only a tap opens them, the page itself loads nothing from there */
$('helpa').onclick=()=>{
 const nl=lang==='nl',G='https://github.com/JvM-nl/MC7580',D=G+'/blob/main/',ic=$('helpa').querySelector('svg').outerHTML,o=document.createElement('div');o.className='rpop';
 o.innerHTML='<div class="rpb hlb" role="dialog" aria-modal="true"><b>'+_d('Hulp en documenten')+'</b>'+[
  [D+(nl?'PROBLEMEN.md':'PROBLEMS.en.md'),_d('Problemen oplossen'),_d('Wat je kunt doen als iets niet werkt')],
  [D+(nl?'TECHNISCH.md':'TECHNISCH.en.md'),_d('Technische uitleg'),_d('Hoe alles werkt, tot in detail')],
  [D+(nl?'CODE.md':'CODE.en.md'),_d('De code'),_d('Wat elk onderdeel doet en waarom')],
  [G,'GitHub',_d('Het project en nieuwe versies')]
 ].map(r=>'<a href="'+r[0]+'" target="_blank" rel="noopener noreferrer"><span>'+r[1]+'<small>'+r[2]+'</small></span>'+ic+'</a>').join('')+'</div>';
 const esc1=e=>{if(e.key==='Escape'){e.stopPropagation();close()}},close=()=>{o.remove();removeEventListener('keydown',esc1,true);$('helpa').focus({preventScroll:true})};
 addEventListener('keydown',esc1,true);
 o.onclick=e=>{if(e.target===o||e.target.closest('a'))setTimeout(close,0)};   // next to it, or after a choice
 document.body.appendChild(o);const f=o.querySelector('.hlb');f.tabIndex=-1;f.style.outline='none';f.focus({preventScroll:true});
};
function sysInfo(s){
 const b=s.gb?new Date(s.gb*1000):null,z=n=>String(n).padStart(2,'0');
 const bt=b?(lang==='en'?b.getFullYear()+'-'+z(b.getMonth()+1)+'-'+z(b.getDate()):lang==='de'?z(b.getDate())+'.'+z(b.getMonth()+1)+'.'+b.getFullYear():z(b.getDate())+'-'+z(b.getMonth()+1)+'-'+b.getFullYear())+' '+z(b.getHours())+':'+z(b.getMinutes()):_t('s.unknown');
 const used=s.ht?Math.round((s.ht-s.hf)*100/s.ht):0,peak=s.ht&&s.hm?Math.round((s.ht-s.hm)*100/s.ht):0;   // peak: the node keeps the lowest free memory since the start, so opening the page does not hide it
 const dc=x=>String(x).replace('.',_t('dec'));
 $('helpa').setAttribute('aria-label',_d('Hulp en documenten'));
 $('bver').textContent=s.gv?_t('s.version')+' '+String(s.gv).replace(/^MC7580 v/,'')+(s.hw?' · '+s.hw:'')+(s.hwt===0?' · '+_t('s.untestedboard'):''):'';
 setH($('sys'),_t('s.commit')+' <b>'+esc(s.gc||_t('s.unknown'))+'</b> · '+_t('s.built')+' '+bt+'<br>'+_t('s.uptime')+' '+dur(s.up)+(s.bv>2500?' · '+_t('s.batt')+' '+dc((s.bv/1000).toFixed(2))+' V'+(s.bv<3500?' · '+_t('s.low'):''):'')+'<br>'+_t('s.ram')+' '+used+'%'+(peak?' ('+_t('s.peak')+' '+Math.max(peak,used)+'%)':'')+'<br>'+_t('s.flash',Math.round(s.fw/10),dc((s.fs/10).toFixed(1)),s.fsk)+'<br>CPU '+Math.round(s.c1/10)+'% (1 min) · '+Math.round(s.c5/10)+'% (5 min) · '+Math.round(s.c15/10)+'% (15 min)'+(s.tc>0?'<br>CPU '+Math.round(s.tc/10)+' °C':'')+'<br>'+_t('s.ip')+' '+esc(s.ip||'')+(s.lk?'<br>'+_t('s.locked'):''));
}
let tsAt=0;
function timeSync(s){   // no internet time: the phone sets the node clock (not waiting for the first message), and the line shows the phone's time
 if(s.ntp||!(s.t>=0))return;
 const now=Math.floor(Date.now()/1000);
 if(Math.abs(s.t-now)<=3||Date.now()-tsAt<60000)return;
 tsAt=Date.now();
 fetch('/api/time',{method:'POST',body:new URLSearchParams({t:now})}).catch(()=>{});
}
function stline(s){
 let h='';
 h+=s.ap?'<span class="stw">'+_d('eigen netwerk')+' MC7580-Setup</span><span>':'<span class="stw" title="wifi '+s.wr+' dBm">'+wifiIcon(s.wr)+esc(s.ssid)+'</span><span>';
 const d=new Date((s.ntp?s.t:Math.floor(Date.now()/1000))*1000),hm=String(d.getHours()).padStart(2,'0')+':'+String(d.getMinutes()).padStart(2,'0');   // without NTP: the phone's time (it is what the node gets)
 h+='&nbsp;· '+((s.ntp?s.t>1700000000:true)?hm:'--:--')+(s.ntp?' <span class="ok" title="'+_d('tijd via NTP')+'">✓</span>':' <span style="color:var(--red);font-weight:700" title="'+_d('tijd van je browser, nog niet via NTP')+'">✗</span>');
 h+=' · '+s.freq+(!s.ap&&(s.ssid||'').length>12?'':' MHz')+' SF'+s.sf+' BW'+s.bw+' CR'+s.cr;
 if(s.lr!==undefined){const r=s.lr,n=r>-90?4:r>-105?3:r>-115?2:1;
  h+=' · <span class="lrx'+(s.la>300?' dim':'')+'" title="'+_d('laatste LoRa-pakket {0} s geleden, SNR {1} dB',s.la,s.ls)+'">'+bars(n)+r+'</span>';
 }else h+=' · <span class="dim">'+bars(0).replace(SIGC[0],'#8e8e93')+_d('geen ontvangst')+'</span>';
 h+='</span>';
 if(!setH($('st'),h,lang+h.replace(/ title="[^"]*"/g,''))){const t=$('st').querySelector('.lrx');if(t)t.title=_d('laatste LoRa-pakket {0} s geleden, SNR {1} dB',s.la,s.ls)}   // the tooltip counts seconds: no reason to draw the line again
 vu(s.ld||0);
 if(ovMode==='cfg')sysInfo(s);   // only while the settings are open; openOv draws it first
}
/* wf: why the node is on its own (setup or emergency) network. 0 = nothing wrong, 1 = network not seen, 2 = refused (password), 3 = other */
function wifiMsg(s){
 const w=s.wf|0,n=esc(s.ssid||''),list=!!(s.nets&&s.nets.length),b=$('banner'),m=$('wfm');
 $('r_net').hidden=!list;$('t_ssid').textContent=_t(list?'s.ssid':'s.net');   // nothing scanned: no empty list, just the name
 b.textContent=w?_d('Geen verbinding met {0}. Kijk bij Instellingen → Wifi.',s.ssid):_t('m.banner');
 b.style.display=w||(s.ap&&!s.ssid)?'block':'none';
 m.hidden=!w;
 if(w)setH(m,eyI('<path d="M12 9v4"/><path d="M10.363 3.591l-8.106 13.534a1.914 1.914 0 0 0 1.636 2.871h16.214a1.914 1.914 0 0 0 1.636 -2.87l-8.106 -13.536a1.914 1.914 0 0 0 -3.274 0z"/><path d="M12 16h.01"/>')+'<span><b>'+(w===1?_d('Netwerk ‘{0}’ niet gevonden',n):_d('Verbinden met ‘{0}’ is niet gelukt',n))+'</b><small>'
  +(w===1?_d('Controleer de naam, of zet de node dichter bij je router. De node kan alleen 2,4 GHz.'):w===2?_d('Waarschijnlijk klopt het wachtwoord niet. Typ het opnieuw, met het oogje kun je meelezen.'):_d('Controleer het wachtwoord en kijk of je router werkt.'))+'</small></span>');
}
let bootAt=0,stS=null;   // stS: the last answer of the node (what the settings are compared with when you save)
/* new firmware on the node while this page was still open (a phone keeps an app on the home screen alive for days): load the page again.
   Compared with the first answer after loading, so it can never go round in circles. Not while you are busy: then it waits. */
let fwAt='';
const busyNow=()=>document.hidden||sending||txt.value.trim()!==''||$('ov').style.display==='flex'||$('con').style.display==='flex'||/^(INPUT|TEXTAREA|SELECT)$/.test((document.activeElement||{}).tagName||'');
function fwCheck(s){
 const v=(s.gv||'')+'|'+(s.gc||'')+'|'+(s.gb||'');
 if(!fwAt)fwAt=v;else if(v!==fwAt&&!busyNow())location.reload();
}
async function state(){
 try{
  const t0=Date.now(),s=await (await fetch('/api/state')).json(),t1=Date.now();
  fwCheck(s);
  me=s.name;
  stline(s);timeSync(s);
  lkOn=!!s.lk;
  privCh=new Set(s.pk||[]);
  const hold=swHold&&Date.now()<swHold.until&&s.channel!==swHold.n;   // we already show the new channel; the node is still switching
  if(swHold&&s.channel===swHold.n)swHold=null;
  cur.gs=s.gs||{};cur.ds=s.dscope||'';if(!hold){cur.rg=s.scope;cur.ch=s.channel}chips();
  if(!hold&&!dmView)showChannel(s.channel);
  if(favsLoaded&&!hold){addWatch('ch',s.channel);if(s.scope)addWatch('rg',s.scope)}
  if(favsLoaded&&s.dscope)addWatch('rg',s.dscope);
  const bt=t1/1000-s.up;   // when the node started. Later than before = it restarted, also when that was hours ago and this page slept
  if(t1-t0<10000){if(bootAt&&bt>bootAt+60)nodeNew();bootAt=bt}   // a slow answer (the phone froze this page in between) says nothing
  stS=s;arSet(!!s.ar);
  if(ddType||Date.now()-seenT>30000)refreshSeen();
  if(ovMode!=='cfg'&&ovMode!=='adv'&&ovMode!=='idn'){   // not while you are editing the settings (or looking at the adverts that came from them)
   $('f_ar').checked=s.ar;
   $('f_ph').value=s.ph||2;if(s.os!=null)$('f_os').value=s.os;
   if(s.tx!=null){$('f_tx').value=s.tx;$('f_cad').checked=!!s.cad;$('r_fe').hidden=s.fe==null;if(s.fe!=null)$('f_fe').checked=!!s.fe;$('f_xs').checked=!!s.xs;lkS={lo:!!s.lo,lk:!!s.lk,li:!!s.li};if(liOn!==!!s.li){liOn=!!s.li;chips()}if($('lip').hidden)$('f_li').checked=!!s.li;lkDraw()}
   $('f_name').value=s.name;pnmSet();$('f_scope').value=s.dscope||'';
   $('f_freq').value=s.freq;$('f_bw').value=s.bw;$('f_sf').value=s.sf;$('f_cr').value=s.cr;$('f_ssid').value=s.ssid;$('f_host').value=s.host||'';
   setH($('f_net'),'<option value="">'+_t('s.pick')+'</option>'+[...new Set(s.nets)].map(n=>'<option value="'+esc(n)+'">'+esc(n)+'</option>').join(''));$('f_net').value='';
  }
  $('pidt').textContent=_t('s.nodeid',s.id);
  nameBytes=new TextEncoder().encode(s.name).length;setLim();
  wifiMsg(s);
 }catch(e){}
}

/* full-screen sheet with a close cross; the phone's back gesture closes it too */
/* As an app on the iPhone home screen there is no history at all: every step kept there gives iOS something to swipe to (settings that come sliding in from the side).
   Elsewhere a step is kept, so the back button (Android, laptop) closes the settings. */
const HIS=navigator.standalone!==true,goTo=u=>HIS?location.href=u:location.replace(u);
let ovOpen=false,ovHome=null,ovNode=null,ovBack='';   // ovBack: the list that was open when you went to the settings
document.querySelector('.prof').onclick=()=>openIdentity();   // the whole card opens the identity screen: name, node id and keys
let ovBye=null,ovTm=0;
function ovEnd(){   // the screen is out of sight: now tidy up what was in it
 clearTimeout(ovTm);if(!ovBye)return;const b=ovBye;ovBye=null;
 $('ov').classList.remove('out');$('ov').style.removeProperty('--ox');$('ov').style.removeProperty('--oy');
 if(b.c)csFold();
 if(b.h&&b.n)b.h.appendChild(b.n);
 rpX();
}
function slide(e,d){   // one step deeper (d 1: in from the right) or back (-1)
 if(!RM()&&e.animate)e.animate([{transform:'translateX('+d*30+'px)',opacity:.2},{transform:'none',opacity:1}],{duration:240,easing:'cubic-bezier(.2,.9,.25,1)'});
}
function openOv(title,node,mode,home,dir){
 ovEnd();const was=$('ov').style.display==='flex';
 if(mode!=='ngrp'&&mode!=='dmnew'&&mode!=='cfg'&&mode!=='adv'&&mode!=='idn')closeDD();   // new group / new message / settings: the list stays open underneath, the cross goes straight back to it (no flash)
 $('ov').classList.toggle('cfgs',mode!=='');   // the identity screen looks like the settings
 if(ovHome&&ovNode&&ovNode!==node)ovHome.appendChild(ovNode);   // another sheet was open (settings): put it back first
 $('ovt').textContent=title;
 const c=$('ovc');c.innerHTML='';c.appendChild(node);
 if(mode==='cfg'&&stS&&stS.up!==undefined)sysInfo(stS);
 ovMode=mode||'';ovHome=home||null;ovNode=home?node:null;rpX();
 const hs=c.querySelectorAll('.cfh');hs.forEach(h=>h.style.display='none');$('ovi').hidden=!hs.length;$('ovi').classList.remove('on');
 $('ov').style.display='flex';if(was)slide(c,dir||1);
 if(!ovOpen){if(HIS)history.pushState({ov:1},'');ovOpen=true}
}
function csFold(){$('f_pass').eye(false);   // settings closed: every group folds shut again, the password panels are emptied
 csO={};try{localStorage.removeItem('dwst_cs')}catch(e){}
 document.querySelectorAll('#cfg .cs').forEach(c=>{c.classList.remove('o');const b=c.querySelector('.csh');if(b)b.setAttribute('aria-expanded','false')});
 ['lip','lkp'].forEach(i=>{const e=$(i);if(e){e.hidden=true;e.textContent=''}});
 if($('f_li'))$('f_li').checked=!!lkS.li;
}
function hideOv(now){   // now: no movement (the phone moved the page itself, or a window takes its place)
 ovEnd();const vis=$('ov').style.display==='flex',cfg=ovMode==='cfg';
 if(cfg){applyTheme(thSaved());$('f_dark').checked=thSaved()==='dark';pushInit=false;setTimeout(()=>{state();loadPush()},0)}   // closed without saving: everything goes back to what the node has
 $('ov').style.display='none';
 ovBye={h:ovHome,n:ovNode,c:cfg};ovHome=ovNode=null;ovMode='';ovOpen=false;
 if(vis&&!RM()&&!(now===true)){$('ov').classList.add('out');ovTm=setTimeout(ovEnd,170)}else ovEnd();
 const b=ovBack;ovBack='';if(b&&!wide()&&!ddType)setTimeout(()=>{if(!ddType&&!ovOpen)openDD(b)},60);   // settings (or the menus behind it) close: back to where you came from
}
$('ovi').onclick=()=>{const hs=$('ovc').querySelectorAll('.cfh'),show=hs.length&&!$('ovi').classList.contains('on');hs.forEach(h=>h.style.display=show?'':'none');$('ovi').classList.toggle('on',!!show)};
const cfgBack=()=>openOv(_t('s.title'),$('cfg'),'cfg',$('cfgbox'),-1);   // the identity screen came from the settings: the cross goes back there
$('ovx').onclick=()=>{
  if(ovMode==='idn'){cfgBack();return}
  if(ovMode==='cfg'&&rpCur&&!$('rp').hidden){if(rpSub){rpDet(rpCur,0);$('ovc').scrollTop=0;return}rpList();$('ovc').scrollTop=0;return}   // inside a repeater: the cross goes back to the list
  closeOv()};
addEventListener('popstate',e=>{if(ovMode==='idn'){history.pushState({ov:1},'');cfgBack();return}hideOv(e.hasUAVisualTransition===true)});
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
(()=>{const w=$('con'),g=document.createElement('div');g.id='conrz';g.title=_d('Formaat aanpassen');w.appendChild(g);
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


$('cog').onclick=()=>{advCount();rpApply();if(!ovOpen)ovBack=ddType||'';openOv(_t('s.title'),$('cfg'),'cfg',$('cfgbox'))};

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
  csAll.forEach(x=>{
   const on=x===c&&o,b=x.querySelector('.csb');
   if(x.classList.contains('o')&&!on){b.style.display='block';fold(b,false,()=>{b.style.display=''})}
   csSh(x,on);csO[x.dataset.k]=on?1:0});
  try{localStorage.setItem('dwst_cs',JSON.stringify(csO))}catch(e){}
  if(o){c.querySelector('.csb').style.display='';fold(c.querySelector('.csb'),true,()=>c.scrollIntoView({block:'nearest',behavior:SM()}))}
 };
});
document.querySelectorAll('#cfg .xbt [data-t]').forEach(b=>b.onclick=()=>conOpen(b.dataset.t));
$('x_up').onclick=()=>goTo('/update');
const xmsg=(t,er,sec)=>{const p=$(sec?'xHs':'xHr');p.textContent=t;p.style.color=er?'var(--red)':''},xmsgS=(t,er)=>xmsg(t,er,1);
async function xcmd(c){try{const r=await fetch('/api/cmd',{method:'POST',body:new URLSearchParams({c})});return (await r.text()).trim()}catch(e){return _t('e.noconn2')}}
$('f_tx').onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();e.target.blur()}};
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
 const inp=ph=>{const i=document.createElement('input');i.type='password';i.placeholder=ph;i.autocomplete='off';i.maxLength=32;i.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();i.blur()}};p.appendChild(i);return eye(i)};
 const btn=(t,fn,cls)=>{const b=document.createElement('button');b.type='button';b.className='xb'+(cls?' '+cls:'');b.textContent=t;b.onclick=fn;p.appendChild(b);return b};
 const txt=t=>{const d=document.createElement('div');d.className='xlt';d.textContent=t;p.appendChild(d)};
 const pwOk=v=>v.length>=3&&v.length<=32&&!/^(on|off|pw)$/i.test(v);
 const go=async(c)=>{const t=await xcmd(c);xmsgS(t,/onjuist|eerst|wachten|kies|moet|al /.test(t));await lkGet()};
 if(!lkS.lo){
  txt(_t('s.l1'));
  const i=inp(_t('s.l2'));
  btn(_t('s.l3'),()=>{if(!pwOk(i.value.trim()))return xmsgS(_t('s.l4'),1);lkOpen=false;go('settings.lock on '+i.value.trim())})
 }else if(lkS.lk){
  txt(_t('s.l5'));
  const i=inp(_t('s.l6'));btn(_t('s.l7'),()=>{if(i.value.trim())go('unlock '+i.value.trim())})
 }else{
  txt(_t('s.l8'));
  btn(_t('s.l9'),()=>go('settings.lock on'));
  const i=inp(_t('s.l10'));btn(_t('s.l11'),()=>{if(!pwOk(i.value.trim()))return xmsgS(_t('s.l4'),1);go('settings.lock pw '+i.value.trim())})
 }
}
$('f_lk').onchange=async()=>{
 const sw=$('f_lk');
 if(sw.checked){lkOpen=true;lkDraw();return}
 if(!lkS.lo){lkOpen=false;lkDraw();return}
 if(lkS.lk){sw.checked=true;xmsgS(_t('s.l12'),1);return}
 const t=await xcmd('settings.lock off');xmsgS(t,/onjuist|eerst|wachten|kies|moet|al /.test(t));await lkGet()
};
async function lkGet(){try{const s=await (await fetch('/api/state')).json();lkS={lo:!!s.lo,lk:!!s.lk,li:!!s.li};if(liOn!==!!s.li){liOn=!!s.li;chips()}}catch(e){}lkDraw()}
function liPanel(){
 const p=$('lip');p.textContent='';
 const t=document.createElement('div');t.className='xlt';t.textContent=_t('s.l13');p.appendChild(t);
 const inp=ph=>{const i=document.createElement('input');i.type='password';i.placeholder=ph;i.autocomplete='new-password';i.maxLength=32;p.appendChild(i);return eye(i)};
 const a=inp(_t('s.l2')),b=inp(_t('s.l14'));
 let busy=false;
 const go=async()=>{
  if(busy)return;
  const v=a.value.trim(),w=b.value.trim();
  if(v.length<3||v.length>32)return xmsgS(_t('s.l15'),1);
  if(v!==w)return xmsgS(_t('s.l16'),1);
  busy=true;
  try{const r=await fetch('/api/loginset',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'on=1&pw='+encodeURIComponent(v)+'&pw2='+encodeURIComponent(w)});xmsgS(await r.text(),!r.ok);if(r.ok){p.hidden=true;p.textContent='';await lkGet()}}catch(e){xmsgS(_t('e.noconn'),1)}
  busy=false;
 };
 const bt=document.createElement('button');bt.type='button';bt.className='xb';bt.textContent=_t('s.l17');bt.onclick=go;p.appendChild(bt);
 a.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();b.focus()}};
 b.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();b.blur()}};
 p.hidden=false;p.scrollIntoView({block:'nearest',behavior:SM()});   // no focus() here: on the iPhone the keyboard popping up by itself makes the page jump
}
$('f_li').onchange=async()=>{
 if($('f_li').checked){liPanel();return}
 $('lip').hidden=true;$('lip').textContent='';
 if(lkS.li){try{const r=await fetch('/api/loginset',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'on=0'});xmsgS(await r.text(),!r.ok)}catch(e){xmsgS(_t('e.noconn'),1)}await lkGet()}
};
lkDraw();
/* donkere modus: alleen in deze browser bewaard */
$("f_dark").checked=document.documentElement.dataset.theme==="dark";
const thSaved=()=>{let t;try{t=localStorage.getItem("dwst_theme")}catch(e){}return t==="dark"||t==="light"?t:(matchMedia("(prefers-color-scheme: dark)").matches?"dark":"light")};
$("f_dark").onchange=()=>applyTheme($("f_dark").checked?"dark":"light");   // you see it at once; it is kept (and the status bar follows) when you save
$('f_net').onchange=e=>{if(e.target.value)$('f_ssid').value=e.target.value};


/* console: tap the info block 4 times -> live log (top half) and a command line (below) */
let conOn=false,logPos=0,logTm=0,logPause=false;
/* the log keeps all lines; the filter box only decides which lines are shown (nothing is lost when you filter) */
let logRaw='',logAll='';   // logAll: also what was wiped from the screen, for the Kopieer button
function logShow(){
 const el=$('log'),near=el.scrollHeight-el.scrollTop-el.clientHeight<40,f=$('lgf').value.trim().toLowerCase();
 el.textContent=f?logRaw.split('\n').filter(l=>l.toLowerCase().includes(f)).join('\n'):logRaw;
 if(near)el.scrollTop=el.scrollHeight;
}
function logAdd(t){logAll=(logAll+t).slice(-12000);logRaw+=t;if(logRaw.length>20000)logRaw=logRaw.slice(-20000);logShow()}
$('lgf').oninput=logShow;
/* the log with what you need to make sense of it, in one tap: version, board, radio, wifi signal and the log. Left out on purpose: the wifi name, your own name, group names and the names in adverts (this ends up in a public issue) */
function helpText(){
 const s=stS||{},L=[],hide=t=>t.replace(/^(\[\d+s\] advert van ).*(: (?:persoon|repeater|room|overig), \d+ hops?)$/gm,'$1…$2').replace(/^(\[\d+s\] klaar, groep ).*(, regio .*)$/gm,'$1…$2').replace(/^\s*(?!\[\d+s\])[^\n]*\n/,'');   // the last: a first line that was cut off halfway
 L.push('MC7580',_d('Versie')+': '+String(s.gv||'?').replace(/^MC7580 v?/,'')+' '+(s.gc||'')+' · '+(s.hw||'?'));
 if(s.up!==undefined){
  L.push(_d('Aan sinds')+': '+dur(s.up)+' · '+_d('klok')+': '+(s.ntp?_d('gelijk'):_d('niet via NTP'))+' · wifi: '+(s.ap?_d('eigen netwerk'):s.wr+' dBm'));
  L.push('Radio: '+s.freq+' MHz SF'+s.sf+' BW'+s.bw+' CR'+s.cr+' · '+s.tx+' dBm');
  L.push(_d('Geheugen')+': '+Math.round(s.hf/1024)+' kB '+_d('vrij')+' ('+_d('laagst')+' '+Math.round(s.hm/1024)+' kB) · CPU '+Math.round(s.c1/10)+'%');
 }
 L.push('Browser: '+navigator.userAgent,'','```',hide(logAll).trim(),'```');
 return L.join('\n');
}
$('lgc').onclick=async()=>{
 const b=$('lgc'),ok=await copyTxt(helpText());
 b.textContent=ok?_d('Gekopieerd ✓'):_d('Mislukt');clearTimeout(b._t);b._t=setTimeout(lgcT,2500);
};
const lgcT=()=>{$('lgc').textContent=_d('Kopieer')};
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
   if(conTab==='rx'){await rxPoll();await rawPoll()}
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
 const h=document.createElement('div');h.className='sts';h.textContent=title(total);el.appendChild(h);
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
 const j=await r.json(),el=$('stl'),keep=el.scrollTop;j.h=stMerge(j.h);j.h.forEach(repFill);
 const nm=x=>x.n?x.n+(x.a?' '+_d(' (of andere)'):''):_d('Onbekend ({0})',x.h);
 let E=0,R=j.d;j.h.forEach(x=>{E+=x.e;R+=x.r});
 el.innerHTML='';
 stSec(el,n=>n?_d('{0} keer herhaald door',n):_d('Herhaald door'),E,j.h.filter(x=>x.e).map(x=>({name:nm(x),n:x.e})),'#534AB7',_d('Nog geen herhalingen gehoord. Stuur een bericht.'));
 const rows=j.h.filter(x=>x.r).map(x=>({name:nm(x),n:x.r,sub:'SNR '+(x.s/4).toFixed(1).replace(/\.0$/,'').replace('.',_t('dec'))}));
 if(j.d)rows.push({name:_d('Direct (geen repeater)'),n:j.d,col:'#878787'});
 stSec(el,n=>n?(n==1?_d('{0} bericht gehoord via',n):_d('{0} berichten gehoord via',n)):_d('Gehoord via'),R,rows,'#0F6E56',_d('Nog niets gehoord.'));
 const n=document.createElement('div');n.className='stn';n.hidden=!conQ;n.textContent=_d('Geteld sinds de laatste herstart. Een naam staat er alleen als je het advert van die repeater hoorde.');el.appendChild(n);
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
 const tm=p.t?new Date(p.t*1000).toLocaleTimeString(LOCALE()):'';
 const s=p.s/4,n=s>=8?4:s>=4?3:s>=0?2:s>=-5?1:0;
 const row=(l,v)=>'<div class="rxr"><span>'+l+'</span><span>'+v+'</span></div>';
 let d=row('Route',RXR[p.r]||p.r)+row('Hash',p.h.toUpperCase())+row(_d('Pad'),cnt+(cnt==1?' hop':' hops')+(cnt?': '+hops.map(h=>'<span class="rh">'+h+'</span>').join(''):''))+row(_d('Hash-grootte'),hs+(hs>1?' bytes':' byte')+' '+_d('per hop'));
 if(p.r==0||p.r==3)d+=row(_d('Transportcodes'),hx(p.c[0]>>8)+hx(p.c[0]&255)+' , '+hx(p.c[1]>>8)+hx(p.c[1]&255));
 if(p.y==5||p.y==6)d+=row(_d('Groepshash'),hx(p.a));
 if(p.y==0||p.y==1||p.y==2||p.y==8)d+=row(_d('Van → naar'),hx(p.b)+' → '+hx(p.a));
 const c=document.createElement('div');c.className='rxc';
 c.innerHTML='<div class="rxb'+(p.r==0||p.r==3?' t':'')+'">'+(p.r==0||p.r==3?'T':p.r==1?'F':'D')+'</div><div class="rxt"><div class="rxh"><span><b>'+(RXY[p.y]||('TYPE_'+p.y))+'</b><i>'+(RXR[p.r]||p.r)+'</i></span><span class="rxs">'+bars(n)+(s%0.5===0?s.toFixed(1):s.toFixed(2)).replace('.',_t('dec'))+' dB</span></div><div class="rxm">'+tm+' · '+p.n+' bytes · '+cnt+(cnt==1?' hop':' hops')+'</div><div class="rxx">'+d+'</div></div>';
 c.onclick=()=>{
  if(String(getSelection())||rxAll)return;
  const x=c.querySelector('.rxx');c._o=!c._o;
  if(c._o){c.classList.add('o');fold(x,true,()=>c.scrollIntoView({block:'nearest',behavior:SM()}))}else fold(x,false,()=>{if(!c._o)c.classList.remove('o')})};   // selecting a hash to copy it does not fold the card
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
/* RX log as JSON (the same list as the MeshCore app saves: timestamp in ms, snr in dB, the raw packet as hex).
   The node keeps the raw packets only while 'Ruw bewaren' is on; this page collects them while the screen is open (up to 500). */
let conQ=false;   // open: the explanation of Stats, or the options of the RX-log (with their explanation)
function conQs(){$('conq').classList.toggle('on',conQ);$('con').classList.toggle('opt',conQ);$('cono').classList.toggle('on',conQ);$('cono').setAttribute('aria-expanded',conQ);const n=$('stl').querySelector('.stn');if(n)n.hidden=!conQ}
const rxKeep=f=>{const l=$('rxl'),b=l.scrollHeight-l.scrollTop-l.clientHeight<60;f();if(b)l.scrollTop=l.scrollHeight};   // the options open or grow: the newest packet stays in view
$('conq').onclick=$('cono').onclick=()=>rxKeep(()=>{conQ=!conQ;conQs()});
let rxAll=false;try{rxAll=localStorage.getItem('dwst_rxd')==='1'}catch(e){}   // Details altijd tonen: remembered on this device
$('rxd').checked=rxAll;$('rxl').classList.toggle('all',rxAll);
$('rxd').onchange=()=>{rxAll=$('rxd').checked;try{localStorage.setItem('dwst_rxd',rxAll?'1':'0')}catch(e){}const l=$('rxl');l.classList.toggle('all',rxAll);l.querySelectorAll('.rxc.o').forEach(c=>{c._o=false;c.classList.remove('o')});l.scrollTop=l.scrollHeight};
let rawOn=false,rawAfter=0;const rawStore=new Map();
function rawUi(){rxKeep(rawDraw)}
function rawDraw(){
 $('cono').classList.toggle('raw',rawOn);$('cono').setAttribute('aria-label',_d('Opties'));
 $('rxdl').textContent=_d('Details altijd tonen');$('rxol').textContent=_d('Ruwe pakketten bewaren');$('rxon').checked=rawOn;
 $('rxsv').hidden=!rawOn&&!rawStore.size;$('rxsv').disabled=!rawStore.size;$('rxsv').textContent=_d('Opslaan als JSON')+(rawStore.size?' ('+rawStore.size+')':'');
 $('rxhint').textContent=_d('Tik op een pakket voor de details.')+' '+(rawOn?_d('De node bewaart de ruwe pakketten (ongeveer 16 kB geheugen) tot je dit uitzet of de node herstart. Laat dit scherm open voor een langere lijst.'):_d('Ruwe pakketten bewaren: de node houdt ze dan vast, zodat je ze kunt opslaan als JSON.'));
}
async function rawPoll(){
 try{
  for(let k=0;k<40;k++){
   const r=await fetch('/api/rxraw?after='+rawAfter,{cache:'no-store'});if(!r.ok)break;
   const j=await r.json();
   if(j.n<rawAfter){rawAfter=0;rawStore.clear()}   // the node restarted, or it was switched off and on again: the numbers begin again
   rawOn=!!j.on;
   j.p.forEach(p=>{rawStore.set(p.q,p);if(p.q>rawAfter)rawAfter=p.q});
   while(rawStore.size>500)rawStore.delete(rawStore.keys().next().value);   // a Map keeps the order of adding: the first is the oldest
   if(!j.more)break;
  }
 }catch(e){}
 rawUi();
}
$('rxon').onchange=async()=>{
 const want=$('rxon').checked;
 if(!want)await rawPoll();   // what the node still has goes to this page before it is let go
 try{
  const r=await fetch('/api/rxraw',{method:'POST',body:new URLSearchParams({on:want?1:0})});
  if(!r.ok){alert(r.status==507?_d('Er is nu te weinig geheugen vrij om dit aan te zetten.'):await r.text());rawUi();return}
  if(want){rawAfter=0;rawStore.clear()}
  rawOn=want;rawUi();if(want)rawPoll();
 }catch(e){rawUi()}
};
$('rxsv').onclick=async()=>{
 await rawPoll();
 const a=[...rawStore.values()].sort((x,y)=>x.q-y.q).map(p=>({timestamp:p.t*1000,snr:p.s/4,packet:p.w}));
 const d=new Date(),z=n=>String(n).padStart(2,'0');
 const name='meshcore_rxlog_'+d.getFullYear()+z(d.getMonth()+1)+z(d.getDate())+'_'+z(d.getHours())+z(d.getMinutes())+z(d.getSeconds())+'.json';
 const u=URL.createObjectURL(new Blob([JSON.stringify(a,null,2)],{type:'application/json'}));
 const l=document.createElement('a');l.href=u;l.download=name;document.body.appendChild(l);l.click();l.remove();
 setTimeout(()=>URL.revokeObjectURL(u),5000);
};
function conTabSet(t){
 conTab=t;
 $('con').className='k-'+t;$('cstt').textContent={cli:'CLI',log:'Log',rx:'RX-log',st:_d('Statistieken')}[t]||'';
 conQ=false;conQs();lgcT();
 if(t==='rx'){rxPoll().catch(()=>{});rawPoll()}
 if(t==='st')stPoll().catch(()=>{});
}
let conBack=false;   // opened from the settings: the cross goes back there
function conOpen(t){
 const fromCfg=$('ov').style.display==='flex';if(wide()||!fromCfg)closeDD();   // from the settings on a phone the list stays open underneath: closing the settings later then shows no flash of the chat
 conTabSet(t||"cli");conBack=fromCfg;
 if(wide()){   // laptop: the console takes the place of the settings window instead of opening on top of it
  const o=$('ov'),c=$('con');
  if(o.style.display==='flex'){c.style.setProperty('--ox',o.style.getPropertyValue('--ox')||'0px');c.style.setProperty('--oy',o.style.getPropertyValue('--oy')||'0px');hideOv(true)}
 }
 clearTimeout(conTm);$('con').classList.remove('out');$('con').style.display='flex';conOn=true;logPause=false;pauseUi();
 logPoll();
}
let conTm=0;
function conClose(now){   // now===true: the finger already moved it away
 const c=$('con'),end=()=>{c.classList.remove('out');['--ox','--oy','--cw','--chh'].forEach(p=>c.style.removeProperty(p))};
 conOn=false;clearTimeout(logTm);clearTimeout(conTm);
 if(c.style.display==='flex'&&!RM()&&now!==true){c.classList.add('out');conTm=setTimeout(end,170)}else end();
 c.style.display='none';$('cmd').blur();
 if(conBack&&$('ov').style.display!=='flex')$('cog').onclick();   // back to the settings it was opened from (on a laptop they were hidden)
 conBack=false;
}
$('conx').onclick=conClose;
$('conc').onclick=()=>{if(conTab==='st'){fetch('/api/hops',{method:'POST'}).then(()=>stPoll()).catch(()=>{});return}if(conTab==='rx')$('rxl').innerHTML='';else if(conTab==='cli')$('ol').innerHTML='';else{logRaw='';logShow()}};
function pauseUi(){$('conp').innerHTML='<svg width="21" height="21" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+(logPause?'M7 5v14l12 -7z':'M8 5v14M16 5v14')+'"/></svg>';$('conp').setAttribute('aria-label',logPause?_d('Verder'):_d('Pauze'));$('conp').style.color=logPause?'var(--acc)':''}
$('conp').onclick=()=>{logPause=!logPause;pauseUi()};
function cliAdd(k,t){
 const o=$('out'),l=$('ol'),d=document.createElement('div');
 d.className='cl '+k;d.textContent=t.replace(/\s+$/,'');l.appendChild(d);
 while(l.children.length>60)l.removeChild(l.firstChild);
 o.scrollTop=o.scrollHeight;
}
cliAdd('re',_d('Typ help voor de opdrachten. Met update open je de firmware-update.'));
$('cmd').addEventListener('keydown',async e=>{
 if(e.key!=='Enter')return;
 e.preventDefault();
 const c=$('cmd').value.trim();$('cmd').value='';
 if(!c)return;
 if(c.toLowerCase()==='clear'){$('ol').innerHTML='';return}
 if(c.toLowerCase()==='update'){goTo('/update');return}
 cliAdd('me',c);
 try{
  const r=await fetch('/api/cmd',{method:'POST',body:new URLSearchParams({c})});
  cliAdd('re',await r.text());
 }catch(err){cliAdd('er',_d('geen verbinding met de node'))}
});
$('out').addEventListener('click',()=>{if(!getSelection().toString())$('cmd').focus()});

/* identity: back up / restore the private key (same 128-hex format as the MeshCore apps' prv.key) */
function pnmSet(){const n=$('f_name').value;$('pnm').textContent=n||_t('s.ph.name');$('pnm').classList.toggle('em',!n)}
const PEN='<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 20h9"/><path d="M16.5 3.5a2.1 2.1 0 0 1 3 3L7 19l-4 1 1-4z"/></svg>',TICK='<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5 12.5l4.5 4.5L19 7"/></svg>';
function openIdentity(){
 const box=document.createElement('div');box.id='idb';
 const mk=(t,c,x)=>{const e=document.createElement(t);if(c)e.className=c;if(x!=null)e.textContent=x;return e};
 const btn=(t,fn)=>{const b=mk('button','fl',t);b.type='button';b.onclick=fn;return b};
 const nm=$('f_name');
 box.appendChild(mk('div','gl',_d('Naam')));
 const gn=mk('div','grp'),nr=mk('div','idp');nr.style.cssText='display:flex;align-items:center;gap:12px;border-top:0;font-size:17px';
 const nt=mk('span');nt.style.cssText='flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap';
 const nin=document.createElement('input');nin.maxLength=20;nin.autocomplete='off';nin.setAttribute('aria-label',_d('Naam'));nin.style.cssText='display:none;flex:1;min-width:0;padding:0;border:0;background:none;color:var(--fg);font:inherit;outline:none';
 const pen=mk('button');pen.type='button';pen.style.cssText='flex:none;background:none;border:0;color:var(--mut);padding:6px;margin:-6px;cursor:pointer';
 const nhint=mk('p','idh');
 let ed=false;
 const nDraw=()=>{nt.textContent=nm.value||_t('s.ph.name');nt.style.color=nm.value?'var(--fg)':'var(--mut)';nt.style.display=ed?'none':'';nin.style.display=ed?'':'none';pen.innerHTML=ed?TICK:PEN;pen.setAttribute('aria-label',ed?_d('Naam bewaren'):_d('Naam wijzigen'))};
 const nGo=()=>{
  if(!ed){ed=true;nin.value=nm.value;nDraw();nin.focus();return}
  const v=nin.value.trim();if(!v)return;
  if(v!==nm.value){nm.value=v;pnmSet();nhint.textContent=_d('De naam wordt bewaard met Opslaan en herstarten.')}
  ed=false;nDraw();
 };
 nin.onblur=()=>setTimeout(()=>{if(!ed)return;if(!nin.value.trim())nin.value=nm.value;ed&&nGo();if(ed){ed=false;nDraw()}},200);   // tapping elsewhere keeps the name too; an empty field goes back to the old name
 pen.onclick=nGo;nin.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();nGo()}};
 nr.appendChild(nt);nr.appendChild(nin);nr.appendChild(pen);gn.appendChild(nr);
 const ni=mk('div','idp',(typeof stS!=='undefined'&&stS&&stS.id)?_t('s.nodeid',stS.id):'');ni.style.cssText='color:var(--mut);font-size:14px';if(ni.textContent)gn.appendChild(ni);
 nDraw();box.appendChild(gn);box.appendChild(nhint);
 box.appendChild(mk('div','gl',_d('Publieke sleutel')));
 const gp=mk('div','grp'),pk=mk('div','idp');pk.style.cssText='font:12px ui-monospace,Menlo,monospace;border-top:0;user-select:all;-webkit-user-select:all;color:var(--fg)';pk.textContent='…';
 const pcp=btn(_d('Kopieer'));pcp.style.display='none';
 const pmsg=mk('p','idh'),pex=mk('p','idh cfh',_d('Je publieke sleutel is je adres in het mesh. Anderen mogen hem gerust kennen.'));   // pmsg: 'copied'; pex: the explanation, behind the question mark
 pcp.onclick=async()=>{cpFb(pcp,await copyTxt(pk.textContent),pmsg)};
 gp.appendChild(pk);gp.appendChild(pcp);box.appendChild(gp);box.appendChild(pmsg);box.appendChild(pex);
 fetch('/api/id/pub',{cache:'no-store'}).then(r=>r.ok?r.json():Promise.reject()).then(j=>{pk.textContent=j.pub;pcp.style.display=''}).catch(()=>{pk.textContent=_d('Ophalen mislukt.')});
 box.appendChild(mk('div','gl',_d('Private sleutel')));
 const pnote=mk('p','idh cfh',_d('Je private sleutel is je identiteit. Wie hem heeft, kan onder jouw naam berichten sturen. Deel hem nooit en bewaar hem veilig.'));pnote.style.marginBottom='10px';box.appendChild(pnote);
 const warn=mk('p','idh',_d('Let op: dit is je private sleutel, het geheim van je identiteit. Wie hem ziet, kan zich voordoen als jou. Toon hem alleen om hem te bewaren, en zorg dat niemand meekijkt.'));warn.style.cssText='color:var(--red);margin-bottom:8px;display:none';   // only after the first tap on the button: no red text on screen for nothing
 box.appendChild(warn);
 const g1=mk('div','grp');
 const out=mk('textarea');out.readOnly=true;out.rows=4;out.style.display='none';
 const msg=mk('p','idh');
 const show=btn(_d('Toon private sleutel'));
 const cp=btn(_d('Kopieer'));cp.style.display='none';
 const dl=btn(_d('Bewaar als prv.key'));dl.style.display='none';
 let shArm=0;
 show.onclick=async()=>{
  if(Date.now()-shArm>8000){shArm=Date.now();warn.style.display='';show.textContent=_d('Ik begrijp het, toon sleutel');show.style.color='var(--red)';return}
  try{
   const r=await fetch('/api/id/export',{method:'POST'});if(!r.ok)throw 0;
   const j=await r.json();
   out.value=j.prv;out.style.display='block';cp.style.display=dl.style.display='';show.style.display='none';
   out.focus();out.select();
  }catch(e){msg.textContent=_d('Ophalen mislukt.')}
 };
 cp.onclick=async()=>{
  const ok=await copyTxt(out.value);cpFb(cp,ok,msg);
  if(!ok){out.focus();out.select()}
 };
 dl.onclick=()=>{
  const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([out.value],{type:'text/plain'}));
  a.download='prv.key';document.body.appendChild(a);a.click();a.remove();
 };
 [show,out,cp,dl].forEach(e=>g1.appendChild(e));
 box.appendChild(g1);box.appendChild(msg);

 box.appendChild(mk('div','gl',_d('Sleutel terugzetten')));
 const g2=mk('div','grp');
 const inp=mk('textarea');inp.rows=5;inp.placeholder=_d('plak hier je private sleutel (128 tekens)');inp.autocapitalize='off';inp.spellcheck=false;
 g2.appendChild(inp);box.appendChild(g2);
 const imp=mk('button','pbtn',_d('Terugzetten en herstarten'));imp.type='button';
 const msg2=mk('p','idh');
 let armed=0;
 imp.onclick=async()=>{
  const k=inp.value.replace(/\s+/g,'');
  if(!/^[0-9a-fA-F]{128}$/.test(k)){msg2.textContent=_d('Dat is geen private sleutel: 128 hex-tekens (0-9, a-f) verwacht.');return}
  if(Date.now()-armed>6000){armed=Date.now();imp.textContent=_d('Zeker weten? Tik nogmaals');msg2.textContent=_d('Je huidige identiteit wordt vervangen en gaat verloren als je hem niet hebt bewaard. De bewaarde berichten verdwijnen.');return}
  imp.disabled=true;
  try{
   const r=await fetch('/api/id/import',{method:'POST',body:new URLSearchParams({k})});
   if(!r.ok){msg2.textContent=await r.text();imp.disabled=false;imp.textContent=_d('Terugzetten en herstarten');armed=0;return}
   rsScreen();
  }catch(e){msg2.textContent=_d('Mislukt, probeer opnieuw.');imp.disabled=false}
 };
 box.appendChild(imp);box.appendChild(msg2);
 openOv(_d('Identiteit'),box,'idn');
}

/* message details: receive path through the repeaters */
function kv(box,k,v){
 let g=box.lastElementChild;if(!g||!g.classList.contains('kvg')){g=document.createElement('div');g.className='kvg';box.appendChild(g)}   // consecutive rows share one card
 const d=document.createElement('div');d.className='kv';
 const b=document.createElement('b');b.textContent=k;d.appendChild(b);const w=document.createElement('span');w.textContent=v;d.appendChild(w);g.appendChild(d);
}
function head(box,t){const h=document.createElement('h4');h.textContent=t;box.appendChild(h)}
/* a repeater the node has no name for: the phone keeps far more adverts, so look there. Only when exactly one fits; a hash of one byte says too little to be sure */
function repFill(p){
 if(!p.n){const h=String(p.h).toLowerCase(),l=Object.keys(adv).filter(k=>adv[k].y===2&&k.toLowerCase().startsWith(h));if(l.length===1){p.n=adv[l[0]].n;p.a=h.length<4?1:0}}
 return p;
}
function rname(p){return p.n?p.n+(p.a?' '+_d('(mogelijk)'):'')+' · '+p.h:p.h+' · '+_d('onbekende repeater')}
function pathBox(parts){
 const o=document.createElement('div');o.className='path';
 parts.forEach((t,i)=>{
  if(i){const a=document.createElement('div');a.className='arr';a.textContent='↓';o.appendChild(a)}
  const r=document.createElement('div');r.className='hop'+(i==0||i==parts.length-1?' end':'');
  const k=t.lastIndexOf(' · '),nb=document.createElement('span'),nm=document.createElement('span');
  const unk=k>0&&t.slice(k+3)===_d('onbekende repeater');     // unknown repeaters: id only
  nb.className='nb';nb.textContent=i+1;nm.className='nm';nm.textContent=unk?_d('Onbekende repeater'):k>0?t.slice(0,k):t;if(i&&t===_d('Geen info beschikbaar'))nm.style.color='var(--mut)';
  r.appendChild(nb);r.appendChild(nm);
  if(k>0){const d=document.createElement('span');d.className='id';d.textContent=unk?t.slice(0,k):t.slice(k+3);r.appendChild(d)}
  o.appendChild(r);
 });
 return o;
}
/* the node keeps the last 20 hops of a path (e.h = the real number): the first ones of a longer path get a row without a name */
const copySteps=e=>[...Array(Math.max(0,e.h-e.p.length)).fill(_d('Geen info beschikbaar')),...e.p.map(rname)];
function hvList(box,E,mk){   // 'Gehoord via': every repeater a copy came through, nearest first; a tap opens the path (mk gives its steps). e.l = a later copy, kept without its path: below the others, no tap
 head(box,_d('Gehoord via ({0})',E.length));
 const hs=E.map(e=>({e,hp:e.h,l:e.p[e.p.length-1]})).sort((x,y)=>(x.e.l||0)-(y.e.l||0)||x.hp-y.hp||y.e.snr-x.e.snr),g=document.createElement('div');g.className='hvg';
 hs.forEach(x=>{
  const r=document.createElement('div');r.className='hvr';
  const t=document.createElement('div');t.className='hvt';
  const nm=document.createElement('span');nm.className='nm';nm.textContent=x.l?(x.l.n?x.l.n+(x.l.a?' '+_d('(mogelijk)'):''):_d('Onbekende repeater {0}',x.l.h)):_d('Direct (geen repeater)');
  const sp=document.createElement('span');sp.className='hvs';sp.textContent=(x.hp==0?_d('direct'):x.hp==1?_d('{0} hop',1):_d('{0} hops',x.hp))+' · SNR '+String(x.e.snr).replace('.',_t('dec'));
  t.appendChild(nm);t.appendChild(sp);r.appendChild(t);
  const bar=document.createElement('div');bar.className='hvb';const f=document.createElement('div');
  f.style.width=Math.max(6,Math.min(100,(x.e.snr+10)*4))+'%';f.style.background=x.e.snr>=5?'#0F6E56':x.e.snr>=0?'#BA7517':'#E24B4A';bar.appendChild(f);r.appendChild(bar);
  g.appendChild(r);
  if(x.e.l){r.style.cursor='default';return}
  r.tabIndex=0;r.setAttribute('role','button');
  const pb=pathBox(mk(x.e));pb.hidden=true;r.appendChild(pb);
  const tg=()=>{pb.hidden=!pb.hidden};r.onclick=tg;r.onkeydown=ev=>{if(ev.key==='Enter'||ev.key===' '){ev.preventDefault();tg()}};
 });
 box.appendChild(g);
 const hn=document.createElement('p');hn.className='hvh cfh';hn.textContent=E.some(e=>e.l)?_d('Tik op een van de eerste {0} voor het pad. Van de andere is alleen de laatste repeater bewaard.',E.filter(e=>!e.l).length):_d('Tik op een repeater voor het volledige pad.');box.appendChild(hn);
}
function lost(box,t){const p=document.createElement('p');p.className='hvh cfh';p.textContent=t;box.appendChild(p)}
async function showMsg(id){
 const box=document.createElement('div');box.className='msgd';box.textContent=_d('laden...');
 openOv(_d('Bericht'),box,'msg');
 try{
  const r=await fetch('/api/msg?i='+id);if(!r.ok)throw 0;
  const j=dmWho(await r.json());box.innerHTML='';
  [j.p||[],...(j.e||[]).map(e=>e.p)].forEach(l=>l.forEach(repFill));
  const q=document.createElement('div');q.className='quote';q.textContent=j.x;box.appendChild(q);
  kv(box,_d('Tijd'),fmtFull(j.t));
  kv(box,_d('Regio'),(j.g===''?_d('geen regio'):j.g==='?'?_d('onbekende regio'):j.g)+(j.c?' ('+j.c.toString(16).padStart(4,'0')+')':''));
  const self=(me||'MC7580')+' '+_d('(deze node)');
  if(j.k==0){
   kv(box,'Hops',j.h==255?_d('via een bekend pad, aantal hops niet te zien'):j.h==0?_d('direct ontvangen, geen repeater ertussen'):String(j.h));
   kv(box,_d('Signaal laatste schakel'),'SNR '+j.snr+' dB');
   const i=j.x.indexOf(': ');
   const snd=i>0?j.x.slice(0,i):_d('afzender');
   const old=!j.e.length;   // the other copies are only kept for the last few messages; an older message has just the one path stored with it
   if(j.h!=255)hvList(box,old?[{p:j.p,h:j.h,snr:j.snr}]:j.e,e=>[snd,...copySteps(e),self]);   // over a known route there is no path to show
   if(old&&j.h!=255)lost(box,_d('De andere kopieën van dit bericht zijn niet meer beschikbaar: alleen de eerste is bewaard.'));
  }else{
   kv(box,_d('Status'),statText(j.s,j.n,j.r,j.f));
   if(j.e.length){
    hvList(box,j.e,e=>[self,...copySteps(e),_d('terug bij deze node')]);
    if(j.n>j.e.length)kv(box,_d('Let op'),_d('nog {0} kopie(ën) niet getoond',(j.n-j.e.length)));
   }else if(j.n>0)kv(box,_d('Herhaling'),_d('{0} keer gehoord, details niet meer beschikbaar',j.n));
   else kv(box,_d('Herhaling'),_d('nog niet gehoord'));
  }
  const n=document.createElement('p');n.className='cfh';n.innerHTML='<small>'+_d('Repeaternamen komen uit adverts die deze node of deze telefoon kent; onbekende repeaters tonen alleen hun id.')+'</small>';box.appendChild(n);
  ovHints();   // the details came in after the screen opened: hide the explanations behind the i
 }catch(e){box.textContent=_d('Details niet (meer) beschikbaar: het bericht staat niet meer in het geheugen.')}
}

async function save(fd){
 const r=await fetch('/api/settings',{method:'POST',body:new URLSearchParams(fd)});
 if(r.ok){try{localStorage.setItem("dwst_theme",$("f_dark").checked?"dark":"light")}catch(e){}rsScreen()}
 else alert(_t('s.savefail')+': '+await r.text());
}
let saving=false;
$('cfg').onsubmit=async e=>{e.preventDefault();if(!$('rp').hidden)return;   // Enter inside the repeater screens must never save the node settings (that restarts the node)
 if(!stS||saving)return;
 const s=stS,tx=$('f_tx').value.trim();
 if($('f_tx').offsetParent!==null||tx!==String(s.tx)){if(!/^-?\d+$/.test(tx)||+tx<-9||+tx>22){alert(_t('s.txbad'));return}}
 saving=true;
 try{
  const post=(u,o)=>fetch(u,{method:'POST',body:new URLSearchParams(o)}).then(r=>{if(!r.ok)throw 0});
  const cmd=async c=>{const t=await xcmd(c);if(!/bewaard/.test(t))throw t};   // the node answers "bewaard" when it kept the value
  if(String($('f_ph').value)!==String(s.ph||2))await post('/api/hash',{v:$('f_ph').value});
  if(s.os!=null&&$('f_os').value!==String(s.os))await cmd('set screen '+$('f_os').value);
  if($('f_ar').checked!==!!s.ar)await post('/api/retry',{on:$('f_ar').checked?1:0});
  if(s.tx!=null){
   if(tx!==String(s.tx))await cmd('set tx '+tx);
   if($('f_cad').checked!==!!s.cad)await cmd('set cad '+($('f_cad').checked?'on':'off'));
   if(s.fe!=null&&$('f_fe').checked!==!!s.fe)await cmd('set radio.fem.rxgain '+($('f_fe').checked?'on':'off'));
  }
  if(pushReady)await pgSave();
  if($('pushH').dataset.err==='1')throw 'push';
 }catch(x){saving=false;alert(_t('s.savefail')+(typeof x==='string'&&x!=='push'?': '+x:_t('s.savefail2')));return}
 saving=false;save(new FormData($('cfg')))};   // stS is only set once the node's status has arrived: never save an empty form

/* channel / region menu: favourites, what has been heard on the radio, and names you chose to listen for.
   The node can only recognise names it is told to try (CAND plus your own); it shows what it really hears. */
const CAND={ch:['public'],rg:[]};
let favs={ch:[],rg:[],wl:{ch:[],rg:[]},hd:{ch:[],rg:[]},off:[]},cur={ch:'',rg:'',ds:'',gs:{}},seen={ch:[],rg:[],oc:0,ur:0,sr:0},ddType='',favT=0;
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
function saveHd(){lsSave('dwst_hd',()=>JSON.stringify(favs.hd))}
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
  if(ddType)chips();   // the totals in the bar and the list below come from the same answer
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
 if(cur.ch&&!dmView&&(wide()||!ddType&&!booting)&&!document.hidden&&(!ntOn()||document.hasFocus())&&rd[cur.ch]!==cntOf(cur.ch)){rd[cur.ch]=cntOf(cur.ch);ch=true}   // not while the phone list covers the chat or the page is hidden: you have not seen those
 if(ch)lsSave('dwst_rd',()=>JSON.stringify(rd));
}
function unseenHere(){   // the group you are in: what lies above your read mark still counts as new (the counter above treats an open group as read)
 const mk=rm[shownCh];if(!mk)return 0;
 let k=0;for(const r of L.children)if(r.dataset.k==='0'&&+r.dataset.t>mk)k++;
 return k;
}
function fresh(n){
 if(rd[n]===undefined||isOff(n))return 0;
 const c=Math.max(0,cntOf(n)-rd[n]);
 return n===shownCh&&!isDm()?Math.max(c,unseenHere()):c;
}
function gone(n){   // some unread messages are gone: the node is full and dropped them before this phone had them (x.g: time of the newest one it dropped)
 const g=((seen.ch||[]).find(y=>y.n===n)||{}).g||0;
 return g>(rm[n]||0)&&!histGet(n).some(o=>o.t===g);   // this phone may have its own copy
}
function atMe(n){   // is one of the unread messages a mention of you? (x.m: the node's counter at the last mention)
 const x=(seen.ch||[]).find(y=>y.n===n);
 if(!x||rd[n]===undefined||isOff(n))return false;
 if((x.m||0)>rd[n])return true;
 const mk=n===shownCh&&!isDm()?rm[n]:0;   // the group you are in: a mention below your read mark
 if(mk)for(const r of L.children)if(r.dataset.k==='0'&&+r.dataset.t>mk&&r.querySelector('.men.me'))return true;
 return false;
}
function chBadge(el,text,n,on){
 const k=text+'|'+n;if(el._b===k&&el.firstChild&&el.firstChild.className==='cn'){el.classList.toggle('on',!!on);return}el._b=k;
 el.textContent='';const t=document.createElement('span');t.className='cn';t.textContent=text;el.appendChild(t);el.classList.toggle('on',!!on);   // a long name is cut off, never the count behind it
 if(n>0){const b=document.createElement('span');b.className='cb';b.textContent=n>99?'99+':n;el.appendChild(b)}
}
const dmFind=id=>dm.c.find(x=>x.id===id&&x.p===0);
let alias={};try{alias=JSON.parse(localStorage.getItem('dwst_alias')||'{}')||{}}catch(e){alias={}}   // names you gave people: only on this phone
const dmShow=c=>alias[c.id]||c.n;
const dmName=id=>{const c=dmFind(id);return c?dmShow(c):_d('gesprek')};
function dmUn(c){return c.ci===undefined||dmr[c.id]===undefined?0:Math.max(0,c.ci-dmr[c.id])}
function dmUnreadTotal(){return dm.c.reduce((a,c)=>a+(c.p===0?dmUn(c):0),0)}
function unreadElsewhere(){
 const g=groupsUnread()-(dmView?0:fresh(cur.ch));
 const d=dm.c.reduce((a,c)=>a+(c.p===0&&c.id!==dmView?dmUn(c):0),0);
 return g+d;
}
function groupsUnread(){return (seen.ch||[]).reduce((a,x)=>a+fresh(x.n),0)}
/* every group has its own region; a group without one uses the default region (which private messages use too) */
const rgOf=n=>n in cur.gs?cur.gs[n]:cur.ds;
function chips(){
 const dt=wide()?'':ddType;
 const lkShow=liOn&&(dt==='ch'||dt==='dm'||wide());$('lkb').style.display=lkShow?'flex':'none';document.body.classList.toggle('lk',lkShow);   // the lock sits where the back button is while a list shows
 $('bk').style.display=dt==='ch'||dt==='dm'?'none':'';   // the two chips say where you are; no cross next to them (back: tap the chosen chip)
 $('seg').classList.toggle('sw',dt==='ch'||dt==='dm');
 $('seg').classList.toggle('sg',!dt);   // in a group: the name and its region share one capsule
 if(dt==='ch'||dt==='dm'){   // list open: two chips, the chosen one in colour, with what is new in each
  chBadge($('chCh'),_d('Groepen'),groupsUnread(),dt==='ch');
  chBadge($('chDm'),_d('Berichten'),dmUnreadTotal(),dt==='dm');
  $('chDm').hidden=false;
 }else{
  $('chDm').hidden=true;
  const nm=dt=='rg'?_d('Regio'):dmView&&!dt?dmName(dmView):(favs.ch.includes(cur.ch)?'★ ':'')+(cur.ch||_d('groep'));   // the channel or person you are in; "Regio" while that list is open
  chBadge($('chCh'),nm,0,false);
 }
 {   // the arrow button says how much is waiting elsewhere (all groups and conversations except the one you are in), like Messages
  const n=ddType?0:unreadElsewhere(),bb=$('bk'),old=bb.querySelector('.cb');
  if(n>0){const b=old||bb.appendChild(Object.assign(document.createElement('span'),{className:'cb'}));b.textContent=n>99?'99+':n}else if(old)old.remove();
  bb.classList.toggle('hn',n>0);bb.setAttribute('aria-label',n>0?_d('Terug, {0} ongelezen',n):_d('Groepenlijst'));
 }
 $('chRg').textContent=((dmView?cur.ds:cur.rg)||_d('geen regio'))+' ▾';
 txt.placeholder=_d('Naar {0}...',(dmView?dmName(dmView):(cur.ch||_d('de groep'))));   // where your message goes
}
function setLim(){LIM=dmView?150:Math.max(20,150-nameBytes);chk()}   // a private message has no sender name in front
function dmMark(){   // what you can see counts as read: the number of messages received at that moment
 let ch=false;
 dm.c.forEach(c=>{
  if(c.p!==0||c.ci===undefined)return;
  const watching=c.id===dmView&&(wide()||!ddType)&&!document.hidden;
  if(dmr[c.id]===undefined||c.ci<dmr[c.id]||(watching&&dmr[c.id]!==c.ci)){dmr[c.id]=c.ci;ch=true}   // the node starts at 0 after a restart: a lower number resets the mark
 });
 if(ch)lsSave('dwst_dmr',()=>JSON.stringify(dmr));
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
 if(ks.length>400)ks.sort((a,b)=>(adv[a].t||0)-(adv[b].t||0)).slice(0,ks.length-400).forEach(k=>delete adv[k]);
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
 const a=document.createElement('a');a.className='loc';a.target='_blank';a.rel='noopener noreferrer';a.title=_d('Locatie op de kaart');a.setAttribute('aria-label',_d('Locatie van {0} op de kaart',n));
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
function closeOv(){if(ovOpen&&HIS)history.back();else hideOv()}
function advCount(){document.querySelectorAll('.advcnt').forEach(e=>{e.textContent=Object.keys(adv).length||''})}
const AVT={1:'',2:'repeater',3:'room',4:'sensor'};
async function openAdv(){
 const root=document.createElement('div');root.id='av';
 const chips=document.createElement('div');chips.className='advch';
 const q=document.createElement('input');q.type='search';q.className='nbq';q.placeholder=_d('Filter op naam…');q.autocomplete='off';q.autocapitalize='off';q.setAttribute('aria-label',_d('Filter op naam'));
 const body=document.createElement('div');
 root.appendChild(chips);root.appendChild(q);root.appendChild(body);
 openOv(_d('Adverts'),root,'adv');
 let tab='p',open=null,armed=0;
 const kind=o=>o.y===1?'p':o.y===2?'r':'o';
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
  [['p',_d('Mensen'),n.p],['r','Repeaters',n.r],['a',_d('Alle'),n.a]].forEach(([t,l,c])=>{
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
    const d=document.createElement('button');d.type='button';d.className='avd';d.textContent=_d('Wis');d.onclick=()=>delOne(k);r.appendChild(d);
    const c=document.createElement('div');c.className='avc';
    c.appendChild(avatar(o.n));
    const b=document.createElement('div');b.className='nbb';
    const a=document.createElement('div');a.className='nbn1';a.textContent=o.n;
    const st=document.createElement('div');st.className='nbs';st.textContent=(o.h===0?'direct':o.h+' hop'+(o.h>1?'s':''))+' · '+(ago(now-(o.t||0))||'zojuist');
    b.appendChild(a);b.appendChild(st);c.appendChild(b);
    if(o.y===1){
     const bt=document.createElement('button');bt.type='button';bt.className='nbk sc';bt.textContent=_d('Chat');
     bt.onclick=async()=>{bt.disabled=true;await dmStart(o.n,k);bt.disabled=false};c.appendChild(bt);
    }else{const tg=document.createElement('span');tg.className='avt';tg.textContent=AVT[o.y]||'overig';c.appendChild(tg)}
    r.appendChild(c);g.appendChild(r);swipe(c,d);
   });
  }else{
   const e=document.createElement('div');e.className='nbt';
   e.textContent=all.length?_d('Niets gevonden met dit filter.'):_d('Nog geen adverts. Zodra je node er een hoort, staat die hier.');body.appendChild(e);
  }
  const t=document.createElement('div');t.className='nbt cfh';
  t.textContent=_d('Deze adverts bewaart je telefoon (maximaal 200), ook als de node herstart. Veeg een regel naar links om hem te verwijderen. De node zelf onthoudt alleen de laatste adverts in het werkgeheugen.');
  body.appendChild(t);
  const w=document.createElement('button');w.type='button';w.className='avw';
  w.innerHTML='<b>'+_d('Alle adverts wissen')+'</b><small>'+_d('alleen op deze telefoon')+'</small>';
  w.onclick=()=>{
   if(Date.now()-armed>4000){armed=Date.now();w.classList.add('arm');w.querySelector('b').textContent=_d('Tik nogmaals om alles te wissen');return}
   advz=Math.floor(Date.now()/1000);adv={};advSave();advxSave();advCount();draw();
  };
  body.appendChild(w);ovHints();
 };
 q.oninput=draw;
 draw();
 await advSync();
 if($('av')===root&&!open)draw();
}
async function sendAdv(){try{const r=await fetch('/api/advert',{method:'POST'});return r.ok}catch(e){return false}}
let cardHex='',cardT=0,cardTry=0,cardBusy=false;
async function cardFetch(){   // our own advert as text: the node makes it in its main loop, so ask first and pick it up a moment later
 if(cardBusy)return;cardBusy=true;cardTry=Date.now();
 try{
  const r=await fetch('/api/card',{method:'POST'});
  if(r.ok||r.status===429)for(let i=0;i<14;i++){
   await new Promise(z=>setTimeout(z,i?150:80));
   const g=await fetch('/api/card');
   if(g.status===200){cardHex=(await g.text()).trim();cardT=Date.now();break}
   if(g.status!==202)break;
  }
 }catch(e){}
 cardBusy=false;
}
function showCard(hex){   // the phone refused to copy by itself: show the link, a long press selects it
 const root=document.createElement('div');root.className='ngf';root.style.cssText='display:block';
 const t=document.createElement('div');t.className='nbt';t.textContent=_d('Houd je vinger in het veld, kies Selecteer alles en dan Kopieer. Plak de link in de MeshCore-app, of bij Nieuw bericht hier.');
 const a=document.createElement('textarea');a.readOnly=true;a.value='meshcore://'+hex;a.rows=8;a.style.cssText='width:100%;font:13px/1.35 ui-monospace,Menlo,monospace;margin-top:10px';a.onfocus=()=>a.select();
 root.appendChild(t);root.appendChild(a);openOv(_d('Mijn contactlink'),root,'adv');setTimeout(()=>{a.focus();a.select()},80);
}
let advAuto=0;
function advAutoSend(){if(Date.now()-advAuto<60000)return;advAuto=Date.now();sendAdv()}   // a new conversation: send ours along, so the other side can answer (at most once a minute: it costs airtime)
function openNewGrp(){   // a new group: type the name, the # comes by itself
 const root=document.createElement('div');root.id='ng';
 const f=document.createElement('form');f.className='ngf';
 const i=document.createElement('input');i.className='nbq';i.placeholder=_d('Naam, bv. test');i.autocapitalize='off';i.autocomplete='off';i.setAttribute('aria-label',_d('Naam van de groep'));
 const g=document.createElement('button');g.type='submit';g.className='nbk';g.textContent=_d('Voeg toe');
 f.appendChild(i);f.appendChild(g);root.appendChild(f);
 const t=document.createElement('div');t.className='nbt';root.appendChild(t);
 const hint=()=>{const n=normN('ch',i.value);t.textContent=n?_d('De groep wordt: {0}',n):''};
 const x=document.createElement('div');x.className='nbt cfh';x.textContent=_d('Een groep is een naam waar je met je radio op meeluistert en in schrijft. Het # komt er vanzelf voor. Een geheime sleutel stel je daarna in via het pijltje achter de groep.');root.appendChild(x);
 i.oninput=hint;hint();
 f.onsubmit=e=>{e.preventDefault();const n=normN('ch',i.value);if(!n)return;closeOv();closeDD();doSwitch('ch',n,true)};
 openOv(_d('Nieuwe groep'),root,'ngrp');
 setTimeout(()=>i.focus(),50);
}
function pathText(c){   // the route to this person that the node has learned (hash bytes of the repeaters, in order)
 if(c.pl===undefined)return _d('Onbekend (deze node geeft de route nog niet door)');
 if(c.pl===255)return _d('Nog geen route bekend. Het eerste bericht gaat als flood; zodra de ander antwoordt, leert je node de route.');
 const hops=c.pl&63,hs=(c.pl>>6)+1;
 if(!hops)return _d('Direct, zonder repeaters');
 return (hops===1?_d('{0} repeater tussen deze node en de ander.',hops):_d('{0} repeaters tussen deze node en de ander.',hops));
}
function pathSteps(c){   // the learned route as the steps of the details screen: this node, every repeater (name · id), the contact; null = no route to draw
 if(c.pl===undefined||c.pl===255)return null;
 const hops=c.pl&63,hs=(c.pl>>6)+1;
 if(!hops)return null;
 const hx=String(c.pp||'').toLowerCase(),parts=[(me||'MC7580')+' '+_d('(deze node)')];
 for(let i=0;i<hops;i++){
  const h=hx.substr(i*hs*2,hs*2),m=Object.keys(adv).filter(k=>k.toLowerCase().startsWith(h)),rp=m.filter(k=>adv[k].y===2);
  const k=rp.length===1?rp[0]:m.length===1?m[0]:'';
  parts.push(k?adv[k].n+' · '+h:h+' · '+_d('onbekende repeater'));
 }
 parts.push(dmShow(c));
 return parts;
}
function cpFb(b,ok,m){   // feedback on the button itself: green "Gekopieerd ✓" for 2 s; only a failure gets a line of text
 const t0=b.dataset.t0||b.textContent;b.dataset.t0=t0;clearTimeout(b._ft);
 if(ok){b.textContent=_d('Gekopieerd ✓');b.style.color='#2e9e5b'}else if(m)m.textContent=_d('Selecteer de tekst en kopieer hem zelf.');
 b._ft=setTimeout(()=>{b.textContent=t0;b.style.color=''},2000)}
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
 const paint=()=>{h2.textContent=dmShow(c);av.textContent=initial(dmShow(c));sub.textContent=alias[c.id]?(_d('Naam in het mesh: {0}',c.n)):''};
 const sub=document.createElement('div');sub.className='dis';
 hd.appendChild(av);hd.appendChild(h2);hd.appendChild(sub);root.appendChild(hd);paint();
 const lab=t=>{const d=document.createElement('div');d.className='gl2';d.textContent=t;root.appendChild(d)};
 lab(_d('Naam voor jezelf'));
 const row=document.createElement('div');row.className='dirow';
 const inp=document.createElement('input');inp.value=alias[c.id]||'';inp.placeholder=c.n;inp.maxLength=32;inp.autocomplete='off';inp.setAttribute('aria-label',_d('Naam voor jezelf'));
 const sv=document.createElement('button');sv.type='button';sv.className='nbk';sv.textContent=_d('Bewaar');
 sv.onclick=()=>{
  const v=inp.value.trim();
  if(v)alias[c.id]=v.slice(0,32);else delete alias[c.id];
  try{localStorage.setItem('dwst_alias',JSON.stringify(alias))}catch(e){}
  paint();chips();if(ddType)buildDD();sv.textContent=_d('Bewaard ✓');setTimeout(()=>{sv.textContent=_d('Bewaar')},1800);
 };
 row.appendChild(inp);row.appendChild(sv);root.appendChild(row);
 const nt=document.createElement('div');nt.className='nbt cfh';nt.textContent=_d('Alleen op deze telefoon; de ander ziet niets. Leeg laten zet de oorspronkelijke naam terug.');root.appendChild(nt);
 lab(_d('Publieke sleutel'));
 const kc=document.createElement('div');kc.className='dic';
 const kt=document.createElement('div');kt.className='dik';kt.textContent=c.k||'';kc.appendChild(kt);root.appendChild(kc);
 const cp=document.createElement('button');cp.type='button';cp.className='dibtn';cp.textContent=_d('Kopieer sleutel');
 cp.onclick=async()=>{cp.textContent=(await copyTxt(c.k||''))?_d('Gekopieerd ✓'):_d('Kopiëren lukt niet; houd de tekst ingedrukt');setTimeout(()=>{cp.textContent=_d('Kopieer sleutel')},2200)};
 root.appendChild(cp);
 lab('Route');
 const ps=pathSteps(c);
 if(ps){const w=document.createElement('div');w.className='msgd';const g=document.createElement('div');g.className='hvg';g.appendChild(pathBox(ps));w.appendChild(g);root.appendChild(w)}
 const rc=document.createElement('div');rc.className=ps?'nbt':'dic';rc.textContent=pathText(c);root.appendChild(rc);
 lab(_d('Gesprek'));
 const gc=document.createElement('div');gc.className='dic';gc.textContent=((c.c||0)===1?_d('{0} bericht in het geheugen van je node.',(c.c||0)):_d('{0} berichten in het geheugen van je node.',(c.c||0)));root.appendChild(gc);
 const gh=document.createElement('div');gh.className='nbt cfh';gh.textContent=_d('Op deze telefoon blijven ze bewaard.');root.appendChild(gh);
 const dl=document.createElement('button');dl.type='button';dl.className='dibtn red';dl.textContent=_d('Gesprek verwijderen');
 let armed=false;
 dl.onclick=()=>{if(!armed){armed=true;dl.textContent=_d('Tik nogmaals om te verwijderen');setTimeout(()=>{armed=false;dl.textContent=_d('Gesprek verwijderen')},3000);return}closeOv();dmDel(c)};
 root.appendChild(dl);
 openOv(_d('Contact'),root,'dminfo');
}
async function dmStart(name,key){   // a person whose key we have: make the conversation and open it
 let id='';
 try{
  const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams({op:'add',n:name,k:key})});
  const t=await r.text();if(!r.ok){alert(t);return}id=t.trim();advAutoSend();
 }catch(e){alert(_t('e.noconn2'));return}
 for(let i=0;i<10;i++){await dmLoad();if(dmFind(id))break;await new Promise(r=>setTimeout(r,350))}   // the node takes it up in its next round
 closeOv();
 if(dmFind(id)){closeDD();openDm(id)}else if(ddType!=='dm')openDD('dm');
}
async function dmCatch(name){   // no key yet: the node waits for an advert with this name
 try{
  const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams({op:'add',n:name})});
  if(!r.ok){alert(await r.text());return}
  advAutoSend();
 }catch(e){alert(_t('e.noconn2'));return}
 closeOv();if(ddType!=='dm')openDD('dm');setTimeout(dmLoad,600);setTimeout(dmLoad,1800);
}
async function openNew(){
 const root=document.createElement('div');root.id='nb';
 const q=document.createElement('input');q.type='search';q.className='nbq';q.placeholder=_d('Zoek een naam…');q.autocomplete='off';q.autocapitalize='off';q.setAttribute('aria-label',_d('Zoek een naam'));
 const body=document.createElement('div');
 root.appendChild(q);root.appendChild(body);
 openOv(_d('Nieuw bericht'),root,'dmnew');
 const rowOf=(g,n,key,sub)=>{
  const r=document.createElement('div');r.className='nbr';
  r.appendChild(avatar(n));
  const b=document.createElement('div');b.className='nbb';
  const a=document.createElement('div');a.className='nbn1';a.textContent=n;
  const st=document.createElement('div');st.className='nbs '+(key?'ok':'no');st.textContent=(key?'● ':'○ ')+(sub||(key?_d('advert bekend'):_d('nog geen advert')));
  b.appendChild(a);b.appendChild(st);r.appendChild(b);
  const k=document.createElement('button');k.type='button';k.className='nbk'+(key?'':' sc');k.textContent=_d('Chat');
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
 const mh=document.createElement('button');mh.type='button';mh.innerHTML='<span><b>'+_d('Naam en sleutel invoeren')+'</b><small>'+_d('als een advert niet aankomt')+'</small></span><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="m9 6 6 6-6 6"/></svg>';
 const mb=document.createElement('div');mb.className='mb';mb.hidden=true;
 const mn=document.createElement('input');mn.type='text';mn.placeholder=_d('Naam');mn.maxLength=31;mn.autocomplete='off';mn.autocapitalize='off';mn.setAttribute('aria-label',_d('Naam'));
 const mk=document.createElement('textarea');mk.placeholder=_d('Publieke sleutel (64 tekens), of plak een meshcore://-link');mk.autocomplete='off';mk.autocapitalize='off';mk.spellcheck=false;mk.setAttribute('aria-label',_d('Publieke sleutel'));
 const mi=document.createElement('div');mi.className='nbt';
 const mg=document.createElement('button');mg.type='button';mg.className='nbk';mg.textContent=_d('Chat');
 mb.appendChild(mn);mb.appendChild(mk);mb.appendChild(mi);mb.appendChild(mg);man.appendChild(mh);man.appendChild(mb);
 const mkv=()=>mk.value.replace(/\s+/g,'').toLowerCase();
 const mcLink=v=>{   // a MeshCore contact link: meshcore://contact/add?name=..&public_key=.. , or meshcore://<hex> (the advert of that contact)
  v=v.trim();if(!/^meshcore:\/\//i.test(v))return null;
  const u=v.slice(11).trim();
  if(/^contact\/add/i.test(u)){const q=new URLSearchParams(u.slice(u.indexOf('?')+1)),k=(q.get('public_key')||'').toLowerCase();return /^[0-9a-f]{64}$/.test(k)?{k:k,n:q.get('name')||''}:null}
  const h=u.replace(/\s+/g,'').toLowerCase();
  if(/^[0-9a-f]{64}$/.test(h))return{k:h,n:''};
  if(!/^(?:[0-9a-f]{2})+$/.test(h))return null;
  const b=[];for(let i=0;i<h.length;i+=2)b.push(parseInt(h.substr(i,2),16));
  if(((b[0]>>2)&15)!==4)return null;   // payload type 4 = advert
  let o=1;if((b[0]&3)===0||(b[0]&3)===3)o+=4;   // transport codes
  const pl=b[o++];o+=(pl&63)*((pl>>6)+1);   // the path the packet had
  if(b.length<o+32+4+64+1)return null;
  const k=b.slice(o,o+32).map(x=>(x<16?'0':'')+x.toString(16)).join('');o+=32+4+64;
  const fl=b[o++];if(fl&16)o+=8;if(fl&32)o+=2;if(fl&64)o+=2;
  let n='';if(fl&128){try{n=new TextDecoder().decode(new Uint8Array(b.slice(o))).replace(/\0+$/,'')}catch(e){}}
  return{k:k,n:n};
 };
 const mup=()=>{
  const k=mkv(),n=mn.value.trim(),bad=k&&!/^[0-9a-f]*$/.test(k);
  mi.textContent=bad?_d('De sleutel mag alleen 0-9 en a-f bevatten.'):_d('{0} van 64 tekens. Plak de meshcore://-link van de ander (Delen in de MeshCore-app), of de losse sleutel: die staat bij hem onder Instellingen, bij het sleutel-icoon naast de naam.',k.length);
  mg.disabled=!(n&&new TextEncoder().encode(n).length<=31&&/^[0-9a-f]{64}$/.test(k));
 };
 mn.oninput=mup;
 mk.oninput=()=>{const l=mcLink(mk.value);if(l){mk.value=l.k;if(l.n&&new TextEncoder().encode(l.n).length<=31)mn.value=l.n}mup()};   // a pasted link becomes name + key
 mup();
 mh.onclick=()=>{mb.hidden=!mb.hidden;mh.classList.toggle('up',!mb.hidden);if(!mb.hidden)setTimeout(()=>mn.focus(),50)};
 mg.onclick=async()=>{mg.disabled=true;await dmStart(mn.value.trim(),mkv());mup()};
 const draw=()=>{
  body.innerHTML='';
  body.appendChild(man);
  const f=q.value.trim().toLowerCase(),now=Math.floor(Date.now()/1000);
  const seenN=new Set(),have=[],none=[];
  names.filter(n=>n&&n!==me&&!hasConv(n)&&(!f||n.toLowerCase().includes(f))).forEach(n=>{
   seenN.add(n.toLowerCase());const a=advByName(n);
   if(a)have.push(g=>rowOf(g,n,a.k,_d('advert bekend · {0}',ago(now-a.t))));else none.push(g=>rowOf(g,n,'',''));
  });
  const ads=Object.keys(adv).filter(k=>{const o=adv[k];return o.y===1&&o.n!==me&&!seenN.has(String(o.n).toLowerCase())&&!hasConv(o.n)&&(!f||String(o.n).toLowerCase().includes(f))}).sort((a,b)=>(adv[b].t||0)-(adv[a].t||0));
  const dedup=[],dn=new Set();ads.forEach(k=>{const n=String(adv[k].n).toLowerCase();if(!dn.has(n)){dn.add(n);dedup.push(k)}});
  dedup.slice(0,20).forEach(k=>have.push(g=>rowOf(g,adv[k].n,k,_d('advert bekend · {0}',ago(now-adv[k].t)))));
  sec(_d('Advert ontvangen'),have);
  sec(_d('Nog geen advert'),none);
  const typed=q.value.trim();
  if(typed&&typed.length<=31&&!have.length&&!none.length&&!hasConv(typed)){
   const h=document.createElement('div');h.className='nbh';h.textContent=_d('Niet gevonden');body.appendChild(h);
   const g=document.createElement('div');g.className='nbg';body.appendChild(g);
   rowOf(g,typed,'','');
  }
  if(!have.length&&!none.length&&!typed){
   const e=document.createElement('div');e.className='nbt';e.textContent=_d('Er zijn nog geen namen om uit te kiezen. Zodra je node iemand in een groep of via een advert hoort, staat die hier. Je kunt ook hierboven een naam typen.');body.appendChild(e);
  }
  const t=document.createElement('div');t.className='nbt cfh';
  t.innerHTML='<b>'+_d('Zo werkt het:')+'</b> '+_d('je kunt pas schrijven als jullie allebei elkaars advert hebben. Staat er nog geen advert bij, dan kun je toch op Chat tikken: je node wacht dan tot die persoon een advert stuurt. Jouw advert sturen we automatisch mee. Komt een advert niet aan, bijvoorbeeld door filters of omdat hij maar een paar hops ver komt, voer dan hierboven naam en sleutel zelf in.');
  body.appendChild(t);ovHints();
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
 if(k(d)===k(y))return _d('gisteren');
 return n-d<6*864e5?d.toLocaleDateString(LOCALE(),{weekday:'short'}):d.toLocaleDateString(LOCALE(),{day:'numeric',month:'short'});
}
function setDmView(id){
 dmView=id;document.body.classList.toggle('dmv',!!id);setLim();chips();
}
function openDm(id){
 if(!dmFind(id))return;
 const nw=shownCh!=='@'+id&&dmUn(dmFind(id))>0,cov=!!ddType&&!wide();
 setDmView(id);closeDD(nw);showChannel('@'+id,cov);dmMark();stick=true;
}
function leaveDm(){
 if(!dmView)return;
 setDmView('');showChannel(cur.ch||'');
}
async function dmDel(c){
 try{const r=await fetch('/api/conv',{method:'POST',body:new URLSearchParams(c.id?{op:'del',id:c.id}:{op:'del',n:c.n})});if(!r.ok)throw new Error(await r.text())}
 catch(e){alert(e.message||_d('Verwijderen mislukt'));return}
 dm.c=dm.c.filter(x=>x!==c);delete dmr[c.id];if(alias[c.id]){delete alias[c.id];try{localStorage.setItem('dwst_alias',JSON.stringify(alias))}catch(e){}}delete rm['@'+c.id];delete hist['@'+c.id];
 try{localStorage.removeItem('dwst.h.@'+c.id)}catch(e){}   // the copy on this phone goes too
 try{localStorage.setItem('dwst_dmr',JSON.stringify(dmr))}catch(e){}
 dmInfo='';if(dmView===c.id)leaveDm();
 chips();if(ddType)buildDD();setTimeout(dmLoad,700);   // from the contact card the list is closed: nothing to redraw
}
async function dmRetry(el,b){
 const x=el.dataset.x;if(!x||!dmView||Date.now()<rsLock)return;
 rsLock=Date.now()+2000;b.disabled=true;rsFree();
 try{
  const r=await fetch('/api/dm',{method:'POST',body:new URLSearchParams({id:dmView,text:x,mid:el.dataset.i||'',t:Math.floor(Date.now()/1000)})});
  if(!r.ok){if(r.status!==429)alert(await r.text());return}
  b.textContent='✓';stick=true;fast=Date.now()+30000;poll();setTimeout(poll,150);setTimeout(poll,400);setTimeout(poll,900);
 }catch(e){b.disabled=false}
}
const dmMode=()=>wide()?wideDm:ddType==='dm';
function dmTabs(dd){   // laptop: the two lists share the left column, so the choice sits at the top of it
 const bar=document.createElement('div');bar.className='dmtabs';
 const mk=(txt,n,on,f)=>{const b=document.createElement('button');b.type='button';b.className='dmtab'+(on?' on':'');chBadge(b,txt,n,false);b.classList.toggle('on',on);b.onclick=f;return b};
 bar.appendChild(mk(_d('Groepen'),groupsUnread(),!wideDm,()=>{if(wideDm){wideDm=false;infoOpen=null;dmInfo='';buildDD()}}));
 bar.appendChild(mk(_d('Berichten'),dmUnreadTotal(),wideDm,()=>{if(!wideDm){wideDm=true;infoOpen=null;dmInfo='';buildDD();refreshSeen()}}));
 const w=document.createElement('div');w.className='dmtw';w.appendChild(bar);dd.insertBefore(w,dd.firstChild);   // the tabs stay put, only the list under them scrolls
}
function switchDD(t){   // phone: from the group list to the message list and back, without closing the sheet
 if(wide()||ddType===t||(ddType!=='ch'&&ddType!=='dm'))return;
 ddType=t;infoOpen=null;dmInfo='';ddQ='';
 if(t==='ch'){ddRank={};(seen.ch||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})}
 ddTouched=false;chips();buildDD();$('dd').scrollTop=0;refreshSeen();
}
/* Groepen and Berichten lie next to each other, like two pages: the one slides out while the other slides in, with a tap and with a swipe.
   The page that is not the real list (#dd) is a picture of it (.ddgh), only there while something moves. */
let pgT=0,ddHold=false;   // ddHold: a finger is on the list, so do not draw it again (that would take the touch away)
const pgSide=t=>t==='dm'?-1:1;   // the way the pages move to get to t
function pgAdd(g){g.classList.add('ddgh');g.classList.remove('out');g.setAttribute('aria-hidden','true');g.style.animation=g.style.transition='none';g.style.opacity='';$('dd').after(g);return g}
function pgEnd(){   // the pictures go, the real list lies where it belongs
 clearTimeout(pgT);ddHold=false;document.body.classList.remove('swp');
 const l=document.querySelectorAll('.ddgh');if(!l.length)return;
 l.forEach(g=>g.remove());const d=$('dd');d.style.transition=d.style.transform='';
}
function pgPeek(t){   // a swipe starts: a picture of the other list, next to this one
 pgEnd();const g=pgAdd($('dd').cloneNode(false)),k=[ddType,ddRank,infoOpen,dmInfo,ddQ];
 ddType=t;infoOpen=null;dmInfo='';ddQ='';
 if(t==='ch'){ddRank={};(seen.ch||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})}
 try{if(t==='dm')buildDm(g);else buildInto(t,g)}finally{[ddType,ddRank,infoOpen,dmInfo,ddQ]=k}
 ddHold=true;document.body.classList.add('swp');return g;
}
function pgGo(t,x){   // to the other list; x: how far the finger already moved the pages
 if(ddType===t)return;
 const d=$('dd'),top=d.scrollTop,s=pgSide(t),W=innerWidth;pgEnd();
 if(RM()){d.style.transition=d.style.transform='';switchDD(t);return}
 const g=pgAdd(d.cloneNode(true));g.querySelectorAll('.ani').forEach(e=>e.classList.remove('ani'));g.scrollTop=top;
 switchDD(t);
 d.style.animation=d.style.transition='none';d.style.transform='translateX('+(x-s*W)+'px)';g.style.transform='translateX('+x+'px)';void d.offsetWidth;
 d.style.transition=g.style.transition='transform .3s cubic-bezier(.2,.9,.25,1)';d.style.transform='translateX(0)';g.style.transform='translateX('+s*W+'px)';
 pgT=setTimeout(pgEnd,320);
}
function advRows(dd){   // adverts live under the conversations: send yours, look at the ones this phone has heard
 const h=document.createElement('div');h.className='ddh glh';h.appendChild(document.createElement('span')).textContent=_d('Adverts');dd.appendChild(h);
 const g=document.createElement('div');g.className='ddg';dd.appendChild(g);
 const row=(label,fn,cnt)=>{
  const r=document.createElement('div');r.className='ddr';
  const b=document.createElement('button');b.type='button';b.className='ddp';b.style.cssText='display:flex;align-items:center;gap:10px';
  const t=document.createElement('span');t.textContent=label;b.appendChild(t);
  const s=document.createElement('span');s.style.cssText='margin-left:auto;color:var(--mut);font-size:15px';if(cnt)s.className='advcnt';b.appendChild(s);
  if(cnt){const c=document.createElement('span');c.innerHTML=CHEV_IC;c.style.cssText='color:var(--mut);display:flex;transform:rotate(-90deg)';b.appendChild(c)}
  b.onclick=()=>fn(b,s);r.appendChild(b);g.appendChild(r);
 };
 row(_d('Mijn advert versturen'),async(b,s)=>{b.disabled=true;s.textContent=(await sendAdv())?_d('Verstuurd ✓'):_d('Mislukt');setTimeout(()=>{s.textContent='';b.disabled=false},3000)},false);
 row(_d('Mijn contactlink kopiëren'),async(b,s)=>{
  b.disabled=true;
  let hex=cardHex&&Date.now()-cardT<600000?cardHex:'',ok=false;
  if(hex)ok=await copyTxt('meshcore://'+hex);   // ready already: copied inside the tap, which iOS insists on
  else{s.textContent='…';await cardFetch();hex=cardHex;if(hex)ok=await copyTxt('meshcore://'+hex)}
  if(hex&&!ok)showCard(hex);
  s.textContent=ok?_d('Gekopieerd ✓'):hex?'':_d('Mislukt');setTimeout(()=>{s.textContent='';b.disabled=false},3000);
 },false);
 row(_d('Adverts bekijken'),()=>{if(!ovOpen)ovBack=ddType||'';openAdv()},true);
 advCount();
 if((!cardHex||Date.now()-cardT>300000)&&Date.now()-cardTry>60000)cardFetch();   // have it ready before the tap
 const n=document.createElement('div');n.className='ddf';n.textContent=_d('Met een advert kunnen anderen jouw naam en sleutel vinden, en alleen dan kunnen ze je een privébericht sturen. Bij een nieuw gesprek sturen we hem automatisch mee.');dd.appendChild(n);n.style.display='none';return n;   // shown with the (i) at the top of the list
}
function buildDm(dd){
 const keep=dd.scrollTop;
 dd.innerHTML='';
 const h=document.createElement('div');h.className='ddh glh';h.appendChild(document.createElement('span')).textContent=_d('Gesprekken');
 const nb=document.createElement('button');nb.type='button';nb.className='dmnew';nb.textContent=_d('+ Nieuw bericht');nb.onclick=openNew;const hr=document.createElement('span');hr.className='hr';hr.appendChild(nb);h.appendChild(hr);dd.appendChild(h);
 const chev=key=>{   // the chevron of a row: opens and closes its menu (key = the conversation, or w:name while waiting)
  const x=document.createElement('button');x.type='button';x.className='dds chev'+(dmInfo===key?' open':'');x.setAttribute('aria-label',_d('Instellingen van dit gesprek'));x.innerHTML=CHEV_IC;x.style.color='var(--mut)';
  x.onclick=()=>{dmInfo=dmInfo===key?'':key;dmArm=0;ddFold(()=>{ddxAnim=!!dmInfo;buildDD()})};
  return x;
 };
 const panel=(c,label,armLabel,text,withPush)=>{   // the menu under a row: (push switch), a delete button that needs two taps, a note
  const ex=document.createElement('div');ex.className='ddx'+(ddxAnim?' ani':'');ddxAnim=false;const ei=document.createElement('div');ei.className='ddxi';ex.appendChild(ei);
  const d=document.createElement('button');d.type='button';d.className='dmdel';d.textContent=label;
  d.onclick=()=>{
   if(Date.now()-dmArm>4000){dmArm=Date.now();d.classList.add('arm');d.textContent=armLabel;return}
   dmDel(c);
  };
  if(withPush){   // same place and look as the group menu: notifications in this browser, and push for this conversation, each on or off
   const pg=document.createElement('div');pg.className='grp';
   const nr=document.createElement('div');nr.className='shr';
   nr.appendChild(document.createElement('span')).textContent=_d('Meldingen');
   const nl=document.createElement('label');nl.className='sw';const ni=document.createElement('input');ni.type='checkbox';ni.checked=!ntMuted('@'+c.id);nl.appendChild(ni);nl.appendChild(document.createElement('span')).className='sl';
   nr.appendChild(nl);pg.appendChild(nr);
   ni.onchange=()=>{ntMute('@'+c.id,!ni.checked);ntInit=false;ntCheck()};
   ei.appendChild(pg);
  }
  if(withPush&&push.on){
   const pg=document.createElement('div');pg.className='grp';const pr=document.createElement('div');pr.className='shr';
   pr.appendChild(document.createElement('span')).textContent='Push';
   const pl=document.createElement('label');pl.className='sw';const pi=document.createElement('input');pi.type='checkbox';pi.checked=('@'+c.id in push.g?push.g['@'+c.id]:1)!==0;pl.appendChild(pi);pl.appendChild(document.createElement('span')).className='sl';
   pr.appendChild(pl);pg.appendChild(pr);ei.appendChild(pg);
   pi.onchange=async()=>{const v=pi.checked?1:0;try{const r=await fetch('/api/pushmode',{method:'POST',body:new URLSearchParams({k:'@'+c.id,m:String(v)})});if(!r.ok)throw 0;push.g['@'+c.id]=v}catch(e){pi.checked=!v}};
  }
  ei.appendChild(d);
  const nt=document.createElement('div');nt.className='dmnote';nt.textContent=text;ei.appendChild(nt);
  return ex;
 };
 const hl=c=>{const a=histGet('@'+c.id);return a.length?a[a.length-1]:null};   // the node forgets messages at a restart; this phone keeps a copy, so the list can still show the last one
 const ht=c=>c.t||(hl(c)||{}).t||0;
 const cs=dm.c.filter(c=>c.p===0).sort((a,b)=>ht(b)-ht(a));
 if(cs.length){
  const g=document.createElement('div');g.className='ddg';dd.appendChild(g);
  cs.forEach(c=>{
   const r=document.createElement('div');r.className='ddr dmrow'+(c.id===dmView?' cur':'');r.style.setProperty('--h',hue(c.n));
   const b=document.createElement('button');b.type='button';b.className='ddp dmp';
   const av=document.createElement('div');av.className='dmav';av.textContent=initial(dmShow(c));
   const bd=document.createElement('div');bd.className='dmb';
   const nm=document.createElement('div');nm.className='dmn';nm.textContent=dmShow(c);
   const px=document.createElement('div');px.className='dmx';
   const noName=x=>{const i=x.indexOf(': ');return i>0&&i<40?x.slice(i+2):x};   // the phone keeps "name: text"; the preview is the text alone, like the node sends it
   const last=c.lx!==undefined&&(c.lx||c.l);   // the last message is known
   const hh=last?null:hl(c);
   px.textContent=last?(c.lk===1?(c.lf?_d('Mislukt: '):c.ls>=2?'✓✓ ':'✓ '):'')+c.lx:hh?(hh.k!==1?'':hh.s>=2?'✓✓ ':hh.f?_d('Mislukt: '):hh.s?'✓ ':_d('Jij: '))+noName(hh.x):(c.c?'':_d('Nog geen berichten'));if(c.lk===1&&c.lf&&last)px.classList.add('bad');
   bd.appendChild(nm);bd.appendChild(px);
   const mt=document.createElement('div');mt.className='dmt';
   mt.appendChild(document.createElement('span')).textContent=dmWhen(ht(c));
   const u=dmUn(c);
   if(u>0){const bb=document.createElement('span');bb.className='cb';bb.textContent=u>99?'99+':u;mt.appendChild(bb)}
   b.appendChild(av);b.appendChild(bd);b.appendChild(mt);
   b.onclick=()=>openDm(c.id);
   r.appendChild(b);
   r.appendChild(chev(c.id));
   g.appendChild(r);
   if(dmInfo===c.id)g.appendChild(panel(c,_d('Gesprek verwijderen'),_d('Tik nogmaals om te verwijderen'),_d('De berichten van dit gesprek verdwijnen uit de node en van deze telefoon. Je kunt later opnieuw een gesprek met deze persoon beginnen.'),true));
  });
 }else if(!dm.c.some(c=>c.p===1)){
  const e=document.createElement('div');e.className='ddf';e.textContent=_d('Nog geen gesprekken. Tik op + Nieuw bericht om er een te beginnen.');dd.appendChild(e);
 }
 dm.c.filter(c=>c.p===1).forEach(c=>{   // waiting for the advert of this person
  const w=document.createElement('div');w.className='dmwait';
  const r=document.createElement('div');r.className='ddr dmrow';r.style.setProperty('--h',hue(c.n));
  const b=document.createElement('div');b.className='ddp dmp';
  const av=document.createElement('div');av.className='dmav gr';av.textContent=initial(c.n);
  const bd=document.createElement('div');bd.className='dmb';
  const nm=document.createElement('div');nm.className='dmn';nm.textContent=c.n;
  const px=document.createElement('div');px.className='dmx wt';px.textContent=_d('Wacht op advert van {0}…',c.n);
  bd.appendChild(nm);bd.appendChild(px);b.appendChild(av);b.appendChild(bd);r.appendChild(b);
  const key='w:'+c.n;
  r.appendChild(chev(key));w.appendChild(r);
  if(dmInfo===key)w.appendChild(panel(c,_d('Niet meer wachten'),_d('Tik nogmaals om te stoppen'),_d('De node luistert naar een advert van {0}. Zodra die binnenkomt wordt dit een gewoon gesprek.',c.n),false));
  dd.appendChild(w);
 });
 const advNote=advRows(dd);
 const note=document.createElement('div');note.className='ddf';
 note.textContent=_d('De node houdt berichten alleen in het werkgeheugen (weg na een herstart); deze telefoon bewaart een kopie van je gesprekken. De gesprekken zelf (naam en sleutel) blijven op de node bewaard. Maximaal {0} gesprekken.',(dm.max||6));
note.style.display='none';h.after(note);hr.appendChild(hbtnQ('dm',note,advNote));
 dd.scrollTop=keep;
}
function ago(a){return a<0?'':a<60?_d('zojuist'):a<3600?_d('{0} min geleden',Math.floor(a/60)):a<172800?_d('{0} u geleden',Math.floor(a/3600)):_d('{0} d geleden',Math.floor(a/86400))}
function toggleFav(t,n){
 const f=favs[t],i=f.indexOf(n);
 if(i>=0)f.splice(i,1);else f.unshift(n);
 if(f.length>20)f.length=20;
 saveFavs();chips();
}
let swHold=null;
let swP=Promise.resolve();   // the switch that is under way (never rejects); sending waits for it
function swPost(b){const p=swPost1(b);swP=p.catch(()=>{});return p}
async function swPost1(b){   // the node takes one switch at a time: when it is busy (429) try once more
 let r=await fetch('/api/switch',{method:'POST',body:new URLSearchParams(b)});
 if(r.status===429){await new Promise(z=>setTimeout(z,400));r=await fetch('/api/switch',{method:'POST',body:new URLSearchParams(b)})}
 return r
}
async function doSwitch(t,n,typed){
 if(t=='ch'){   // at once: close the list and show the channel from what this phone already has; the node follows in the background
  markSeen();   // the channel you leave counts as read up to the last known count
  const nw=(dmView||n!==shownCh)&&fresh(n)>0;
  const prev=cur.ch,cov=!!ddType&&!wide();
  if(dmView)setDmView('');
  cur.ch=n;cur.rg=rgOf(n);swHold={n,until:Date.now()+6000};chips();closeDD(nw);showChannel(n,cov);
  let r=null,msg='';
  try{r=await swPost({channel:n});if(!r.ok)msg=await r.text()}catch(e){msg=_t('e.noconn2')}
  if(msg){swHold=null;if(cur.ch===n){cur.ch=prev;cur.rg=rgOf(prev);chips();showChannel(prev)}alert(msg);return}
  addWatch(t,n);
  fast=Date.now()+8000;setTimeout(poll,300);setTimeout(state,900);refreshSeen();
  return;
 }
 const r=await swPost(t=='ch'?{channel:n}:dmView?{scope:n,defset:1}:{scope:n||'-',scopeset:1,for:cur.ch});   // a region is for the open group; in a private conversation it is the default region
 if(!r.ok){alert(await r.text());return}
 addWatch(t,n);   // every channel/region you switch to is remembered and listened for from now on
 if(t=='rg'){if(dmView)cur.ds=n;else{cur.rg=n;cur.gs[cur.ch]=n}}else cur[t]=n;
 chips();closeDD();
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
const X_IC='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M7 7l10 10M17 7L7 17"/></svg>';
const AT_IC='<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M8 12a4 4 0 1 0 8 0a4 4 0 1 0 -8 0"/><path d="M16 12v1.5a2.5 2.5 0 0 0 5 0v-1.5a9 9 0 1 0 -5.5 8.28"/></svg>';
const INFO_IC='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M9.6 9.6a2.45 2.45 0 1 1 3.6 2.15c-.8 .45 -1.2 .95 -1.2 1.85"/><circle cx="12" cy="16.6" r=".65" fill="currentColor"/></svg>';
const LOCK_IC='<svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-2px;margin-left:6px"><rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V7a4 4 0 0 1 8 0v4"/></svg>';
const CHEV_IC='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M6 9l6 6 6-6"/></svg>';
let ddQ='';   // which list has its explanation open: the list is drawn again every few seconds, the text must stay while you read
function hbtnQ(key,...t){const b=hbtn(...t);if(ddQ===key)b.onclick();b.addEventListener('click',()=>{ddQ=t[0].style.display==='none'?'':key});return b}
function hbtn(target,...more){   // small (i) that shows or hides a help text
 const b=document.createElement('button');b.type='button';b.className='hib';b.innerHTML=INFO_IC;b.setAttribute('aria-label',_d('Uitleg'));
 b.onclick=()=>{const show=target.style.display==='none';[target,...more].forEach(x=>{x.style.display=show?'':'none'});b.style.color=show?'var(--acc)':'';};
 return b;
}
const IC=d=>'<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round">'+d+'</svg>';
const COPY_IC=IC('<rect x="9" y="9" width="11" height="11" rx="2.5"/><path d="M5 15V6.5A2.5 2.5 0 0 1 7.5 4H15"/>');
const TRASH_IC=IC('<path d="M4 7h16M10 11v6M14 11v6"/><path d="M6 7l1 12.2A1.8 1.8 0 0 0 8.8 21h6.4a1.8 1.8 0 0 0 1.8-1.8L18 7M9 7V4.6c0-.3.3-.6.6-.6h4.8c.3 0 .6.3.6.6V7"/>');
const CHECK_HAND='<svg width="23" height="23" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-5px;margin-left:8px;color:var(--acc)"><path d="M4.2 13.2c1.7 1.3 3.2 3 4.4 5 2-4.8 6-10.2 11.6-14.4"/></svg>';
const CHECK_IC='<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" style="vertical-align:-3px;margin-left:8px"><path d="M5 12.5l4.5 4.5L19 7"/></svg>';
let privCh=new Set(),infoOpen=null,ddxAnim=false;
function mk(tag,cls,txt){const e=document.createElement(tag);if(cls)e.className=cls;if(txt!=null)e.textContent=txt;return e}
function closeInfo(){infoOpen=null}
let ddFt=0;
function ddFold(f){   // the open part folds shut first, then the list is drawn again
 clearTimeout(ddFt);
 const x=[...document.querySelectorAll('.ddx')];
 if(!x.length||RM()){f();return}
 x.forEach(e=>{e.classList.remove('ani');e.classList.add('shut');const p=e.previousElementSibling,c=p&&p.querySelector('.chev');if(c)c.classList.remove('open')});
 ddFt=setTimeout(()=>{if(ddType||wide())f()},170);
}
function openInfo(t,n){   // the settings of a channel or region unfold inside the list, under their own row
 infoOpen=infoOpen&&infoOpen.t===t&&infoOpen.n===n?null:{t,n};ddFold(()=>{ddxAnim=!!infoOpen;buildDD()});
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
   row(g,_d('Push bij @naam'),lb);
   c.onchange=async()=>{const v=c.checked?2:0;try{const r=await fetch('/api/pushmode',{method:'POST',body:new URLSearchParams({k:n,m:String(v)})});if(!r.ok)throw 0;push.g[n]=v}catch(e){c.checked=!c.checked}};
  };
  const ntRow=g=>{const lb=mk('label','sw'),c=document.createElement('input');c.type='checkbox';c.checked=!ntMuted(n);lb.appendChild(c);lb.appendChild(mk('span','sl'));row(g,_d('Meldingen'),lb);c.onchange=()=>{ntMute(n,!c.checked);ntInit=false;ntCheck()}};   // only for groups; regions have no messages of their own
  if(t==='ch'&&n==='public'){   // fixed key: nothing to set, only on or off
   const g1=grp(),here=cur.ch==='public';
   const lb=mk('label','sw'),cb=document.createElement('input');cb.type='checkbox';cb.checked=!favs.off.includes('public')||here;cb.disabled=here;lb.appendChild(cb);lb.appendChild(mk('span','sl'));
   row(g1,_d('Ingeschakeld'),lb);
   ntRow(g1);pushRow(g1);
   cb.onchange=()=>{
    favs.off=favs.off.filter(x=>x!=='public');
    if(!cb.checked)favs.off.push('public');
    saveFavs();buildDD();
   };
   body.appendChild(mk('p','shf',here?_d('Je zit nu in deze groep. Kies eerst een andere groep om het uit te schakelen.'):_d('Uitgeschakeld: berichten van public worden niet meer bewaard of geteld. De groep blijft in de lijst staan om het weer aan te zetten.')));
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
   if(priv){   // key, copy and wipe only show while the switch is on (switch it on and the node makes the key)
    const glk=mk('div','gl glh');glk.appendChild(mk('span',null,_d('Sleutel')));
    const help=mk('p','shf hlp',_d('Wie deze sleutel heeft, kan meelezen en schrijven in deze groep. Tik op de sleutel om een andere in te voeren. Met de prullenbak wis je hem; daarna is de groep niet meer privé.'));
    help.style.display='none';glk.appendChild(hbtn(help));body.appendChild(glk);body.appendChild(help);
    const g2=grp();
    const fmt=k=>k.length===32?k.slice(0,8)+' '+k.slice(8,16)+'\n'+k.slice(16,24)+' '+k.slice(24):k;
    const kr=mk('div','shkr');g2.appendChild(kr);
    const ta=document.createElement('textarea');ta.className='kin';ta.rows=2;ta.wrap='off';
    ta.setAttribute('autocapitalize','off');ta.setAttribute('autocorrect','off');ta.autocomplete='off';ta.spellcheck=false;
    ta.placeholder=_d('Sleutel plakken…');
    ta.value=fmt(key);
    kr.appendChild(ta);
    const foot=mk('p','shf',note);foot.style.display=note?'':'none';
    body.appendChild(foot);
    const commit=async()=>{
     const v=ta.value.replace(/\s/g,'').toLowerCase();
     if(v===''||v===key){ta.value=fmt(key);return}
     if(!/^[0-9a-f]{32}$/.test(v)){foot.textContent=_d('Een sleutel heeft 32 tekens: cijfers 0-9 en letters a-f.');foot.style.display='';foot.classList.add('err');return}
     try{await keyCall(n,v);privCh.add(n);if(keyChanged(n))return;note=_d('Sleutel opgeslagen.')}catch(e){note=e.message}
     draw();
    };
    ta.onchange=commit;
    ta.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();ta.blur()}};
    const ic=mk('div','kic');kr.appendChild(ic);
    const kbtn=(svg,label,fn)=>{const b=mk('button','kb');b.type='button';b.innerHTML=svg;b.setAttribute('aria-label',label);b.onclick=fn;ic.appendChild(b);return b};
    const say=(m,err)=>{foot.classList.toggle('err',!!err);foot.textContent=m;foot.style.display=m?'':'none'};
    // copy it, or wipe it (tap twice; afterwards the group is no longer private)
    const cpy=kbtn(COPY_IC,_d('Kopieer sleutel'),()=>{copyTxt(key);cpy.innerHTML=CHECK_IC;cpy.firstChild.style.margin='0';setTimeout(()=>{cpy.innerHTML=COPY_IC},1500)});
    const del=kbtn(TRASH_IC,_d('Sleutel wissen'),async()=>{
     if(Date.now()-armKey>4000){armKey=Date.now();del.classList.add('arm');say(_d('Tik nogmaals om de sleutel te wissen. Zonder sleutel kun je deze groep niet meer lezen, tenzij je de sleutel opnieuw invoert.'));setTimeout(()=>del.classList.remove('arm'),4000);return}
     try{await keyCall(n,'');privCh.delete(n);if(keyChanged(n))return;note=''}catch(e){note=e.message}
     draw();
    });
   }
  }
  if(!(t==='ch'&&n==='public')){
   body.appendChild(mk('div','gl',''));
   {
    const g3=grp();
    const d=row(g3,t==='ch'?_d('Groep verwijderen'):_d('Regio verwijderen'),null,'shd');
    d.onclick=async()=>{
     if(Date.now()-armDel>4000){armDel=Date.now();d.firstChild.textContent=_d('Tik nogmaals om te wissen');return}
     const here=n===cur[t];   // you are in it: step out first (a group goes to another group you have, or public if there is none; a region to no scope), afterwards the list opens so you can pick another
     if(here){
      closeInfo();
      const alt=t==='ch'?([...favs.ch,...favs.wl.ch].find(x=>x!==n&&!isOff(x))||'public'):'';   // another group you have; public only when there is none (public switched off stays off as long as another group exists)
      if(t==='ch'&&dmView){cur.ch=alt;try{await swPost({channel:alt})}catch(e){}}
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
   if(need>0)dd.scrollTo({top:Math.min(dd.scrollTop+need,r.offsetTop-8),behavior:SM()});
  },280);
 });
}
/* the list: on a phone one sheet; on a laptop the channels stay on the left and the regions open as a small menu under the region button */
let wrg=false;
function buildDD(){if(ddHold)return;if(dmMode())buildDm($('dd'));else buildInto(ddType,$('dd'));if(wide()){dmTabs($('dd'));const g=$('dd').querySelectorAll(':scope>.ddg');if(g.length)g[g.length-1].classList.add('fill')}if(wrg)buildInto('rg',$('rgp'));}
function closeRg(){wrg=false;document.body.classList.remove('rgopen')}
function buildInto(t,dd){
 const keep=dd.scrollTop;
 dd.innerHTML='';
 const cnt={},age={};
 (seen[t]||[]).forEach(x=>{cnt[x.n]=x.c;age[x.n]=x.a});
 const rk=n=>ddRank[n]===undefined?1e9:ddRank[n];   // newest message first; channels never heard keep their place at the end
 const fav=t=='rg'?[]:[...favs[t]].sort((a,b)=>rk(a)-rk(b));   // regions have no favourites: every region you used or heard is simply listed
 const rgl=t=='rg';   // regions: one list you fill yourself, the same for every group; what was heard on the radio is not listed
 const heard=rgl?[]:Object.keys(cnt).filter(n=>cnt[n]>0&&!fav.includes(n)).sort((a,b)=>rk(a)-rk(b)||cnt[b]-cnt[a]);
 const before=rgl?[]:favs.hd[t].filter(n=>!fav.includes(n)&&!heard.includes(n));
 const wl=rgl?[]:[...new Set(favs.wl[t])].filter(n=>!fav.includes(n)&&!heard.includes(n)&&!before.includes(n));
 const offP=t=='ch'&&isOff('public');
 if(offP)[fav,heard,before,wl].forEach(a=>{const i=a.indexOf('public');if(i>=0)a.splice(i,1)});   // switched off: greyed out at the end of the list
 const shown=new Set([...fav,...heard,...before,...wl]);
 const hide=b=>{b.innerHTML='<svg width="22" height="22" viewBox="0 0 24 24"></svg>';b.style.visibility='hidden';b.disabled=true;return b};   // an invisible button keeps the columns of the rows in line
 const row=n=>{
  const off=t=='ch'&&isOff(n);
  const r=document.createElement('div');r.className='ddr'+(n===cur[t]?' cur':'');
  const b=document.createElement('button');b.type='button';b.className='ddp';
  b.appendChild(document.createTextNode(n||_d('geen regio')));
  if(t==='rg'&&n===(dmView?cur.ds:cur.rg)){const ck=document.createElement('span');ck.innerHTML=CHECK_HAND;b.appendChild(ck)}   // regions: the tick shows which one is active
  if(t==='ch'&&privCh.has(n)){const lk=document.createElement('span');lk.innerHTML=LOCK_IC;lk.style.color='var(--mut)';b.appendChild(lk)}
  const nw=t=='ch'&&n?fresh(n):0;
  if(nw>0){   // regions only limit how far a message goes: nothing to count there. Groups: the count as a purple badge, like on the Groepen | Berichten chips; underneath only when it was heard
   const bd=document.createElement('span'),ls=gone(n);bd.className='cb'+(ls?' ls':'');bd.textContent=nw>99?'99+':nw;
   bd.setAttribute('aria-label',(nw==1?_d('{0} bericht gehoord',nw):_d('{0} berichten gehoord',nw))+(ls?', '+_d('de oudste zijn gewist'):''));
   b.appendChild(bd);
   if(atMe(n)){const at=document.createElement('span');at.className='cat';at.innerHTML=AT_IC;at.setAttribute('role','img');at.setAttribute('aria-label',_d('je bent vermeld'));b.appendChild(at)}
   const ag=ago(age[n]);if(ag){const m=document.createElement('small');m.textContent=ag;b.appendChild(m)}
  }
  const okSw=!lkOn||(t=='ch'?(n==='public'||n===cur.ch||favs.ch.includes(n)):(n===''||n===cur.rg||favs.rg.includes(n)||favs.wl.rg.includes(n)||favs.hd.rg.includes(n)));
  b.onclick=()=>doSwitch(t,n);if(off){b.disabled=true;b.style.opacity='.4'}else if(!okSw){b.disabled=true;b.style.opacity='.4'}r.appendChild(b);
  if(n&&t!='rg'&&!lkOn&&!off){const s=document.createElement('button');s.type='button';s.className='dds';const on=favs[t].includes(n);s.innerHTML=on?STAR_ON:STAR_OFF;s.setAttribute('aria-label',on?_d('Geen favoriet meer'):_d('Favoriet'));s.style.color=on?'var(--fg)':'var(--mut)';s.onclick=()=>{toggleFav(t,n);buildDD()};r.appendChild(s)}
  if(n&&t==='rg'){   // a region of your own list: a cross takes it out of the list; the one in use but not in the list has no cross
   const x=document.createElement('button');x.type='button';x.className='dds';x.style.color='var(--mut)';
   if(!lkOn&&favs.rg.includes(n)){x.setAttribute('aria-label',_d('Uit de lijst halen'));x.innerHTML=X_IC;x.onclick=()=>{favs.rg=favs.rg.filter(y=>y!==n);favs.wl.rg=favs.wl.rg.filter(y=>y!==n);favs.hd.rg=favs.hd.rg.filter(y=>y!==n);saveFavs();buildDD()}}
   else hide(x)
   r.appendChild(x);
  }
  else if(n&&!lkOn){   // info sheet: private key, delete (public: on / off)
   const x=document.createElement('button');x.type='button';x.className='dds';x.setAttribute('aria-label',_d('Instellingen'));x.innerHTML=CHEV_IC;x.classList.add('chev');if(infoOpen&&infoOpen.t===t&&infoOpen.n===n)x.classList.add('open');x.style.color='var(--mut)';x.onclick=()=>openInfo(t,n);r.appendChild(x);
  }
  else if(n){const ph=document.createElement('button');ph.type='button';ph.className='dds';r.appendChild(hide(ph))}
  return r;
 };
 let firstH=null,rgN=null;   // rgN: the line under the default region; opens with the same question mark
 const sec=(title,list)=>{
  if(!list.length)return;
  const h=document.createElement('div');h.className='ddh';h.textContent=title;h.dataset.t=title;dd.appendChild(h);
  if(!firstH)firstH=h;
  const gg=document.createElement('div');gg.className='ddg';dd.appendChild(gg);
  list.forEach(n=>{const r=row(n);gg.appendChild(r);if(infoOpen&&infoOpen.t===t&&infoOpen.n===n)addInfo(gg,r,t,n)});
 };
 if(t=='ch'){   // one card: favourites first, then the other channels, the newest on top
  sec(_d('Groepen'),[...(cur[t]&&!shown.has(cur[t])&&!offP?[cur[t]]:[]),...fav,...heard,...before,...wl,...(offP?['public']:[])]);
 }else{
  const cn=dmView?cur.ds:cur.rg;
  sec(_d('Regio\'s'),['',...favs.rg]);   // the same list in every group: "geen regio" and what you added yourself
  if(cn&&!favs.rg.includes(cn)){const cl=document.createElement('div');cl.className='ddf';cl.textContent=_d('{0} gebruikt {1}, dat niet in je lijst staat.',(dmView?_d('Standaardregio'):_d('Deze groep')),cn);dd.appendChild(cl)}   // outside the list, so the list itself stays identical
 }
 if(t=='ch'&&!fav.length&&!heard.length&&!before.length&&!wl.length){
  const e=document.createElement('div');e.className='ddf';e.textContent=_d('Nog niets gehoord. Zodra er pakketten van een groep binnenkomen, verschijnt die hier vanzelf.');dd.appendChild(e);
 }
 const f=document.createElement('form');f.className='ddn';
 const i=document.createElement('input');i.placeholder=_d('regio toevoegen, bv. nl-ut');i.autocapitalize='off';
 const g=document.createElement('button');g.type='submit';g.textContent=_d('Voeg toe');
 f.appendChild(i);f.appendChild(g);
 f.onsubmit=e=>{e.preventDefault();const n=normN(t,i.value);if(!n)return;
  if(!favs.rg.includes(n)){if(favs.rg.length>=20){alert(_d('De lijst is vol (20 regio\'s). Haal er eerst een weg.'));return}favs.rg.push(n);saveFavs()}   // only added to the list: choosing one is a tap on its row
  i.value='';buildDD()};
 if(!lkOn&&t!=='ch')dd.appendChild(f);   // groups: the + Nieuwe groep button in the heading; regions keep the field
 if(t=='rg'){   // the default region at the bottom: private messages, adverts and groups without a region of their own
  const dh=document.createElement('div');dh.className='ddh';dh.textContent=_d('Standaardregio');dd.appendChild(dh);
  const dg=document.createElement('div');dg.className='ddg';const sl=document.createElement('select');sl.setAttribute('aria-label',_d('Standaardregio'));
  sl.style.cssText='width:100%;background:transparent;border:0;border-radius:0;color:inherit;font:inherit;padding:14px 16px;appearance:none;-webkit-appearance:none';
  [...new Set(['',cur.ds,...favs.rg])].forEach(n=>{const o=document.createElement('option');o.value=n;o.textContent=n||_d('geen regio');sl.appendChild(o)});
  sl.value=cur.ds||'';
  sl.onchange=async()=>{const v=sl.value;try{const r=await swPost({scope:v,defset:1});if(!r.ok){alert(await r.text());sl.value=cur.ds||'';return}}catch(e){alert(_d('Geen verbinding met de node'));sl.value=cur.ds||'';return}cur.ds=v;chips();buildDD();fast=Date.now()+8000;setTimeout(state,900)};
  dg.style.position='relative';const ar=document.createElement('span');ar.innerHTML=CHEV_IC;ar.style.cssText='position:absolute;right:14px;top:0;bottom:0;display:flex;align-items:center;color:var(--mut);pointer-events:none';
  dg.appendChild(sl);dg.appendChild(ar);dd.appendChild(dg);
  const dn=document.createElement('div');dn.className='ddf';dn.style.display='none';rgN=dn;dn.textContent=_d('Voor privéberichten, adverts en groepen zonder eigen regio.');dd.appendChild(dn);
 }
 const nbg=document.createElement('button');nbg.type='button';nbg.className='dmnew';nbg.textContent=_d('+ Nieuwe groep');nbg.onclick=openNewGrp;
 const note=document.createElement('div');note.className='ddf';
 note.textContent=t=='ch'?_d('Je groepen blijven ook op de achtergrond bewaard (max. 8, samen 200 berichten). Is het vol, dan gaat eerst weg wat een telefoon al heeft opgehaald, daarna het oudste van de groep die boven zijn deel zit. Een groep met een ster mag anderhalf keer zoveel berichten houden. Een rood aantal: er zijn ongelezen berichten gewist. Onbekend verkeer: {0}.',seen.oc)
  :_d('Je eigen lijst met regio\'s, voor alle groepen dezelfde. Tik op een regio om hem voor deze groep te kiezen; het kruisje haalt hem uit de lijst. Zonder regio: {0} · andere regio: {1}.',seen.ur,seen.sr);
 if(lkOn)note.textContent=_d('🔒 Vergrendeld: je kunt wisselen tussen de bekende {0}. Nieuwe toevoegen kan pas na unlock.',(t=='ch'?_d('favoriete groepen'):_d('regio\'s')));
 if(firstH&&!lkOn){   // the explanation sits behind a small (i) in the first heading
  firstH.className+=' glh';firstH.textContent='';firstH.appendChild(document.createElement('span')).textContent=firstH.dataset.t||'';
  note.style.display='none';firstH.after(note);
  if(t==='ch'){const rt=document.createElement('span');rt.className='hr';rt.appendChild(nbg);rt.appendChild(hbtnQ('ch',note));firstH.appendChild(rt)}
  else firstH.appendChild(rgN?hbtnQ('rg',note,rgN):hbtnQ('rg',note));
 }else{
  if(t==='ch'&&!lkOn){const w=document.createElement('div');w.className='ddh glh';w.appendChild(document.createElement('span')).textContent=_d('Groepen');w.appendChild(nbg);dd.insertBefore(w,dd.firstChild)}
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
 clearTimeout(ddOut);ddW=false;$('dd').style.pointerEvents='';
 if(document.activeElement===txt)txt.blur();   // the list replaces the chat: the keyboard goes with it
 readFlush();markSeen();ddType=t;document.body.classList.add('ddopen');chips();
 const rank=()=>{ddRank={};(seen[t]||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a})};
 rank();buildDD();ddTouched=false;
 const hh=document.querySelector('header').offsetHeight;
 $('dd').style.top=(hh+10)+'px';$('ddb').style.top=hh+'px';
 if($('dd').style.display!=='block'||$('dd').classList.contains('out')){   // not open yet, or still sliding out
  $('dd').classList.remove('out');$('ddb').classList.remove('out');
  $('dd').style.animation='';$('ddb').style.animation='';
  $('dd').style.display='block';$('ddb').style.display='block';
 }
    // only now the sheet has a height to measure
 await refreshSeen();
 if(ddType===t&&!ddTouched){rank();buildDD()}
}
['touchstart','pointerdown','focusin'].forEach(ev=>$('dd').addEventListener(ev,()=>{ddTouched=true},{passive:true}));
function closeDD(w){   // w: the group you open has new messages: the list stays up until they are drawn below it, so you do not see an old chat that jumps
 if(wide()){closeRg();ddType='ch';infoOpen=null;chips();buildDD();return}
 pgEnd();const was=$('dd').style.display==='block';
 ddType='';infoOpen=null;ddQ='';document.body.classList.remove('ddopen');chips();refreshSeen();renewMark();   // an unfolded channel is folded again for the next time
 clearTimeout(ddOut);
 if(!was){$('dd').style.display='none';$('ddb').style.display='none';return}
 if(w){$('dd').style.pointerEvents='none';ddW=true;ddOut=setTimeout(ddGo,700);return}   // slow connection: do not wait longer than this
 ddGo();
}
let ddW=false;
function ddGo(){   // the list slides out
 ddW=false;clearTimeout(ddOut);$('dd').style.pointerEvents='';
 $('dd').classList.add('out');$('ddb').classList.add('out');
 ddOut=setTimeout(()=>{$('dd').style.display='none';$('ddb').style.display='none';$('dd').classList.remove('out');$('ddb').classList.remove('out')},170);
}
$('bk').onclick=()=>{if(ddType)closeDD();else openDD(dmView?'dm':'ch')};   // in the chat: the list; in a list: back to the chat
$('chRg').onclick=()=>openDD('rg');
$('chCh').onclick=()=>{
 if(dmView&&(wide()||!ddType)){if(!ovOpen)openDmInfo(dmView);return}
 if(ddType==='dm')pgGo('ch',0);else if(ddType==='ch'&&!wide())closeDD();
};   // in a conversation: the name opens the contact card   // the chosen chip again: back to the chat
$('chDm').onclick=()=>{if(ddType==='ch')pgGo('dm',0);else if(ddType==='dm')closeDD()};
$('ddb').onclick=()=>closeDD();

/* sending */
let sending=false;   // one message at a time: a second tap on a slow connection must not send it twice
$('go').onpointerdown=e=>e.preventDefault();   // keep the keyboard open
$('snd').onsubmit=async e=>{
 e.preventDefault();const t=txt.value.trim();if(!t||sending||$('go').disabled)return;
 const g=$('go');g.classList.remove('fly');void g.offsetWidth;g.classList.add('fly');setTimeout(()=>g.classList.remove('fly'),520);   // the arrow flies off and a new one comes in
 sending=true;
 const raw=txt.value,u=dmView?'/api/dm':'/api/send',o=dmView?{id:dmView,text:t}:{text:t,ch:cur.ch};   // ch: the node refuses the message when it is on another group (another phone switched it)
 let r;
 try{
  if(!dmView)await swP;   // a group switch that is still under way goes first, else the message lands in the group you just left
  for(let i=0;i<4;i++){
   o.t=Math.floor(Date.now()/1000);r=await fetch(u,{method:'POST',body:new URLSearchParams(o)});
   if(r.status!==429)break;
   await new Promise(z=>setTimeout(z,400));   // the node is still busy with the switch or the message before this one
  }
 }catch(e){alert(_d('Geen verbinding met de node'));return}finally{sending=false}
 if(r.status===409)state();
 if(r.ok){readAll();txt.value=txt.value.startsWith(raw)?txt.value.slice(raw.length).trimStart():txt.value;grow();ac.hidden=true;stick=true;fast=Date.now()+30000;txt.focus();poll();setTimeout(poll,150);setTimeout(poll,400);setTimeout(poll,900)}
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
txt.addEventListener('input',()=>{if(/\n\s*\n\s*\n/.test(txt.value))txt.value=txt.value.replace(/\n\s*\n\s*\n/g,'\n\n');grow();acUpdate()});
/* Enter: send or a new line. A choice per device; without one a phone gets the new line and a laptop sends. Ctrl/Cmd+Enter always sends, Shift+Enter never does. */
const entOn=()=>{let v=null;try{v=localStorage.getItem('dwst_ent')}catch(e){}return v===null?matchMedia('(hover:hover) and (pointer:fine)').matches:v==='1'};
function entApply(){const on=entOn();$('f_ent').checked=on;txt.setAttribute('enterkeyhint',on?'send':'enter')}   // also the word on the phone's own key
$('f_ent').onchange=()=>{try{localStorage.setItem('dwst_ent',$('f_ent').checked?'1':'0')}catch(e){}txt.setAttribute('enterkeyhint',$('f_ent').checked?'send':'enter')};
entApply();
txt.addEventListener('keydown',e=>{if(e.key==='Enter'&&!e.isComposing&&!e.shiftKey&&(e.ctrlKey||e.metaKey||entOn())){e.preventDefault();$('go').click()}});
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
   In a browser the first 24 px of the screen are left to iOS (its own back swipe). */
(function(){
 let x0=0,y0=0,t0=0,mode='',kind='',row=null,msgEl=null,hint=null,dx=0,ok=false,raf=0,fol=false,busy=false,swT='',ghost=null;   // swT: the list a sideways swipe goes to, ghost: its picture
 const TH=64,rub=m=>m<=TH?m:TH+40*(1-Math.exp(-(m-TH)/40));   // finger and bubble move together, then a smooth resistance
 const EASE='cubic-bezier(.2,.9,.25,1)';
 const reset=()=>{   // the bubble springs back, the round arrow shrinks away
  if(row){row.classList.add('swr');if(msgEl){msgEl.style.transform='';const m=msgEl;setTimeout(()=>{m.style.willChange=''},420)}if(hint){hint.style.transition='transform .25s '+EASE+',opacity .25s';hint.style.opacity=0;const h=hint,r=row;setTimeout(()=>{h.remove();r.classList.remove('swr')},420)}}
  row=null;msgEl=null;hint=null;
 };
 const dd=()=>$('dd'),bd=()=>$('ddb');
 const clean=()=>{pgEnd();const d=dd(),b=bd();[d,b].forEach(e=>{e.style.transition='';e.style.transform='';e.style.opacity=''})};
 const frame=()=>{raf=0;
  if(kind==='reply'){
   if(!msgEl||!hint)return;
   const m=Math.max(0,-dx),p=Math.min(1,m/TH),pull=rub(m);
   row.classList.remove('swr');msgEl.style.willChange='transform';msgEl.style.transform='translateX('+(-pull)+'px)';   // its own layer only while it moves
   hint.style.opacity=p;hint.style.transform='scale('+(.5+.5*p+(m>=TH?.12:0))+')';
   if(hint.classList.contains('on')!==(m>=TH)){hint.classList.toggle('on',m>=TH);hint.style.transition=m>=TH?'transform .16s cubic-bezier(.3,1.6,.5,1),background .12s':'background .12s'}
  }else if(kind==='open'){
   const W=innerWidth,q=Math.max(0,Math.min(dx,W));
   if(!fol){if(q<14)return;fol=true;openDD(dmView?'dm':'ch');const d=dd(),b=bd();d.style.animation='none';b.style.animation='none';d.style.transition=b.style.transition='none'}
   dd().style.transform='translateX('+(q-W)+'px)';bd().style.opacity=q/W;
  }else if(kind==='sw'){
   const W=innerWidth,sd=pgSide(swT),q=sd*Math.max(0,Math.min(sd*dx,W));   // only towards the other list
   if(!fol){if(Math.abs(q)<14)return;fol=true;ghost=pgPeek(swT);dd().style.animation=dd().style.transition='none'}
   dd().style.transform='translateX('+q+'px)';ghost.style.transform='translateX('+(q-sd*W)+'px)';
  }
 };
 const sched=()=>{if(!raf)raf=requestAnimationFrame(frame)};
 const flush=()=>{if(raf){cancelAnimationFrame(raf);raf=0}frame()};
 const finish=commit=>{   // the list sheet follows the finger; here it is let go
  const d=dd(),b=bd(),W=innerWidth;busy=true;
  const free=()=>{busy=false;fol=false;mode='';kind=''};
  if(kind==='open'){
   if(commit){d.style.transition='transform .3s '+EASE;b.style.transition='opacity .3s';d.style.transform='translateX(0)';b.style.opacity=1;setTimeout(()=>{d.style.transition=b.style.transition='';d.style.transform='';b.style.opacity='';free()},330)}
   else{d.style.transition='transform .25s '+EASE;b.style.transition='opacity .25s';d.style.transform='translateX('+(-W)+'px)';b.style.opacity=0;setTimeout(()=>{d.style.display='none';b.style.display='none';clean();d.style.animation='';b.style.animation='';closeDD();free()},270)}
  }else{
   const sd=pgSide(swT),x=sd*Math.max(0,Math.min(sd*dx,W));
   if(commit){pgGo(swT,x);setTimeout(free,330)}
   else{d.style.transition=ghost.style.transition='transform .25s '+EASE;d.style.transform='translateX(0)';ghost.style.transform='translateX('+(-sd*W)+'px)';setTimeout(()=>{pgEnd();buildDD();free()},270)}
  }
 };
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

 const stuck=()=>{const d=dd(),b=bd();return !!(d&&b&&(d.style.transform||d.style.opacity||d.style.transition||b.style.opacity||b.style.transition))};
 const settle=()=>{if(busy)return;reset();mode='';kind='';fol=false;if(stuck())clean()};   // a gesture that never got its end (iOS took the touch, or the app went away mid-swipe) must not leave the sheet shifted
 document.addEventListener('visibilitychange',settle);window.addEventListener('pageshow',settle);window.addEventListener('focus',settle);
 document.addEventListener('touchstart',e=>{
  if(busy)return;
  if(stuck())clean();   // a new touch means the earlier gesture is over
  reset();ok=false;dx=0;mode='';kind='';fol=false;
  if(e.touches.length!==1)return;
  const t=e.touches[0],el=e.target;x0=t.clientX;y0=t.clientY;t0=performance.now();
  if((x0<24&&HIS)||!el.closest||el.closest('input,textarea,#ac'))return;
  if(!ddType&&el.closest('button,a'))return;   // in the list the rows are buttons: a swipe may start on them
  if(ddType&&!wide()){ok=!!el.closest('#dd,#ddb')}
  else{ok=!!el.closest('#list');if(ok)row=el.closest('.row[data-who]')}
 },{passive:true});
 document.addEventListener('touchmove',e=>{
  if(busy||!ok||e.touches.length!==1)return;
  const t=e.touches[0];dx=t.clientX-x0;const dy=t.clientY-y0;
  if(!mode){
   if(Math.abs(dx)<10&&Math.abs(dy)<10)return;
   mode=Math.abs(dx)>Math.abs(dy)*1.5?'h':'v';
   if(mode==='h'){
    if(row&&dx<0){kind='reply';hint=document.createElement('div');hint.className='swh';hint.textContent='\u21a9';row.appendChild(hint);msgEl=row.querySelector('.msg')}
    else if(!wide()&&!ddType&&dx>0)kind='open';
    else if(!wide()&&((ddType==='ch'&&dx<0)||(ddType==='dm'&&dx>0))){kind='sw';swT=ddType==='ch'?'dm':'ch'}
   }
  }
  if(mode==='h'&&kind)sched();
 },{passive:true});
 document.addEventListener('touchend',()=>{
  if(busy)return;
  if(!ok||mode!=='h'||!kind){reset();return}
  flush();
  const v=Math.abs(dx)/Math.max(1,performance.now()-t0);
  if(kind==='reply'){
   const r=row,go=hint&&-dx>=TH;
   if(go&&r&&r.dataset.who){reply(r.dataset.who,r.dataset.q);if(hint){hint.style.transition='transform .25s,opacity .25s';hint.style.transform='scale(1.5)'}}
   reset();mode='';kind='';return;
  }
  const q=kind==='sw'?Math.max(0,pgSide(swT)*dx):Math.max(0,dx),commit=q>=TH*1.4||(q>=40&&v>.45);
  if(!fol){   // a very quick flick: no frame followed it, do it the plain way
   if(commit){if(kind==='open')openDD(dmView?'dm':'ch');else pgGo(swT,0)}
   mode='';kind='';return;
  }
  finish(commit);
 },{passive:true});
 document.addEventListener('touchcancel',()=>{if(busy)return;if(fol)finish(false);else{reset();mode='';kind=''}},{passive:true});
})();

/* home screen app on the iPhone: a swipe from the left edge closes the settings or a tool, or goes one step back inside them. iOS did this itself, but with its own movement on top of ours */
if(!HIS)(function(){
 let el=null,x0=0,y0=0,t0=0,dx=0,on=false,deep=false,under=false,busy=false;
 const EASE='cubic-bezier(.2,.9,.25,1)';
 const mv=()=>{el.style.transform='translateX('+(deep?60*(1-Math.exp(-dx/90)):dx)+'px)'};
 document.addEventListener('touchstart',e=>{
  if(busy)return;el=null;on=false;dx=0;
  const t=e.touches[0];if(e.touches.length!==1||t.clientX>=28||wide()||document.querySelector('.rpop')||document.body.classList.contains('lgnon'))return;
  el=[$('con'),$('ov')].find(x=>x.style.display==='flex')||null;x0=t.clientX;y0=t.clientY;t0=performance.now();
 },{passive:true});
 document.addEventListener('touchmove',e=>{
  if(busy||!el||e.touches.length!==1)return;
  const t=e.touches[0],y=Math.abs(t.clientY-y0);dx=Math.max(0,t.clientX-x0);
  if(!on){
   if(dx<10&&y<10)return;
   if(dx<=y*1.5){el=null;return}
   on=true;deep=el.id==='ov'&&(ovMode==='idn'||ovMode==='cfg'&&!!rpCur&&!$('rp').hidden);
   if(document.activeElement)document.activeElement.blur();
   el.style.animation=el.style.transition='none';
   under=el.id==='ov'&&!deep&&!!ovBack&&!ddType;if(under){openDD(ovBack);$('dd').style.animation=$('ddb').style.animation='none'}   // the list you came from already lies underneath
  }
  mv();
 },{passive:true});
 const end=ok=>{
  if(busy||!el)return;if(!on){el=null;return}
  const o=el,go=ok&&(dx>=90||dx>=40&&dx/Math.max(1,performance.now()-t0)>.45),out=go&&!deep;busy=true;
  if(go&&deep)$('ovx').onclick();
  o.style.transition='transform .25s '+EASE;o.style.transform=out?'translateX(100%)':'translateX(0)';
  setTimeout(()=>{
   if(out){if(o.id==='con')conClose(true);else hideOv(true)}else if(under)closeDD();
   o.style.transform=o.style.transition=o.style.animation='';el=null;on=false;busy=false;
  },260);
 };
 document.addEventListener('touchend',()=>end(true),{passive:true});document.addEventListener('touchcancel',()=>end(false),{passive:true});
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
/* a field in a sheet (settings, new message, ...) on a phone: the sheet keeps its height and the keyboard simply slides over it.
   It gets extra room at the bottom, and it scrolls once, only when the field would end up behind the keyboard. */
const inSheet=e=>!wide()&&$('ovc').contains(e)&&!e.closest('.term');   // the repeater terminal fits itself
let shKb=0,shT=0,shAt=0,shTo=-1;
function sheetPad(kb){
 const o=$('ovc');clearTimeout(shT);
 if(kb>80){shKb=kb;o.style.paddingBottom=(kb+28)+'px';return}
 if(!shKb)return;
 const off=()=>{shKb=0;o.style.paddingBottom=''},mx=Math.max(0,o.scrollHeight-shKb-o.clientHeight);
 if(o.scrollTop>mx+1){o.scrollTo({top:mx,behavior:SM()});shT=setTimeout(off,400)}else off();   // first back to where the sheet ends, then the extra room goes: no jump
}
function reveal(t){
 if(!shKb||performance.now()-shAt>1000)return;   // only right after the tap: after that the scrolling is yours
 const o=$('ovc'),q=(t.closest('.fl')||t).getBoundingClientRect(),b=o.getBoundingClientRect(),lo=b.top+8,hi=b.bottom-shKb-60;
 const d=q.bottom>hi?Math.min(q.bottom-hi,q.top-lo):q.top<lo?q.top-lo:0,to=Math.round(o.scrollTop+d);
 if(!d||Math.abs(to-shTo)<3)return;
 shTo=to;o.scrollTo({top:to,behavior:SM()});
}
function fit(){
 // iOS can keep the old, short height of the keyboard after the app was away: with no field in focus no keyboard is up, so the whole window counts
 const ae=document.activeElement,typing=!!(vv&&ae&&/^(INPUT|TEXTAREA|SELECT)$/.test(ae.tagName));
 const sh=typing&&inSheet(ae),h=typing&&!sh?vv.height:innerHeight,top=typing?vv.offsetTop:0,ox=vv?Math.round(vv.offsetLeft):0;
 document.body.style.height=h+'px';document.body.style.top=top+'px';
 document.body.style.left=ox?ox+'px':'';document.body.style.right=ox?-ox+'px':'';   // the view was pushed sideways (a zoom after typing): follow it back
 window.scrollTo(0,0);
 sheetPad(sh&&vv.scale<1.05?Math.max(0,Math.round(innerHeight-vv.height)):0);if(sh)reveal(ae);
 follow(450);
}
addEventListener('scroll',()=>window.scrollTo(0,0));
// after "Opslaan en herstarten": a calm screen; the page reloads by itself as soon as the node answers again
function rsScreen(){
 document.body.style.cssText='height:100%;top:0';
 document.body.innerHTML='<div class="rs"><div class="rsc"><div class="rsp"></div><h2>'+_d('Opgeslagen')+'</h2><p>'+_d('De node herstart. Deze pagina laadt vanzelf opnieuw zodra hij weer klaar is.')+'</p><small>'+_d('Bij nieuw wifi: zoek het nieuwe adres of ga naar mc7580.local')+'</small></div></div>';
 const go=async()=>{try{const c=new AbortController();setTimeout(()=>c.abort(),2000);const r=await fetch('/api/state',{cache:'no-store',signal:c.signal});if(r.ok){location.reload();return}}catch(e){}setTimeout(go,1500)};
 setTimeout(go,5000);
}
$('ovc').addEventListener('focusin',e=>{   // the sheet is shorter while the keyboard is up: bring the field into view once it has settled
 const t=e.target;if(!t.matches||!t.matches('input,textarea,select'))return;
 if(inSheet(t)){shAt=performance.now();shTo=-1;reveal(t);[350,800].forEach(ms=>setTimeout(()=>{if(document.activeElement===t)reveal(t)},ms));return}
 [350,800].forEach(ms=>setTimeout(()=>{if(document.activeElement===t)t.scrollIntoView({block:'center',behavior:SM()})},ms));
});
if(vv){vv.addEventListener('resize',fit);vv.addEventListener('scroll',fit)}
else addEventListener('resize',fit);
addEventListener('orientationchange',()=>setTimeout(fit,300));
const fitLater=()=>[0,150,600,1500].forEach(ms=>setTimeout(fit,ms));
document.addEventListener('visibilitychange',()=>{if(!document.hidden)fitLater()});   // back in the app: measure again, the keyboard may be gone
addEventListener('pageshow',fitLater);
addEventListener('focus',fitLater);
document.addEventListener('focusout',()=>setTimeout(fit,120));
txt.addEventListener('focus',()=>{fit();setTimeout(fit,100);setTimeout(fit,400)});
txt.addEventListener('blur',()=>{ac.hidden=true;setTimeout(fit,100)});
L.addEventListener('scroll',()=>{if(anim)return;const d=L.scrollHeight-L.scrollTop-L.clientHeight;stick=d<80});
L.addEventListener('scroll',()=>{if(rtq)return;rtq=true;requestAnimationFrame(()=>{rtq=false;readTick();nwUpdate();dnUp();fdUp()})},{passive:true});
setInterval(readTick,2000);

/* Meldingen: the number of unread messages in the tab title, a short tone, and (where the browser allows it) a pop-up when something new arrives while you are not looking at the page. */
const NT0=document.title;let ntLast=0,ntInit=false,ntAc=null;
const ntOn=()=>{try{return localStorage.getItem('dwst_ntf')==='1'}catch(e){return false}};
const ntPop=()=>window.isSecureContext&&'Notification' in window;
const ntAway=()=>document.hidden||!document.hasFocus();
/* iPhone: sound only works after a touch of the page, so the audio is prepared on every touch while notifications are on.
   'ambient' = the tone mixes with other sound. Not 'playback': that is the type of a music player, and iOS then stops the music of other apps at the first touch.
   The price: with the phone on silent there is no tone (push is there for that). */
const ntMix=()=>{try{if(navigator.audioSession&&navigator.audioSession.type!=='ambient')navigator.audioSession.type='ambient'}catch(e){}};
ntMix();
function ntUnlock(){if(!ntOn())return;try{ntMix();ntAc=ntAc||new (window.AudioContext||window.webkitAudioContext)();if(ntAc.state!=='running')ntAc.resume()}catch(e){}}
['touchend','pointerup','keydown'].forEach(ev=>addEventListener(ev,ntUnlock,{passive:true}));
function ntBeep(){try{ntAc=ntAc||new (window.AudioContext||window.webkitAudioContext)();if(ntAc.state==='suspended')ntAc.resume();const o=ntAc.createOscillator(),g=ntAc.createGain(),t=ntAc.currentTime;o.type='sine';o.frequency.value=880;g.gain.setValueAtTime(.0001,t);g.gain.exponentialRampToValueAtTime(.2,t+.02);g.gain.exponentialRampToValueAtTime(.0001,t+.35);o.connect(g);g.connect(ntAc.destination);o.start(t);o.stop(t+.4)}catch(e){}}
/* groups you turned notifications off for (the list is kept in this browser): they still show their badge, but add nothing to the title, tone or pop-up */
const ntM=()=>{try{return JSON.parse(localStorage.getItem('dwst_ntm')||'[]')}catch(e){return[]}};
const ntMuted=n=>ntM().includes(n);
function ntMute(n,m){const a=ntM().filter(x=>x!==n);if(m)a.push(n);try{localStorage.setItem('dwst_ntm',JSON.stringify(a.slice(-50)))}catch(e){}}
function ntCnt(){
 const away=ntAway();
 const g=(seen.ch||[]).reduce((a,x)=>a+(ntMuted(x.n)||(!away&&!dmView&&x.n===cur.ch)?0:fresh(x.n)),0);
 const d=dm.c.reduce((a,c)=>a+(c.p===0&&!ntMuted('@'+c.id)&&(away||c.id!==dmView)?dmUn(c):0),0);
 return g+d;
}
function ntCheck(){
 if(!ntOn()){if(document.title!==NT0)document.title=NT0;ntInit=false;return}
 const n=ntCnt();
 document.title=(n>0?'('+(n>99?'99+':n)+') ':'')+NT0;
 if(ntInit&&n>ntLast){
  ntBeep();
  if(ntPop()&&Notification.permission==='granted'){try{const x=new Notification('MC7580',{body:n===1?_d('1 nieuw bericht'):_d('{0} nieuwe berichten',n),tag:'mc7580'});x.onclick=()=>{window.focus();x.close()}}catch(e){}}
 }
 ntInit=true;ntLast=n;
}
function ntHint(){
 let t=_t('s.n1');
 if(!ntPop())t+=_t('s.n2');
 else t+=_t(Notification.permission==='granted'?'s.n3':Notification.permission==='denied'?'s.n4':'s.n5');
 t+=_t('s.n6');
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
 let t=_t('s.p1');
 t+=_t('s.p2');
 t+=_t(push.on?'s.p3':'s.p4');
 $('pushH').textContent=t;
}
async function pgSave(){
 $('pushH').dataset.err='';
 if(!pushReady){$('pushH').textContent=_t('s.notready');$('pushH').dataset.err='1';loadPush();return}   // never send "off and empty" before the node has told what it has
 const on=$('f_push').checked&&$('f_ps').value.trim()&&$('f_pt').value.trim();
 if((on?1:0)===(push.on?1:0)&&$('f_ps').value.trim()===(push.s||'')&&$('f_pt').value.trim()===(push.t||''))return;   // nothing changed
 try{
  const r=await fetch('/api/push',{method:'POST',body:new URLSearchParams({on:on?'1':'0',s:$('f_ps').value.trim(),t:$('f_pt').value.trim()})});
  if(!r.ok){$('pushH').textContent=await r.text();$('pushH').dataset.err='1';return}
 }catch(e){$('pushH').textContent=_t('e.noconn');$('pushH').dataset.err='1';return}
 await loadPush();
}
$('f_push').onchange=()=>{$('cfg').classList.toggle('pon',$('f_push').checked)};   // saved with the rest, see $('cfg').onsubmit
$('pushTb').onclick=async()=>{
 const b=$('pushTb');b.disabled=true;b.textContent=_t('s.busy');
 const done=t=>{b.textContent=t;setTimeout(()=>{b.textContent=_t('s.pushtest');b.disabled=false},3500)};
 try{
  const r=await fetch('/api/pushtest',{method:'POST'});
  if(!r.ok){done(await r.text());return}
  for(let i=0;i<28;i++){
   await new Promise(f=>setTimeout(f,1000));
   const g=await fetch('/api/push',{cache:'no-store'});if(!g.ok)continue;push=await g.json();
   if(push.r){done(push.r==='ok'?_t('s.sent'):push.r==='geen verbinding'?_t('s.nosrv'):_t('s.srvsays')+push.r);return}
  }
  done(_t('s.toolong'));
 }catch(e){done(_t('e.noconn2'))}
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
  if(r.dataset.who)it.push([_d('Reageren'),()=>window.ctxReply&&ctxReply(r.dataset.who,r.dataset.q)]);
  if(r.dataset.mid)it.push([_d('Bericht details'),()=>showMsg(+r.dataset.mid)]);
  if(tx)it.push([_d('Kopieer tekst'),()=>copy(tx.innerText)]);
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
$('nw').onclick=()=>{if(!newRow)return;newSeen=true;$('nw').classList.remove('show');stick=false;L.scrollTo({top:L.scrollTop+newRow.getBoundingClientRect().top-L.getBoundingClientRect().top-10,behavior:SM()})};
$('dn').onpointerdown=e=>e.preventDefault();   // keep the keyboard as it is
$('dn').onclick=()=>{stick=true;L.scrollTo({top:L.scrollHeight,behavior:SM()})};

let booting=true;   // until the first screen is there: the chat under it does not count as read yet
let tickT=0,stateT=0;   // tickT: the timer that is waiting (0 = a request is under way); stateT: when the status was last asked
const locked=()=>document.body.classList.contains('lgnon');   // the password screen is up: the node refuses everything, so do not ask
function tick(){tickT=0;(document.hidden||locked()?Promise.resolve():poll()).finally(()=>{tickT=setTimeout(tick,document.hidden?10000:Date.now()<fast?1000:quiet()?8000:3000)})}
function stateTick(){if(document.hidden||locked()||(quiet()&&Date.now()-stateT<14500))return;stateT=Date.now();state()}   // every 5 s, every 15 s when it is quiet
function wake(){if(tickT){clearTimeout(tickT);tick()}stateT=0;stateTick()}
document.addEventListener('visibilitychange',()=>{if(!document.hidden){poll();state();
 if(ddType){   // the list stood open while the page slept: sort it again by the newest message (nobody is touching it now)
  ddTouched=false;
  refreshSeen().then(()=>{if(ddType&&!ddTouched){ddRank={};(seen[ddType]||[]).forEach(x=>{if(x.a>=0)ddRank[x.n]=x.a});buildDD()}});
 }}});
async function bootList(){   // a phone starts with the groups: first see what you missed, then choose what to read
 await refreshSeen();
 if(stS&&!stS.ap&&!ddType&&!ovOpen&&!wide())openDD('ch');   // not on the setup network: there the banner shows the way
 booting=false;
}
fit();loadPush();loadFavs().then(()=>{if(wide()){ddType='ch';chips();buildDD()}sendWatch();return state()}).then(bootList).then(tick);setInterval(stateTick,5000);
MQ.onchange=()=>{closeRg();const d=$('dd');document.body.classList.remove('ddopen');d.classList.remove('out');$('ddb').classList.remove('out');$('ddb').style.display='none';infoOpen=null;if(wide()){ddType='ch';chips();buildDD()}else{ddType='';chips();d.style.display='none'}};   // window made wider or narrower
document.addEventListener('pointerdown',e=>{if(wrg&&!e.target.closest('#rgp,#chRg'))closeRg()});
addEventListener('keydown',e=>{if(e.key==='Escape'&&wrg)closeRg()});
setTimeout(()=>document.body.classList.remove('boot'),2500);   // slow node: show the page anyway

// ---- repeaters: talks to the node (/api/rpt). One request at a time; the node never waits, we ask again until it has the answer ----
// state of the repeater screens (nothing here survives a reload; your repeaters, routes and the saved-password list follow further down)
const rpNbC={},rpStC={},rpPC={};   // last neighbour answer, status answer and ping result per repeater (key: 8 hex), kept while the page is open
const rpOpen={},rpStP={};   // which cards are open and the previous status answer (for the up/down arrows)
const rpPrevT={},rpCurT={};   // the tab you came from: the back button in the terminal goes one step back to it
const rpLost={},rpOff={},rpSyT={};   // rpLost: our session at that repeater is gone (it restarted or only a guest login worked); rpOff: we logged out on purpose, so no automatic login until the next one; rpSyT: when we last compared with the node
const rpCli={},rpVer={};   // rpCli: what was typed and answered per repeater; rpVer[k]={t:text,at:time}
let rpCur=null,rpTok=0,rpBusy=false;   // open repeater, token of the screen that may still draw, a request is running
let rpErr='';   // why the last request failed (empty: it did not)
let rpF={q:'',m:'all'};   // filter of the list: name search and all / direct / nearby
let rpLv=0,rpSub=0;   // 1 on a screen inside a repeater (login, route): back goes to the repeater
function rpX(t){rpSub=t?1:0;   // t: the title of a screen inside one repeater. top left: a cross, but inside one repeater (or its login / route screen) a back arrow
 const x=$('ovx'),inRp=ovMode==='cfg'&&rpCur&&!$('rp').hidden,lv=inRp?(t?2:1):0;
 if(lv!==rpLv&&ovMode==='cfg'&&!$('rp').hidden)slide($('rp'),lv>rpLv?1:-1);   // list, repeater, login or route: a step deeper or back
 rpLv=lv;
 if(ovMode==='cfg')$('ovt').textContent=inRp?t||_d('Repeater'):_t('s.title');
 $('rptabs').style.display=inRp?'none':'';   // inside one repeater the Node | Repeaters switch is not needed: more room
 if(x.dataset.b===(inRp?'1':'0'))return;x.dataset.b=inRp?'1':'0';
 x.setAttribute('aria-label',inRp?_d('Terug'):_d('Sluiten'));
 x.innerHTML='<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+(inRp?'M15 5l-7 7 7 7':'M6 6l12 12M18 6L6 18')+'"/></svg>';
}
const rpOn=()=>{try{return localStorage.getItem('dwst_rpt')==='1'}catch(e){return false}};   // Repeaterbeheer has its own switch in the Expert group, it works with Expert off too
let rpo={};try{rpo=JSON.parse(localStorage.getItem('dwst_rpo')||'{}')}catch(e){}   // your own repeaters: key (8 hex) -> {n} ; the password is never kept
let rpv={};try{rpv=JSON.parse(localStorage.getItem('dwst_rpv')||'{}')}catch(e){}   // route per repeater: key (8 hex) -> hash byte (2 hex) of the repeater in between
const rpvSave=()=>{try{localStorage.setItem('dwst_rpv',JSON.stringify(rpv))}catch(e){}};
const rpoSave=()=>{try{localStorage.setItem('dwst_rpo',JSON.stringify(rpo))}catch(e){}};
let rpSv={};   // repeaters whose admin password the node keeps (first 8 characters of the key); the password itself never comes back to the page
async function rpSvLoad(){try{const r=await fetch('/api/rptpw',{cache:'no-store'});if(r.ok){const l=await r.json();rpSv={};l.forEach(x=>{rpSv[x]=1})}}catch(e){}}
async function rpPwSave(kf,pw){try{await fetch('/api/rptpw',{method:'POST',body:new URLSearchParams({k:kf,pw:pw})})}catch(e){}await rpSvLoad()}
const rpN=n=>Number(n).toLocaleString(LOCALE());
const rpD=(x,d)=>Number(x).toFixed(d).replace('.',_t('dec'));
function rpDur(s){const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return d?d+' d '+h+' '+_t('u.h')+' '+m+' m':h?h+' '+_t('u.h')+' '+m+' m':m?m+' m':Math.floor(s)+' s'}
function rpApply(){const on=rpOn();let st=false;try{st=localStorage.getItem('dwst_rpt')==='1'}catch(e){}$('f_rpt').checked=st;$('rptabs').hidden=!on;rpTab(0)}
function rpTab(n){rpTok++;$('cfg').classList.remove('tmode');$('cfg').classList.toggle('rpm',!!n);$('rp').hidden=!n;const b=$('rptabs').children;b[0].classList.toggle('on',!n);b[1].classList.toggle('on',!!n);if(n){rpCur=null;rpList()}rpX()}
const RPCH='<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" style="color:var(--mut);flex:none"><path d="m9 6 6 6-6 6"/></svg>';
function rpRow(l,name,sub,tag,key){return '<div class="rr" data-k="'+esc(key)+'"><div class="rb"><b><span class="nm">'+esc(name)+'</span>'+tag+'</b><small>'+esc(sub)+'</small></div>'+RPCH+'</div>'}
// ask the node and wait for the answer; null = could not ask (message in rpErr)
const rpNoAns=j=>_d('Geen antwoord van de repeater.')+' '+_d('Hij kan te ver weg zijn')+(j&&j.ntp===false?_d(', of de klok van de node staat nog niet goed (de repeater weigert dan het inloggen)'):'')+_d('. Probeer het opnieuw.');
function rpPop(t,m,cb){   // a message the person has to tap away: used when a failed attempt logged us out
 const o=document.createElement('div');o.className='rpop';o.innerHTML='<div class="rpb"><b></b><p></p><button type="button">OK</button></div>';
 o.querySelector('b').textContent=t;o.querySelector('p').textContent=m;
 o.querySelector('button').onclick=()=>{o.remove();if(cb)cb()};document.body.appendChild(o);
}
// the Beheerder row while the node logs in by itself with the saved password
function rpBhSet(k8,busy){
 const w=$('rpBhW');if(!w||rpCur!==k8)return;
 const kf=Object.keys(adv).find(x=>x.startsWith(k8))||k8,nm=(rpo[k8]&&rpo[k8].n)||'?',a=!!rpo[k8]&&!rpo[k8].g&&!rpLost[k8];
 w.innerHTML=rpBeh(a,rpIsLost(k8),busy);rpHelp();const b=$('rpBh');if(b&&!busy)b.onclick=()=>rpLogin(k8,nm,kf,a);
}
// log in again with the password the node keeps; the Beheerder row shows "bezig met inloggen" meanwhile
async function rpSavedLogin(k8,kf){
 rpBhSet(k8,1);const l=await rpReq0('login',kf,'',true);
 if(l&&l.st===2&&l.role>=2)delete rpLost[k8];   // before the row is drawn again, so it turns green
 rpBhSet(k8,0);
 return l;
}
async function rpReq(op,kf,a,sv){
 const k8=kf.slice(0,8);
 // logged out earlier (a request stayed unanswered) and the node keeps the password: log in again first, by itself
 if(op!=='login'&&op!=='ping'&&rpLost[k8]&&rpSv[k8]&&!rpOff[k8]){const l=await rpSavedLogin(k8,kf);if(!l||l.st!==2)return l}
 let j=await rpReq0(op,kf,a,sv);
 let m=j?(j.st===3?(j.err||''):''):rpErr;
 // the repeater forgot us (it restarted) and the node keeps the password: log in again by itself and ask once more
 if(op!=='login'&&/inloggen/i.test(m)&&rpSv[k8]){const l=await rpSavedLogin(k8,kf);if(l&&l.st===2&&l.role>=2){j=await rpReq0(op,kf,a);m=j?(j.st===3?(j.err||''):''):rpErr}}
 // two requests stayed unanswered: the node forgot the login. Say so, and show Beheer again when the message is tapped away
 if(op!=='login'&&j&&j.st===3&&j.lo&&rpo[k8]&&!rpo[k8].g){rpLost[k8]=true;delete rpStC[k8];
  rpPop(_d('Uitgelogd'),_d('De repeater antwoordde twee keer niet, daarom ben je uitgelogd. ')+(rpSv[k8]?_d('Het wachtwoord blijft bewaard: bij de volgende keer verversen logt je node zelf weer in.'):_d('Log opnieuw in via Beheer.')),()=>{if(rpCur===k8)rpDet(k8,0)})}
 // the node forgot our login (it restarted): drop the "ingelogd" state and show Beheer again
 if(op!=='login'&&/inloggen/i.test(m)&&rpo[k8]&&!rpo[k8].g&&!rpLost[k8]){rpLost[k8]=true;delete rpStC[k8];if(rpCur===k8)setTimeout(()=>{if(rpCur===k8)rpDet(k8,0)},1800)}
 return j;
}
async function rpReq0(op,kf,a,sv){
 const k8=kf.slice(0,8);
 rpErr='';
 let r;
 try{r=await fetch('/api/rpt',{method:'POST',body:new URLSearchParams({op:op,k:kf,a:a||'',v:rpv[k8]||'',s:sv?'1':''})})}catch(e){rpErr=_d('Geen verbinding met de node');return null}
 if(!r.ok){let m=_d('Het lukte niet');try{m=(await r.json()).err||m}catch(e){}rpErr=m.trim();return null}
 const t0=Date.now();
 let w=350;   // first look quickly, then every half second (the node only reads a flag, this costs it nothing)
 while(Date.now()-t0<180000){   // as long as the node may wait: up to about 40 s per try, a second try over flood, and a login first
  await new Promise(z=>setTimeout(z,w));w=500;
  try{const g=await fetch('/api/rpt');if(!g.ok)continue;const j=await g.json();
   if(j.st===2||j.st===3){if(j.k!==k8)continue;return j}
  }catch(e){}
 }
 rpErr=_d('De node gaf geen antwoord');return null;
}
const RPOLD=8*86400;   // flood adverts go at most every 168 h (7 days): older than 8 days = gone
const rpH=o=>o.h==null?99:o.h,rpHs=h=>h==null?'':h===0?' · '+_d('direct'):' · '+(h===1?_d('{0} hop',h):_d('{0} hops',h));
const rpIn=o=>rpF.m==='dir'?o.h===0:rpF.m==='near'?o.h>=1&&o.h<=4:true;   // all = every repeater, also the far ones
function rpNear(){
 const now=Math.floor(Date.now()/1000),q=rpF.q.trim().toLowerCase();
 return Object.keys(adv).filter(k=>adv[k].y===2&&!rpo[k.slice(0,8)]&&now-(adv[k].t||0)<RPOLD).map(k=>Object.assign({k:k},adv[k])).filter(o=>
  rpIn(o)&&(!q||String(o.n||'').toLowerCase().includes(q))).sort((a,b)=>rpH(a)-rpH(b)||(b.t||0)-(a.t||0));   // closest first
}
function rpFill(){
 const now=Math.floor(Date.now()/1000),l=rpNear(),all=Object.keys(adv).filter(k=>adv[k].y===2&&!rpo[k.slice(0,8)]&&now-(adv[k].t||0)<RPOLD).length;
 let h='';
 if(l.length){h='<div class="grp" style="padding:0">';l.forEach(o=>{h+=rpRow(String(o.n||'?')[0],o.n||'?',_d('advert {0}',ago(now-(o.t||0)))+rpHs(o.h),'',o.k.slice(0,8))});h+='</div>'}
 else h=all?'<p class="cfm">'+_d('Geen repeaters gevonden. Pas de zoekopdracht of het filter aan.')+'</p>':'<p class="cfm">'+_d('Nog geen repeaters gehoord. Wacht tot een repeater een advert stuurt.')+'</p>';
 $('rpL').innerHTML=h;$('rpN').textContent=all?(l.length===all?all:_d('{0} van {1}',l.length,all)):'';
}
function rpList(){
 rpSvLoad();
 $('cfg').classList.remove('tmode');rpCur=null;rpTok++;rpBusy=false;rpX();
 const now=Math.floor(Date.now()/1000),heard={};
 Object.keys(adv).filter(k=>adv[k].y===2).forEach(k=>{heard[k.slice(0,8)]=Object.assign({k:k},adv[k])});
 const own=Object.keys(rpo).sort((a,b)=>(rpo[a].g?1:0)-(rpo[b].g?1:0));
 let h='';
 if(own.length){h+='<div class="gl">'+_d('Jouw repeaters')+'</div><div class="grp" style="padding:0">';own.forEach(k=>{const o=heard[k];h+=rpRow(String(rpo[k].n||'?')[0],rpo[k].n||'?',o?_d('gehoord {0}',ago(now-(o.t||0)))+rpHs(o.h):_d('nu niet gehoord'),rpo[k].g?'<span class="tag">'+_d('Gast')+'</span>':'<span class="tag ad">'+_d('Beheer')+'</span>',k)});h+='</div>'}
 h+='<div class="gl">'+_d('Gehoord in de buurt ')+'<span id="rpN"></span></div><div class="rpf"><input type="search" id="rpQ" placeholder="'+_d('Zoek op naam')+'" aria-label="'+_d('Zoek repeater')+'" autocomplete="off" autocapitalize="off" value="'+esc(rpF.q)+'"><div class="rpfc">'
  +[['all',_d('Alle')],['dir','Direct'],['near',_d('Dichtbij')]].map(x=>'<button type="button" data-m="'+x[0]+'" class="'+(rpF.m===x[0]?'on':'')+'">'+x[1]+'</button>').join('')+'</div></div><div id="rpL"></div>'
  +'<p class="cfh">'+_d('Tik op een repeater om de status te zien. Dat werkt voor elke repeater. Beheren kan alleen met het beheerderswachtwoord. De lijst begint met de dichtstbijzijnde repeaters. Direct zijn repeaters die je zelf hoort, Dichtbij is 1 tot 4 hops. Repeaters verder weg antwoorden vaak niet. Repeaters die langer dan 8 dagen niets lieten horen staan er niet in.')+'</p>';
 $('rp').innerHTML=h;
 $('rpQ').oninput=()=>{rpF.q=$('rpQ').value;rpFill()};
 $('rp').querySelectorAll('.rpfc button').forEach(b=>b.onclick=()=>{rpF.m=b.dataset.m;$('rp').querySelectorAll('.rpfc button').forEach(x=>x.classList.toggle('on',x===b));rpFill()});
 rpFill();rpHelp();
}
const rpEv=v=>[[1,_d('Geheugen vol')],[2,_d('Zond in drukte')],[4,_d('Radio even doof')],[256,_d('Interne melding')]].filter(x=>v&x[0]).map(x=>x[1]).join(', ')||_d('Onbekend ({0})',v);
function rpStRows(j,p){
 const s=j.s,q=p&&p.s,up=s.up||1,tx=s.txa/up*100,rx=s.rxa/up*100;
 const dl=(a,b,u,d,hi)=>{if(b==null||a===b)return '';const x=a-b;return '<small style="color:'+((hi?x>0:x<0)?'#34c759':'#ff9f0a')+'">'+(x>0?'↑ ':'↓ ')+rpD(Math.abs(x),d)+' '+u+'</small>'};
 const air=(l,x,t)=>'<div class="kv" style="min-height:58px"><span>'+l+'</span><span class="ab2"><span>'+rpD(x,2)+'% · '+rpDur(t)+'</span><span class="abr"><i style="width:'+Math.min(100,x*10).toFixed(1)+'%"></i></span></span></div>';
 const kv=(a,b,c)=>'<div class="kv" style="min-height:'+(c?58:46)+'px"><span>'+a+'</span><span>'+b+(c||'')+'</span></div>',sm=t=>'<small>'+t+'</small>';
 const cl=(t,c)=>'<span style="color:'+c+';font-weight:600">'+t+'</span>',lv=(x,a,b,c,d)=>x>=a?'#34c759':x>=b?'#a3d65c':x>=c?'#ffcc00':x>=d?'#ff9500':'#ff453a';   // green ... red
 return kv(_d('Voeding'),s.mv?cl(rpD(s.mv/1000,2)+' V',lv(s.mv/1000,4.0,3.8,3.6,3.4)):_d('onbekend'),s.mv&&q&&q.mv?dl(s.mv/1000,q.mv/1000,'V',3,true):'')+kv(_d('Bedrijfstijd'),rpDur(s.up))
  +air(_d('Zendtijd'),tx,s.txa)+air(_d('Ontvangtijd'),rx,s.rxa)
  +kv(_d('Laatste RSSI'),cl(s.rssi+' dBm',lv(s.rssi,-85,-100,-110,-118)),q?dl(s.rssi,q.rssi,'dBm',0,true):'')+kv(_d('Laatste SNR'),cl(rpD(s.snr,1)+' dB',lv(s.snr,5,0,-5,-7)),q?dl(s.snr,q.snr,'dB',1,true):'')+kv(_d('Ruisvloer'),cl(s.nf+' dBm',lv(-s.nf,105,100,95,85)),q?dl(s.nf,q.nf,'dBm',0,false):'')
  +kv(_d('Verzonden'),rpN(s.tx),sm(_d('direct')+' '+rpN(s.sd)+' · flood '+rpN(s.sf)))+kv(_d('Ontvangen'),rpN(s.rx),sm(_d('direct')+' '+rpN(s.rd)+' · flood '+rpN(s.rf)))+kv(_d('Dubbel ontvangen'),rpN(s.dd+s.df),sm(_d('direct')+' '+rpN(s.dd)+' · flood '+rpN(s.df)))+kv(_d('Fouten'),rpN(s.er))+(s.ev==null?'':s.ev?kv(_d('Meldingen'),cl(rpEv(s.ev),'#ff9f0a'),sm(_d('Blijven staan tot de repeater herstart'))):kv(_d('Meldingen'),cl(_d('Geen'),'#34c759')))+kv(_d('Uitgaande wachtrij'),s.q)
  +'<div class="rcn" style="border:0;border-top:1px solid var(--ln)">'+_d('Bijgewerkt {0}',rpHm(j.at))+'<div class="cfh" style="margin:4px 0 0">'+_d('De pijltjes tonen het verschil met de vorige meting.')+'</div></div>';
}
const rpMap=o=>o&&o.la!=null?'<a class="rpm" href="https://www.openstreetmap.org/?mlat='+o.la+'&mlon='+o.lo+'#map=14/'+o.la+'/'+o.lo+'" target="_blank" rel="noopener noreferrer">'+_d('Kaart ↗')+'</a>':'';   // opens OpenStreetMap only when you tap it
const rpCol=x=>x>=5?'#34c759':x>=0?'#a3d65c':x>=-5?'#ffcc00':x>=-8?'#ff9500':'#ff453a';
const rpHm=t=>new Date(t).toLocaleTimeString(LOCALE(),{hour:'2-digit',minute:'2-digit'});
const rpHelp=()=>{const on=$('ovi').classList.contains('on');$('rp').querySelectorAll('.cfh').forEach(h=>{h.style.display=on?'':'none'})};
const rpVia=k=>{const v=rpv[k];if(!v)return rpPadAuto(k);const kk=Object.keys(adv).find(a=>a.startsWith(v)&&adv[a].y===2);return _d('Via {0}',(kk?adv[kk].n:v.toUpperCase())+' ('+v+')')};
const rpPadAuto=k=>{const kk=Object.keys(adv).find(x=>x.startsWith(k)),o=kk?adv[kk]:null;return !o||o.h==null?_d('Onbekend'):o.h===0?_d('Direct'):(o.h===1?_d('{0} hop',o.h):_d('{0} hops',o.h))};
const rpSvg=(d,s,w)=>'<svg width="'+s+'" height="'+s+'" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="'+w+'" stroke-linecap="round" stroke-linejoin="round" style="flex:none">'+d+'</svg>';
const RPRF=rpSvg('<path d="M20 12a8 8 0 1 1-2.3-5.6M20 4v5h-5"/>',20,1.8),RPKEY=rpSvg('<circle cx="8" cy="15" r="4"/><path d="M11 12l9-9M16 7l3 3M14 9l2 2"/>',24,2);
// the icons in front of the groups, drawn like the ones in Instellingen
const RPIC={pg:'<circle cx="12" cy="12" r="2"/><path d="M8 8a5.7 5.7 0 0 0 0 8M16 8a5.7 5.7 0 0 1 0 8M5 5a9.9 9.9 0 0 0 0 14M19 5a9.9 9.9 0 0 1 0 14"/>',st:'<path d="M3 12h4l3 -8l4 16l3 -8h4"/>',nb:'<circle cx="12" cy="5" r="2"/><circle cx="5" cy="19" r="2"/><circle cx="19" cy="19" r="2"/><path d="M11 7l-5 10M13 7l5 10M7 19h10"/>',
 ci:'<circle cx="12" cy="12" r="9"/><path d="M12 11v5M12 8h.01"/>',vr:'<rect x="6" y="6" width="12" height="12" rx="2"/><path d="M9 3v3M15 3v3M9 18v3M15 18v3M3 9h3M3 15h3M18 9h3M18 15h3"/>',
 pd:'<circle cx="6" cy="19" r="2"/><circle cx="18" cy="5" r="2"/><path d="M8 19h8a3.5 3.5 0 0 0 0 -7h-8a3.5 3.5 0 0 1 0 -7h8"/>',s_id:'<circle cx="12" cy="10" r="3"/><path d="M12 21l-5.5 -5.5a8 8 0 1 1 11 0z"/>',
 s_rd:'<path d="M6 18v-3M10 18v-6M14 18v-9M18 18v-12"/>',s_gd:'<path d="M4 12v-3a3 3 0 0 1 3 -3h13M17 3l3 3l-3 3M20 12v3a3 3 0 0 1 -3 3h-13M7 21l-3 -3l3 -3"/>',
 s_ad:'<circle cx="12" cy="12" r="1.5"/><path d="M8 16a5.6 5.6 0 0 1 0 -8M16 8a5.6 5.6 0 0 1 0 8M5 19a10 10 0 0 1 0 -14M19 5a10 10 0 0 1 0 14"/>',s_ow:'<circle cx="12" cy="8" r="4"/><path d="M5 21v-1a5 5 0 0 1 5 -5h4a5 5 0 0 1 5 5v1"/>',
 s_ac:'<rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11v-4a4 4 0 1 1 8 0v4"/>',s_rg:'<path d="M3 7l6 -3l6 3l6 -3v13l-6 3l-6 -3l-6 3zM9 4v13M15 7v13"/>'};
const rpIc=id=>'<span class="ic" style="display:flex">'+rpSvg(RPIC[id]||'',24,2)+'</span>';
function rpCard(id,title,o){
 return '<div class="grp rcd" id="rc_'+id+'" style="padding:0"><div class="rch" data-c="'+id+'">'+rpIc(id)+'<b>'+title+'</b><span class="rcr">'+(o.right||'')+'</span>'+(o.rf?'<button type="button" class="rcf" data-f="'+id+'" aria-label="'+_d('Ophalen')+'">'+RPRF+'</button>':'')
  +'<svg class="rcv'+(o.open?' up':'')+'" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></svg></div><div class="rcb"'+(o.open?'':' hidden')+'>'+(o.body||'')+'</div></div>'+(o.sub?'<p class="cfh rcs">'+o.sub+'</p>':'');
}
const rpIsLost=k=>!!rpo[k]&&!rpo[k].g&&!!rpLost[k];   // we think we are admin, but the node lost the session
const rpBeh=(adm,lost,busy)=>busy?'<div class="grp rcd" style="padding:0"><div class="rch" id="rpBh"><span style="color:#ff9f0a;display:flex;margin-right:2px">'+RPKEY+'</span><b>'+_d('Beheerder')+'</b><span class="rcr" style="color:#ff9f0a">'+_d('bezig met inloggen…')+'</span></div></div><p class="cfh rcs">'+_d('De node logt zelf in met het bewaarde wachtwoord.')+'</p>'
 :adm?'<div class="grp rcd" style="padding:0"><div class="rch" id="rpBh"><span style="color:#34c759;display:flex;margin-right:2px">'+RPKEY+'</span><b>'+_d('Beheerder')+'</b><span class="rcr" style="color:#34c759">'+_d('ingelogd')+'</span>'+RPCH+'</div></div><p class="cfh rcs">'+_d('Tik op Beheerder om het wachtwoord te wijzigen.')+'</p>'
 :lost?'<div class="grp rcd" style="padding:0"><div class="rch" id="rpBh"><span style="color:var(--red);display:flex;margin-right:2px">'+RPKEY+'</span><b>'+_d('Beheerder')+'</b><span class="rcr" style="color:var(--red)">'+_d('uitgelogd')+'</span>'+RPCH+'</div></div><p class="cfh rcs">'+_d('De node is niet (meer) ingelogd bij deze repeater. Tik op Beheerder om opnieuw in te loggen.')+'</p>'
 :'<div class="grp rcd" style="padding:0"><div class="rch" id="rpBh"><span style="color:var(--acc);display:flex;margin-right:2px">'+RPKEY+'</span><b>'+_d('Beheer')+'</b>'+RPCH+'</div></div><p class="cfh rcs">'+_d('Log één keer in als beheerder om te kunnen instellen. Staat de schakelaar Bewaar op je node aan, dan bewaart je node het wachtwoord.')+'</p>';
function rpNb(j){
 const list=(j.nb||[]).slice().sort((a,b)=>b[2]-a[2]);
 return list.map(x=>{
  const id=x[0],kk=Object.keys(adv).find(a=>a.startsWith(id)),o=kk?adv[kk]:null,snr=x[2]/4,nm=o?o.n:id,n=snr>=5?4:snr>=0?3:snr>=-5?2:1,c=rpCol(snr);
  return '<div class="rr'+(o?'':' nk')+'"'+(o?' data-k="'+esc(id)+'"':'')+'><div class="rb"><b><span class="nm">'+esc(nm)+'</span></b><small>'+(o?esc(id.slice(0,4).toUpperCase())+' · '+_d('gehoord {0}',ago(x[1]))+(o.la!=null?' · '+rpMap(o):''):_d('niet bekend bij jouw node · {0}',ago(x[1])))+'</small></div><div class="nbv"><span class="sb">'+[0,1,2,3].map(i=>'<i style="height:'+(5+i*3)+'px'+(i<n?';background:'+c:'')+'"></i>').join('')+'</span><small>SNR '+rpD(snr,1)+' dB</small></div>'+(o?RPCH:'<span style="width:16px;flex:none"></span>')+'</div>'}).join('');
}
const rpRole=r=>r>=2?_d('beheerder'):r===1?_d('alleen lezen'):_d('gast');
function rpLogin(k,nm,kf,chg){
 const my=++rpTok;rpBusy=false;rpCur=k;const k8=kf.slice(0,8),had=!!rpSv[k8];
 const st=chg?_d('Ingelogd'):rpo[k8]&&!rpo[k8].g?_d('Uitgelogd'):_d('Nog niet ingelogd');
 $('rp').innerHTML='<div class="rhd"><div class="n">'+esc(nm)+'</div><div class="i">'+st+(had?' · '+_d('wachtwoord bewaard'):'')+'</div></div>'
  +'<div class="grp" style="padding:0;margin-top:12px"><div class="fl"><input type="password" id="rpPw" placeholder="'+(chg?_d('Nieuw wachtwoord'):_d('Beheerderswachtwoord'))+'" aria-label="'+_d('Wachtwoord')+'" autocomplete="off" autocapitalize="off" maxlength="60"></div>'
  +'<div class="fl swrow"><span class="t">'+_d('Bewaar op je node')+'</span><label class="sw"><input type="checkbox" id="rpSv" checked><span class="sl"></span></label></div></div>'
  +'<p class="cfh">'+(chg?_d('Je bent ingelogd. Vul een nieuw wachtwoord in om het bewaarde wachtwoord te vervangen. Het oude blijft staan tot een nieuw wachtwoord werkt.')+(had?_d(' Uitloggen vergeet alleen de sessie: het bewaarde wachtwoord blijft staan.'):''):_d('Eén keer invullen. Staat de schakelaar aan, dan bewaart je node het wachtwoord in zijn eigen geheugen (niet op je telefoon) en hoef je het nooit meer in te vullen, ook niet na een herstart van de repeater.'))+'</p>'
  +'<p class="cfm" id="rpLm">'+(had&&!chg?_d('Verbinden met het bewaarde wachtwoord…'):'')+'</p><button type="button" class="pbtn" id="rpLi">'+_d('Inloggen')+'</button>'+(chg?'<button type="button" class="pbtn" id="rpOut" style="background:none;color:var(--red)">'+_d('Uitloggen')+'</button>':'');
 rpHelp();rpX(_d('Beheer'));
 const ot=$('rpOut');if(ot)ot.onclick=async()=>{
  if(rpBusy)return;ot.disabled=true;
  try{const r=await fetch('/api/rptout',{method:'POST'});if(!r.ok)throw 0}catch(e){ot.disabled=false;$('rpLm').textContent=_d('Uitloggen lukte niet: er loopt nog een verzoek. Probeer het zo opnieuw.');return}
  rpLost[k]=true;rpOff[k]=true;delete rpStC[k];rpDet(k,0,1)};   // rpOff: after Uitloggen the node does not log in again by itself until the next login
 eye($('rpPw')).onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();$('rpLi').click()}};
 const run=async(useSaved)=>{
  const pw=useSaved?'':$('rpPw').value,li=$('rpLi');if((!useSaved&&!pw)||rpBusy)return;rpBusy=true;li.disabled=true;li.textContent=_d('Inloggen…');$('rpLm').textContent='';$('rpLm').className='cfm';
  const x=await rpReq('login',kf,pw,useSaved);if(my!==rpTok||!$('rpLi'))return;rpBusy=false;$('rpPw').value='';
  if(x&&x.st===2&&x.role>=2){
   if(!useSaved&&$('rpSv').checked)await rpPwSave(kf,pw);   // a working password is kept; we never wipe it ourselves (only the button Bewaard wachtwoord wissen does)
   delete rpLost[k];delete rpOff[k];rpo[k]={n:nm};rpoSave();delete rpStC[k];rpDet(k,0)}
  else{li.disabled=false;li.textContent=_d('Inloggen');$('rpLm').className='cfm er';$('rpLm').textContent=useSaved?_d('Geen antwoord met het bewaarde wachtwoord. Het blijft bewaard: de repeater kan te ver weg zijn. Vul een nieuw wachtwoord in als het veranderd is.'):x&&x.st===2?_d('Ingelogd, maar niet als beheerder. Controleer het wachtwoord.'):x?_d('Geen antwoord van de repeater. Probeer het opnieuw.'):rpErr}
 };
 $('rpLi').onclick=()=>run(false);
 if(had&&!chg)run(true);
}

// one command to the repeater (shared by the CLI terminal and the actions under Instellingen); the answer is added to the log of that repeater
async function rpCmdRun(k,kf,c){
 const log=rpCli[k]||(rpCli[k]=[]);let e;
 if(rpStC[k]&&rpStC[k].role<2)e={c:c,r:_d('Je bent als gast verbonden. Log in als beheerder via Beheer op het tabblad Status.'),e:1};
 else{
  const j=await rpReq('cmd',kf,c);
  if(j&&j.st===2)e={c:c,r:j.txt||_d('(leeg antwoord)')};
  else{const m=j?(j.err||_d('Geen antwoord van de repeater.')):rpErr;e={c:c,r:/inloggen/i.test(m)?_d('De node is niet meer ingelogd. Log opnieuw in via Beheer.'):m+(c==='reboot'||c==='advert'?_d(' (sommige opdrachten geven geen antwoord)'):''),e:1,rt:/inloggen/i.test(m)?0:1};if(/inloggen/i.test(m))rpLost[k]=true}
  if(c==='reboot'){rpLost[k]=true;delete rpStC[k]}
 }
 log.push(e);if(log.length>60)log.splice(0,log.length-60);
 return e;
}
// tab CLI: a terminal. Everything typed goes to the repeater, except help and clear.
// help: a repeater has no help of its own (MeshCore answers "Unknown command"), so it points to the lists that MeshCore and MCRS keep up to date themselves
const rpHlp=()=>[[_d('Opdrachten van MeshCore'),'docs.meshcore.io/cli_commands/'],[_d('Opdrachten van MCRS'),'github.com/neilalexander/mcrs/blob/main/CONFIG.md']].map(x=>esc(x[0])+'\n<a href="https://'+x[1]+'" target="_blank" rel="noopener noreferrer">'+x[1]+'</a>').join('\n\n')+'\n\n'+esc(_d('Sommige opdrachten werken alleen via de USB-kabel. Typ clear om dit scherm leeg te maken.'));
function rpTermTab(k,kf,nm){
 const log=rpCli[k]||(rpCli[k]=[]),box=document.createElement('div');$('rp').appendChild(box);
 const hist=[];let hi=0,wait=false;
 box.innerHTML='<div class="term" id="rcT"><div id="rcL"></div><div class="pr"><b>&gt;</b><input id="rcI" type="text" maxlength="78" enterkeyhint="send" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" aria-label="'+_d('opdracht')+'"></div></div>';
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
  L.innerHTML='<div class="cl sy">'+_d('Verbonden met {0}. Typ help voor de opdrachten.',esc(nm))+'</div>'
   +log.map((x,n)=>'<div class="cl me">'+esc(x.c)+'</div><div class="cl re'+(x.e?' er':'')+(x.rt?' rt" data-n="'+n:'')+'">'+(x.h?rpHlp():esc(x.r))+(x.rt?' · '+_d('tik om opnieuw te proberen'):'')+'</div>').join('')
   +(wait?'<div class="cl sy">…</div>':'');
  i.disabled=wait;
  fit();
 };
 const up=()=>{if(!hist.length)return;hi=Math.max(0,hi-1);i.value=hist[hi]},down=()=>{hi=Math.min(hist.length,hi+1);i.value=hist[hi]||''};   // arrow up / down on a keyboard: earlier commands
 i.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();go(i.value)}else if(e.key==='ArrowUp'){e.preventDefault();up()}else if(e.key==='ArrowDown'){e.preventDefault();down()}};
 i.onfocus=()=>setTimeout(fit,250);i.onblur=()=>setTimeout(fit,250);
 T.onclick=e=>{if(e.target.closest('a'))return;   // a red line without an answer: tap it to send the command again; anywhere else: the prompt
  const r=e.target.closest&&e.target.closest('.cl.rt');
  if(r&&!wait&&!rpBusy){const x=log[+r.dataset.n];if(x){log.splice(+r.dataset.n,1);go(x.c)}return}
  if(!wait&&!(window.getSelection&&String(getSelection())))i.focus();
 };
 if(window.visualViewport){visualViewport.addEventListener('resize',fit);visualViewport.addEventListener('scroll',fit)}
 const go=async v=>{
  v=v.trim();if(!v||wait||rpBusy)return;hist.push(v);hi=hist.length;i.value='';
  if(v==='clear'){log.length=0;draw();i.focus();return}
  if(v==='help'){log.push({c:v,h:1});draw();i.focus();return}
  wait=true;rpBusy=true;draw();const my=rpTok;
  await rpCmdRun(k,kf,v);
  if(my!==rpTok||!$('rcT'))return;
  wait=false;rpBusy=false;draw();i.focus({preventScroll:true});
 };
 draw();
}
// tab Instellingen: read the settings of a repeater and change them, per card. The commands stay hidden; each card says whether it was applied.
const rpCkPw=v=>/^\S{1,15}$/.test(v),rpMPw=_d('Wachtwoord: 1 tot 15 tekens, zonder spaties.'),rpCkHop=v=>+v>=0&&+v<=64&&Number.isInteger(+v),rpMHop=_d('Hops: 0 tot 64.');   // checks that several fields share
let RPS;function rpsMake(){RPS={
 id:{t:_d('Identiteit en locatie'),sub:_d('Naam en plaats van de repeater, zoals ze in de advertentie staan.'),f:[
  {k:'name',l:_d('Naam'),g:'get name',ty:'text',ck:v=>v.length>0&&v.length<=30,m:_d('De naam is 1 tot 30 tekens.')},
  {k:'lat',l:_d('Breedtegraad'),g:'get lat',ty:'num',ck:v=>v!==''&&+v>=-90&&+v<=90,m:_d('Breedtegraad: tussen -90 en 90.')},
  {k:'lon',l:_d('Lengtegraad'),g:'get lon',ty:'num',ck:v=>v!==''&&+v>=-180&&+v<=180,m:_d('Lengtegraad: tussen -180 en 180.')}]},
 rd:{t:_d('Radio'),sub:_d('Let op: verkeerde radio-instellingen maken de repeater onbereikbaar. Radio-wijzigingen worden pas actief na herstarten.'),f:[
  {k:'freq',l:_d('Frequentie (MHz)'),g:'get radio',rg:0,ty:'num',ck:v=>+v>=300&&+v<=2500,m:_d('Frequentie: 300 tot 2500 MHz.')},
  {k:'bw',l:_d('Bandbreedte (kHz)'),g:'get radio',rg:1,ty:'num',ck:v=>+v>=7.8&&+v<=500,m:_d('Bandbreedte: 7,8 tot 500 kHz.')},
  {k:'sf',l:_d('Spreading factor'),g:'get radio',rg:2,ty:'num',ck:v=>+v>=5&&+v<=12&&Number.isInteger(+v),m:_d('Spreading factor: 5 tot 12.')},
  {k:'cr',l:_d('Coding rate'),g:'get radio',rg:3,ty:'num',ck:v=>+v>=5&&+v<=8&&Number.isInteger(+v),m:_d('Coding rate: 5 tot 8.')},
  {k:'tx',l:_d('Zendvermogen (dBm)'),g:'get tx',ty:'num',ck:v=>+v>=1&&+v<=22&&Number.isInteger(+v),m:_d('Zendvermogen: 1 tot 22 dBm.')}]},
 gd:{t:_d('Gedrag'),sub:_d('Of de repeater pakketten doorgeeft en hoe ver.'),f:[
  {k:'repeat',l:_d('Herhalen'),g:'get repeat',ty:'seg',o:[['on',_d('Aan')],['off',_d('Uit')]]},
  {k:'loop',l:_d('Lusdetectie'),g:'get loop.detect',ty:'seg',o:[['off',_d('Uit')],['minimal',_d('Minimaal')],['moderate',_d('Matig')],['strict',_d('Streng')]]},
  {k:'fmax',l:_d('Maximaal aantal hops (flood)'),g:'get flood.max',ty:'num',ck:rpCkHop,m:rpMHop},
  {k:'fmaxa',l:_d('Maximaal aantal hops (advert)'),g:'get flood.max.advert',ty:'num',ck:rpCkHop,m:rpMHop}]},
 ad:{t:_d('Advertenties'),sub:_d('Hoe vaak de repeater zich laat horen.'),f:[
  {k:'fi',l:_d('Flood-advertentie (uren)'),g:'get flood.advert.interval',ty:'num',ck:v=>+v>=3&&+v<=168&&Number.isInteger(+v),m:_d('Interval: 3 tot 168 uur.')},
  {k:'zi',l:_d('Zero-hop advertentie (min)'),g:'get advert.interval',ty:'num',ck:v=>+v===0||(+v>=60&&+v<=240&&Number.isInteger(+v)),m:_d('Interval: 0 (uit) of 60 tot 240 minuten.')}]},
 ow:{t:_d('Contactgegevens'),sub:_d('Tekst voor wie de repeater tegenkomt. Een nieuwe regel kan.'),f:[
  {k:'owner',l:_d('Eigenaar'),g:'get owner.info',s:v=>'set owner.info '+v.replace(/\n/g,'|'),ty:'area',ck:v=>v.length<=100,m:_d('Maximaal 100 tekens.')}]},
 ac:{t:_d('Toegang'),arm:_d('Tik nogmaals om het beheerderswachtwoord te wijzigen.'),sub:_d('Wachtwoorden van de repeater. Let op: een gastwachtwoord betekent dat gasten alleen nog met dat wachtwoord kunnen kijken, ook jij op het tabblad Status zonder beheer. Leegmaken kan via het tabblad CLI.'),f:[
  {k:'adm',l:_d('Nieuw beheerderswachtwoord'),w:1,s:v=>'password '+v,ok:/^password now/i,ty:'text',ck:rpCkPw,m:rpMPw},
  {k:'gp',l:_d('Gastwachtwoord'),g:'get guest.password',ty:'text',ck:rpCkPw,m:rpMPw},
  {k:'rp',l:_d('Alleen-lezen wachtwoord'),g:'get ro.password',ty:'text',ck:rpCkPw,m:rpMPw},
  {k:'ro',l:_d('Alleen-lezen aan'),g:'get allow.read.only',ty:'seg',o:[['on',_d('Aan')],['off',_d('Uit')]]}]},
 rg:{t:_d('Regio\'s'),sub:_d('Waar de repeater pakketten voor doorstuurt. Een regio die op Uit staat, wordt niet doorgestuurd.'),f:[]}
};
}
// a field that has a "get x" and no own command of its own is set with "set x <value>" (the radio fields have their own way: they are set together)
(function(){const o=rpsMake;rpsMake=function(){o();Object.values(RPS).forEach(c=>c.f.forEach(f=>{if(!f.s&&f.rg==null&&/^get /.test(f.g||''))f.s=v=>'set '+f.g.slice(4)+' '+v}))}})();rpsMake();
const rpCfg={};   // per repeater: field -> value as the repeater has it; 'at' per card
function rpSetTab(k,kf,nm){
 const box=document.createElement('div');$('rp').appendChild(box);
 const cfg=rpCfg[k]||(rpCfg[k]={}),open={};let armed=0,aMsg='',aTok=0;
 const fld=(f,c)=>{
  const v=cfg[f.k];
  if(f.ty==='seg')return '<div class="kv ri"><span>'+f.l+'</span><span class="sgw" data-f="'+f.k+'">'+f.o.map(o=>'<button type="button" class="sg'+(v===o[0]?' on':'')+'" data-v="'+o[0]+'">'+o[1]+'</button>').join('')+'</span></div>';
  if(f.ty==='area')return '<div class="ri" style="padding:12px 18px"><div style="margin-bottom:6px">'+f.l+'</div><textarea data-f="'+f.k+'" rows="3" maxlength="100" '+(c?'':'disabled')+'>'+esc(v||'')+'</textarea></div>';
  const st=f.ty==='text';   // a text value can be long: label above, field over the full width
  return '<div class="kv ri"'+(st?' style="display:block;padding:12px 18px;height:auto"':'')+'><span'+(st?' style="display:block;margin-bottom:8px"':'')+'>'+f.l+'</span><input data-f="'+f.k+'" type="text" inputmode="'+(f.ty==='num'?'decimal':'text')+'" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" value="'+esc(v==null?'':v)+'" placeholder="—" '+(st?'style="width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:12px;padding:10px 12px;box-sizing:border-box" ':'')+(c?'':'disabled')+'></div>';
 };
 const foot=id=>'<div class="rcn rfoot" style="border:0;border-top:1px solid var(--ln);display:flex;gap:12px;align-items:center;justify-content:space-between"><span class="rmsg" data-m="'+id+'"></span><button type="button" class="pg" data-ap="'+id+'" disabled>'+_d('Toepassen')+'</button></div>';   // message + Toepassen under every card
 const hint=t=>'<p class="cfm">'+t+'</p>';
 const openCard=id=>{open[id]=1;const e=$('rc_s_'+id);e.querySelector('.rcb').hidden=false;e.querySelector('.rcv').classList.add('up');rpOpen[k+'s_'+id]=true};   // fold a card open and remember it
 const body=id=>{
  if(id==='rg')return rgBody();
  const c=RPS[id],have=c.f.every(f=>cfg[f.k]!=null);
  return (have?'':hint(_d('Tik op het ververs-icoon om de instellingen uit te lezen.')))
   +(have?c.f.map(f=>fld(f,true)).join('')+foot(id):'');
 };
 const card=id=>rpCard('s_'+id,RPS[id].t,{rf:1,open:!!open[id],body:body(id),sub:RPS[id].sub});
 const draw=()=>{
  box.innerHTML=Object.keys(RPS).map(card).join('')
   +'<div class="gl">'+_d('Acties')+'</div><div class="grp rcd" style="padding:0">'
   +'<div class="rr" data-a="advert"><div class="rb"><b><span class="nm">'+_d('Advertentie verzenden')+'</span></b><small class="cfh">'+_d('De repeater laat zich horen')+'</small></div>'+RPCH+'</div>'
   +'<div class="rr" data-a="clock sync"><div class="rb"><b><span class="nm">'+_d('Tijd synchroniseren')+'</span></b><small class="cfh">'+_d('Zet de klok van de repeater gelijk met deze node')+'</small></div>'+RPCH+'</div>'
   +'<div class="rr" data-a="reboot"><div class="rb"><b><span class="nm" style="color:var(--red)">'+_d('Apparaat herstarten')+'</span></b><small id="rcRs">'+_d('Daarna moet je opnieuw inloggen')+'</small></div></div></div>'
   +'<p class="cfm" id="rcAm">'+aMsg+'</p>'
   +'<p class="cfh">'+_d('Eigen opdrachten typ je op het tabblad CLI.')+'</p>';
  rpHelp();wire();
 };
 const msg=(id,t,cls)=>{const e=box.querySelector('.rmsg[data-m="'+id+'"]');if(e){e.textContent=t;e.style.color=cls==='ok'?'#34c759':cls==='er'?'#ff9f0a':'var(--mut)'}};
 const cur=id=>{if(id==='rg')return rgCur();const o={};RPS[id].f.forEach(f=>{const e=box.querySelector('#rc_s_'+id+' [data-f="'+f.k+'"]');if(!e)return;o[f.k]=f.ty==='seg'?((e.querySelector('.sg.on')||{dataset:{}}).dataset.v):e.value.trim()});return o};
 const dirty=id=>{if(id==='rg')return rgDirty();const o=cur(id);return RPS[id].f.some(f=>o[f.k]!==undefined&&String(o[f.k])!==String(cfg[f.k]))};
 const upd=id=>{const b=box.querySelector('[data-ap="'+id+'"]');if(b){b.disabled=!dirty(id)||rpBusy;b.textContent=_d('Toepassen');armed=0}msg(id,'')};
 const guest=()=>rpStC[k]&&rpStC[k].role<2;
 const run=async c=>{const j=await rpReq('cmd',kf,c);return j&&j.st===2?{ok:1,t:(j.txt||'').replace(/^>\s*/,'')}:{ok:0,t:j?(!j.err||/geen antwoord/i.test(j.err)?rpNoAns(j):j.err):rpErr}};
 const lock=(b,id)=>{rpBusy=b;box.style.pointerEvents=b?'none':'';box.querySelectorAll('.rcf').forEach(x=>{x.disabled=b;x.classList.remove('sp')});const f=b&&id&&$('rc_s_'+id)&&$('rc_s_'+id).querySelector('.rcf');if(f)f.classList.add('sp')};   // like the Status tab: the icon of the group that is being read turns, the others wait
 // ---- Regio's: the list the repeater knows, per region forwarding on/off, home region, default scope, a new region ----
 const rgName=s=>/^[A-Za-z0-9_#*-]{1,30}$/.test(s);
 const rgTxt=(l,key,v,ph)=>'<div class="kv ri" style="display:block;padding:12px 18px;height:auto"><span style="display:block;margin-bottom:8px">'+l+'</span><input data-f="'+key+'" type="text" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" value="'+esc(v||'')+'" placeholder="'+ph+'" style="width:100%;text-align:left;background:rgba(120,120,128,.14);border-radius:12px;padding:10px 12px;box-sizing:border-box"></div>';
 function rgBody(){
  if(!cfg.rgL)return hint(_d('Tik op het ververs-icoon om de regio\'s uit te lezen.'));
  const rows=cfg.rgL.map(r=>'<div class="kv ri"><span style="padding-left:'+(r.d*14)+'px;min-width:0;overflow:hidden;text-overflow:ellipsis">'+esc(r.n)+(r.h?' <small style="color:var(--mut)">'+_d('thuis')+'</small>':'')+'</span><span class="sgw" data-f="r:'+esc(r.n)+'"><button type="button" class="sg'+(r.f?' on':'')+'" data-v="1">'+_d('Aan')+'</button><button type="button" class="sg'+(r.f?'':' on')+'" data-v="0">'+_d('Uit')+'</button></span></div>').join('');
  return rows+(cfg.rgCut?'<p class="cfm">'+_d('De lijst is te lang voor één antwoord van de repeater: een deel ontbreekt.')+'</p>':'')
   +rgTxt(_d('Thuisregio'),'home',cfg.rgHome,_d('naam van een bestaande regio'))+rgTxt(_d('Standaardscope'),'def',cfg.rgDef,_d('leeg = geen'))+rgTxt(_d('Nieuwe regio toevoegen'),'new','',_d('bijvoorbeeld nl-ge'))
   +foot('rg');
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
  if(!L.length)return _d('De repeater gaf geen regio-lijst terug.');
  const h=await run('region home'),d=await run('region default');
  if(!h.ok)return h.t;if(!d.ok)return d.t;
  cfg.rgL=L;cfg.rgCut=String(a.t).length>=155;
  const hm=/home is (.*)$/.exec(h.t.trim()),dm=/default scope is (.*)$/.exec(d.t.trim());
  cfg.rgHome=hm&&hm[1]!=='*'?hm[1].trim():'';cfg.rgDef=dm&&dm[1].trim()!=='<null>'?dm[1].trim():'';
  return '';
 }
 async function rgRead(){
  if(rpBusy)return;const my=rpTok;
  if(guest()){msg('rg',_d('Je bent als gast verbonden. Log in als beheerder via Beheer.'),'er');return}
  openCard('rg');
  lock(true,'rg');const m=await rgFetch();if(my!==rpTok||!box.isConnected)return;lock(false);
  if(m){fail('rg',m);return}
  redraw('rg',_d('Uitgelezen {0}',rpHm(Date.now())),'');
 }
 async function rgApply(){
  if(rpBusy)return;const my=rpTok;
  if(guest()){msg('rg',_d('Je bent als gast verbonden.'),'er');return}
  const o=rgCur(),cmds=[];
  for(const n of [o.home,o.def,o.new])if(n&&!rgName(n)){msg('rg',_d('Gebruik alleen letters, cijfers, - en _ in een regionaam.'),'er');return}
  if(o.new)cmds.push('region put '+o.new);
  cfg.rgL.forEach(r=>{if(o.reg[r.n]!==undefined&&o.reg[r.n]!==!!r.f)cmds.push((o.reg[r.n]?'region allowf ':'region denyf ')+r.n)});
  if(o.home!==(cfg.rgHome||'')&&o.home)cmds.push('region home '+o.home);
  if(o.def!==(cfg.rgDef||''))cmds.push('region default '+(o.def||'<null>'));
  cmds.push('region save');
  lock(true,'rg');msg('rg',_d('Toepassen…'));let bad='';
  for(const c of cmds){const r=await run(c);if(my!==rpTok||!box.isConnected)return;if(!r.ok||/^err/i.test(r.t)){bad=r.t||_d('Geen bevestiging van de repeater.');break}}
  if(!bad){const m=await rgFetch();if(my!==rpTok||!box.isConnected)return;if(m)bad=m}
  lock(false);
  if(bad){redraw('rg',_d('✗ Niet toegepast: {0}',bad),'er');return}
  redraw('rg',_d('✓ Toegepast en opgeslagen'),'ok');
 }
 async function read(id){
  if(id==='rg')return rgRead();
  if(rpBusy)return;const c=RPS[id],my=rpTok;
  if(guest()){msg(id,_d('Je bent als gast verbonden. Log in als beheerder via Beheer.'),'er');return}
  openCard(id);
  lock(true,id);const gets=[...new Set(c.f.filter(f=>!f.w).map(f=>f.g))];let n=0;c.f.forEach(f=>{if(f.w)cfg[f.k]=''});
  for(const g of gets){
   const r=await run(g);if(my!==rpTok||!box.isConnected)return;n++;
   if(!r.ok||/^(unknown|error|\?\?)/i.test(r.t)){lock(false);fail(id,r.t);return}
   c.f.filter(f=>f.g===g).forEach(f=>{cfg[f.k]=f.rg!=null?(r.t.split(',')[f.rg]||'').trim():r.t.trim()});
  }
  lock(false);cfg['at_'+id]=Date.now();redraw(id,_d('Uitgelezen {0}',rpHm(Date.now())),'');
 }
 const fail=(id,t)=>{const e=$('rc_s_'+id);e.querySelector('.rcb').hidden=false;if(!e.querySelector('.rmsg')){e.querySelector('.rcb').innerHTML='<p class="cfm er">'+esc(t)+'</p>';return}msg(id,t,'er');const m=e.querySelector('.rmsg[data-m="'+id+'"]');if(m)m.style.color='var(--red)'};
 const redraw=(id,t,cls)=>{const e=$('rc_s_'+id);e.querySelector('.rcb').innerHTML=body(id);e.querySelector('.rcb').hidden=false;bindCard(id);msg(id,t,cls)};
 async function apply(id){
  if(id==='rg')return rgApply();
  if(rpBusy)return;const c=RPS[id],o=cur(id),my=rpTok;
  if(guest()){msg(id,_d('Je bent als gast verbonden.'),'er');return}
  for(const f of c.f)if(f.ck&&String(o[f.k])!==String(cfg[f.k])&&!f.ck(o[f.k])){msg(id,f.m,'er');return}
  const radioCh=c.f.some(f=>f.rg!=null&&String(o[f.k])!==String(cfg[f.k]));
  const b=box.querySelector('[data-ap="'+id+'"]');
  const arm=radioCh||c.f.some(f=>f.w&&o[f.k]);
  if(arm&&!armed){armed=1;b.textContent=_d('Zeker weten?');msg(id,c.arm||_d('Tik nogmaals om de radio te wijzigen.'),'er');setTimeout(()=>{if(armed&&box.isConnected){armed=0;b.textContent=_d('Toepassen');msg(id,'')}},5000);return}
  armed=0;
  const cmds=[];
  if(radioCh)cmds.push(['radio','set radio '+c.f.filter(f=>f.rg!=null).map(f=>o[f.k]).join(',')]);
  c.f.forEach(f=>{if(f.s&&String(o[f.k])!==String(cfg[f.k]))cmds.push([f.k,f.s(o[f.k]),f.ok])});
  lock(true,id);msg(id,_d('Toepassen…'));let bad='';
  for(const [key,cmd,okre] of cmds){
   const r=await run(cmd);if(my!==rpTok||!box.isConnected)return;
   if(!r.ok||!(okre||/^ok/i).test(r.t)){bad=r.t||_d('Geen bevestiging van de repeater.');break}
   if(key==='radio')c.f.filter(f=>f.rg!=null).forEach(f=>cfg[f.k]=o[f.k]);else cfg[key]=o[key];
  }
  lock(false);
  if(!bad)c.f.forEach(f=>{if(f.w){cfg[f.k]='';const e=box.querySelector('#rc_s_'+id+' [data-f="'+f.k+'"]');if(e)e.value=''}});
  upd(id);
  if(bad){msg(id,_d('✗ Niet toegepast: {0}',bad),'er');return}
  msg(id,_d('✓ Toegepast')+(radioCh?_d('. Actief na herstarten van de repeater.'):''),'ok');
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
  if(c==='reboot'){if(!armed){armed=1;$('rcRs').textContent=_d('Tik nogmaals om te bevestigen');$('rcRs').style.color='var(--red)';setTimeout(()=>{armed=0;const s=$('rcRs');if(s){s.textContent=_d('Daarna moet je opnieuw inloggen');s.style.color=''}},4000);return}armed=0}
  if(rpBusy)return;const my=rpTok;lock(true);$('rcAm').style.color='';$('rcAm').textContent=_d('Bezig…');
  const r=await rpCmdRun(k,kf,c);if(my!==rpTok||!box.isConnected)return;lock(false);
  const A=$('rcAm');
  if(r.e&&(/^Geen antwoord/.test(r.r)||r.r.indexOf(_d('Geen antwoord van de repeater.'))===0))A.textContent=(c==='reboot'?_d('De opdracht is verstuurd. De repeater herstart, log daarna opnieuw in.'):_d('Geen bevestiging ontvangen. De opdracht kan toch zijn uitgevoerd.')),A.style.color='#ff9f0a';
  else if(r.e)A.textContent='✗ '+r.r,A.style.color='#ff9f0a';
  else A.textContent=c==='advert'?_d('✓ Advertentie verzonden'):c==='clock sync'?_d('✓ Tijd gesynchroniseerd'):_d('✓ Herstart opdracht verstuurd. Log daarna opnieuw in.'),A.style.color='#34c759';
  aMsg=A.textContent;
 }
 const wire=()=>{
  Object.keys(RPS).forEach(id=>{
   const e=$('rc_s_'+id);
   e.querySelector('.rch').onclick=ev=>{if(ev.target.closest('.rcf'))return;const v=e.querySelector('.rcv');open[id]=!v.classList.contains('up');foldH(e.querySelector('.rcb'),v,open[id])};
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
 $('rp').innerHTML='<div class="rhd"><div class="n">'+esc(nm)+'</div><div class="i">'+esc(rpVia(k))+'</div></div>'
  +'<div class="gl">'+_d('Route')+'</div><div class="grp" style="padding:0">'+row('',_d('Automatisch'),_d('Laat het mesh de route zoeken (flood)'))+reps.map(x=>row(x.slice(0,2),adv[x].n,x.slice(0,8)+(adv[x].h===0?' · '+_d('direct'):adv[x].h?' · '+(adv[x].h>1?_d('{0} hops',adv[x].h):_d('{0} hop',adv[x].h)):'')+(rpo[x.slice(0,8)]?' · '+_d('mijn repeater'):''))).join('')+'</div>'
  +'<p class="cfh">'+_d('Het verzoek gaat dan eerst naar de gekozen repeater en van daaruit naar {0}. De keuze wordt op deze telefoon onthouden.',esc(nm))+'</p>';
 rpHelp();rpX(_d('Pad'));
 $('rp').querySelectorAll('.rr[data-v]').forEach(e=>e.onclick=()=>{const v=e.dataset.v;if(v)rpv[k]=v;else delete rpv[k];rpvSave();delete rpStC[k];rpDet(k,0)});
}
// what does the node really hold? After a restart of the node (or after a guest login) our admin session is gone, whatever this page remembers
async function rpSync(k,tab,my){
 if(!rpo[k]||rpo[k].g||rpBusy||Date.now()-(rpSyT[k]||0)<4000)return;rpSyT[k]=Date.now();
 try{
  const r=await fetch('/api/rpt',{cache:'no-store'});if(!r.ok)return;const j=await r.json();
  const ok=j.lk===k&&j.lr>=2,was=!!rpLost[k];
  if(ok&&was)delete rpLost[k];else if(!ok&&!was){rpLost[k]=true;delete rpStC[k]}else return;
  if(my===rpTok&&rpCur===k&&!rpBusy)rpDet(k,tab,1);
 }catch(e){}
}
function rpDet(k,tab,auto){
 rpCur=k;const my=++rpTok;rpBusy=false;tab=tab||0;if(!auto)rpSync(k,tab,my);
 const kf=Object.keys(adv).find(x=>x.startsWith(k))||k,o=adv[kf]||{},nm=(rpo[k]&&rpo[k].n)||o.n||'?',adm=()=>!!rpo[k]&&!rpo[k].g&&!rpLost[k],tm=tab===2&&adm();
 $('cfg').classList.toggle('tmode',tm);
 if(rpCurT[k]!==tab){if(rpCurT[k]!==undefined)rpPrevT[k]=rpCurT[k];rpCurT[k]=tab}
 let h='<div class="rhd"><div class="n">'+esc(nm)+'</div><div class="i">ID '+esc(k)+(o.h==null?'':o.h===0?' · '+_d('direct gehoord'):' · '+(o.h===1?_d('{0} hop',o.h):_d('{0} hops',o.h)))+(rpv[k]?' · '+_d('eigen route'):'')+'</div></div>';
 h+='<div class="rpc">'+[_d('Status'),_d('Instellingen'),'CLI'].map((t,i)=>'<button type="button" data-t="'+i+'" class="'+(i===tab?'on':'')+'">'+t+'</button>').join('')+'</div>';
 if(tm)h='<div class="tmb"><button type="button" class="tmx" id="tmX" aria-label="'+_d('Terug')+'"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>'+h.slice(h.indexOf('<div class="rpc">'))+'</div>';
 const chips=()=>$('rp').querySelectorAll('.rpc button').forEach(b=>b.onclick=()=>rpDet(k,+b.dataset.t));
 if(tab>=1&&adm()){$('rp').innerHTML=h;chips();if(tm)$('tmX').onclick=()=>rpDet(k,rpPrevT[k]===1?1:0);(tab===1?rpSetTab:rpTermTab)(k,kf,nm);rpX();return}
 if(tab>=1){h+='<div id="rpBhW">'+rpBeh(false,rpIsLost(k))+'</div><p class="cfm" style="margin:12px 20px">'+_d('Log eerst in als beheerder.')+'</p>';
  $('rp').innerHTML=h;chips();$('rpBh').onclick=()=>rpLogin(k,nm,kf,false);rpHelp();rpX();return}
 const sc=rpStC[k],nc=rpNbC[k],hm=t=>rpHm(t);
 const rw=(a,b)=>'<div class="kv"><span>'+a+'</span><span>'+b+'</span></div>',now=Math.floor(Date.now()/1000);
 const nbBody=()=>!nc?'<p class="cfm">'+_d('Nog niet opgehaald. Tik op het ververs-icoon voor de 6 sterkste buren.')+'</p>':!nc.nb.length?'<p class="cfm">'+_d('Deze repeater heeft nog geen buren gehoord.')+'</p>':'<div class="rcn">'+_d('De {0} sterkste van {1} · bijgewerkt {2}',nc.nb.length,nc.tot,hm(nc.at))+'</div>'+rpNb(nc)+(nc.nb.length<nc.tot?'<button type="button" class="rcl" id="rpNbM">'+_d('Toon meer ({0})',(nc.tot-nc.nb.length))+'</button>':'');
 const verBody=()=>rpVer[k]?'<div class="kv" style="min-height:58px"><span>'+_d('Firmware')+'</span><span style="text-align:right;word-break:break-word">'+esc(rpVer[k].t)+'<small>'+_d('Bijgewerkt {0}',hm(rpVer[k].at))+'</small></span></div>':'<p class="cfm">'+_d('Nog niet opgehaald. Tik op het ververs-icoon.')+'</p>';
 const ciBody=()=>rw(_d('Naam'),esc(nm))+rw('ID',esc(k))+rw(_d('Rol'),'<span id="rpRo">'+(rpStC[k]?rpRole(rpStC[k].role):adm()?_d('beheerder'):rpo[k]?_d('gast'):_d('onbekend'))+'</span>')+(o.t?rw(_d('Laatst gehoord'),ago(now-o.t)):'')+(o.la!=null?rw(_d('Locatie'),rpD(o.la,4)+', '+rpD(o.lo,4)+' '+rpMap(o)):'')+(rpStC[k]&&rpStC[k].fw?rw(_d('Firmware-niveau'),rpStC[k].fw):'');
 h+='<div id="rpBhW">'+rpBeh(adm(),rpIsLost(k))+'</div>'
  +rpCard('st',_d('Status'),{rf:1,open:!!rpOpen[k+'st']&&!!sc,body:sc?rpStRows(sc,rpStP[k]):'<p class="cfm">'+_d('Nog niet opgehaald. Tik op het ververs-icoon.')+'</p>',sub:_d('Wordt alleen op verzoek opgehaald, zodat het mesh rustig blijft.')})
  +rpCard('nb',_d('Buren'),{rf:1,right:nc?nc.tot:'',open:!!rpOpen[k+'nb']&&!!nc,body:nbBody(),sub:_d('Andere repeaters die deze repeater direct hoort.')})
  +rpCard('pg',_d('Ping'),{rf:1,open:!!rpOpen[k+'pg']&&!!rpPC[k],body:rpPC[k]||'<p class="cfm">'+_d('Nog niet getest. Tik op het ververs-icoon.')+'</p>',sub:_d('Test of de repeater jou direct hoort, zonder andere repeaters ertussen.')})
  +rpCard('ci',_d('Contactinfo'),{open:!!rpOpen[k+'ci'],body:ciBody(),sub:_d('Naam, rol en locatie.')})
  +rpCard('vr',_d('Versie'),{rf:1,open:!!rpOpen[k+'vr']&&!!rpVer[k],body:verBody(),sub:_d('Vraagt de repeater om zijn firmwareversie (opdracht ver).')})
  +'<div class="grp rcd" style="padding:0"><div class="rch" id="rpPd">'+rpIc('pd')+'<b>'+_d('Pad')+'</b><span class="rcr">'+esc(rpVia(k))+'</span>'+RPCH+'</div></div><p class="cfh rcs">'+(rpv[k]?_d('Eigen route. Tik om te wijzigen of te herstellen.'):_d('Automatisch. Tik om zelf een route te kiezen.'))+'</p>'
  +(rpSv[k]?'<button type="button" class="pbtn" id="rpFg" style="background:none;color:var(--mut)">'+_d('Bewaard wachtwoord wissen')+'</button>':'')
  +(rpo[k]&&rpo[k].g?'<button type="button" class="pbtn" id="rpRm" style="background:none;color:var(--mut)">'+_d('Uit mijn lijst halen')+'</button>':'');
 $('rp').innerHTML=h;chips();rpHelp();rpX();
 const alive=()=>my===rpTok&&$('rc_st'),cb=id=>$('rc_'+id).querySelector('.rcb');
 const setOpen=id=>{const e=$('rc_'+id);e.querySelector('.rcb').hidden=false;e.querySelector('.rcv').classList.add('up');rpOpen[k+id]=true};
 const busy=(b,id)=>{rpBusy=b;$('rp').querySelectorAll('.rcf,#rpNbM').forEach(x=>{x.disabled=b});const f=id&&$('rp').querySelector('.rcf[data-f="'+id+'"]');if(f)f.classList.toggle('sp',b)};
 const bind=()=>{
  const bh=$('rpBh');if(bh)bh.onclick=()=>rpLogin(k,nm,kf,adm());
  const pd=$('rpPd');if(pd)pd.onclick=()=>rpRoute(k,nm);
  const m=$('rpNbM');if(m)m.onclick=()=>nbGo(true);
 };
 $('rp').querySelectorAll('.rch[data-c]').forEach(e=>e.onclick=ev=>{if(ev.target.closest('.rcf'))return;const v=e.querySelector('.rcv');rpOpen[k+e.dataset.c]=!v.classList.contains('up');foldH(e.parentNode.querySelector('.rcb'),v,rpOpen[k+e.dataset.c])});
 $('rp').querySelectorAll('.rcf').forEach(e=>e.onclick=ev=>{ev.stopPropagation();if(e.dataset.f==='st')status();else if(e.dataset.f==='vr')verGo();else if(e.dataset.f==='pg')ping();else nbGo(false)});
 async function status(quiet){   // quiet: fetched by itself after logging in, the card stays as it is so the screen does not jump
  if(rpBusy)return;busy(true,'st');if(!quiet)setOpen('st');const old=rpStC[k]?rpStRows(rpStC[k],rpStP[k]):'';cb('st').innerHTML='<p class="cfm">'+_d('Status ophalen…')+'</p>'+old;rpHelp();
  const j=await rpReq('status',kf,'');if(!alive())return;
  if(j&&j.st===2){if(rpStC[k])rpStP[k]=rpStC[k];j.at=Date.now();rpStC[k]=j;cb('st').innerHTML=rpStRows(j,rpStP[k]);role(j);
   busy(false,'st')}
  else{busy(false,'st');cb('st').innerHTML='<p class="cfm er">'+esc(j?rpNoAns(j):rpErr)+'</p>'+old}
  rpHelp();
 }
 function role(j){
  if(j.role>=2)delete rpLost[k];else if(rpo[k]&&!rpo[k].g)rpLost[k]=true;   // we thought we were admin, but the repeater sees a guest
  if(j.role>=2&&(!rpo[k]||rpo[k].g)){rpo[k]={n:nm};rpoSave()}
  else if(j.role<2&&!rpo[k]){rpo[k]={n:nm,g:1};rpoSave()}   // looked at as a guest: stays in your list
  $('rpBhW').innerHTML=rpBeh(adm(),rpIsLost(k));rpHelp();bind();const r=$('rpRo');if(r)r.textContent=rpRole(j.role);
 }
async function verGo(){
  if(rpBusy)return;busy(true,'vr');setOpen('vr');const old=rpVer[k]?verBody():'';cb('vr').innerHTML='<p class="cfm">'+_d('Versie ophalen…')+'</p>';
  const fail=m=>{cb('vr').innerHTML='<p class="cfm er">'+esc(m)+'</p>'+old};
  if(!rpStC[k]&&!adm()){const l=await rpReq('login',kf,'');if(!alive())return;if(!l||l.st!==2){busy(false,'vr');fail(l?_d('Inloggen als gast lukte niet.'):rpErr);return}}   // a guest login first (blank password)
  const v=await rpReq('cmd',kf,'ver');if(!alive())return;busy(false,'vr');
  if(v&&v.st===2&&v.txt){rpVer[k]={t:v.txt,at:Date.now()};cb('vr').innerHTML=verBody()}
  else{const m=v?(v.err||''):rpErr;fail(/inloggen/i.test(m)?_d('De node is niet meer ingelogd. Log opnieuw in via Beheer.'):v?_d('Geen antwoord. Sommige repeaters geven de versie alleen aan beheerders.'):m)}
 }
 async function nbGo(add){
  if(rpBusy)return;const c=rpNbC[k];busy(true,'nb');setOpen('nb');
  const j=await rpReq('nb',kf,add&&c?String(c.nb.length):'0');if(!alive())return;busy(false,'nb');
  if(j&&j.st===2){rpNbC[k]={tot:j.tot,nb:add&&c?c.nb.concat(j.nb):j.nb,at:Date.now()};nc2()}
  else{let m=$('rpNbE');if(!m){cb('nb').insertAdjacentHTML('afterbegin','<p class="cfm er" id="rpNbE"></p>');m=$('rpNbE')}m.textContent=j?_d('Geen antwoord van de repeater. Probeer het opnieuw.'):rpErr}
 }
 function nc2(){const c=rpNbC[k];cb('nb').innerHTML=!c.nb.length?'<p class="cfm">'+_d('Deze repeater heeft nog geen buren gehoord.')+'</p>':'<div class="rcn">'+_d('De {0} sterkste van {1} · bijgewerkt {2}',c.nb.length,c.tot,hm(c.at))+'</div>'+rpNb(c)+(c.nb.length<c.tot?'<button type="button" class="rcl" id="rpNbM">'+_d('Toon meer ({0})',(c.tot-c.nb.length))+'</button>':'');$('rc_nb').querySelector('.rcr').textContent=c.tot;bind()}
 async function ping(){
  if(rpBusy)return;busy(true,'pg');setOpen('pg');cb('pg').innerHTML='<p class="cfm">'+_d('Even wachten, een ping kan tot ongeveer 10 s duren')+'</p>';
  const j=await rpReq('ping',kf);if(!alive())return;busy(false,'pg');
  const sn=v=>'<span style="color:'+rpCol(v)+'">SNR '+rpD(v,1)+' dB</span>';
  cb('pg').innerHTML=rpPC[k]=j&&j.st===2?rw(_d('Direct bereik'),'<span style="color:#34c759">'+_d('ja')+'</span>')+rw(_d('De repeater hoort jou'),sn(j.so))+rw(_d('Jij hoort de repeater'),sn(j.sb))+rw(_d('Tijd heen en terug'),rpD(j.ms/1000,1)+' s')
   :'<p class="cfm er">'+esc(j?_d('De repeater antwoordde niet direct. Hij kan te ver weg zijn of alleen via andere repeaters bereikbaar.'):rpErr)+'</p>';
 }
 const rm=$('rpRm');if(rm)rm.onclick=async()=>{if(rpSv[k])await rpPwSave(kf,'');delete rpo[k];rpoSave();rpList()};
 const fg=$('rpFg');if(fg)fg.onclick=async()=>{await rpPwSave(kf,'');rpLost[k]=true;delete rpStC[k];rpDet(k,0)};
 bind();
 if(auto&&!sc)status(true);
}
$('rp').addEventListener('click',e=>{if(e.target.closest('a'))return;const r=e.target.closest('.rr');if(r&&r.dataset.k)rpDet(r.dataset.k,0)});
$('rptabs').children[0].onclick=()=>rpTab(0);$('rptabs').children[1].onclick=()=>rpTab(1);
$('f_rpt').onchange=()=>{try{localStorage.setItem('dwst_rpt',$('f_rpt').checked?'1':'0')}catch(e){}rpApply()};
rpApply();

/* language choice: changes the page right away */
(function(){
 let v='auto';try{v=localStorage.getItem('dwst_lang')||'auto'}catch(e){}
 $('f_lang').value=LNG[v]?v:'auto';
 $('f_lang').onchange=()=>{
  try{localStorage.setItem('dwst_lang',$('f_lang').value)}catch(e){}
  lang=langPick();applyLang();rpsMake();
  if(typeof ovMode!=='undefined'&&ovMode==='cfg')$('ovt').textContent=_t('s.title');
  if(stS){sysInfo(stS);$('pidt').textContent=_t('s.nodeid',stS.id)}
  ntHint();pushUi();lkKey='';lkDraw();
  const sel=$('f_net'),o=sel.options[0];if(o&&o.value==='')o.textContent=_t('s.pick');
  $('f_pass').eye(false);if(stS)wifiMsg(stS);
 };
 applyLang();
})();
</script></body></html>
)rawliteral";
