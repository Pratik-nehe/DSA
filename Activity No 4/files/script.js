// ---------- Priority Queue: min-heap ----------
// Highest priority = emergency first, then lowest fuel.
class MinHeap {
  constructor(){ this.a = []; }
  size(){ return this.a.length; }
  peek(){ return this.a[0]; }
  before(x, y){
    if(x.emergency !== y.emergency) return x.emergency;
    return x.fuel < y.fuel;
  }
  push(p){ this.a.push(p); this.up(this.a.length - 1); }
  pop(){
    if(!this.a.length) return null;
    const top = this.a[0], last = this.a.pop();
    if(this.a.length){ this.a[0] = last; this.down(0); }
    return top;
  }
  remove(id){
    const i = this.a.findIndex(p => p.id === id);
    if(i < 0) return null;
    const item = this.a[i], last = this.a.pop();
    if(i < this.a.length){ this.a[i] = last; this.up(i); this.down(i); }
    return item;
  }
  heapify(){ for(let i = (this.a.length >> 1) - 1; i >= 0; i--) this.down(i); }
  swap(i, j){ [this.a[i], this.a[j]] = [this.a[j], this.a[i]]; }
  up(i){
    while(i > 0){
      const p = (i - 1) >> 1;
      if(this.before(this.a[i], this.a[p])){ this.swap(i, p); i = p; } else break;
    }
  }
  down(i){
    const n = this.a.length;
    for(;;){
      let s = i; const l = 2*i + 1, r = 2*i + 2;
      if(l < n && this.before(this.a[l], this.a[s])) s = l;
      if(r < n && this.before(this.a[r], this.a[s])) s = r;
      if(s === i) break;
      this.swap(i, s); i = s;
    }
  }
}

// ---------- Game ----------
const COLORS = ["#fb923c", "#22c55e", "#a78bfa", "#38bdf8", "#f472b6"];
const SLOTS = [[3,12],[34,2],[62,14],[16,46],[56,44]];   // [left %, top %]
const heap = new MinHeap();
let score, lives, selected, running = false, nextId = 1, tickT, spawnT;
const slotUsed = [false, false, false, false, false];

const $ = id => document.getElementById(id);

function planeSVG(color, emergency){
  return `<svg viewBox="0 0 120 70" aria-hidden="true">
  <g stroke="#1b2a5a" stroke-width="3" stroke-linejoin="round">
    <g style="filter:brightness(.8)">
      <polygon points="30,28 20,6 44,14 50,28" fill="${color}"/>
      <polygon points="52,26 70,6 86,12 78,30" fill="${color}"/>
    </g>
    ${emergency ? '<rect x="52" y="14" width="10" height="9" rx="3" fill="#f9a8d4"/><path d="M50 8l-4-5M57 6v-6M64 8l4-5" fill="none"/>' : ''}
    <ellipse cx="60" cy="40" rx="46" ry="18" fill="${color}"/>
    <polygon points="48,46 68,64 84,60 76,46" fill="${color}" style="filter:brightness(.85)"/>
    <circle cx="38" cy="38" r="5" fill="#fff"/><circle cx="52" cy="38" r="5" fill="#fff"/><circle cx="66" cy="38" r="5" fill="#fff"/>
    <circle cx="86" cy="35" r="7" fill="#fff"/>
  </g>
  <circle cx="88" cy="35" r="3" fill="#1b2a5a"/>
  <path d="M80 46 Q88 52 96 45" fill="none" stroke="#1b2a5a" stroke-width="3" stroke-linecap="round"/></svg>`;
}

function say(t, cls){ const m = $("msg"); m.textContent = t; m.className = "msg " + (cls || ""); }

function addPlane(){
  const free = slotUsed.indexOf(false);
  if(!running || free < 0) return;
  slotUsed[free] = true;
  const emergency = Math.random() < 0.25;
  const p = {
    id: nextId++, emergency, slot: free,
    fuel: emergency ? 40 + Math.random()*25 : 55 + Math.random()*45,
    rate: emergency ? 2.6 : 1.2 + Math.random()*1.2,
    color: emergency ? "#ef4444" : COLORS[Math.floor(Math.random()*COLORS.length)]
  };
  const el = document.createElement("button");
  el.className = "plane";
  el.style.left = SLOTS[free][0] + "%"; el.style.top = SLOTS[free][1] + "%";
  el.style.animationDelay = (-Math.random()*3) + "s";
  el.setAttribute("aria-label", "Plane");
  el.innerHTML = planeSVG(p.color, emergency) + `<div class="gauge"><i></i></div><div class="emg"></div>`;
  el.onclick = () => select(p.id);
  p.el = el; $("planes").appendChild(el);
  heap.push(p); render();
}

function select(id){ selected = id; render(); }

function render(){
  $("score").textContent = score;
  $("lives").textContent = "♥".repeat(lives) + "♡".repeat(3 - lives);

  heap.a.forEach(p => {
    const pct = Math.max(0, Math.round(p.fuel));
    p.el.classList.toggle("sel", p.id === selected);
    const g = p.el.querySelector(".gauge");
    g.className = "gauge" + (p.fuel < 20 ? " low" : p.fuel < 50 ? " mid" : "");
    g.firstChild.style.width = pct + "%";
    p.el.querySelector(".emg").textContent = p.emergency ? "EMERGENCY!" : "";
  });

  // Show the queue in priority order by popping from a copy of the heap
  const copy = new MinHeap(); copy.a = [...heap.a];
  const q = $("queue"); q.innerHTML = ""; let rank = 1;
  while(copy.size()){
    const p = copy.pop();
    const b = document.createElement("button");
    const pct = Math.max(0, Math.round(p.fuel));
    b.className = "qi" + (p.emergency ? " emg" : p.fuel < 50 ? " mid" : "") + (p.id === selected ? " sel" : "");
    b.textContent = `${rank++}  ${p.emergency ? "Emergency" : "Fuel " + pct + "%"}`;
    b.onclick = () => select(p.id);
    q.appendChild(b);
  }
}

function removeFromSky(p, cls){
  p.el.classList.add(cls);
  setTimeout(() => { p.el.remove(); slotUsed[p.slot] = false; }, 950);
}

function land(){
  if(!running) return;
  if(selected == null || !heap.a.some(p => p.id === selected)) return say("Pick a plane first.", "bad");
  if(heap.peek().id === selected){
    const p = heap.pop(); score += 10; selected = null;
    say("Cleared to land. Right call!", "good");
    removeFromSky(p, "out");
  } else {
    lives--; say("Wrong plane! A higher-priority plane is waiting.", "bad");
    if(lives <= 0) return end();
  }
  render();
}

function tick(){
  heap.a.forEach(p => p.fuel -= p.rate * 0.5);
  heap.heapify();
  while(heap.size() && heap.peek().fuel <= 0){
    const p = heap.pop(); lives--;
    if(selected === p.id) selected = null;
    say("A plane ran out of fuel!", "bad");
    removeFromSky(p, "crash");
    if(lives <= 0) return end();
  }
  render();
}

function end(){
  running = false; clearInterval(tickT); clearInterval(spawnT); render();
  $("ovTitle").textContent = "Game over";
  $("ovText").textContent = "Final score: " + score + ". Remember: emergencies first, then the lowest fuel.";
  $("play").textContent = "PLAY AGAIN";
  $("overlay").classList.remove("hide");
}

function start(){
  clearInterval(tickT); clearInterval(spawnT);
  heap.a.forEach(p => p.el.remove());
  heap.a = []; slotUsed.fill(false);
  score = 0; lives = 3; selected = null; running = true;
  $("overlay").classList.add("hide");
  say("Pick the plane that must land first, then press LAND.");
  for(let i = 0; i < 3; i++) addPlane();
  tickT = setInterval(tick, 500);
  spawnT = setInterval(addPlane, 4000);
}

$("play").onclick = start;
$("land").onclick = land;
$("home").onclick = () => {
  running = false; clearInterval(tickT); clearInterval(spawnT);
  $("ovTitle").textContent = "Airport Runway";
  $("ovText").textContent = "Planes are circling. Emergencies land first, then the plane with the least fuel. Click a plane (or a queue item) and press LAND. A wrong pick costs a heart, and so does a crash.";
  $("play").textContent = "PLAY";
  $("overlay").classList.remove("hide");
};
score = 0; lives = 3; render();
