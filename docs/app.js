const $ = id => document.getElementById(id);
const el = (tag, text, cls) => Object.assign(document.createElement(tag), {textContent: text, className: cls || ''});
let wasm;

const text = ptr => {
  const m = new Uint8Array(wasm.memory.buffer);
  return new TextDecoder().decode(m.subarray(ptr, m.indexOf(0, ptr)));
};
const state = () => JSON.parse(text(wasm.state()));
const where = p => p.seat < 0 ? 'Waiting list' :
  `Coach ${p.coach + 1}, seat ${p.seat + 1} (${p.seat < 5 ? 'lower' : 'upper'})`;

function render() {
  const s = state();
  $('coaches').replaceChildren(...[0, 1].map(c => {
    const box = el('div', '', 'coach'), grid = el('div', '', 'seats');
    for (let i = 0; i < 10; i++) {
      const p = s.passengers.find(p => p.coach === c && p.seat === i);
      const seat = el('div', `${i + 1} ${i < 5 ? 'Lower' : 'Upper'}`, p ? 'seat taken' : 'seat');
      seat.title = p ? `${p.name}, PNR ${p.pnr}` : 'Available';
      grid.append(seat);
    }
    box.append(el('h2', `Coach ${c + 1}`), grid);
    if (s.protected[c]) box.append(el('p', 'Free lower berths are now held for priority passengers.'));
    return box;
  }));
  $('list').replaceChildren(...s.passengers.map(p => {
    const row = el('tr', ''), btn = el('button', 'Cancel'), cell = el('td', '');
    btn.onclick = () => { wasm.cancel(p.pnr); $('msg').textContent = `Cancelled PNR ${p.pnr}.`; render(); };
    cell.append(btn);
    row.append(el('td', p.pnr), el('td', p.name), el('td', where(p)), cell);
    return row;
  }));
}

$('form').onsubmit = e => {
  e.preventDefault();
  const name = $('name').value.trim();
  if (!name) return $('msg').textContent = 'Enter a passenger name.';
  const buf = new Uint8Array(wasm.memory.buffer, wasm.input_buffer(), 256);
  buf.fill(0);
  new TextEncoder().encodeInto(name, buf.subarray(0, 255));
  const pnr = wasm.book(+$('priority').value, +$('berth').value, +$('strict').checked);
  render();
  const p = state().passengers.find(p => p.pnr === pnr);
  $('msg').textContent = `PNR ${pnr}: ${where(p)}.`;
  $('name').value = '';
};
$('hours').onchange = e => {
  const h = Math.min(100000, Math.max(0, parseInt(e.target.value) || 0));
  e.target.value = h;
  wasm.set_hours(h);
  render();
};

// The C++ standard library asks for a few system calls; none are needed here.
const bytes = Uint8Array.from(atob(WASM_BASE64), c => c.charCodeAt(0));
const module_ = new WebAssembly.Module(bytes);
const imports = {};
for (const i of WebAssembly.Module.imports(module_))
  (imports[i.module] ||= {})[i.name] = () => 0;
wasm = new WebAssembly.Instance(module_, imports).exports;
wasm._initialize?.();
render();
