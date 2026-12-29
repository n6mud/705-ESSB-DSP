// SPDX-License-Identifier: MIT
const canvas = document.querySelector('canvas');
const ctx = canvas.getContext('2d');
const status = document.querySelector('#status');
const bands = document.querySelector('#bands');
const bypass = document.querySelector('#bypass');
const modes = document.querySelectorAll('[data-count]');
const sliders = document.querySelectorAll('input');
const bytes = await fetch('./eq.wasm').then(response => response.arrayBuffer());
const {instance} = await WebAssembly.instantiate(bytes);
const api = instance.exports;
api._initialize();
const panel = api.start();
const read = (i, field) => api.panel_read(panel, i, field);
const select = i => api.panel_set(panel, 0, i);
const selected = () => read(0, 0);
let count = 10;
let bypassed = false;
let plot;

function draw() {
    const width = canvas.clientWidth, height = canvas.clientHeight;
    const scale = window.devicePixelRatio;
    canvas.width = width * scale;
    canvas.height = height * scale;
    ctx.scale(scale, scale);
    plot = {left: 38, top: 24, width: width - 62, height: height - 62};
    const x = hz => plot.left + plot.width * Math.log(hz / 40) / Math.log(150);
    const y = db => plot.top + plot.height * (18 - db) / 36;
    ctx.font = '12px monospace';
    ctx.fillStyle = '#a5baca';
    ctx.textAlign = 'right';
    for (let db = -18; db <= 18; db += 6) {
        ctx.fillText(db || '0 dB', 32, y(db) + 4);
        ctx.strokeStyle = db ? '#233543' : '#527080';
        ctx.strokeRect(plot.left, y(db), plot.width, 0);
    }
    ctx.textAlign = 'center';
    for (const hz of [40, 100, 250, 500, 1000, 2500, 6000]) {
        ctx.fillText(hz >= 1000 ? hz / 1000 + 'k' : hz, x(hz), height - 10);
        ctx.strokeRect(x(hz), plot.top, 0, plot.height);
    }
    ctx.save();
    ctx.beginPath();
    ctx.rect(plot.left, plot.top - 1, plot.width, plot.height + 2);
    ctx.clip();
    ctx.beginPath();
    for (let i = 0; i <= plot.width; i++) {
        const hz = 40 * 150 ** (i / plot.width);
        ctx.lineTo(plot.left + i, y(api.panel_response(panel, hz)));
    }
    ctx.strokeStyle = bypassed ? '#ffbf75' : '#83edda';
    ctx.lineWidth = 2.5;
    ctx.stroke();
    ctx.restore();
    plot.points = Array.from({length: count}, (_, i) =>
        ({i, x: x(read(i, 1)), y: y(read(i, 2))}));
    for (const p of [...plot.points, plot.points[selected()]]) {
        ctx.beginPath();
        ctx.arc(p.x, p.y, 12, 0, 2 * Math.PI);
        ctx.fillStyle = p.i === selected() ? '#83edda' : '#324c60';
        ctx.fill();
        ctx.fillStyle = p.i === selected() ? '#092425' : 'white';
        ctx.fillText(p.i + 1, p.x, p.y + 4);
    }
}

function refresh() {
    for (const button of modes)
        button.setAttribute('aria-pressed', Number(button.dataset.count) === count);
    bypass.setAttribute('aria-pressed', bypassed);
    for (const [i, button] of [...bands.children].entries()) {
        button.hidden = i >= count;
        button.setAttribute('aria-pressed', selected() === i);
    }
    sliders.forEach((slider, i) => {
        slider.value = read(selected(), i + 1);
        slider.previousElementSibling.value = slider.value + [' Hz', ' dB', ''][i];
    });
    status.textContent = (bypassed ? 'Bypassed' : 'EQ active') +
        ' ? Band ' + (selected() + 1) + ' ? 48 kHz preview';
    draw();
}

for (let i = 0; i < 10; i++) {
    const button = document.createElement('button');
    button.textContent = i + 1;
    button.onclick = () => { select(i); refresh(); };
    bands.append(button);
}
for (const button of modes) button.onclick = () => {
    count = Number(button.dataset.count);
    api.panel_bands(panel, count);
    refresh();
};
bypass.onclick = () => {
    bypassed = !bypassed;
    api.panel_bypass(panel, bypassed);
    refresh();
};
sliders.forEach((slider, i) => {
    slider.oninput = () => {
        api.panel_set(panel, i + 1, slider.valueAsNumber);
        refresh();
    };
    slider.onwheel = event => {
        event.preventDefault();
        api.panel_turn(panel, i + 1, -Math.sign(event.deltaY));
        refresh();
    };
});
let dragId = null;
canvas.onlostpointercapture = () => { dragId = null; };
canvas.onpointerdown = event => {
    if (!event.isPrimary) return;
    const distance = p => Math.hypot(event.offsetX - p.x, event.offsetY - p.y);
    const nearest = plot.points.slice().sort((a,b) => distance(a) - distance(b))[0];
    if (distance(nearest) > 24) return;
    dragId = event.pointerId;
    select(nearest.i);
    canvas.setPointerCapture(event.pointerId);
    refresh();
};
canvas.onpointermove = event => {
    if (dragId !== event.pointerId || !canvas.hasPointerCapture(event.pointerId)) return;
    api.panel_drag(panel, (event.offsetX - plot.left) / plot.width,
                   (event.offsetY - plot.top) / plot.height);
    refresh();
};
document.querySelector('#flat').onclick = () => {
    const previous = selected();
    for (let i = 0; i < count; i++) {
        select(i);
        api.panel_set(panel, 2, 0);
    }
    select(previous);
    refresh();
};
new ResizeObserver(draw).observe(canvas);
refresh();
