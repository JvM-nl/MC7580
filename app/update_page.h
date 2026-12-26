#pragma once
#include <pgmspace.h>

// the page at /update: choose mc7580-upgrade.bin, upload with progress, wait until the node is back (own style; the upload itself is handled by AsyncElegantOTA)
static const char UPDATE_PAGE[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="nl"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="color-scheme" content="dark light">
<meta name="apple-mobile-web-app-capable" content="yes"><meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black">
<title>MC7580 update</title>
<style>
:root{--bg:#f2f2f7;--cd:#fff;--fg:#1b1b1b;--mu:#6b6b6b;--bt:#e5e5ea;--ln:rgba(60,60,67,.18);--ac:#5a55c3;--ok:#34c759;--er:#d9372b}
:root[data-theme=dark]{--bg:#000;--cd:#1c1c1e;--fg:#f2f2f7;--mu:#8e8e93;--bt:#2c2c2e;--ln:rgba(255,255,255,.14);--er:#ff6b61}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.4 -apple-system,system-ui,sans-serif;min-height:100vh;padding:max(16px,env(safe-area-inset-top)) 16px max(20px,env(safe-area-inset-bottom))}
main{max-width:480px;margin:0 auto}
header{display:flex;align-items:center;justify-content:space-between;margin:0 0 18px}
header h1{font-size:17px;font-weight:600;margin:0}
#x{width:40px;height:40px;border-radius:50%;border:0;background:var(--bt);color:var(--fg);display:flex;align-items:center;justify-content:center;cursor:pointer;padding:0}
.sp{width:40px}
.card{background:var(--cd);border-radius:18px;padding:4px 16px;margin:0 0 12px}
.row{display:flex;justify-content:space-between;gap:12px;padding:13px 0;font-size:15px}
.row+.row{border-top:.5px solid var(--ln)}
.row span:last-child{color:var(--mu);text-align:right}
#drop{display:block;background:var(--cd);border-radius:18px;padding:26px 16px;text-align:center;border:1.5px dashed var(--ln);cursor:pointer}
#drop.on{border-color:var(--ac)}
#drop svg{color:var(--mu)}
#drop b{font-weight:400;color:var(--ac)}
#drop small{display:block;color:var(--mu);font-size:13px;margin-top:4px}
#fn{font-size:15px;margin-top:8px;word-break:break-all}
.note{font-size:13px;color:var(--mu);margin:12px 4px 0}
.pan{background:var(--cd);border-radius:18px;padding:16px}
.bar{height:8px;border-radius:4px;background:var(--bt);overflow:hidden;margin:10px 0 8px}
.bar i{display:block;height:100%;width:0;background:var(--ok);border-radius:4px;transition:width .2s}
.cap{display:flex;justify-content:space-between;font-size:13px;color:var(--mu)}
.done{text-align:center;padding:24px 16px}
.done .ck{width:46px;height:46px;border-radius:50%;background:var(--ok);margin:0 auto 10px;display:flex;align-items:center;justify-content:center;color:#fff}
.done h2{font-size:17px;font-weight:600;margin:0}
.done p{font-size:14px;color:var(--mu);margin:6px 0 0}
.btn{display:flex;width:100%;height:48px;border-radius:24px;border:0;margin-top:14px;align-items:center;justify-content:center;font-size:17px;cursor:pointer;background:var(--ac);color:#fff}
.btn.off{background:var(--bt);color:var(--mu)}
.btn.sec{background:var(--bt);color:var(--fg)}
#er{min-height:20px;color:var(--er);font-size:14px;margin:10px 4px 0}
[hidden]{display:none!important}
</style>
<script>(function(){var t;try{t=localStorage.getItem("dwst_theme")}catch(e){}if(t!=="dark"&&t!=="light")t=matchMedia("(prefers-color-scheme: dark)").matches?"dark":"light";document.documentElement.dataset.theme=t})()</script>
</head><body><main>
<header><button id="x" type="button" aria-label="Terug naar de chat"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg></button><h1>Firmware-update</h1><span class="sp"></span></header>
<div class="card"><div class="row"><span>Nu geïnstalleerd</span><span id="vc">...</span></div><div class="row"><span>Gebouwd</span><span id="vb">...</span></div></div>
<section id="s1">
<label id="drop" for="fi"><svg width="32" height="32" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h10a2 2 0 0 0 2-2V8z"/><path d="M14 3v5h5M12 18v-6M9.5 14.5L12 12l2.5 2.5"/></svg><div id="fn">Kies het bestand <b>mc7580-upgrade.bin</b><small>Of sleep het hierheen</small></div></label>
<input type="file" id="fi" accept=".bin,application/octet-stream" hidden>
<div class="note">Na het uploaden controleert de node het bestand en start zichzelf opnieuw op. Instellingen en berichten blijven bewaard.</div>
</section>
<section id="s2" hidden><div class="pan"><div class="cap" style="font-size:15px;color:var(--fg)"><span id="pn">firmware.bin</span><span id="ps" style="color:var(--mu)"></span></div><div class="bar"><i id="pb"></i></div><div class="cap"><span id="pt">Uploaden</span><span id="pp">0%</span></div></div><div class="note">Sluit deze pagina niet en haal de stroom er niet af.</div></section>
<section id="s3" hidden><div class="pan done"><div class="ck"><svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg></div><h2 id="dt">Update gelukt</h2><p id="dm"></p></div></section>
<div id="er" role="alert"></div>
<button type="button" class="btn" id="go">Update starten</button>
<button type="button" class="btn off" id="rl" hidden>Even wachten...</button>
</main>
<script>
const $=id=>document.getElementById(id);
let file=null,busy=false;
const fmt=n=>n>=1048576?(n/1048576).toFixed(1).replace('.',',')+' MB':Math.round(n/1024)+' KB';
const err=t=>{$('er').textContent=t||''};
async function ver(){try{const r=await fetch('/api/state',{cache:'no-store'});if(!r.ok)return;const s=await r.json();$('vc').textContent=s.gc||'onbekend';const d=s.gb?new Date(s.gb*1000):null;$('vb').textContent=d?d.toLocaleDateString('nl-NL',{day:'2-digit',month:'2-digit',year:'numeric'}).replace(/\//g,'-')+' '+d.toLocaleTimeString('nl-NL',{hour:'2-digit',minute:'2-digit'}):'onbekend'}catch(e){}}
ver();
$('x').onclick=()=>{if(!busy)location.href='/'};
function pick(f){err('');if(!f)return;file=f;$('fn').innerHTML='';$('fn').textContent=f.name+' ('+fmt(f.size)+')'}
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
const show=n=>{['s1','s2','s3'].forEach((k,i)=>$(k).hidden=i+1!==n)};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
async function up(){
 if(busy)return;
 if(!file){err('Kies eerst het bestand mc7580-upgrade.bin.');return}
 err('');
 const buf=await file.arrayBuffer();
 if(buf.byteLength<100000||new Uint8Array(buf)[0]!==0xE9){err('Dit lijkt geen firmware-bestand voor de node (mc7580-upgrade.bin).');return}
 busy=true;$('go').hidden=true;show(2);$('pn').textContent=file.name;$('ps').textContent=fmt(file.size);
 $('pt').textContent='Bestand controleren';await sleep(30);
 const sum=md5(buf);
 const fd=new FormData();fd.append('MD5',sum);fd.append('file',new Blob([buf]),'firmware');
 const x=new XMLHttpRequest();x.open('POST','/update');
 x.upload.onprogress=e=>{if(!e.lengthComputable)return;const p=Math.round(e.loaded/e.total*100);$('pb').style.width=p+'%';$('pp').textContent=p+'%';$('pt').textContent=p<100?'Uploaden':'Installeren'};
 let sent=false,rs=false;stopRs=false;const go2=()=>{if(!rs){rs=true;restart()}};
 /* start waiting as soon as the file is in: the node often restarts before it answers, and then the answer never comes */
 x.upload.onload=()=>{sent=true;go2()};
 x.onload=()=>{if(x.status===200)go2();else{stopRs=true;fail(x.status===403?'De node is vergrendeld. Ontgrendel eerst de instellingen in de chat (opdracht unlock <wachtwoord>) en probeer het opnieuw.':'De node weigerde het bestand ('+(x.responseText||x.status)+').')}};
 x.onerror=()=>{if(sent)go2();else fail('Geen verbinding met de node.')};
 x.send(fd);
}
function fail(t){busy=false;show(1);$('go').hidden=false;err(t)}
/* the node restarts by itself after the upload: wait until it is gone and back again */
let stopRs=false;
async function restart(){
 $('pb').style.width='100%';$('pp').textContent='100%';$('pt').textContent='De node start opnieuw op';
 const t0=Date.now();let down=false;
 for(;;){
  await sleep(1000);
  if(stopRs)return;
  let ok=false;
  try{const c=new AbortController();const to=setTimeout(()=>c.abort(),1500);const r=await fetch('/ping?'+Date.now(),{cache:'no-store',signal:c.signal});clearTimeout(to);ok=r.ok}catch(e){}
  if(!ok)down=true;
  if(ok&&(down||Date.now()-t0>15000))break;
  if(Date.now()-t0>120000){fail('De node reageert niet meer. Wacht even en open de pagina opnieuw.');return}
 }
 busy=false;show(3);ver();
 $('dm').textContent='De node draait weer. Herlaad de chat om de nieuwe versie te gebruiken.';
 const b=$('rl');b.hidden=false;b.className='btn';b.textContent='Chat herladen';
 b.onclick=()=>location.replace('/?v='+Date.now());
}
$('go').onclick=up;
</script></body></html>
)rawliteral";
