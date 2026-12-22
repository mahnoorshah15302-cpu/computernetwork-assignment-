// The web page, stored in flash memory. Edit the HTML between the two HTML markers.
#pragma once
#include <Arduino.h>

const char WEBPAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>From 5G to 6G</title>
<link rel="icon" href="data:,">
<style>
:root{--ink:#1d1145;--deep:#2a1a66;--sun:#ffd23f;--coral:#ff6258;--teal:#0fa396;--paper:#f5f2fc;--line:#dcd5f0;--soft:#5b5180}
*{box-sizing:border-box;margin:0}
html{scroll-behavior:smooth}
body{font:17px/1.6 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;color:var(--ink);background:var(--paper)}
.wrap{max-width:1000px;margin:0 auto;padding:0 20px}
h1,h2,h3{line-height:1.12;letter-spacing:-.02em;text-wrap:balance}
h2{font-size:clamp(1.7rem,5vw,2.5rem);margin-bottom:12px}
section{padding:56px 0}
.lead{max-width:62ch;color:var(--soft);margin-bottom:28px}
button{font:inherit;cursor:pointer}
button:focus-visible,a:focus-visible{outline:3px solid var(--coral);outline-offset:3px}

header{background:var(--ink);color:#fff;padding:22px 0 44px;overflow:hidden}
nav{display:flex;flex-wrap:wrap;gap:4px 20px;font-weight:600;font-size:.95rem}
nav a{color:#d8cff8;text-decoration:none;padding:8px 0}
nav a:hover{color:var(--sun)}
h1{font-size:clamp(2.5rem,10vw,5rem);font-weight:800;margin:34px 0 14px}
h1 b{color:var(--sun)}
header p{max-width:54ch;color:#d8cff8}
canvas{display:block;width:100%;height:150px;margin:18px 0 10px}
.gens{display:grid;grid-template-columns:repeat(6,1fr);gap:6px}
.gens button{border:2px solid #57459c;background:none;color:#fff;font-weight:800;padding:11px 0;border-radius:10px}
.gens button[aria-pressed=true]{background:var(--sun);border-color:var(--sun);color:var(--ink)}
.gen{display:grid;gap:4px 28px;margin-top:20px;min-height:128px}
.gen strong{font-size:1.5rem;color:var(--sun);line-height:1.2}
@media(min-width:700px){.gen{grid-template-columns:240px 1fr;min-height:84px}}

.three{display:grid;gap:16px}
@media(min-width:760px){.three{grid-template-columns:repeat(3,1fr)}}
.svc{border-radius:18px;padding:24px;color:var(--ink)}
.svc svg{width:64px;height:64px;display:block;margin-bottom:14px}
.svc h3{font-size:1.3rem;margin-bottom:6px}
.svc small{display:block;font-weight:700;margin-top:12px;font-size:.95rem}
.a{background:var(--sun)}.b{background:#ffb3ad}.c{background:#9fe3da}

.how{background:#fff}
dl{display:grid;gap:22px 40px}
@media(min-width:760px){dl{grid-template-columns:1fr 1fr}}
dt{font-weight:800;font-size:1.15rem}
dd{color:var(--soft)}

.race{background:var(--deep);color:#fff}
.race .lead{color:#d8cff8}
.lane{display:grid;grid-template-columns:44px 1fr 84px;gap:12px;align-items:center;margin:12px 0;font-weight:700}
.track{height:26px;border-radius:13px;background:#1d1145;overflow:hidden}
.bar{height:100%;width:100%;transform:scaleX(0);transform-origin:left;background:var(--sun)}
.lane:nth-child(2) .bar{background:#9fe3da}.lane:nth-child(3) .bar{background:var(--coral)}
.lane span{text-align:right;font-variant-numeric:tabular-nums}
.go{background:var(--sun);color:var(--ink);border:0;border-radius:12px;font-weight:800;padding:13px 24px;margin-top:14px}
.note{font-size:.9rem;margin-top:14px;color:#c9bff0}

.scroll{overflow-x:auto;border-radius:16px;background:#fff;border:1px solid var(--line)}
table{border-collapse:collapse;width:100%;min-width:540px}
th,td{text-align:left;padding:13px 16px;border-bottom:1px solid var(--line)}
tr:last-child>*{border-bottom:0}
thead th{background:var(--ink);color:#fff}
td:last-child{background:#fff6d3;font-weight:700}

.six{background:#9fe3da}
.six .lead{color:#17423e}
.six ul{list-style:none;padding:0;display:grid;gap:18px 40px}
@media(min-width:760px){.six ul{grid-template-columns:1fr 1fr}}
.six li{border-top:3px solid var(--ink);padding-top:12px}
.six h3{font-size:1.15rem;margin-bottom:4px}

.q{font-weight:700;font-size:1.2rem;margin-bottom:14px}
.opts{display:grid;gap:10px;max-width:560px}
.opts button{text-align:left;background:#fff;color:var(--ink);border:2px solid var(--line);border-radius:12px;padding:13px 16px}
.opts button:hover:enabled{border-color:var(--ink)}
.opts .ok{background:#c9f2ec;border-color:var(--teal)}
.opts .no{background:#ffdcd9;border-color:var(--coral)}
.opts button:disabled{color:var(--ink);cursor:default}
#fb{min-height:56px;margin-top:14px;max-width:60ch}
#next{background:var(--ink);color:#fff}

footer{background:var(--ink);color:#d8cff8;padding:38px 0}
.stat{display:grid;grid-template-columns:repeat(2,1fr);gap:18px;margin:16px 0 22px}
@media(min-width:700px){.stat{grid-template-columns:repeat(4,1fr)}}
.stat b{display:block;color:#fff;font-size:1.5rem;font-variant-numeric:tabular-nums}
footer h2{color:#fff;font-size:1.4rem}
@media(prefers-reduced-motion:reduce){html{scroll-behavior:auto}}
</style>
</head>
<body>
<header><div class="wrap">
<nav><a href="#five">5G</a><a href="#how">How it works</a><a href="#race">Speed race</a><a href="#compare">Compare</a><a href="#six">6G</a><a href="#quiz">Quiz</a></nav>
<h1>From <b>5G</b> to <b>6G</b></h1>
<p>A new generation of mobile network arrives about every ten years. Tap through them and watch the signal carry more.</p>
<canvas id="wave" aria-hidden="true"></canvas>
<div class="gens" id="gens"></div>
<div class="gen" aria-live="polite"><strong id="gt"></strong><p id="gd"></p></div>
</div></header>

<main>
<section id="five"><div class="wrap">
<h2>5G is three networks in one</h2>
<p class="lead">5G is the fifth generation of mobile technology, launched commercially in 2019. Earlier generations mostly served phones. 5G was designed around three very different jobs.</p>
<div class="three">
<div class="svc a"><svg viewBox="0 0 64 64" fill="none" stroke="#1d1145" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"><rect x="18" y="5" width="28" height="54" rx="6"/><path d="M28 24v16l12-8z" fill="#1d1145"/></svg>
<h3>Very fast data</h3><p>Streaming in 4K, cloud gaming and virtual reality, even in crowded places.</p><small>Enhanced Mobile Broadband (eMBB)</small></div>
<div class="svc b"><svg viewBox="0 0 64 64" fill="none" stroke="#1d1145" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"><path d="M6 42V32l8-3 7-12h20l10 12 7 3v10z"/><circle cx="18" cy="44" r="6" fill="#ffb3ad"/><circle cx="46" cy="44" r="6" fill="#ffb3ad"/><path d="M22 29h22"/></svg>
<h3>Instant response</h3><p>Connected cars, factory robots and remote control, where a late message is a failure.</p><small>Ultra-Reliable Low-Latency Communication (URLLC)</small></div>
<div class="svc c"><svg viewBox="0 0 64 64" fill="none" stroke="#1d1145" stroke-width="4" stroke-linecap="round"><path d="M32 32 12 14M32 32l20-18M32 32 12 50M32 32l20 18"/><g fill="#9fe3da"><circle cx="32" cy="32" r="8" fill="#1d1145"/><circle cx="11" cy="13" r="6"/><circle cx="53" cy="13" r="6"/><circle cx="11" cy="51" r="6"/><circle cx="53" cy="51" r="6"/></g></svg>
<h3>Millions of things</h3><p>Smart meters, farm sensors and city lights, each sending a little data for years.</p><small>Massive Machine-Type Communication (mMTC)</small></div>
</div></div></section>

<section id="how" class="how"><div class="wrap">
<h2>What makes 5G work</h2>
<p class="lead">No single invention made 5G fast. Four ideas work together.</p>
<dl>
<div><dt>Higher frequencies</dt><dd>5G adds millimetre waves above 24 GHz. They offer very wide channels, but travel a short distance and are blocked by walls.</dd></div>
<div><dt>Small cells</dt><dd>Because high frequencies fade quickly, many small base stations on poles and buildings fill the gaps between large towers.</dd></div>
<div><dt>Massive MIMO</dt><dd>MIMO means multiple input, multiple output. One base station uses dozens of antennas to serve many users at the same time.</dd></div>
<div><dt>Beamforming</dt><dd>Instead of spreading the signal everywhere, the antennas aim a narrow beam at each device. This gives a stronger signal and less interference.</dd></div>
</dl></div></section>

<section id="race" class="race"><div class="wrap">
<h2>Download a 5 GB film</h2>
<p class="lead">How long does it take at each generation's peak speed? The 4G bar is sped up, so you only wait four seconds instead of forty.</p>
<div id="lanes">
<div class="lane">4G<div class="track"><div class="bar"></div></div><span>40 s</span></div>
<div class="lane">5G<div class="track"><div class="bar"></div></div><span>2 s</span></div>
<div class="lane">6G<div class="track"><div class="bar"></div></div><span>0.2 s</span></div>
</div>
<button class="go" id="go">Start the race</button>
<p class="note">Uses peak rates of 1, 20 and 200 Gbit/s. Real speeds are much lower, and the 6G figure is a research target.</p>
</div></section>

<section id="compare"><div class="wrap">
<h2>4G, 5G and 6G side by side</h2>
<p class="lead">The 4G and 5G columns show the ITU's requirements. The 6G column shows its research targets for 2030.</p>
<div class="scroll"><table>
<thead><tr><th>Feature</th><th>4G</th><th>5G</th><th>6G (target)</th></tr></thead>
<tbody>
<tr><th>Launch</th><td>2009</td><td>2019</td><td>Around 2030</td></tr>
<tr><th>Peak speed</th><td>1 Gbit/s</td><td>20 Gbit/s</td><td>50 to 200 Gbit/s</td></tr>
<tr><th>Radio delay</th><td>10 ms</td><td>1 ms</td><td>0.1 to 1 ms</td></tr>
<tr><th>Devices per km²</th><td>100 thousand</td><td>1 million</td><td>1 to 100 million</td></tr>
<tr><th>Main idea</th><td>Mobile internet</td><td>Connected things</td><td>AI and sensing built in</td></tr>
</tbody></table></div></div></section>

<section id="six" class="six"><div class="wrap">
<h2>What 6G could add</h2>
<p class="lead">6G is still being researched and standardised. The ITU calls it IMT-2030, and the first networks are expected around 2030.</p>
<ul>
<li><h3>A network that senses</h3><p>Radio waves bounce off objects. 6G could use those echoes like radar to detect position and movement.</p></li>
<li><h3>AI inside the network</h3><p>AI could choose frequencies, aim beams and save power automatically, instead of being added on top.</p></li>
<li><h3>Coverage from the sky</h3><p>Satellites and high-altitude platforms could join ground towers to reach villages, mountains and oceans.</p></li>
<li><h3>Holograms and digital twins</h3><p>Huge data rates could carry live 3D video, or a real-time virtual copy of a factory or city.</p></li>
<li><h3>Sub-terahertz spectrum</h3><p>Researchers are testing frequencies above 100 GHz. They offer enormous capacity over very short distances.</p></li>
<li><h3>The hard parts</h3><p>Short range, energy use, cost, privacy and security all need answers before 6G can launch.</p></li>
</ul></div></section>

<section id="quiz"><div class="wrap">
<h2>Check what you learned</h2>
<p class="q" id="q"></p><div class="opts" id="opts"></div>
<p id="fb" aria-live="polite"></p>
<button class="go" id="next" hidden>Next question</button>
</div></section>
</main>

<footer><div class="wrap">
<h2>Served live by an ESP32</h2>
<div class="stat">
<div><b id="s1">-</b>devices connected</div><div><b id="s2">-</b>page visits</div><div><b id="s3">-</b>server uptime</div><div><b id="s4">-</b>free memory</div>
</div>
<p>This page is stored on the chip and needs no internet. Network: <span id="s5">ESP32</span></p>
</div></footer>

<script>
var $=function(i){return document.getElementById(i)};
var still=matchMedia('(prefers-reduced-motion:reduce)').matches;
/* generations + wave */
var G=[['1G','1980s: voice','Analogue phone calls only. No texts, no internet and poor security.'],
['2G','1991: text','Calls became digital and SMS arrived, followed by very slow mobile data.'],
['3G','2001: mobile web','Web browsing, email and video calls became possible on a phone.'],
['4G','2009: apps and video','Fast all-internet networks made streaming, ride apps and social video normal.'],
['5G','2019: everything connects','Up to 20 Gbit/s peak speed, with about 1 ms radio delay and a million devices per square kilometre.'],
['6G','Around 2030: networks that sense','Still in research. Targets reach 200 Gbit/s, with AI and sensing built into the network.']];
var cur=4,f=5,c=$('wave'),x=c.getContext('2d'),t=0;
G.forEach(function(g,i){var b=document.createElement('button');b.textContent=g[0];b.onclick=function(){pick(i)};$('gens').appendChild(b)});
function pick(i){cur=i;$('gt').textContent=G[i][1];$('gd').textContent=G[i][2];
[].forEach.call($('gens').children,function(b,n){b.setAttribute('aria-pressed',n==i)});if(still){f=i+1;draw()}}
function size(){var d=Math.min(devicePixelRatio||1,2);c.width=c.clientWidth*d;c.height=150*d;x.setTransform(d,0,0,d,0,0);draw()}
function draw(){var w=c.clientWidth,k,p,y;x.clearRect(0,0,w,150);
[['#57459c',.6,2],['#ff6258',.8,2.5],['#ffd23f',1,4]].forEach(function(s,n){x.beginPath();x.strokeStyle=s[0];x.lineWidth=s[2];
for(p=0;p<=w;p+=1.5){k=Math.sin(p/w*Math.PI);y=75+Math.sin(p/w*Math.PI*2*(f*f*.85+.6)*s[1]-t*(1+n*.3))*58*k*s[1];p?x.lineTo(p,y):x.moveTo(p,y)}x.stroke()})}
function tick(){f+=(cur+1-f)*.06;t+=.05;if(!document.hidden&&scrollY<700)draw();requestAnimationFrame(tick)}
addEventListener('resize',size);pick(4);size();if(!still)tick();
/* race */
$('go').onclick=function(){[].forEach.call(document.querySelectorAll('.bar'),function(b,i){b.style.transition='none';b.style.transform='scaleX(0)';b.offsetWidth;
b.style.transition='transform '+[4,2,.2][i]+'s linear';b.style.transform='scaleX(1)'});this.textContent='Race again'};
/* quiz */
var Q=[['Which 5G service is meant for connected cars and robots?',['eMBB','URLLC','mMTC'],1,'URLLC stands for Ultra-Reliable Low-Latency Communication.'],
['Why does 5G need small cells?',['High frequencies travel a short distance','Phones are smaller now','They replace the internet'],0,'Millimetre waves fade quickly and are blocked by walls.'],
['What does beamforming do?',['Stores data on the tower','Aims the signal at each device','Turns light into Wi-Fi'],1,'A focused beam is stronger and causes less interference.'],
['When are the first 6G networks expected?',['2020','Around 2030','They are already everywhere'],1,'6G is still being researched and standardised.']],n=0,score=0;
function ask(){var q=Q[n];$('q').textContent=(n+1)+' of '+Q.length+': '+q[0];$('opts').innerHTML='';$('fb').textContent='';$('next').hidden=true;
q[1].forEach(function(o,i){var b=document.createElement('button');b.textContent=o;b.onclick=function(){var k=$('opts').children;
[].forEach.call(k,function(z){z.disabled=true});k[q[2]].className='ok';if(i==q[2])score++;else b.className='no';
$('fb').textContent=(i==q[2]?'Correct. ':'Not quite. ')+q[3];$('next').textContent=n<Q.length-1?'Next question':'See my score';$('next').hidden=false};$('opts').appendChild(b)})}
$('next').onclick=function(){if(n>=Q.length){n=0;score=0;return ask()}n++;if(n<Q.length)return ask();
$('q').textContent='You scored '+score+' out of '+Q.length;$('opts').innerHTML='';$('fb').textContent='';this.textContent='Try again'};ask();
/* live server status */
function stat(){if(document.hidden)return;fetch('/status').then(function(r){return r.json()}).then(function(d){var u=d.uptime;
$('s1').textContent=d.devices;$('s2').textContent=d.visits;$('s3').textContent=u<60?u+' s':u<3600?Math.floor(u/60)+' min':Math.floor(u/3600)+' h '+Math.floor(u%3600/60)+' min';
$('s4').textContent=Math.round(d.heap/1024)+' KB';$('s5').textContent=d.ssid}).catch(function(){})}
stat();setInterval(stat,5000);
</script>
</body>
</html>
)HTML";
