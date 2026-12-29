#pragma once
#include <pgmspace.h>

// the page at /update: choose the upgrade file of your board (mc7580-v3-upgrade.bin or mc7580-v4-upgrade.bin), upload with progress, wait until the node is back (own style; the upload itself is handled by AsyncElegantOTA)
static const char UPDATE_PAGE[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="nl"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="color-scheme" content="dark light">
<meta name="apple-mobile-web-app-capable" content="yes"><meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black">
<title>MC7580 update</title>
<style>
:root{--bg:#f2f2f7;--cd:#fff;--fg:#1b1b1b;--mu:#6b6b6b;--bt:#e5e5ea;--ln:rgba(60,60,67,.18);--ac:#5a55c3;--lk:#5a55c3;--ok:#34c759;--er:#d9372b}
:root[data-theme=dark]{--lk:#9b97f5;--bg:#1c1c1e;--cd:#2c2c2e;--fg:#f2f2f7;--mu:#9a9aa2;--bt:#3a3a3c;--ln:rgba(255,255,255,.14);--er:#ff6b61}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.4 -apple-system,system-ui,sans-serif;min-height:100vh;padding:max(10px,env(safe-area-inset-top)) 16px max(20px,env(safe-area-inset-bottom))}
main{max-width:480px;margin:0 auto}
header{display:flex;align-items:center;justify-content:space-between;margin:0 0 14px}
header h1{font-size:17px;font-weight:600;margin:0}
#x,#q{width:40px;height:40px;border-radius:50%;border:1px solid rgba(0,0,0,.07);background:linear-gradient(180deg,rgba(255,255,255,.95),rgba(255,255,255,.6) 60%,rgba(255,255,255,.8)),rgba(235,235,240,.7);box-shadow:inset 0 1px 0 #fff,0 4px 14px rgba(0,0,0,.1);color:var(--fg);display:flex;align-items:center;justify-content:center;cursor:pointer;padding:0}
:root[data-theme=dark] :is(#x,#q){border-color:rgba(255,255,255,.13);background:linear-gradient(180deg,rgba(255,255,255,.12),rgba(255,255,255,.03) 55%,rgba(255,255,255,.07)),rgba(40,40,44,.7);box-shadow:inset 0 1px 0 rgba(255,255,255,.34),0 4px 14px rgba(0,0,0,.4)}
#q.on{color:var(--lk)}
.card{background:var(--cd);border-radius:22px;padding:0 18px;margin:0 0 12px}
.row{display:flex;justify-content:space-between;align-items:center;gap:12px;min-height:56px;font-size:17px}
.row+.row{border-top:.5px solid var(--ln)}
.row span:last-child{font-size:16px;color:var(--mu);text-align:right}
#drop{display:block;background:var(--cd);border-radius:22px;padding:28px 18px;text-align:center;border:1.5px dashed var(--ln);cursor:pointer}
#drop.on{border-color:var(--ac)}
#drop svg{color:var(--mu)}
#drop b{font-weight:400;color:var(--lk);white-space:nowrap}
#drop small{display:block;color:var(--mu);font-size:13px;margin-top:4px}@media(hover:none){#drop small{display:none}}   /* no dragging on a phone */
#fn{font-size:16px;margin-top:8px;word-break:break-all}
.note{font-size:12px;line-height:1.5;color:var(--mu);margin:10px 20px 0}#s2 .note{font-size:14px}
.pan{background:var(--cd);border-radius:22px;padding:18px}
.bar{height:8px;border-radius:4px;background:var(--bt);overflow:hidden;margin:10px 0 8px}
.bar i{display:block;height:100%;width:0;background:var(--ok);border-radius:4px;transition:width .2s}
.cap{display:flex;justify-content:space-between;font-size:13px;color:var(--mu)}
.done{text-align:center;padding:24px 16px}
.done .ck{width:46px;height:46px;border-radius:50%;background:var(--ok);margin:0 auto 10px;display:flex;align-items:center;justify-content:center;color:#fff}
.done h2{font-size:17px;font-weight:600;margin:0}
.done p{font-size:14px;color:var(--mu);margin:6px 0 0}
.btn{display:flex;width:100%;height:50px;border-radius:25px;border:0;margin-top:14px;align-items:center;justify-content:center;font-size:17px;cursor:pointer;background:var(--ac);color:#fff}
.btn.off{background:var(--bt);color:var(--mu)}
.btn.sec{background:var(--bt);color:var(--fg)}
#er{min-height:20px;color:var(--er);font-size:14px;margin:10px 4px 0}
[hidden]{display:none!important}
</style>
<script>(function(){var t;try{t=localStorage.getItem("dwst_theme")}catch(e){}if(t!=="dark"&&t!=="light")t=matchMedia("(prefers-color-scheme: dark)").matches?"dark":"light";document.documentElement.dataset.theme=t})()</script>
</head><body><main>
<header><button id="x" type="button" aria-label="Terug naar de chat" data-ia="back"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><h1 data-i="h">Firmware-update</h1><button id="q" type="button" aria-label="Uitleg" data-ia="exp"><svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M9.6 9.6a2.45 2.45 0 1 1 3.6 2.15c-.8 .45 -1.2 .95 -1.2 1.85"/><circle cx="12" cy="16.6" r=".65" fill="currentColor"/></svg></button></header>
<div class="card"><div class="row"><span data-i="cur">Nu geïnstalleerd</span><span id="vc">...</span></div><div class="row"><span data-i="blt">Gebouwd</span><span id="vb">...</span></div></div>
<section id="s1">
<label id="drop" for="fi"><svg width="32" height="32" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h10a2 2 0 0 0 2-2V8z"/><path d="M14 3v5h5M12 18v-6M9.5 14.5L12 12l2.5 2.5"/></svg><div id="fn" data-ih="pick"></div></label>
<input type="file" id="fi" accept=".bin,application/octet-stream" hidden>
<div class="note" id="n1" data-i="n1" hidden>Na het uploaden controleert de node het bestand en start zichzelf opnieuw op. Instellingen blijven bewaard. De node vergeet de berichten; wat je op dit apparaat al hebt gelezen, blijft hier staan.</div>
</section>
<section id="s2" hidden><div class="pan"><div class="cap" style="font-size:15px;color:var(--fg)"><span id="pn">firmware.bin</span><span id="ps" style="color:var(--mu)"></span></div><div class="bar"><i id="pb"></i></div><div class="cap"><span id="pt"></span><span id="pp">0%</span></div></div><div class="note" data-i="n2">Sluit deze pagina niet en haal de stroom er niet af.</div></section>
<section id="s3" hidden><div class="pan done"><div class="ck"><svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg></div><h2 id="dt" data-i="ok">Update gelukt</h2><p id="dm"></p></div></section>
<div id="er" role="alert"></div>
<button type="button" class="btn" id="go" data-i="go">Update starten</button>
<button type="button" class="btn off" id="rl" hidden data-i="wait">Even wachten...</button>
</main>
<script>
const $=id=>document.getElementById(id);
const L={
nl:{back:'Terug naar de chat',exp:'Uitleg',pick1:'Kies het bestand<br><b>{0}</b><small>Of sleep het hierheen</small>',h:'Firmware-update',cur:'Nu geïnstalleerd',blt:'Gebouwd',unk:'onbekend',
 pick:'Kies het upgrade-bestand voor jouw bord <b>mc7580-v3-upgrade.bin</b> of <b>mc7580-v4-upgrade.bin</b><small>Of sleep het hierheen</small>',
 n1:'Na het uploaden controleert de node het bestand en start zichzelf opnieuw op. Instellingen blijven bewaard. De node vergeet de berichten; wat je op dit apparaat al hebt gelezen, blijft hier staan.',n2:'Sluit deze pagina niet en haal de stroom er niet af.',
 ok:'Update gelukt',go:'Update starten',wait:'Even wachten...',up:'Uploaden',inst:'Installeren',chkf:'Bestand controleren',rst:'De node start opnieuw op',
 merged:'Dit is het bestand voor de eerste keer flashen. Kies het bestand met upgrade in de naam.',
 other:'Dit bestand is voor de Heltec {0}, maar deze node is een Heltec {1}. Kies mc7580-{2}-upgrade.bin.',
 v4only:'Deze node is een Heltec V4. Kies mc7580-v4-upgrade.bin.',
 nofile:'Kies eerst het upgrade-bestand voor jouw bord.',
 nofw:'Dit lijkt geen firmware-bestand voor de node (het upgrade-bestand van jouw bord).',
 locked:'De node is vergrendeld. Ontgrendel eerst de instellingen in de chat (opdracht unlock <wachtwoord>) en probeer het opnieuw.',
 refused:'De node weigerde het bestand ({0}).',noconn:'Geen verbinding met de node.',
 gone:'De node reageert niet meer. Wacht even en open de pagina opnieuw.',back2:'De node draait weer. Herlaad de chat om de nieuwe versie te gebruiken.',reload:'Chat herladen',loc:'nl-NL',dec:','},
en:{back:'Back to the chat',exp:'Explanation',pick1:'Choose the file<br><b>{0}</b><small>Or drag it here</small>',h:'Firmware update',cur:'Currently installed',blt:'Built',unk:'unknown',
 pick:'Choose the upgrade file for your board <b>mc7580-v3-upgrade.bin</b> or <b>mc7580-v4-upgrade.bin</b><small>Or drag it here</small>',
 n1:'After uploading, the node checks the file and restarts itself. Settings are kept. The node forgets the messages; what you have already read on this device stays here.',n2:'Do not close this page and do not remove the power.',
 ok:'Update successful',go:'Start update',wait:'Please wait...',up:'Uploading',inst:'Installing',chkf:'Checking file',rst:'The node is restarting',
 merged:'This is the file for the first flash. Choose the file with upgrade in its name.',
 other:'This file is for the Heltec {0}, but this node is a Heltec {1}. Choose mc7580-{2}-upgrade.bin.',
 v4only:'This node is a Heltec V4. Choose mc7580-v4-upgrade.bin.',
 nofile:'First choose the upgrade file for your board.',
 nofw:'This does not look like a firmware file for the node (the upgrade file for your board).',
 locked:'The node is locked. First unlock the settings in the chat (command unlock <password>) and try again.',
 refused:'The node refused the file ({0}).',noconn:'No connection to the node.',
 gone:'The node no longer responds. Wait a moment and open the page again.',back2:'The node is running again. Reload the chat to use the new version.',reload:'Reload chat',loc:'en-GB',dec:'.'},
de:{back:'Zurück zum Chat',exp:'Erklärung',pick1:'Wähle die Datei<br><b>{0}</b><small>Oder ziehe sie hierher</small>',h:'Firmware-Update',cur:'Aktuell installiert',blt:'Erstellt',unk:'unbekannt',
 pick:'Wähle die Upgrade-Datei für dein Board <b>mc7580-v3-upgrade.bin</b> oder <b>mc7580-v4-upgrade.bin</b><small>Oder ziehe sie hierher</small>',
 n1:'Nach dem Hochladen prüft der Node die Datei und startet sich selbst neu. Einstellungen bleiben erhalten. Der Node vergisst die Nachrichten; was du auf diesem Gerät schon gelesen hast, bleibt hier.',n2:'Schließe diese Seite nicht und trenne die Stromversorgung nicht.',
 ok:'Update erfolgreich',go:'Update starten',wait:'Bitte warten...',up:'Hochladen',inst:'Installieren',chkf:'Datei wird geprüft',rst:'Der Node startet neu',
 merged:'Das ist die Datei für das erste Flashen. Wähle die Datei mit upgrade im Namen.',
 other:'Diese Datei ist für das Heltec {0}, aber dieser Node ist ein Heltec {1}. Wähle mc7580-{2}-upgrade.bin.',
 v4only:'Dieser Node ist ein Heltec V4. Wähle mc7580-v4-upgrade.bin.',
 nofile:'Wähle zuerst die Upgrade-Datei für dein Board.',
 nofw:'Das sieht nicht nach einer Firmware-Datei für den Node aus (die Upgrade-Datei für dein Board).',
 locked:'Der Node ist gesperrt. Entsperre zuerst die Einstellungen im Chat (Befehl unlock <Passwort>) und versuche es erneut.',
 refused:'Der Node hat die Datei abgelehnt ({0}).',noconn:'Keine Verbindung zum Node.',
 gone:'Der Node antwortet nicht mehr. Warte einen Moment und öffne die Seite erneut.',back2:'Der Node läuft wieder. Lade den Chat neu, um die neue Version zu verwenden.',reload:'Chat neu laden',loc:'de-DE',dec:','}};
let lang='nl';
(function(){let p='auto';try{p=localStorage.getItem('dwst_lang')||'auto'}catch(e){}if(!L[p]){const n=String(navigator.language||'nl').slice(0,2).toLowerCase();p=L[n]?n:'en'}lang=p})();
const t=(k,...a)=>{let x=L[lang][k];a.forEach((v,i)=>{x=x.replace('{'+i+'}',v)});return x};
document.documentElement.lang=lang;
document.querySelectorAll('[data-i]').forEach(e=>{e.textContent=t(e.dataset.i)});
document.querySelectorAll('[data-ih]').forEach(e=>{e.innerHTML=t(e.dataset.ih)});
document.querySelectorAll('[data-ia]').forEach(e=>{e.setAttribute('aria-label',t(e.dataset.ia))});
$('pt').textContent=t('up');
let file=null,busy=false,board='';   // board: v3 or v4, from /api/state (empty: unknown, then nothing is checked)
/* a file for the other board, or the file for the first flash, is refused before anything is sent */
function chk(n){
 n=(n||'').toLowerCase();
 if(n.indexOf('merged')>=0)return t('merged');
 if(!board)return '';
 const o=board==='v4'?'v3':'v4';
 if(n.indexOf('-'+o+'-')>=0)return t('other',o.toUpperCase(),board.toUpperCase(),board);
 if(board==='v4'&&n.indexOf('-v4-')<0)return t('v4only');
 return '';
}
const fmt=n=>n>=1048576?(n/1048576).toFixed(1).replace('.',t('dec'))+' MB':Math.round(n/1024)+' KB';
const err=t=>{$('er').textContent=t||''};
async function ver(){try{const r=await fetch('/api/state',{cache:'no-store'});if(!r.ok)return;const s=await r.json();board=s.hw?(/V4/i.test(s.hw)?'v4':'v3'):'';if(file)err(chk(file.name));else if(board)$('fn').innerHTML=t('pick1','mc7580-'+board+'-upgrade.bin');   // the node knows its board: only that file is named
 $('vc').textContent=[(s.gv||'').replace(/^MC7580 v?/,''),s.gc].filter(Boolean).join(' · ')||t('unk');const d=s.gb?new Date(s.gb*1000):null;$('vb').textContent=d?d.toLocaleDateString(t('loc'),{day:'2-digit',month:'2-digit',year:'numeric'}).replace(/\//g,'-')+' '+d.toLocaleTimeString(t('loc'),{hour:'2-digit',minute:'2-digit'}):t('unk')}catch(e){}}
ver();
$('q').onclick=()=>{$('n1').hidden=!$('n1').hidden;$('q').classList.toggle('on',!$('n1').hidden)};
$('x').onclick=()=>{if(busy)return;if(navigator.standalone)location.replace('/');else location.href='/'};
function pick(f){err('');if(!f)return;file=f;err(chk(f.name));$('fn').innerHTML='';$('fn').textContent=f.name+' ('+fmt(f.size)+')'}
$('fi').onchange=()=>pick($('fi').files[0]);
const dr=$('drop');
['dragenter','dragover'].forEach(e=>dr.addEventListener(e,ev=>{ev.preventDefault();dr.classList.add('on')}));
['dragleave','drop'].forEach(e=>dr.addEventListener(e,ev=>{ev.preventDefault();dr.classList.remove('on')}));
dr.addEventListener('drop',ev=>{const f=ev.dataTransfer&&ev.dataTransfer.files[0];if(f)pick(f)});
/* MD5 of the file: the node checks it after the upload, so a damaged file is refused */
function md5(buf){
 const S=[7,12,17,22,5,9,14,20,4,11,16,23,6,10,15,21],K=new Int32Array(64);
 for(let i=0;i<64;i++)K[i]=Math.floor(Math.abs(Math.sin(i+1))*4294967296)|0;
 const n=buf.byteLength,len=(((n+8)>>>6)+1)*64,p=new Uint8Array(len);
 p.set(new Uint8Array(buf));p[n]=0x80;
 const dv=new DataView(p.buffer);dv.setUint32(len-8,(n<<3)>>>0,true);dv.setUint32(len-4,Math.floor(n/536870912),true);
 const M=new Int32Array(len/4);for(let i=0;i<M.length;i++)M[i]=dv.getInt32(i*4,true);
 let a0=0x67452301|0,b0=0xefcdab89|0,c0=0x98badcfe|0,d0=0x10325476|0;
 for(let o=0;o<M.length;o+=16){
  let A=a0,B=b0,C=c0,D=d0;
  for(let i=0;i<64;i++){
   let F,g;
   if(i<16){F=(B&C)|(~B&D);g=i}else if(i<32){F=(D&B)|(~D&C);g=(5*i+1)&15}else if(i<48){F=B^C^D;g=(3*i+5)&15}else{F=C^(B|~D);g=(7*i)&15}
   const s=S[(i>>4)*4+(i&3)];
   F=(F+A+K[i]+M[o+g])|0;A=D;D=C;C=B;B=(B+((F<<s)|(F>>>(32-s))))|0;
  }
  a0=(a0+A)|0;b0=(b0+B)|0;c0=(c0+C)|0;d0=(d0+D)|0;
 }
 let h='';for(const w of [a0,b0,c0,d0])for(let k=0;k<4;k++)h+=((w>>>(k*8))&255).toString(16).padStart(2,'0');
 return h;
}
const show=n=>{['s1','s2','s3'].forEach((k,i)=>$(k).hidden=i+1!==n);$('q').style.visibility=n===1?'':'hidden'};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
async function up(){
 if(busy)return;
 if(!file){err(t('nofile'));return}
 {const c=chk(file.name);if(c){err(c);return}}
 err('');
 const buf=await file.arrayBuffer();
 if(buf.byteLength<100000||new Uint8Array(buf)[0]!==0xE9){err(t('nofw'));return}
 busy=true;$('go').hidden=true;show(2);$('pn').textContent=file.name;$('ps').textContent=fmt(file.size);
 $('pt').textContent=t('chkf');await sleep(30);
 const sum=md5(buf);
 const fd=new FormData();fd.append('MD5',sum);fd.append('file',new Blob([buf]),'firmware');
 const x=new XMLHttpRequest();x.open('POST','/update');
 x.upload.onprogress=e=>{if(!e.lengthComputable)return;const p=Math.round(e.loaded/e.total*100);$('pb').style.width=p+'%';$('pp').textContent=p+'%';$('pt').textContent=p<100?t('up'):t('inst')};
 let sent=false,rs=false;stopRs=false;const go2=()=>{if(!rs){rs=true;restart()}};
 /* start waiting as soon as the file is in: the node often restarts before it answers, and then the answer never comes */
 x.upload.onload=()=>{sent=true;go2()};
 x.onload=()=>{if(x.status===200)go2();else{stopRs=true;fail(x.status===403?t('locked'):t('refused',x.responseText||x.status))}};
 x.onerror=()=>{if(sent)go2();else fail(t('noconn'))};
 x.send(fd);
}
function fail(t){busy=false;show(1);$('go').hidden=false;err(t)}
/* the node restarts by itself after the upload: wait until it is gone and back again */
let stopRs=false;
async function restart(){
 $('pb').style.width='100%';$('pp').textContent='100%';$('pt').textContent=t('rst');
 const t0=Date.now();let down=false;
 for(;;){
  await sleep(1000);
  if(stopRs)return;
  let ok=false;
  try{const c=new AbortController();const to=setTimeout(()=>c.abort(),1500);const r=await fetch('/ping?'+Date.now(),{cache:'no-store',signal:c.signal});clearTimeout(to);ok=r.ok}catch(e){}
  if(!ok)down=true;
  if(ok&&(down||Date.now()-t0>15000))break;
  if(Date.now()-t0>120000){fail(t('gone'));return}
 }
 busy=false;show(3);ver();
 $('dm').textContent=t('back2');
 const b=$('rl');b.hidden=false;b.className='btn';b.textContent=t('reload');
 b.onclick=()=>location.replace('/?v='+Date.now());
}
$('go').onclick=up;
</script></body></html>
)rawliteral";
