---
source_file: "apps/fg/view_page.html"
type: "document"
community: "Community 187"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_187
---

# fg/view_page.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/view_page.html](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html) · 1,611 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `a98fbe217` · fg fingerprint and fg view: the formula of a shape file
- 2026-12-07 · `0663b9c53` · fg view: the fingerprint of every solid, with its equation
- 2026-12-06 · `abbea34a8` · fg view: where only the side of a sample is known, the slice shows the side
- 2026-12-06 · `12142ec6b` · fg view: a Field button, a Cross-section button with a fixed cut, one scrolling column
- 2026-12-06 · `098ece88e` · fg view: shaded surface for shape files, legends with scales, layout
- 2026-12-05 · `7a096ca06` · fg view: a slice shows a distance only where the engine certified one
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `165530e1a` · fg view: the file's header line reads "File exported by"
- and 2 earlier

> [!abstract]- Full source (1,611 lines)
> ```html
> <!doctype html>
> <html lang="en">
> <head>
> <meta charset="utf-8">
> <meta name="viewport" content="width=device-width, initial-scale=1">
> <title><!--FG_TITLE--> - fieldgeom view</title>
> <style>
>   :root { --bg: #14171c; --panel: #1c2027; --line: #2c323c; --text: #dfe3ea; --dim: #8e97a6;
>           --accent: #6cb6ff; --bad: #ff6b6b; --warn: #f2c14e; --good: #63d297; }
>   * { box-sizing: border-box; }
>   html, body { height: 100%; margin: 0; background: var(--bg); color: var(--text);
>                font: 13px/1.45 "Segoe UI", system-ui, sans-serif; }
>   #app { display: flex; height: 100%; }
>   /* The left column scrolls as one piece: nothing in it is ever covered by another panel. */
>   #left { width: 400px; min-width: 300px; height: 100%; overflow-y: auto; overflow-x: hidden;
>           background: var(--panel); border-right: 1px solid var(--line); overflow-wrap: break-word;
>           scrollbar-color: #566173 transparent; }
>   #head { padding: 14px 16px 12px; }
>   #side { padding: 0 16px 24px; }
>   #side > h2:first-child { border-top: 0; margin-top: 4px; }
>   #stage { position: relative; flex: 1; min-width: 0; }
>   canvas { position: absolute; inset: 0; width: 100%; height: 100%; display: block; cursor: grab;
>            touch-action: none; }
>   h1 { font-size: 16px; margin: 0 0 2px; word-break: break-all; }
>   h2 { font-size: 11px; letter-spacing: .08em; text-transform: uppercase; color: var(--dim);
>        margin: 18px 0 6px; border-top: 1px solid var(--line); padding-top: 12px; }
>   p { margin: 4px 0; }
>   .dim { color: var(--dim); }
>   .bad { color: var(--bad); } .warn { color: var(--warn); } .good { color: var(--good); }
>   table { border-collapse: collapse; width: 100%; }
>   td, th { text-align: left; padding: 2px 8px 2px 0; vertical-align: top; }
>   th { color: var(--dim); font-weight: 500; white-space: nowrap; }
>   td.n { text-align: right; font-variant-numeric: tabular-nums; white-space: nowrap; }
>   td.long { overflow-wrap: anywhere; }
>   .mono { font-family: Consolas, "Cascadia Mono", monospace; font-size: 12px; }
>   details { margin: 4px 0; } summary { cursor: pointer; color: var(--accent); }
>   .print { display: flex; gap: 8px; align-items: center; justify-content: space-between; }
>   .print .mono { user-select: all; font-size: 11.5px; overflow-wrap: anywhere; }
>   .print button { padding: 1px 8px; font-size: 12px; }
>   pre { margin: 6px 0; padding: 8px; max-height: 320px; overflow: auto; background: #14171c;
>         border: 1px solid var(--line); border-radius: 4px; }
>   .item { padding: 4px 0; border-bottom: 1px solid var(--line); }
>   .link { color: var(--accent); cursor: pointer; text-decoration: underline; }
>   #bar { position: absolute; left: 12px; top: 12px; right: 12px; display: flex; flex-wrap: wrap;
>          gap: 8px 12px; align-items: center; pointer-events: none; }
>   #bar > div { background: rgba(28, 32, 39, .92); border: 1px solid var(--line); border-radius: 6px;
>                padding: 6px 10px; pointer-events: auto; }
>   label { margin-right: 10px; white-space: nowrap; } input { vertical-align: -2px; }
>   button { background: #2a303a; color: var(--text); border: 1px solid var(--line);
>            border-radius: 4px; padding: 3px 10px; cursor: pointer; font: inherit; }
>   button:disabled { opacity: .45; cursor: default; }
>   button.toggle { min-width: 92px; margin-right: 6px; }
>   button.toggle[aria-pressed=true] { background: #23466b; border-color: var(--accent); color: #fff; }
>   #bottom { position: absolute; left: 12px; right: 12px; bottom: 12px; display: flex; gap: 12px;
>             justify-content: space-between; align-items: flex-end; pointer-events: none; }
>   #pick, #readout { background: rgba(28, 32, 39, .95); border: 1px solid var(--line); border-radius: 6px;
>                     padding: 8px 12px; pointer-events: auto; min-width: 0; max-width: 520px; }
>   #readout { width: 400px; flex-shrink: 0; }
>   #readout:empty { display: none; }
>   #legend { border-top: 1px solid #3d4653; border-bottom: 1px solid #3d4653; background: #20252d;
>             padding: 10px 16px 12px; }
>   #legend > .label { font-size: 11px; letter-spacing: .08em; text-transform: uppercase; color: var(--dim); }
>   .sw { display: inline-block; width: 10px; height: 10px; border-radius: 2px; margin-right: 6px; }
>   #slicebar input[type=range] { width: 110px; vertical-align: middle; }
>   select { background: #2a303a; color: var(--text); border: 1px solid var(--line);
>            border-radius: 4px; padding: 2px 6px; font: inherit; }
>   #legend > div:not(.label):not(:empty) ~ div { margin-top: 8px; border-top: 1px solid var(--line); padding-top: 6px; }
>   #legend > div:not(.label) { margin-top: 6px; }
>   #legend > div:empty { display: none; }
>   .scale { height: 12px; border-radius: 2px; margin-top: 6px; }
>   .ticks { display: flex; justify-content: space-between; font-size: 11px; color: var(--dim);
>            font-variant-numeric: tabular-nums; }
>   .hidden { display: none !important; }
>   #fail { display: none; position: absolute; inset: 60px 12px auto 12px; background: #3a1d1d;
>           border: 1px solid var(--bad); border-radius: 6px; padding: 10px 14px; white-space: pre-wrap; }
>   /* A narrow window: the drawing first, the report under it, and the page scrolls. */
>   @media (max-width: 900px) {
>     html, body, #app { height: auto; }
>     #app { flex-direction: column-reverse; }
>     #stage { flex: none; height: 80vh; min-height: 460px; }
>     #left { width: auto; height: auto; overflow: visible; border-right: 0; border-top: 1px solid var(--line); }
>     #bottom { flex-direction: column; align-items: stretch; gap: 6px; }
>     #pick, #readout { width: auto; max-width: none; }
>   }
> </style>
> </head>
> <body>
> <div id="app">
>   <aside id="left"><div id="head"></div>
>     <div id="legend"><div class="label">On the drawing now</div><div id="surface-legend"></div><div id="edge-legend"></div>
>       <div id="section-legend"></div><div id="slice-legend"></div></div>
>     <div id="side"></div></aside>
>   <main id="stage">
>     <canvas id="gl"></canvas>
>     <div id="bar">
>       <div>Colour by
>         <label><input type="radio" name="mode" value="face" checked> face</label>
>         <label><input type="radio" name="mode" value="instance"> instance</label>
>         <label><input type="radio" name="mode" value="curve"> curve kind</label>
>         <label class="hidden"><input type="radio" name="mode" value="plain"> plain</label>
>       </div>
>       <div id="layers">Layers
>         <label class="hidden"><input type="checkbox" id="layer-surface" checked> shaded surface</label>
>         <label><input type="checkbox" id="layer-edges" checked> edges</label>
>         <label><input type="checkbox" id="layer-chords" checked> edges not drawn</label>
>       </div>
>       <!-- One plane, and two things to do on it: show the field, cut the shaded part open. -->
>       <div id="slicebar">Slice across
>         <label><input type="radio" name="slice-axis" value="x"> x</label>
>         <label><input type="radio" name="slice-axis" value="y"> y</label>
>         <label><input type="radio" name="slice-axis" value="z"> z</label>
>         <input type="range" id="slice-at" min="0" max="0" step="1" value="0">
>         <span id="slice-pos" class="mono"></span>
>       </div>
>       <div id="fieldbar">
>         <button id="field" class="toggle" aria-pressed="true">Field: on</button>
>         <select id="slice-layer" title="What the field is coloured by">
>           <option value="distance">distance</option>
>           <option value="face">nearest face</option>
>           <option value="bound">error bound</option>
>           <option value="status">status</option>
>         </select>
>       </div>
>       <div id="sectionbar" class="hidden">
>         <button id="section" class="toggle" aria-pressed="false">Cross-section: off</button>
>         <button id="flip" title="Take away the other half">Flip side</button>
>       </div>
>       <div><button id="fit">Fit</button></div>
>     </div>
>     <div id="fail"></div>
>     <div id="bottom"><div id="pick" class="dim"></div><div id="readout"></div></div>
>   </main>
> </div>
> <script id="fg-report" type="application/json">/*FG_REPORT*/</script>
> <script id="fg-model" type="application/json">/*FG_MODEL*/</script>
> <script id="fg-slices" type="application/json">/*FG_SLICES*/</script>
> <script>
> 'use strict';
> // Everything below runs from this file alone: no network, no libraries.
> const $ = (id) => document.getElementById(id);
> function fail(message) {
>   const box = $('fail');
>   box.style.display = 'block';
>   box.textContent = 'This page could not draw the model.\n' + message;
>   document.body.dataset.fgStatus = 'error';
> }
> window.addEventListener('error', (e) => fail(e.message));
>
> function el(tag, text, cls) {
>   const node = document.createElement(tag);
>   if (text !== undefined && text !== null) node.textContent = String(text);
>   if (cls) node.className = cls;
>   return node;
> }
> function fmt(v) {
>   if (v === null || v === undefined) return 'none';
>   const a = Math.abs(v);
>   if (a !== 0 && (a < 1e-4 || a >= 1e7)) return v.toExponential(3);
>   return String(Math.round(v * 1e4) / 1e4);
> }
> const vec = (v) => '(' + v.map(fmt).join(', ') + ')';
> const plural = (n, one, more) => n + ' ' + (n === 1 ? one : more);
>
> const report = JSON.parse($('fg-report').textContent);
> const model = JSON.parse($('fg-model').textContent);
> const sliceData = JSON.parse($('fg-slices').textContent) ||
>                   { note: 'this page was written without slices', list: [], patches: [], diagnostics: [] };
> function unpack(text) {
>   const s = atob(text), out = new Uint8Array(s.length);
>   for (let i = 0; i < s.length; ++i) out[i] = s.charCodeAt(i);
>   return out;
> }
> // A shape file is the engine's own format: it has no STEP entities and no edges.
> const isShape = report.file.format === 'fieldgeom shape';
> // The surface traced from the field when the page was written. FOR DISPLAY ONLY: it is made of
> // flat triangles. Every number on this page comes from the field and none from here.
> const surface = sliceData.surface && sliceData.surface.triangles ? sliceData.surface : null;
> if (surface) {
>   surface.point = new Float32Array(unpack(surface.points).buffer);
>   surface.normal = new Int8Array(unpack(surface.normals).buffer);
>   surface.patch = new Uint32Array(unpack(surface.faces).buffer);
>   surface.index = new Uint32Array(unpack(surface.triangles).buffer);
>   surface.visible = true;
>   surface.picked = 0;  // the selected face, an index into the table of patches
> }
>
> // ----------------------------------------------------------------------------------- geometry
> // One entry per straight piece of an edge, of every place where a part stands.
> const CURVE_COLOUR = { line: [142, 190, 255], circle: [99, 210, 151], ellipse: [242, 193, 78],
>                        b_spline: [226, 122, 255], unsupported: [255, 107, 107] };
> function hue(n) {  // a colour per number, far from its neighbours
>   const h = (n * 0.61803398875) % 1, s = 0.62, l = 0.62;
>   const f = (k) => {
>     const t = (k + h * 12) % 12;
>     return Math.round(255 * (l - s * Math.min(l, 1 - l) * Math.max(-1, Math.min(t - 3, 9 - t, 1))));
>   };
>   return [f(0), f(8), f(4)];
> }
> function place(m, x, y, z) {  // origin + x * X + y * Y + z * Z
>   return [m[0] + x * m[3] + y * m[6] + z * m[9], m[1] + x * m[4] + y * m[7] + z * m[10],
>           m[2] + x * m[5] + y * m[8] + z * m[11]];
> }
>
> const faceBase = [];  // per part: the number of its first face among all faces
> let faceCount = 0;
> for (const part of model.parts) { faceBase.push(faceCount); faceCount += part.faces.length; }
>
> function buildLayer(wantDrawn) {
>   let count = 0;
>   for (const inst of model.instances) {
>     for (const edge of model.parts[inst.part].edges) {
>       if (edge.drawn === wantDrawn) count += Math.max(0, edge.points.length / 3 - 1);
>     }
>   }
>   const layer = { count, geo: new Float32Array(count * 8), col: new Uint8Array(count * 8),
>                   ref: new Uint32Array(count * 2), visible: true };
>   let k = 0;
>   model.instances.forEach((inst, ii) => {
>     const part = model.parts[inst.part];
>     part.edges.forEach((edge, ei) => {
>       if (edge.drawn !== wantDrawn) return;
>       const p = edge.points;
>       let prev = place(inst.matrix, p[0], p[1], p[2]);
>       let along = 0;
>       for (let i = 3; i + 2 < p.length; i += 3) {
>         const next = place(inst.matrix, p[i], p[i + 1], p[i + 2]);
>         const len = Math.hypot(next[0] - prev[0], next[1] - prev[1], next[2] - prev[2]);
>         layer.geo.set([prev[0], prev[1], prev[2], next[0], next[1], next[2], along, along + len],
>                       k * 8);
>         layer.ref[k * 2] = ii;
>         layer.ref[k * 2 + 1] = ei;
>         along += len;
>         prev = next;
>         ++k;
>       }
>     });
>   });
>   return layer;
> }
> const layers = { edges: buildLayer(true), chords: buildLayer(false) };
> // The creases of the drawn surface, for a shape that has no edges of its own: the sides where two
> // faces meet at an angle.
> function buildCreases() {
>   const at = new Map(), place = new Uint32Array(surface.patch.length);  // corners that stand in one place
>   for (let i = 0; i < place.length; ++i) {
>     const key = surface.point[3 * i] + ',' + surface.point[3 * i + 1] + ',' + surface.point[3 * i + 2];
>     if (!at.has(key)) at.set(key, i);
>     place[i] = at.get(key);
>   }
>   const open = new Map(), lines = [], n = surface.normal;
>   for (let t = 0; t < surface.index.length; t += 3) {
>     for (let k = 0; k < 3; ++k) {
>       const a = surface.index[t + k], b = surface.index[t + (k + 1) % 3], pa = place[a], pb = place[b];
>       if (pa === pb) continue;
>       const back = pb * place.length + pa, other = open.get(back);  // the other way round
>       if (other === undefined) { open.set(pa * place.length + pb, a); continue; }
>       const c = (n[4 * a] * n[4 * other] + n[4 * a + 1] * n[4 * other + 1] + n[4 * a + 2] * n[4 * other + 2]) / 16129;
>       if (surface.patch[a] !== surface.patch[other] && c < 0.9) lines.push(a, b);
>     }
>   }
>   const layer = { count: lines.length / 2, geo: new Float32Array(lines.length * 4), col: new Uint8Array(lines.length * 4),
>                   ref: new Uint32Array(lines.length), visible: true };
>   for (let k = 0; k < layer.count; ++k) {
>     layer.geo.set(surface.point.subarray(3 * lines[2 * k], 3 * lines[2 * k] + 3), 8 * k);
>     layer.geo.set(surface.point.subarray(3 * lines[2 * k + 1], 3 * lines[2 * k + 1] + 3), 8 * k + 3);
>     layer.col.set([24, 28, 34, 255, 24, 28, 34, 255], 8 * k);
>   }
>   return layer;
> }
> const creases = surface && !layers.edges.count ? buildCreases() : null;
>
> function colourLayer(layer, mode, isChord) {
>   for (let k = 0; k < layer.count; ++k) {
>     const inst = model.instances[layer.ref[k * 2]];
>     const edge = model.parts[inst.part].edges[layer.ref[k * 2 + 1]];
>     let a, b;
>     if (isChord) {
>       a = CURVE_COLOUR.unsupported; b = [20, 23, 28];  // red, broken by the background
>     } else if (mode === 'instance') {
>       a = b = hue(layer.ref[k * 2]);
>     } else if (mode === 'curve') {
>       a = b = CURVE_COLOUR[edge.curve] || CURVE_COLOUR.unsupported;
>     } else {
>       const f = edge.faces;
>       a = f.length > 0 ? hue(faceBase[inst.part] + f[0]) : [150, 150, 150];
>       b = f.length > 1 ? hue(faceBase[inst.part] + f[1]) : a;
>     }
>     layer.col.set([a[0], a[1], a[2], 255, b[0], b[1], b[2], 255], k * 8);
>   }
> }
>
> // ------------------------------------------------------------------------------------- camera
> const cam = { target: [0, 0, 0], rot: [1, 0, 0, 0, 1, 0, 0, 0, 1], scale: 1, radius: 1,
>               shift: 0 };  // the target stands this many pixels below the middle of the canvas
> function bounds() {
>   const lo = [Infinity, Infinity, Infinity], hi = [-Infinity, -Infinity, -Infinity];
>   for (const layer of [layers.edges, layers.chords]) {
>     for (let k = 0; k < layer.count; ++k) {
>       for (let e = 0; e < 2; ++e) {
>         for (let c = 0; c < 3; ++c) {
>           const v = layer.geo[k * 8 + e * 3 + c];
>           if (v < lo[c]) lo[c] = v;
>           if (v > hi[c]) hi[c] = v;
>         }
>       }
>     }
>   }
>   if (lo[0] > hi[0] && surface) {
>     surface.point.forEach((v, i) => { lo[i % 3] = Math.min(lo[i % 3], v); hi[i % 3] = Math.max(hi[i % 3], v); });
>   }
>   if (lo[0] > hi[0]) {  // nothing is drawn: the slices give the size
>     for (const s of sliceData.list) {
>       for (const a of [-0.5, 0.5]) {
>         for (const b of [-0.5, 0.5]) {
>           for (let c = 0; c < 3; ++c) {
>             const v = s.origin[c] + a * s.width * s.u[c] + b * s.height * s.v[c];
>             if (v < lo[c]) lo[c] = v;
>             if (v > hi[c]) hi[c] = v;
>           }
>         }
>       }
>     }
>   }
>   return lo[0] <= hi[0] ? { lo, hi } : null;
> }
> function norm3(v) { const l = Math.hypot(v[0], v[1], v[2]) || 1; return [v[0] / l, v[1] / l, v[2] / l]; }
> function cross(a, b) { return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]; }
> function fit(resetView) {
>   const b = bounds();
>   const canvas = $('gl');
>   if (b) {
>     cam.target = [0, 1, 2].map((c) => (b.lo[c] + b.hi[c]) / 2);
>     cam.radius = Math.max(1e-9, Math.hypot(b.hi[0] - b.lo[0], b.hi[1] - b.lo[1], b.hi[2] - b.lo[2]) / 2);
>   }
>   // The middle of the area that the panels leave free, and its size.
>   const above = $('bar').offsetHeight + 12, below = $('pick').offsetHeight + 12;
>   cam.shift = (above - below) / 2;
>   cam.scale = 0.5 * Math.min(canvas.clientWidth, Math.max(120, canvas.clientHeight - above - below)) / cam.radius;
>   if (resetView) {  // from the front right, a little above, with z up
>     const back = norm3([1, -1, 0.8]);
>     const right = norm3(cross([0, 0, 1], back));
>     const up = cross(back, right);
>     cam.rot = [right[0], right[1], right[2], up[0], up[1], up[2], back[0], back[1], back[2]];
>   }
>   draw();
> }
> function turn(dx, dy) {  // about the screen's vertical and horizontal axes
>   const r = cam.rot, cy = Math.cos(dx), sy = Math.sin(dx), cx = Math.cos(dy), sx = Math.sin(dy);
>   const out = new Array(9);
>   for (let c = 0; c < 3; ++c) {
>     const x = r[c], y = r[3 + c], z = r[6 + c];
>     const x1 = cy * x + sy * z, z1 = -sy * x + cy * z;
>     out[c] = x1; out[3 + c] = cx * y - sx * z1; out[6 + c] = sx * y + cx * z1;
>   }
>   // Keep the three rows at right angles and of length one.
>   const a = norm3(out.slice(0, 3));
>   const cz = norm3(cross(a, out.slice(3, 6)));
>   const b2 = cross(cz, a);
>   cam.rot = [...a, ...b2, ...cz];
> }
> function toScreen(p, w, h) {  // CSS pixels, and depth towards the viewer
>   const r = cam.rot, t = cam.target;
>   const x = p[0] - t[0], y = p[1] - t[1], z = p[2] - t[2];
>   return [w / 2 + cam.scale * (r[0] * x + r[1] * y + r[2] * z),
>           h / 2 + cam.shift - cam.scale * (r[3] * x + r[4] * y + r[5] * z), r[6] * x + r[7] * y + r[8] * z];
> }
>
> // ------------------------------------------------------------------------------------ drawing
> const canvas = $('gl');
> const gl = canvas.getContext('webgl2', { antialias: true, stencil: true });
> let program = null;
> function compile(type, source) {
>   const s = gl.createShader(type);
>   gl.shaderSource(s, source);
>   gl.compileShader(s);
>   if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s));
>   return s;
> }
> const VS = `#version 300 es
> layout(location=0) in vec2 corner;
> layout(location=1) in vec3 a;
> layout(location=2) in vec3 b;
> layout(location=3) in vec2 along;
> layout(location=4) in vec4 colourA;
> layout(location=5) in vec4 colourB;
> uniform mat4 view;
> uniform vec2 half_size;
> uniform float width;
> uniform float px_per_mm;
> uniform float nearer;
> out vec3 col_a;
> out vec3 col_b;
> out vec3 at;
> out float run;
> void main() {
>   vec4 pa = view * vec4(a, 1.0);
>   vec4 pb = view * vec4(b, 1.0);
>   vec2 dir = (pb.xy - pa.xy) * half_size;
>   float len = length(dir);
>   vec2 normal = len > 1e-6 ? vec2(-dir.y, dir.x) / len : vec2(0.0, 1.0);
>   vec2 lengthwise = len > 1e-6 ? dir / len : vec2(1.0, 0.0);
>   vec4 p = mix(pa, pb, corner.x);
>   p.xy += (normal * corner.y + lengthwise * (corner.x * 2.0 - 1.0)) * width * 0.5 / half_size;
>   p.z -= nearer;  // a line lies on the surface: it is drawn a little in front of it
>   gl_Position = p;
>   at = mix(a, b, corner.x);
>   col_a = colourA.rgb;
>   col_b = colourB.rgb;
>   run = mix(along.x, along.y, corner.x) * px_per_mm;
> }`;
> const FS = `#version 300 es
> precision highp float;
> in vec3 col_a;
> in vec3 col_b;
> in vec3 at;
> in float run;
> uniform float dash;
> uniform vec4 force;
> uniform vec4 cut;
> out vec4 colour;
> void main() {
>   if (dot(cut.xyz, at) > cut.w) discard;
>   vec3 c = mod(run, 2.0 * dash) < dash ? col_a : col_b;
>   colour = vec4(mix(c, force.rgb, force.a), 1.0);
> }`;
> let uniforms = {};
> function setupLayer(layer) {
>   layer.vao = gl.createVertexArray();
>   gl.bindVertexArray(layer.vao);
>   const quad = gl.createBuffer();
>   gl.bindBuffer(gl.ARRAY_BUFFER, quad);
>   gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([0, -1, 0, 1, 1, -1, 1, 1]), gl.STATIC_DRAW);
>   gl.enableVertexAttribArray(0);
>   gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
>   layer.geoBuffer = gl.createBuffer();
>   gl.bindBuffer(gl.ARRAY_BUFFER, layer.geoBuffer);
>   gl.bufferData(gl.ARRAY_BUFFER, layer.geo, gl.STATIC_DRAW);
>   [[1, 3, 0], [2, 3, 12], [3, 2, 24]].forEach(([loc, size, offset]) => {
>     gl.enableVertexAttribArray(loc);
>     gl.vertexAttribPointer(loc, size, gl.FLOAT, false, 32, offset);
>     gl.vertexAttribDivisor(loc, 1);
>   });
>   layer.colBuffer = gl.createBuffer();
>   gl.bindBuffer(gl.ARRAY_BUFFER, layer.colBuffer);
>   gl.bufferData(gl.ARRAY_BUFFER, layer.col, gl.DYNAMIC_DRAW);
>   [[4, 0], [5, 4]].forEach(([loc, offset]) => {
>     gl.enableVertexAttribArray(loc);
>     gl.vertexAttribPointer(loc, 4, gl.UNSIGNED_BYTE, true, 8, offset);
>     gl.vertexAttribDivisor(loc, 1);
>   });
>   gl.bindVertexArray(null);
> }
> function uploadColours(layer) {
>   gl.bindBuffer(gl.ARRAY_BUFFER, layer.colBuffer);
>   gl.bufferData(gl.ARRAY_BUFFER, layer.col, gl.DYNAMIC_DRAW);
> }
> // The shaded surface. `cut` takes away the half of the part in front of the shown slice.
> const SURFACE_VS = `#version 300 es
> layout(location=0) in vec3 point;
> layout(location=1) in vec4 normal;
> layout(location=2) in vec4 colour_in;
> uniform mat4 view;
> uniform mat3 turn;
> out vec3 at, n, base;
> void main() {
>   at = point;
>   n = turn * normal.xyz;
>   base = colour_in.rgb;
>   gl_Position = view * vec4(point, 1.0);
> }`;
> const SURFACE_FS = `#version 300 es
> precision highp float;
> in vec3 at, n, base;
> uniform vec4 cut;
> uniform float suspect;
> out vec4 colour;
> void main() {
>   if (dot(cut.xyz, at) > cut.w) discard;
>   vec3 m = normalize(gl_FrontFacing ? n : -n);
>   float light = 0.34 + 0.50 * max(0.0, dot(m, normalize(vec3(-0.35, 0.55, 0.76)))) + 0.18 * max(0.0, m.z);
>   vec3 c = base * light + 0.10 * pow(max(0.0, dot(m, normalize(vec3(-0.18, 0.29, 0.94)))), 30.0);
>   if (suspect > 0.5 && mod(floor((gl_FragCoord.x + gl_FragCoord.y) / 4.0), 2.0) < 1.0) c = vec3(1.0, 0.25, 0.25);
>   colour = vec4(c, 1.0);
> }`;
> let surfaceProgram = null;
> const surfaceUniforms = {};
> function link(vs, fs, names, into) {
>   const p = gl.createProgram();
>   gl.attachShader(p, compile(gl.VERTEX_SHADER, vs));
>   gl.attachShader(p, compile(gl.FRAGMENT_SHADER, fs));
>   gl.linkProgram(p);
>   if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p));
>   names.forEach((n) => { into[n] = gl.getUniformLocation(p, n); });
>   return p;
> }
> function setupSurface() {
>   surface.vao = gl.createVertexArray();
>   gl.bindVertexArray(surface.vao);
>   const attribute = (loc, data, size, type, usage) => {
>     const buffer = gl.createBuffer();
>     gl.bindBuffer(gl.ARRAY_BUFFER, buffer);
>     gl.bufferData(gl.ARRAY_BUFFER, data, usage);
>     gl.enableVertexAttribArray(loc);
>     gl.vertexAttribPointer(loc, size, type, type !== gl.FLOAT, 0, 0);
>     return buffer;
>   };
>   attribute(0, surface.point, 3, gl.FLOAT, gl.STATIC_DRAW);
>   attribute(1, surface.normal, 4, gl.BYTE, gl.STATIC_DRAW);
>   surface.colour = new Uint8Array(surface.patch.length * 4);
>   surface.colourBuffer = attribute(2, surface.colour, 4, gl.UNSIGNED_BYTE, gl.DYNAMIC_DRAW);
>   gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, gl.createBuffer());
>   gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, surface.index, gl.STATIC_DRAW);
>   gl.bindVertexArray(null);
> }
> const PLAIN = [178, 188, 200];
> function colourSurface(mode) {
>   const instances = new Map(model.instances.map((inst, i) => [inst.path, i]));
>   const of = sliceData.patches.map((patch, i) => {
>     if (i === surface.picked && i > 0) return [255, 196, 70];
>     if (mode === 'face') return mix(PLAIN, hue(i), 0.6);
>     if (mode === 'instance' && patch && instances.has(patch.path)) return mix(PLAIN, hue(instances.get(patch.path)), 0.6);
>     return PLAIN;
>   });
>   surface.patch.forEach((p, i) => { surface.colour.set(of[p], 4 * i); });
>   gl.bindBuffer(gl.ARRAY_BUFFER, surface.colourBuffer);
>   gl.bufferData(gl.ARRAY_BUFFER, surface.colour, gl.DYNAMIC_DRAW);
> }
> // The cross-section: the shaded part is cut open on the picked plane, and one half is taken away.
> // Which half is chosen when the cross-section is switched on, when the axis changes and by
> // "Flip side". It never follows the camera: a part that changed sides while it was turned could
> // not be looked at from behind.
> const cutting = () => Boolean(sliceView.section && sliceView.plane && surface && surface.visible);
> const towardsViewer = (n) => n[0] * cam.rot[6] + n[1] * cam.rot[7] + n[2] * cam.rot[8];
> function cutPlane() {
>   const s = sliceView.plane;
>   if (!cutting()) return [0, 0, 0, 1];
>   const n = cross(s.u, s.v).map((c) => c * sliceView.side);
>   return [...n, n[0] * s.origin[0] + n[1] * s.origin[1] + n[2] * s.origin[2]];
> }
> function faceViewer() {  // take away the half that faces the viewer now
>   const s = sliceView.plane;
>   if (s) sliceView.side = towardsViewer(cross(s.u, s.v)) < 0 ? -1 : 1;
> }
> function drawSurface(m, cut) {
>   gl.useProgram(surfaceProgram);
>   gl.uniformMatrix4fv(surfaceUniforms.view, false, m);
>   const r = cam.rot;
>   gl.uniformMatrix3fv(surfaceUniforms.turn, false, [r[0], r[3], r[6], r[1], r[4], r[7], r[2], r[5], r[8]]);
>   gl.uniform4fv(surfaceUniforms.cut, cut);
>   gl.bindVertexArray(surface.vao);
>   const all = surface.index.length, good = all - 3 * surface.suspect;
>   gl.enable(gl.DEPTH_TEST);
>   gl.depthFunc(gl.LEQUAL);
>   gl.uniform1f(surfaceUniforms.suspect, 0);
>   gl.drawElements(gl.TRIANGLES, good, gl.UNSIGNED_INT, 0);
>   if (good < all) {
>     gl.uniform1f(surfaceUniforms.suspect, 1);
>     gl.drawElements(gl.TRIANGLES, all - good, gl.UNSIGNED_INT, 4 * good);
>   }
>   if (sliceView.shown) {
>     // The field on its plane, in its place among the faces: what stands in front of it hides it.
>     drawSlice(m);
>   } else if (cutting() && capProgram && towardsViewer(cut) > 0) {
>     // The cut face, hatched. Where the cut goes through material, an odd number of surfaces lies
>     // behind it. Seen from the other side the cut face is hidden by the part itself.
>     gl.disable(gl.DEPTH_TEST);
>     gl.enable(gl.STENCIL_TEST);
>     gl.stencilFunc(gl.ALWAYS, 0, 1);
>     gl.stencilOp(gl.KEEP, gl.KEEP, gl.INVERT);
>     gl.colorMask(false, false, false, false);
>     gl.drawElements(gl.TRIANGLES, all, gl.UNSIGNED_INT, 0);
>     gl.colorMask(true, true, true, true);
>     gl.stencilFunc(gl.EQUAL, 1, 1);
>     gl.stencilOp(gl.KEEP, gl.KEEP, gl.KEEP);
>     gl.enable(gl.DEPTH_TEST);
>     gl.depthFunc(gl.ALWAYS);
>     drawCap(m);
>     gl.disable(gl.STENCIL_TEST);
>     gl.depthFunc(gl.LEQUAL);
>   }
>   gl.bindVertexArray(null);
> }
> let picked = null;  // { layer, inst, edge, vao, count }
> function draw() {
>   if (!gl || !program) return;
>   const dpr = window.devicePixelRatio || 1;
>   const w = Math.max(1, Math.round(canvas.clientWidth * dpr));
>   const h = Math.max(1, Math.round(canvas.clientHeight * dpr));
>   if (canvas.width !== w || canvas.height !== h) { canvas.width = w; canvas.height = h; }
>   gl.viewport(0, 0, w, h);
>   gl.clearColor(20 / 255, 23 / 255, 28 / 255, 1);
>   gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT | gl.STENCIL_BUFFER_BIT);
>   gl.disable(gl.DEPTH_TEST);
>   gl.useProgram(program);
>   // Parallel projection: view = scale * rot * (p - target), in clip coordinates.
>   const r = cam.rot, t = cam.target;
>   const sx = 2 * cam.scale * dpr / w, sy = 2 * cam.scale * dpr / h, sz = 1 / (4 * cam.radius + 1e-9);
>   const m = new Float32Array(16);
>   for (let c = 0; c < 3; ++c) {
>     m[c * 4] = sx * r[c]; m[c * 4 + 1] = sy * r[3 + c]; m[c * 4 + 2] = -sz * r[6 + c];
>   }
>   for (let row = 0; row < 3; ++row) {
>     m[12 + row] = -(m[row] * t[0] + m[4 + row] * t[1] + m[8 + row] * t[2]);
>   }
>   m[13] -= 2 * cam.shift * dpr / h;
>   m[15] = 1;
>   const cut = cutPlane(), solid = surface && surface.visible && surfaceProgram;
>   if (solid) drawSurface(m, cut); else drawSlice(m);  // first, so that the edges stand on it
>   gl.useProgram(program);
>   gl.uniform4fv(uniforms.cut, cut);
>   gl.uniform1f(uniforms.nearer, solid ? 0.0015 : 0);
>   gl.uniformMatrix4fv(uniforms.view, false, m);
>   gl.uniform2f(uniforms.half_size, w / 2, h / 2);
>   gl.uniform1f(uniforms.px_per_mm, cam.scale * dpr);
>   const pass = (layer, width, dash, force) => {
>     if (!layer.count) return;
>     gl.bindVertexArray(layer.vao);
>     gl.uniform1f(uniforms.width, width * dpr);
>     gl.uniform1f(uniforms.dash, dash * dpr);
>     gl.uniform4fv(uniforms.force, force);
>     gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, layer.count);
>   };
>   if (layers.edges.visible) pass(layers.edges, 1.6, 9, [0, 0, 0, 0]);
>   // The creases stand in for the edges of a shape. On their own, on the dark background, they
>   // are drawn light.
>   if (creases && layers.edges.visible) pass(creases, 1.3, 9, solid ? [0, 0, 0, 0] : [0.6, 0.66, 0.74, 1]);
>   if (layers.chords.visible) pass(layers.chords, 1.6, 4, [0, 0, 0, 0]);
>   gl.disable(gl.DEPTH_TEST);
>   if (picked && picked.count) pass(picked, 4.5, 9, [1, 1, 1, 0.55]);
>   gl.bindVertexArray(null);
> }
>
> // ------------------------------------------------------------------------------------- slices
> // Cuts through the field, evaluated by the engine when the page was written. Every value here is
> // the engine's own number with all its bits. The page only colours them.
> let sliceReach = 0;  // the largest certified distance in any slice, mm
> let deepest = 0, outermost = 0;  // the ends of the distance scale: the lowest and the highest value
> for (const s of sliceData.list) {
>   s.value = new Float64Array(unpack(s.value).buffer);
>   s.bound = new Float32Array(unpack(s.bound).buffer);
>   s.patch = new Uint32Array(unpack(s.patch).buffer);
>   s.status = unpack(s.status);
>   s.value.forEach((v, k) => {
>     if (s.status[k] !== 0) return;
>     deepest = Math.min(deepest, v);
>     outermost = Math.max(outermost, v);
>     sliceReach = Math.max(outermost, -deepest);
>   });
> }
> function niceStep(x) {  // 1, 2 or 5 times a power of ten, near x
>   const p = Math.pow(10, Math.floor(Math.log10(x))), m = x / p;
>   return (m < 1.5 ? 1 : m < 3.5 ? 2 : m < 7.5 ? 5 : 10) * p;
> }
> const sliceStep = sliceReach > 0 ? niceStep(sliceReach / 10) : 1;
> const STATUS = ['certified', 'bound-only', 'unknown'];
> const STATUS_COLOUR = [[70, 168, 116], [226, 170, 60], [112, 116, 126]];
> const INSIDE = [[150, 190, 250], [22, 52, 130]], OUTSIDE = [[250, 224, 184], [140, 58, 22]];
> const BOUND_STOPS = [[28, 44, 110], [38, 130, 160], [120, 190, 110], [240, 210, 80], [226, 80, 60]];
> const mix = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];
> function distanceColour(d) {
>   const t = Math.sqrt(Math.min(1, Math.abs(d) / sliceReach));
>   return d < 0 ? mix(INSIDE[0], INSIDE[1], t) : mix(OUTSIDE[0], OUTSIDE[1], t);
> }
> function boundColour(b) {  // from 1e-15 mm (dark blue) to 1e-3 mm and more (red). Null: there is no bound
>   if (!Number.isFinite(b)) return null;
>   const t = Math.max(0, Math.min(1, (Math.log10(Math.max(b, 1e-300)) + 15) / 12)) * (BOUND_STOPS.length - 1);
>   const k = Math.min(BOUND_STOPS.length - 2, Math.floor(t));
>   return mix(BOUND_STOPS[k], BOUND_STOPS[k + 1], t - k);
> }
> // How many samples of a slice are not certified.
> const notCertified = (s) => s.status.reduce((n, st) => n + (st !== 0 ? 1 : 0), 0);
> const CHEQUER = (px, py) => (((px >> 2) + (py >> 2)) % 2 ? [96, 98, 106] : [70, 72, 80]);
> // The side of the surface a sample is on, from its value and its bound: 1 outside, -1 inside, 0 on
> // the surface within the bound, null when it is not known. The read-out and the picture both use
> // it, so they cannot disagree.
> function sideAt(s, k) {
>   const v = s.value[k], b = s.bound[k];
>   return v > b ? 1 : v < -b ? -1 : Number.isFinite(b) ? 0 : null;
> }
> // The picture of one slice in one layer, as RGBA bytes. Distances and bounds are drawn four
> // pixels to a cell and interpolated between the samples; faces and statuses one pixel a sample.
> // A distance is drawn plainly, with its contour lines, only between four certified samples.
> // Between samples that are not all certified but whose side is known, the side is drawn in its
> // colour and chequered: inside is still blue and outside still brown, and the pattern says that
> // the distance is only a lower bound. With a sample of status "unknown" among them no distance
> // is promised at all, so the blue or brown is one flat tone. Where the side is not known the
> // chequer is grey. A guess painted like an answer would be read as one. The engine promises the
> // side in every status (include/fieldgeom/eval/evaluator.h).
> function paintSlice(s, layer) {
>   const smooth = layer === 'distance' || layer === 'bound';
>   const up = smooth ? 4 : 1;
>   const w = (s.nx - 1) * up + 1, h = (s.ny - 1) * up + 1;
>   const data = new Uint8Array(w * h * 4);
>   const line = 0.6 * (s.width / (s.nx - 1)) / up;  // mm: a contour line is about a pixel wide
>   for (let py = 0; py < h; ++py) {
>     const gy = py / up, j = Math.min(s.ny - 2, Math.floor(gy)), fy = gy - j;
>     for (let px = 0; px < w; ++px) {
>       const gx = px / up, i = Math.min(s.nx - 2, Math.floor(gx)), fx = gx - i;
>       const k00 = j * s.nx + i, k10 = k00 + 1, k01 = k00 + s.nx, k11 = k01 + 1;
>       const near = fy < 0.5 ? (fx < 0.5 ? k00 : k10) : (fx < 0.5 ? k01 : k11);
>       let c;
>       if (layer === 'distance' && (s.status[k00] | s.status[k10] | s.status[k01] | s.status[k11])) {
>         if (sideAt(s, k00) === null || sideAt(s, k10) === null || sideAt(s, k01) === null || sideAt(s, k11) === null) {
>           c = CHEQUER(px, py);
>         } else {
>           const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
>                     (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
>           const flat = (s.status[k00] | s.status[k10] | s.status[k01] | s.status[k11]) > 1;
>           const tone = flat ? mix(...(d < 0 ? INSIDE : OUTSIDE), 0.5) : distanceColour(d);
>           c = mix(tone, [20, 23, 28], ((px >> 2) + (py >> 2)) % 2 ? 0.5 : 0.12);
>         }
>       } else if (layer === 'distance') {
>         const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
>                   (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
>         c = distanceColour(d);
>         const f = Math.abs(d) / sliceStep;
>         if (Math.abs(f - Math.round(f)) * sliceStep < line) c = mix(c, [20, 23, 28], 0.4);
>         if (Math.abs(d) < 1.5 * line) c = [255, 255, 255];
>       } else if (layer === 'bound') {
>         // The largest bound of the four samples around: a bound is never drawn smaller than it is.
>         c = boundColour(Math.max(s.bound[k00], s.bound[k10], s.bound[k01], s.bound[k11])) ||
>             CHEQUER(px, py);
>       } else if (layer === 'status') {
>         c = STATUS_COLOUR[s.status[near]] || STATUS_COLOUR[2];
>       } else {
>         c = s.patch[near] ? hue(s.patch[near]) : [60, 62, 70];
>       }
>       const o = (py * w + px) * 4;
>       data[o] = c[0]; data[o + 1] = c[1]; data[o + 2] = c[2]; data[o + 3] = 255;
>     }
>   }
>   return { w, h, data, smooth };
> }
>
> // `plane` is the picked slice. `shown` is the same slice while "Field" is on, and null otherwise.
> // `section` cuts the shaded part open on the plane, and `side` (+1 or -1) says which half goes.
> const sliceView = { axis: 'off', index: 0, layer: 'distance', plane: null, shown: null, field: true,
>                     section: false, side: 1, tex: null, texel: [1, 1] };
> let sliceProgram = null, sliceVao = null, capProgram = null;
> const sliceUniforms = {}, capUniforms = {};
> // The cut face of a cross-section: light, with thin lines across it as on a drawing.
> const CAP_VS = `#version 300 es
> uniform mat4 view;
> uniform vec3 origin, su, sv;
> out vec2 mm;
> void main() {
>   vec2 c = vec2(float(gl_VertexID & 1), float(gl_VertexID >> 1)) - 0.5;
>   mm = c * vec2(length(su), length(sv));
>   gl_Position = view * vec4(origin + c.x * su + c.y * sv, 1.0);
> }`;
> const CAP_FS = `#version 300 es
> precision highp float;
> uniform float pitch;  // mm from one line to the next
> in vec2 mm;
> out vec4 colour;
> void main() {
>   float t = (mm.x + mm.y) / pitch, w = fwidth(t);
>   float line = 1.0 - smoothstep(0.6 * w, 1.6 * w, abs(fract(t) - 0.5));
>   colour = vec4(mix(vec3(0.80, 0.83, 0.87), vec3(0.30, 0.34, 0.40), 0.85 * line), 1.0);
> }`;
> const CAP = [204, 212, 222];
> const SLICE_VS = `#version 300 es
> uniform mat4 view;
> uniform vec3 origin, su, sv;
> uniform vec2 texel;
> out vec2 uv;
> void main() {
>   vec2 c = vec2(float(gl_VertexID & 1), float(gl_VertexID >> 1));
>   uv = 0.5 * texel + c * (1.0 - texel);  // the corner samples sit on the corners of the plane
>   gl_Position = view * vec4(origin + (c.x - 0.5) * su + (c.y - 0.5) * sv, 1.0);
> }`;
> const SLICE_FS = `#version 300 es
> precision mediump float;
> uniform sampler2D tex;
> in vec2 uv;
> out vec4 colour;
> void main() { colour = vec4(texture(tex, uv).rgb, 0.94); }`;
> const slicesOf = (axis) => sliceData.list.filter((s) => s.axis === axis);
> function swatch(box, rgb, text) {
>   const d = el('div'), s = el('span', null, 'sw');
>   s.style.background = 'rgb(' + rgb.map(Math.round).join(',') + ')';
>   d.appendChild(s);
>   d.appendChild(el('span', text));
>   box.appendChild(d);
> }
> function buildSliceLegend() {
>   const box = $('slice-legend'), s = sliceView.shown;
>   box.textContent = '';
>   if (!sliceData.list.length) { box.appendChild(el('div', 'No slices: ' + sliceData.note + '.', 'warn')); return; }
>   if (!s) return;
>   box.appendChild(el('div', 'Field: ' + LAYER[sliceView.layer].replace(/^./, (c) => c.toLowerCase())));
>   box.appendChild(el('div', 'On the slice ' + s.axis + ' = ' + fmt(s.at) + ' mm: ' + s.nx + ' x ' + s.ny +
>                             ' samples, ' + fmt(s.width / (s.nx - 1)) + ' mm apart', 'dim'));
>   const share = (n) => (100 * n / s.status.length).toFixed(1) + '%';
>   if (sliceView.layer === 'distance') {
>     // The scale runs from the deepest to the outermost certified distance of all slices. Zero is
>     // marked where it falls.
>     const span = outermost - deepest;
>     if (span > 0) {
>       const zero = -deepest / span;
>       scaleBar(box, (t) => (Math.abs(t - zero) < 0.006 ? [255, 255, 255] : distanceColour(deepest + t * span)),
>                [0, 0.25, 0.5, 0.75, 1].map((t) => fmt(Number((deepest + t * span).toPrecision(3)))), 'mm');
>     }
>     box.appendChild(el('div', 'Blue: inside the material (negative). White: the surface, 0 mm. Brown: outside.'));
>     // Samples that are not certified: those whose side is known all the same, and the rest.
>     let sided = 0, flat = 0, blind = 0;
>     s.status.forEach((st, k) => { if (st !== 0) { if (sideAt(s, k) === null) blind += 1; else if (st === 1) sided += 1; else flat += 1; } });
>     if (sided > 0) {
>       swatch(box, mix(INSIDE[0], INSIDE[1], 0.5), 'chequered blue or brown: inside or outside for certain, but the distance is only a lower bound. ' +
>                                                   'The surface is at least as far as the colour says. ' + sided + ' of ' + s.status.length + ' samples of this slice');
>     }
>     if (flat > 0) {
>       swatch(box, mix(OUTSIDE[0], OUTSIDE[1], 0.5), 'chequered in one flat blue or brown: inside or outside for certain, and no distance is known. ' +
>                                                     flat + ' of ' + s.status.length + ' samples of this slice');
>     }
>     if (blind > 0) {
>       swatch(box, [96, 98, 106], 'chequered grey: not certified, and the side is not known either. ' + blind + ' of ' +
>                                  s.status.length + ' samples of this slice');
>     }
>     box.appendChild(el('div', 'A line every ' + fmt(sliceStep) + ' mm. Between samples the picture is interpolated.', 'dim'));
>   } else if (sliceView.layer === 'bound') {
>     scaleBar(box, (t) => boundColour(Math.pow(10, -15 + 12 * t)), ['1e-15', '1e-12', '1e-9', '1e-6', '1e-3'], 'mm');
>     box.appendChild(el('div', 'How far the stated distance can be from the true one. The ends of the scale also stand for less and for more.', 'dim'));
>     if (s.bound.some((b) => !Number.isFinite(b))) swatch(box, [96, 98, 106], 'chequered: no bound, the value is not certified');
>   } else if (sliceView.layer === 'status') {
>     const n = [0, 0, 0];
>     for (const st of s.status) n[Math.min(2, st)] += 1;
>     ['certified: the distance, within its bound', 'bound-only: the surface is at least this far', 'unknown: no distance is promised']
>       .forEach((name, k) => swatch(box, STATUS_COLOUR[k], name + '. ' + n[k] + ' samples, ' + share(n[k])));
>   } else {
>     const seen = new Map();
>     for (const p of s.patch) seen.set(p, (seen.get(p) || 0) + 1);
>     const most = [...seen].sort((a, b) => b[1] - a[1]);
>     box.appendChild(el('div', 'One colour per face, ' + plural(most.length, 'face', 'faces') + ' in this slice. The share of the samples nearest to each:', 'dim'));
>     most.slice(0, 5).forEach(([p, n]) => swatch(box, p ? hue(p) : [60, 62, 70], share(n) + '  ' + patchName(sliceData.patches[p])));
>     if (most.length > 5) box.appendChild(el('div', '... and ' + (most.length - 5) + ' more. The pointer names the face it is over.', 'dim'));
>   }
> }
> const LAYER = { distance: 'Distance to the surface, in mm', face: 'Nearest face (no unit)',
>                 bound: 'Error bound of the distance, in mm', status: 'Status of each sample (no unit)' };
> function patchName(p) {
>   if (!p) return 'none';
>   if (p.kind) return p.kind + (p.name ? ' "' + p.name + '"' : '') + ' (node ' + p.node + '), ' + p.side + (p.path ? ', placed by "' + p.path + '"' : '');
>   return (p.id === undefined ? '' : 'face ' + p.face + ' (#' + p.id + ' ' + p.surface + ')') + (p.path ? ' of ' + p.path : '');
> }
> // A strip of colour with its numbers below it. `colour` takes a place from 0 to 1.
> function scaleBar(box, colour, ticks, unit) {
>   const stops = [];
>   for (let k = 0; k <= 160; ++k) stops.push('rgb(' + colour(k / 160).map(Math.round).join(',') + ')');
>   const bar = el('div', null, 'scale'), row = el('div', null, 'ticks');
>   bar.style.background = 'linear-gradient(to right,' + stops.join(',') + ')';
>   ticks.forEach((t, k) => row.appendChild(el('span', t + (k === ticks.length - 1 ? ' ' + unit : ''))));
>   box.appendChild(bar);
>   box.appendChild(row);
> }
> // The legend is not shown while it has nothing to say.
> function legendShown() {
>   $('legend').classList.toggle('hidden', !['surface-legend', 'edge-legend', 'section-legend', 'slice-legend'].some((id) => $(id).childNodes.length));
> }
> function buildSectionLegend() {
>   const box = $('section-legend'), s = sliceView.plane;
>   box.textContent = '';
>   if (!cutting()) return;
>   const n = cross(s.u, s.v), c = 'xyz'.indexOf(s.axis);
>   box.appendChild(el('div', 'Cross-section at ' + s.axis + ' = ' + fmt(s.at) + ' mm'));
>   box.appendChild(el('div', 'The shaded part is cut open there. The half towards ' + (n[c] * sliceView.side < 0 ? '-' : '+') + s.axis +
>                             ' is taken away, from wherever it is looked at. "Flip side" takes the other half.', 'dim'));
>   if (!sliceView.shown) swatch(box, CAP, 'hatched: the cut through the material');
> }
> // The buttons and the controls of the slice say what is on.
> function showControls() {
>   const some = sliceData.list.length > 0, can = Boolean(some && surface && surface.visible);
>   const press = (id, on, name) => { $(id).setAttribute('aria-pressed', String(on)); $(id).textContent = name + (on ? ': on' : ': off'); };
>   press('field', some && sliceView.field, 'Field');
>   press('section', cutting(), 'Cross-section');
>   $('field').disabled = !some;
>   $('field').title = some ? 'Show the field on the slice, or hide it' : 'This page has no slices';
>   $('slice-layer').disabled = !some || !sliceView.field;
>   $('section').disabled = !can;
>   $('section').title = can ? 'Cut the shaded part open on the slice' : 'Needs the shaded surface: tick it under Layers';
>   $('flip').disabled = !cutting();
>   // With the field hidden and nothing cut, the slice has nothing to place.
>   const idle = !sliceView.shown && !cutting();
>   document.querySelectorAll('input[name=slice-axis]').forEach((i) => { i.disabled = idle || !slicesOf(i.value).length; });
>   $('slice-at').disabled = idle || slicesOf(sliceView.axis).length < 2;
>   $('slicebar').title = idle && some ? 'Switch on Field or Cross-section to place the slice' : '';
>   $('slicebar').classList.toggle('dim', idle);
> }
> function showSlice() {  // after a change of axis, position, layer, field or cross-section
>   const list = slicesOf(sliceView.axis);
>   sliceView.index = Math.max(0, Math.min(list.length - 1, sliceView.index));
>   const plane = sliceView.plane = list[sliceView.index] || null;
>   const s = sliceView.shown = sliceView.field ? plane : null;
>   const slider = $('slice-at');
>   slider.max = String(Math.max(0, list.length - 1));
>   slider.value = String(sliceView.index);
>   $('slice-pos').textContent = plane ? plane.axis + ' = ' + fmt(plane.at) + ' mm' : '';
>   showControls();
>   if (s && gl && sliceProgram) {
>     const img = paintSlice(s, sliceView.layer);
>     if (!sliceView.tex) sliceView.tex = gl.createTexture();
>     gl.bindTexture(gl.TEXTURE_2D, sliceView.tex);
>     gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
>     gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, img.w, img.h, 0, gl.RGBA, gl.UNSIGNED_BYTE, img.data);
>     const filter = img.smooth ? gl.LINEAR : gl.NEAREST;
>     gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, filter);
>     gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, filter);
>     gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
>     gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
>     sliceView.texel = [1 / img.w, 1 / img.h];
>   }
>   buildSliceLegend();
>   buildSectionLegend();
>   legendShown();
>   showProbe(null);
>   document.body.dataset.fgSlice = s ? s.axis + ' ' + sliceView.index + ' ' + sliceView.layer : 'off';
>   document.body.dataset.fgSliceOpen = s ? String(notCertified(s)) : '0';
>   // The half that the cross-section takes away, as "z+" or "z-", or "off".
>   document.body.dataset.fgSection = cutting() ? plane.axis + (cross(plane.u, plane.v)['xyz'.indexOf(plane.axis)] * sliceView.side < 0 ? '-' : '+') : 'off';
>   draw();
> }
> function drawCap(m) {  // the cut face of the cross-section, where the stencil lets it through
>   const s = sliceView.plane;
>   gl.useProgram(capProgram);
>   gl.bindVertexArray(sliceVao);
>   gl.uniformMatrix4fv(capUniforms.view, false, m);
>   gl.uniform3fv(capUniforms.origin, s.origin);
>   gl.uniform3fv(capUniforms.su, s.u.map((c) => c * s.width));
>   gl.uniform3fv(capUniforms.sv, s.v.map((c) => c * s.height));
>   gl.uniform1f(capUniforms.pitch, Math.max(s.width, s.height) / 70);
>   gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
>   gl.bindVertexArray(null);
> }
> function drawSlice(m) {  // called by draw() before the edges
>   const s = sliceView.shown;
>   if (!s || !sliceProgram || !sliceView.tex) return;
>   gl.useProgram(sliceProgram);
>   gl.enable(gl.BLEND);
>   gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
>   gl.bindVertexArray(sliceVao);
>   gl.activeTexture(gl.TEXTURE0);
>   gl.bindTexture(gl.TEXTURE_2D, sliceView.tex);
>   gl.uniform1i(sliceUniforms.tex, 0);
>   gl.uniformMatrix4fv(sliceUniforms.view, false, m);
>   gl.uniform3fv(sliceUniforms.origin, s.origin);
>   gl.uniform3fv(sliceUniforms.su, s.u.map((c) => c * s.width));
>   gl.uniform3fv(sliceUniforms.sv, s.v.map((c) => c * s.height));
>   gl.uniform2fv(sliceUniforms.texel, sliceView.texel);
>   gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
>   gl.disable(gl.BLEND);
>   gl.bindVertexArray(null);
> }
> // The sample of the shown slice that lies under a point of the screen, or null.
> function sliceAt(px, py) {
>   const s = sliceView.shown;
>   if (!s) return null;
>   const r = cam.rot, t = cam.target;
>   const a = (px - canvas.clientWidth / 2) / cam.scale, b = -(py - canvas.clientHeight / 2 - cam.shift) / cam.scale;
>   const p0 = [0, 1, 2].map((c) => t[c] + a * r[c] + b * r[3 + c]);  // a point of the line of sight
>   const back = [r[6], r[7], r[8]], n = cross(s.u, s.v);
>   const along = n[0] * back[0] + n[1] * back[1] + n[2] * back[2];
>   if (Math.abs(along) < 1e-6) return null;  // the plane is seen edge-on
>   const k = ((s.origin[0] - p0[0]) * n[0] + (s.origin[1] - p0[1]) * n[1] + (s.origin[2] - p0[2]) * n[2]) / along;
>   const q = [0, 1, 2].map((c) => p0[c] + k * back[c] - s.origin[c]);
>   const x = q[0] * s.u[0] + q[1] * s.u[1] + q[2] * s.u[2], y = q[0] * s.v[0] + q[1] * s.v[1] + q[2] * s.v[2];
>   const i = Math.round((x / s.width + 0.5) * (s.nx - 1)), j = Math.round((y / s.height + 0.5) * (s.ny - 1));
>   return i < 0 || j < 0 || i >= s.nx || j >= s.ny ? null : { s, i, j };
> }
> // What the engine found at one sample: its own numbers, not the interpolated picture.
> function showProbe(hit) {
>   const box = $('readout');
>   box.textContent = '';
>   delete document.body.dataset.fgProbe;
>   if (!hit) {
>     if (!sliceView.shown) return;
>     box.appendChild(el('div', 'Field shown: ' + LAYER[sliceView.layer]));
>     box.appendChild(el('div', 'Move the pointer over the field to read a sample.', 'dim'));
>     return;
>   }
>   const s = hit.s, k = hit.j * s.nx + hit.i;
>   const x = -0.5 * s.width + hit.i * (s.width / (s.nx - 1)), y = -0.5 * s.height + hit.j * (s.height / (s.ny - 1));
>   const p = [0, 1, 2].map((c) => s.origin[c] + x * s.u[c] + y * s.v[c]);
>   const v = s.value[k], b = s.bound[k], st = Math.min(2, s.status[k]), patch = sliceData.patches[s.patch[k]];
>   const t = el('table');
>   const row = (name, text, cls) => { const tr = el('tr'); tr.appendChild(el('th', name)); tr.appendChild(el('td', text, cls)); t.appendChild(tr); };
>   row('Field shown', LAYER[sliceView.layer]);
>   row('Point', vec(p) + ' mm');
>   const where = sideAt(s, k);
>   row(st === 0 ? 'Distance' : st === 1 ? 'Distance (at least)' : 'Distance (a guess)',
>       String(v) + ' mm' + (where === 1 ? ', outside' : where === -1 ? ', inside' : where === 0 ? ', on the surface within the bound' : ', side not known'), 'mono');
>   row('Error bound', Number.isFinite(b) ? b.toExponential(2) + ' mm' : 'none');
>   row('Status', STATUS[st], st === 0 ? 'good' : st === 1 ? 'warn' : 'dim');
>   if (patch && patch.kind) {  // a primitive of the graph, not an imported solid
>     row('Nearest face', patchName(patch));
>   } else if (patch) {
>     row('Part', (patch.part || '(unnamed)') + (patch.path ? ',  placed by ' + patch.path : ''));
>     if (patch.id !== undefined) row('Nearest face', 'face ' + patch.face + ' (#' + patch.id + ' ' + patch.type + ', ' + patch.surface + ')');
>   }
>   box.appendChild(t);
>   document.body.dataset.fgProbe = String(v);
> }
>
> // ------------------------------------------------------------------------------------ picking
> function nearest(px, py) {
>   const w = canvas.clientWidth, h = canvas.clientHeight;
>   let best = null, bestD = 7, bestZ = -Infinity;  // within 7 pixels
>   for (const name of ['edges', 'chords']) {
>     const layer = layers[name];
>     if (!layer.visible) continue;
>     const g = layer.geo;
>     for (let k = 0; k < layer.count; ++k) {
>       const a = toScreen([g[k * 8], g[k * 8 + 1], g[k * 8 + 2]], w, h);
>       const b = toScreen([g[k * 8 + 3], g[k * 8 + 4], g[k * 8 + 5]], w, h);
>       const dx = b[0] - a[0], dy = b[1] - a[1], l2 = dx * dx + dy * dy;
>       const s = l2 > 0 ? Math.max(0, Math.min(1, ((px - a[0]) * dx + (py - a[1]) * dy) / l2)) : 0;
>       const d = Math.hypot(px - a[0] - s * dx, py - a[1] - s * dy);
>       const z = a[2] + s * (b[2] - a[2]);
>       if (d < bestD - 0.75 || (d < bestD + 0.75 && d < 7 && z > bestZ)) {
>         bestD = Math.min(d, bestD); bestZ = z;
>         best = { name, inst: layer.ref[k * 2], edge: layer.ref[k * 2 + 1] };
>       }
>     }
>   }
>   return best;
> }
> // The triangle of the drawn surface under a point of the screen: the nearest one to the viewer.
> function surfaceAt(px, py) {
>   if (!surface || !surface.visible) return null;
>   const w = canvas.clientWidth, h = canvas.clientHeight, at = surface.point, cut = cutPlane();
>   let best = null, bestZ = -Infinity;
>   const p = [0, 0, 0].map(() => [0, 0, 0]);
>   for (let t = 0; t < surface.index.length; t += 3) {
>     for (let k = 0; k < 3; ++k) {
>       const i = 3 * surface.index[t + k];
>       p[k] = toScreen([at[i], at[i + 1], at[i + 2]], w, h);
>     }
>     const side = (a, b) => (b[0] - a[0]) * (py - a[1]) - (b[1] - a[1]) * (px - a[0]);
>     const u = side(p[1], p[2]), v = side(p[2], p[0]), s = side(p[0], p[1]), sum = u + v + s;
>     if (sum === 0 || u / sum < 0 || v / sum < 0 || s / sum < 0) continue;
>     const z = (u * p[0][2] + v * p[1][2] + s * p[2][2]) / sum;
>     if (z <= bestZ) continue;
>     const point = [0, 1, 2].map((c) => (u * at[3 * surface.index[t] + c] + v * at[3 * surface.index[t + 1] + c] +
>                                         s * at[3 * surface.index[t + 2] + c]) / sum);
>     if (point[0] * cut[0] + point[1] * cut[1] + point[2] * cut[2] > cut[3]) continue;
>     bestZ = z;
>     best = { patch: surface.patch[surface.index[t]], point };
>   }
>   return best;
> }
> const mode = () => document.querySelector('input[name=mode]:checked').value;
> function select(hit) {
>   const box = $('pick');
>   box.textContent = '';
>   if (picked && picked.vao) { gl.deleteVertexArray(picked.vao); }
>   picked = null;
>   if (surface && surfaceProgram) {
>     surface.picked = hit && hit.patch ? hit.patch : 0;
>     colourSurface(mode());
>   }
>   if (!hit) {
>     box.className = 'dim';
>     const what = layers.edges.count ? (surface ? 'an edge or a face' : 'an edge') : surface ? 'a face' : '';
>     if (what) box.appendChild(el('div', 'Nothing selected. Click ' + what + '.'));
>     box.appendChild(el('div', 'Drag: rotate · right drag or shift+drag: move · wheel: zoom'));
>     draw();
>     return;
>   }
>   if (hit.patch) {
>     box.className = '';
>     box.appendChild(el('div', patchName(sliceData.patches[hit.patch])));
>     box.appendChild(el('div', 'Clicked at ' + vec(hit.point) + ' mm, on the drawn surface: within ' +
>                               fmt(surface.tolerance) + ' mm of the true one where it was probed.', 'dim'));
>     document.body.dataset.fgPicked = 'face ' + hit.patch;
>     draw();
>     return;
>   }
>   const layer = layers[hit.name];
>   const rows = [];
>   for (let k = 0; k < layer.count; ++k) {
>     if (layer.ref[k * 2] === hit.inst && layer.ref[k * 2 + 1] === hit.edge) rows.push(k);
>   }
>   picked = { count: rows.length, geo: new Float32Array(rows.length * 8),
>              col: new Uint8Array(rows.length * 8) };
>   rows.forEach((k, i) => {
>     picked.geo.set(layer.geo.subarray(k * 8, k * 8 + 8), i * 8);
>     picked.col.set(layer.col.subarray(k * 8, k * 8 + 8), i * 8);
>   });
>   if (gl && program) setupLayer(picked);
>   const inst = model.instances[hit.inst];
>   const part = model.parts[inst.part];
>   const edge = part.edges[hit.edge];
>   box.className = '';
>   box.appendChild(el('div', 'Edge ' + hit.edge + ' of part ' + (inst.part + 1) +
>                             (part.name ? ' "' + part.name + '"' : '')));
>   const t = el('table');
>   const row = (k, v, cls) => { const tr = el('tr'); tr.appendChild(el('th', k)); tr.appendChild(el('td', v, cls)); t.appendChild(tr); };
>   row('STEP entity', '#' + edge.id + ' EDGE_CURVE');
>   row('Curve', edge.curve + (edge.curve_id ? '  #' + edge.curve_id + ' ' + edge.curve_type : ''));
>   if (!edge.drawn) row('Drawn', 'no: its curve cannot be drawn. The dashed red line joins its two ends.', 'bad');
>   row('Faces', edge.faces.length === 0 ? 'none' :
>       edge.faces.map((f) => 'face ' + f + ' (#' + part.faces[f][0] + ' ' + part.faces[f][1] + ')').join(',  '));
>   row('Instance', (hit.inst + 1) + ' of ' + model.instances.length + ':  ' + (inst.path || '(unnamed)'));
>   box.appendChild(t);
>   document.body.dataset.fgPicked = String(edge.id);
>   draw();
> }
>
> // ------------------------------------------------------------------------------------- report
> function section(parent, title) { parent.appendChild(el('h2', title)); }
> // `numeric` lists the columns of numbers, `long` those whose text may be broken anywhere (type names).
> function table(parent, head, rows, numeric, long) {
>   const t = el('table');
>   if (head) { const tr = el('tr'); head.forEach((h) => tr.appendChild(el('th', h))); t.appendChild(tr); }
>   rows.forEach((r) => {
>     const tr = el('tr');
>     r.forEach((c, i) => tr.appendChild(el('td', c, numeric && numeric.includes(i) ? 'n' : long && long.includes(i) ? 'long' : '')));
>     t.appendChild(tr);
>   });
>   parent.appendChild(t);
>   return t;
> }
> function kinds(obj) {
>   const parts = Object.keys(obj).filter((k) => obj[k] > 0).map((k) => obj[k] + ' ' + k);
>   return parts.length ? parts.join(', ') : 'none';
> }
> function fold(parent, title, open) {
>   const d = el('details');
>   d.open = !!open;
>   d.appendChild(el('summary', title));
>   parent.appendChild(d);
>   return d;
> }
> function list(parent, items) {
>   items.forEach((i) => {
>     const d = el('div', null, 'item');
>     d.appendChild(el('span', i.severity + '  ', i.severity === 'error' ? 'bad' : i.severity === 'warning' ? 'warn' : 'dim'));
>     d.appendChild(el('span', i.code + (i.id ? '  #' + i.id : '') + (i.line ? '  line ' + i.line : ''), 'mono'));
>     d.appendChild(el('div', i.message));
>     if (i.effect) d.appendChild(el('div', '→ ' + i.effect, 'dim'));
>     parent.appendChild(d);
>   });
> }
> // What the signed-distance field of the model can answer, as building it found.
> function fieldSection(side) {
>   section(side, 'Distance field');
>   const found = sliceData.diagnostics || [];
>   if (sliceData.list.length > 0) {
>     side.appendChild(el('p', plural(sliceData.list.length, 'slice', 'slices') + ' through the field, evaluated when this page was written. ' +
>         'Pick one above the drawing. "Field" shows the field on it, inside the part and around it: move the pointer over it to read a sample.' +
>         (surface ? ' "Cross-section" cuts the shaded part open on the same slice.' : '')));
>   } else {
>     side.appendChild(el('p', 'No slices: ' + sliceData.note + '.', 'warn'));
>   }
>   if (found.length > 0) {
>     list(fold(side, (isShape ? 'What building the field found (' : 'What the field cannot answer (') + found.length + ' listed)', found.length <= 12), found);
>   } else if (sliceData.list.length > 0) {
>     if (!isShape) side.appendChild(el('p', 'Every solid is evaluated exactly.', 'good'));
>   }
> }
> function copyButton(text, label) {
>   const b = el('button', label || 'Copy');
>   b.onclick = () => {
>     const box = document.createElement('textarea');
>     box.value = text;
>     document.body.appendChild(box);
>     box.select();
>     const done = document.execCommand('copy');
>     box.remove();
>     b.textContent = done ? 'Copied' : 'Not copied';
>     setTimeout(() => { b.textContent = label || 'Copy'; }, 1500);
>   };
>   return b;
> }
> function codeLine(parent, code) {
>   const line = el('div', null, 'print');
>   line.appendChild(el('span', code, 'mono'));
>   line.appendChild(copyButton(code));
>   parent.appendChild(line);
> }
> // A part that was designed here: one formula, straight from the design.
> function shapeFingerprint(head) {
>   const f = sliceData.fingerprint;
>   document.body.dataset.fgFingerprints = f ? 1 : 0;
>   if (!f) { head.appendChild(el('p', 'None: the shape has no field.', 'dim')); return; }
>   if (f.code) codeLine(head, f.code);
>   if (!f.complete) head.appendChild(el('p', 'Incomplete: ' + f.missing + '.', 'warn'));
>   if (f.formula) {
>     const more = fold(head, 'The part as one formula', true);
>     const oneLine = f.formula.replace(/ *#.*$/gm, '').replace(/\s+/g, ' ').replace(/\( /g, '(').replace(/ \)/g, ')').trim();
>     more.appendChild(copyButton(oneLine, 'Copy as one line'));
>     more.appendChild(el('pre', f.formula, 'mono'));
>     if (f.place) more.appendChild(el('p', 'The formula is of the part itself. On the drawing it is ' + f.place + '.'));
>     more.appendChild(el('p', 'Below 0 inside, 0 on the surface, above 0 outside. Its distances can be too small. Those on the drawing are better: where one is only a lower bound, it is chequered.', 'dim'));
>   }
> }
> // The fingerprint of every solid: its code, and the equation of its field.
> function fingerprintSection(head) {
>   section(head, 'Fingerprint');
>   if (isShape) {
>     shapeFingerprint(head);
>     head.appendChild(el('p', 'The code stays the same when the part is moved or turned, and changes when the part does.', 'dim'));
>     return;
>   }
>   const prints = [];
>   model.parts.forEach((p, i) => p.fingerprints.forEach((f, k) => prints.push(
>       { f, name: 'Part ' + (i + 1) + (p.name ? ' "' + p.name + '"' : '') + (p.fingerprints.length > 1 ? ', solid ' + (k + 1) : '') })));
>   document.body.dataset.fgFingerprints = prints.length;
>   if (prints.length === 0) { head.appendChild(el('p', 'None: the file has no solid.', 'dim')); return; }
>   const box = prints.length > 2 ? fold(head, plural(prints.length, 'solid', 'solids') + ', one fingerprint each', false) : head;
>   prints.forEach(({ f, name }) => {
>     if (prints.length > 1) box.appendChild(el('div', name, 'dim'));
>     codeLine(box, f.code);
>     if (!f.complete) box.appendChild(el('p', 'Incomplete: ' + f.missing + '. The code does not stand for the whole part.', 'warn'));
>     const more = fold(box, 'The equation of its field', false);
>     more.appendChild(copyButton(f.equation));
>     more.appendChild(el('pre', f.equation, 'mono'));
>   });
>   head.appendChild(el('p', 'Stays the same when the part is moved or turned, and changes when the part does.', 'dim'));
> }
> function surfaceSection(side) {
>   if (!sliceData.surface) return;
>   section(side, 'Shaded surface');
>   if (!surface) { side.appendChild(el('p', 'None: ' + sliceData.surface.note + '.', 'warn')); return; }
>   side.appendChild(el('p', 'For display only: flat triangles traced from the field when this page was written. Every number on this page comes from the field.'));
>   const lo = [Infinity, Infinity, Infinity], hi = [-Infinity, -Infinity, -Infinity];
>   surface.point.forEach((v, i) => { lo[i % 3] = Math.min(lo[i % 3], v); hi[i % 3] = Math.max(hi[i % 3], v); });
>   table(side, null, [
>     ['Size as drawn', [0, 1, 2].map((c) => fmt(Math.round(100 * (hi[c] - lo[c])) / 100)).join(' × ') + ' mm'],
>     ['Faces seen', new Set(surface.patch).size], ['Triangles', (surface.index.length / 3).toLocaleString('en-US')],
>     ['Tolerance', fmt(surface.tolerance) + ' mm'], ['Points probed', surface.probed.toLocaleString('en-US')],
>     ['Farthest of them', fmt(surface.farthest) + ' mm from the true surface']]);
>   side.appendChild(el('p', 'Probed: the corners, the middles of the sides and the centre of every triangle. A wall or a gap thinner than ' +
>       fmt(surface.smallest_cell) + ' mm can be missing.', 'dim'));
>   if (surface.suspect) side.appendChild(el('p', plural(surface.suspect, 'triangle is', 'triangles are') + ' not known to be within the tolerance: striped red.', 'bad'));
>   if (surface.open) side.appendChild(el('p', 'The drawing has holes that the part does not have: there the field does not know inside from outside.', 'bad'));
>   if (surface.limited) side.appendChild(el('p', 'The shape needs more cells than are allowed: parts of it are drawn coarsely.', 'bad'));
> }
> function buildReport() {
>   // The name and the verdict stand above the legend, the report below it.
>   const head = $('head'), side = $('side'), f = report.file, s = report.summary;
>   head.appendChild(el('h1', f.name));
>   if (isShape) {
>     head.appendChild(el('p', 'A shape file: the part written directly as a field, without STEP. Units: mm', 'dim'));
>   } else {
>     head.appendChild(el('p', [f.format, f.application_protocol, plural(report.accounting.instances, 'instance', 'instances'),
>                               plural(f.lines, 'line', 'lines')].filter(Boolean).join(' · '), 'dim'));
>   }
>   if (f.originating_system || f.preprocessor) {
>     head.appendChild(el('p', 'File exported by ' + [f.originating_system, f.preprocessor].filter(Boolean).join(' / '), 'dim'));
>   }
>   const status = s.errors > 0 ? ['Read, with ' + plural(s.errors, 'error', 'errors') + ' and ' + plural(s.warnings, 'warning', 'warnings'), 'bad']
>                : s.warnings > 0 ? ['Read, with ' + plural(s.warnings, 'warning', 'warnings'), 'warn']
>                : ['Read without errors or warnings', 'good'];
>   head.appendChild(el('p', status[0], status[1]));
>   if (!f.complete) head.appendChild(el('p', 'The file is not complete: its end was not reached in good order.', 'bad'));
>   fingerprintSection(head);
>   surfaceSection(side);
>   if (isShape) {  // the rest is about STEP
>     fieldSection(side);
>     return;
>   }
>
>   section(side, 'Model');
>   table(side, null, [
>     ['Parts', s.parts], ['Solids', s.solids + ' (' + s.solids_closed + ' closed)'],
>     ['Faces', s.faces + ':  ' + kinds(s.faces_by_kind)], ['Edges', s.edges + ':  ' + kinds(s.edges_by_kind)],
>     ['Vertices', s.vertices], ['Placed parts', model.instances.length]]);
>   if (s.faces_not_exact > 0) {
>     side.appendChild(el('p', plural(s.faces_not_exact, 'face is', 'faces are') +
>         ' not evaluated exactly: the surface, an edge curve or the outline could not be used.', 'warn'));
>   }
>
>   section(side, 'Units');
>   table(side, ['Part', 'Length', 'Converted', 'Angle'], report.parts.map((p, i) => [
>     (i + 1) + (p.name ? ' "' + p.name + '"' : ''), p.units.length,
>     p.units.length_to_mm === 1 ? 'none (already mm)' : '× ' + fmt(p.units.length_to_mm) + ' to mm',
>     p.units.angle + (p.units.stated ? '' : ' (not stated: assumed)')]));
>
>   section(side, 'Bounding box (mm)');
>   if (s.box_mm) {
>     table(side, null, [['min', vec(s.box_mm.min)], ['max', vec(s.box_mm.max)],
>                        ['size', s.box_mm.size.map(fmt).join(' × ')]]).className = 'mono';
>   } else {
>     side.appendChild(el('p', 'None: there is nothing to measure.', 'warn'));
>   }
>   side.appendChild(el('p', 'Of vertices and edges. Exact along lines, circles and ellipses, within ' +
>       fmt(s.box.spline_tolerance_mm) + ' mm along B-spline edges.', 'dim'));
>   if (s.box.faces_beyond_edges > 0) {
>     side.appendChild(el('p', plural(s.box.faces_beyond_edges, 'face', 'faces') + ' on spheres, tori or surfaces that' +
>         ' are not exact can reach beyond their edges: the box may be too small.', 'warn'));
>   }
>   if (s.box.edges_not_measured > 0) {
>     side.appendChild(el('p', plural(s.box.edges_not_measured, 'edge', 'edges') + ' could not be measured: only their ends are in the box.', 'warn'));
>   }
>   if (!s.box.tight) side.appendChild(el('p', 'So much is placed that the total box may be too large.', 'warn'));
>   if (!s.box.complete) side.appendChild(el('p', 'The assembly has more nodes than were visited: the box is partial.', 'bad'));
>
>   section(side, 'Tolerance (mm)');
>   table(side, ['Part', 'Stated by the file', 'Measured'], report.parts.map((p, i) => [
>     i + 1, p.stated_tolerance_mm === null ? 'not stated' : fmt(p.stated_tolerance_mm), fmt(p.measured_tolerance_mm)]));
>   side.appendChild(el('p', 'Measured: the largest gap between pieces the file joins (a vertex and its edge curves, an edge' +
>       ' curve and its surfaces). ' + plural(s.edge_uses_not_measured_for_tolerance, 'use', 'uses') +
>       ' of an edge could not be measured.', 'dim'));
>
>   section(side, 'Drawing');
>   let total = 0, missing = [];
>   model.parts.forEach((part, pi) => part.edges.forEach((e, ei) => { ++total; if (!e.drawn) missing.push([pi, ei, e]); }));
>   side.appendChild(el('p', (total - missing.length) + ' of ' + plural(total, 'edge', 'edges') + ' drawn, as polylines within ' +
>       fmt(model.chord_tolerance_mm) + ' mm of their curves (for B-spline edges that is measured, not proven).'));
>   if (!model.instances_complete) side.appendChild(el('p', 'The assembly places more parts than this page holds: some are not drawn.', 'bad'));
>   if (missing.length > 0) {
>     const d = fold(side, plural(missing.length, 'edge', 'edges') + ' could not be drawn', true);
>     d.querySelector('summary').className = 'bad';
>     d.appendChild(el('p', 'Each is shown as a dashed red line between its two ends, and listed here.', 'dim'));
>     missing.slice(0, 500).forEach(([pi, ei, e]) => {
>       const line = el('div', 'part ' + (pi + 1) + ', edge ' + ei + ':  #' + e.id + ', curve ' + e.curve +
>                               (e.curve_id ? ' #' + e.curve_id + ' ' + e.curve_type : ''), 'link');
>       line.onclick = () => {
>         const ii = model.instances.findIndex((x) => x.part === pi);
>         if (ii >= 0) select({ name: 'chords', inst: ii, edge: ei });
>       };
>       d.appendChild(line);
>     });
>     if (missing.length > 500) d.appendChild(el('p', '... and ' + (missing.length - 500) + ' more.', 'dim'));
>   }
>
>   section(side, 'Not converted');
>   const left = report.census.filter((c) => c.treatment === 'deferred' || c.treatment === 'unsupported' ||
>                                            c.treatment === 'unknown' || c.reported > 0);
>   if (left.length === 0) {
>     side.appendChild(el('p', 'Every type in the file is read or ignored by design.', 'good'));
>   } else {
>     table(side, ['Entity type', 'Count', 'Treatment', 'Reported'],
>           left.map((c) => [c.type.split('+').join(' + '), c.count,
>                            c.treatment + (c.kind && c.treatment !== 'read' ? ': ' + c.kind : ''), c.reported]), [1, 3], [0]);
>     side.appendChild(el('p', '"deferred": B-spline geometry of a form that is not read. "unsupported": recognized,' +
>         ' not read. "unknown": a type this reader does not know.', 'dim'));
>   }
>
>   section(side, 'Diagnostics');
>   const dg = report.diagnostics;
>   side.appendChild(el('p', plural(s.errors, 'error', 'errors') + ', ' + plural(s.warnings, 'warning', 'warnings') +
>       ', ' + plural(s.infos, 'note', 'notes')));
>   if (dg.by_code.length > 0) table(side, ['Code', 'Count'], dg.by_code.map((c) => [c.code, c.count]), [1]);
>   const serious = dg.items.filter((i) => i.severity !== 'info');
>   const notes = dg.items.filter((i) => i.severity === 'info');
>   if (serious.length > 0) list(fold(side, 'Errors and warnings (' + serious.length + ' listed)', serious.length <= 12), serious);
>   if (notes.length > 0) list(fold(side, 'Notes (' + notes.length + ')', false), notes);
>
>   fieldSection(side);
>
>   section(side, 'Parts and solids');
>   report.parts.forEach((p, i) => {
>     const d = fold(side, 'Part ' + (i + 1) + (p.name ? ' "' + p.name + '"' : '') + ':  ' + plural(p.solids.length, 'solid', 'solids') +
>                    ', ' + p.faces + ' faces, ' + p.edges + ' edges', report.parts.length <= 3);
>     p.solids.forEach((so) => {
>       const genus = so.shells.length > 0 && so.shells[0].genus >= 0 ? ', genus ' + so.shells[0].genus : '';
>       d.appendChild(el('div', 'solid "' + so.name + '" #' + so.id + ':  ' + (so.closed ? 'closed' : 'NOT CLOSED') + genus +
>                               (so.shells.length > 1 ? ', ' + plural(so.shells.length - 1, 'void', 'voids') : ''), so.closed ? '' : 'bad'));
>       d.appendChild(el('div', 'faces: ' + kinds(so.faces_by_kind) + ';  edges: ' + kinds(so.edges_by_kind), 'dim'));
>       if (so.box_mm) d.appendChild(el('div', 'box  min ' + vec(so.box_mm.min) + '  max ' + vec(so.box_mm.max), 'mono dim'));
>     });
>   });
>
>   section(side, 'Entity census');
>   const a = report.accounting;
>   side.appendChild(el('p', a.instances + ' instances = ' + a.used + ' read + ' + a.ignored + ' ignored by design + ' + a.reported + ' reported'));
>   table(fold(side, 'All ' + report.census.length + ' entity types', false), ['Entity type', 'Count', 'Treatment'],
>         report.census.map((c) => [c.type.split('+').join(' + '), c.count, c.treatment]), [1], [0]);
> }
>
> function buildSurfaceLegend() {
>   const box = $('surface-legend');
>   box.textContent = '';
>   if (!surface) {
>     if (sliceData.surface) box.appendChild(el('div', 'No shaded surface: ' + sliceData.surface.note + '.', 'warn'));
>     return;
>   }
>   if (!surface.visible) return;
>   box.appendChild(el('div', 'Shaded surface: for display only'));
>   box.appendChild(el('div', 'Within ' + fmt(surface.tolerance) + ' mm of the true surface at ' +
>                             (surface.suspect ? 'the probed points, except where striped.' : 'all ' + surface.probed.toLocaleString('en-US') + ' points probed.'), 'dim'));
>   if (surface.suspect) swatch(box, [255, 64, 64], 'striped red: not known to be within it');
>   if (surface.open) box.appendChild(el('div', 'The drawing has holes that the part does not have: there the field does not know inside from outside.', 'warn'));
>   legendShown();
> }
> function buildLegend() {
>   const mode = document.querySelector('input[name=mode]:checked').value;
>   const box = $('edge-legend');
>   box.textContent = '';
>   buildSurfaceLegend();
>   if (isShape) return;  // it has no edges
>   const swatch = (rgb, text) => {
>     const d = el('div');
>     const s = el('span', null, 'sw');
>     s.style.background = 'rgb(' + rgb.join(',') + ')';
>     d.appendChild(s);
>     d.appendChild(el('span', text));
>     box.appendChild(d);
>   };
>   if (mode === 'face') {
>     box.appendChild(el('div', 'Each edge shows the colours of the two faces it joins, in turns. ' + faceCount + ' faces.', 'dim'));
>   } else if (mode === 'instance') {
>     model.instances.slice(0, 14).forEach((inst, i) => swatch(hue(i), inst.path || '(unnamed)'));
>     if (model.instances.length > 14) box.appendChild(el('div', '... and ' + (model.instances.length - 14) + ' more', 'dim'));
>   } else {
>     const counts = {};
>     model.parts.forEach((p) => p.edges.forEach((e) => { counts[e.curve] = (counts[e.curve] || 0) + 1; }));
>     Object.keys(CURVE_COLOUR).forEach((k) => { if (counts[k]) swatch(CURVE_COLOUR[k], k + ':  ' + counts[k]); });
>   }
>   if (layers.chords.count > 0) swatch(CURVE_COLOUR.unsupported, 'dashed: an edge that could not be drawn, as a line between its ends');
>   legendShown();
> }
> function recolour() {
>   const mode = document.querySelector('input[name=mode]:checked').value;
>   colourLayer(layers.edges, mode, false);
>   colourLayer(layers.chords, mode, true);
>   if (gl && program) { uploadColours(layers.edges); uploadColours(layers.chords); }
>   if (surfaceProgram) colourSurface(mode);
>   buildLegend();
>   draw();
> }
>
> // -------------------------------------------------------------------------------------- start
> buildReport();
> if (!gl) {
>   fail('This browser does not offer WebGL 2, which the drawing needs. The report on the left is complete.');
> } else {
>   program = link(VS, FS, ['view', 'half_size', 'width', 'px_per_mm', 'nearer', 'dash', 'force', 'cut'], uniforms);
>   setupLayer(layers.edges);
>   setupLayer(layers.chords);
>   sliceProgram = link(SLICE_VS, SLICE_FS, ['view', 'origin', 'su', 'sv', 'texel', 'tex'], sliceUniforms);
>   sliceVao = gl.createVertexArray();
>   if (surface) {
>     capProgram = link(CAP_VS, CAP_FS, ['view', 'origin', 'su', 'sv', 'pitch'], capUniforms);
>     surfaceProgram = link(SURFACE_VS, SURFACE_FS, ['view', 'turn', 'cut', 'suspect'], surfaceUniforms);
>     setupSurface();
>     if (creases) setupLayer(creases);
>   }
> }
> // Only the controls that do something on this page are shown.
> const control = (selector, shown) => document.querySelector(selector).closest('label').classList.toggle('hidden', !shown);
> control('input[name=mode][value=plain]', surface);
> control('#layer-surface', surface);
> control('input[name=mode][value=instance]', !isShape);
> control('input[name=mode][value=curve]', !isShape);
> control('#layer-edges', layers.edges.count || creases || !isShape);
> control('#layer-chords', layers.chords.count);
> $('sectionbar').classList.toggle('hidden', !surface);
> recolour();
> select(null);
> fit(true);
>
> // Every page opens the same way: on the middle slice across z, or across the first axis that has
> // slices, with the field shown and nothing cut open.
> function pickAxis(axis, index) {
>   const n = slicesOf(axis).length;
>   sliceView.axis = n ? axis : 'off';
>   sliceView.index = index === undefined ? Math.floor(n / 2) : index;
>   const input = document.querySelector('input[name=slice-axis][value="' + sliceView.axis + '"]');
>   if (input) input.checked = true;
>   sliceView.plane = slicesOf(sliceView.axis)[sliceView.index] || null;
>   faceViewer();  // a cross-section across a new axis opens towards the viewer
>   showSlice();
> }
> function setField(on) { sliceView.field = on; showSlice(); }
> function setSection(on) {
>   sliceView.section = on;
>   if (on) faceViewer();
>   showSlice();
> }
> document.querySelectorAll('input[name=slice-axis]').forEach((i) => i.addEventListener('change', () => pickAxis(i.value)));
> $('slice-at').addEventListener('input', (e) => { sliceView.index = Number(e.target.value); showSlice(); });
> $('slice-layer').addEventListener('change', (e) => { sliceView.layer = e.target.value; showSlice(); });
> $('field').addEventListener('click', () => setField(!sliceView.field));
> $('section').addEventListener('click', () => setSection(!sliceView.section));
> $('flip').addEventListener('click', () => { sliceView.side = -sliceView.side; showSlice(); });
> pickAxis(['z', 'x', 'y'].find((a) => slicesOf(a).length) || 'off');
>
> let drag = null;
> canvas.addEventListener('contextmenu', (e) => e.preventDefault());
> canvas.addEventListener('pointerdown', (e) => {
>   canvas.setPointerCapture(e.pointerId);
>   drag = { x: e.clientX, y: e.clientY, moved: 0, pan: e.button === 2 || e.button === 1 || e.shiftKey };
> });
> canvas.addEventListener('pointermove', (e) => {
>   if (!drag) {
>     const box = canvas.getBoundingClientRect();
>     showProbe(sliceAt(e.clientX - box.left, e.clientY - box.top));
>     return;
>   }
>   const dx = e.clientX - drag.x, dy = e.clientY - drag.y;
>   drag.x = e.clientX; drag.y = e.clientY; drag.moved += Math.abs(dx) + Math.abs(dy);
>   if (drag.pan) {
>     const r = cam.rot;
>     for (let c = 0; c < 3; ++c) cam.target[c] += (-dx * r[c] + dy * r[3 + c]) / cam.scale;
>   } else {
>     turn(dx * 0.008, dy * 0.008);
>   }
>   draw();
> });
> canvas.addEventListener('pointerup', (e) => {
>   if (drag && drag.moved < 4 && e.button === 0) {
>     const box = canvas.getBoundingClientRect();
>     const x = e.clientX - box.left, y = e.clientY - box.top;
>     select(nearest(x, y) || surfaceAt(x, y));
>   }
>   drag = null;
> });
> canvas.addEventListener('wheel', (e) => {
>   e.preventDefault();
>   const box = canvas.getBoundingClientRect();
>   const k = Math.exp(-e.deltaY * 0.0015);
>   // Zoom about the pointer: the model point under it stays under it.
>   const px = e.clientX - box.left - box.width / 2, py = -(e.clientY - box.top - box.height / 2 - cam.shift);
>   const r = cam.rot, shift = (1 / cam.scale) * (1 - 1 / k);
>   for (let c = 0; c < 3; ++c) cam.target[c] += (px * r[c] + py * r[3 + c]) * shift;
>   cam.scale *= k;
>   draw();
> }, { passive: false });
> document.querySelectorAll('input[name=mode]').forEach((i) => i.addEventListener('change', recolour));
> $('layer-surface').addEventListener('change', (e) => { surface.visible = e.target.checked; buildSurfaceLegend(); showSlice(); });
> $('layer-edges').addEventListener('change', (e) => { layers.edges.visible = e.target.checked; draw(); });
> $('layer-chords').addEventListener('change', (e) => { layers.chords.visible = e.target.checked; draw(); });
> $('fit').addEventListener('click', () => fit(true));
> window.addEventListener('resize', draw);
>
> // A link can open the page on one edge and one colouring:  page.html#colour=instance&pick=1.7
> // (pick = placed part, counted from 1, then the edge's index in its part). The slice, the field
> // and the cross-section the same way:  page.html#slice=y.2&field=off&section=on
> new URLSearchParams(location.hash.slice(1)).forEach((value, key) => {
>   if (key === 'colour') {
>     const input = document.querySelector('input[name=mode][value="' + value.replace(/[^a-z]/g, '') + '"]');
>     if (input) { input.checked = true; recolour(); }
>   } else if (key === 'pick') {
>     const [inst, edge] = value.split('.').map((v) => parseInt(v, 10));
>     const placed = model.instances[inst - 1];
>     if (placed && model.parts[placed.part].edges[edge]) {
>       const name = model.parts[placed.part].edges[edge].drawn ? 'edges' : 'chords';
>       select({ name, inst: inst - 1, edge });
>     }
>   } else if (key === 'slice') {  // slice=z.2: the third slice across z. slice=off: no field, nothing cut
>     const [axis, index] = value.split('.');
>     if (/^[xyz]$/.test(axis)) pickAxis(axis, index === undefined ? undefined : parseInt(index, 10) || 0);
>     else { sliceView.section = false; setField(false); }
>   } else if (key === 'field') {  // field=off, field=on
>     setField(value !== 'off');
>   } else if (key === 'section') {  // section=on, section=off, section=flip: on, the other half taken away
>     setSection(value !== 'off');
>     if (value === 'flip') { sliceView.side = -sliceView.side; showSlice(); }
>   } else if (key === 'layer') {
>     const option = Array.from($('slice-layer').options).find((o) => o.value === value);
>     if (option) { $('slice-layer').value = value; sliceView.layer = value; showSlice(); }
>   } else if (key === 'probe') {  // probe=10.20: the sample in column 10 of row 20 of the shown slice
>     const [i, j] = value.split('.').map((v) => parseInt(v, 10));
>     const s = sliceView.shown;
>     if (s && i >= 0 && j >= 0 && i < s.nx && j < s.ny) showProbe({ s, i, j });
>   } else if (key === 'click') {  // click=50.40: a click in the middle of the drawing, at 40% of its height
>     const [x, y] = value.split('.').map((v) => parseInt(v, 10) / 100);
>     select(nearest(x * canvas.clientWidth, y * canvas.clientHeight) || surfaceAt(x * canvas.clientWidth, y * canvas.clientHeight));
>   } else if (key === 'surface' && surface) {  // surface=off
>     $('layer-surface').checked = surface.visible = value !== 'off';
>     buildSurfaceLegend();
>     showSlice();
>   } else if (key === 'turn') {  // turn=60: the time of 60 drawings, turned a little each time
>     const one = new Uint8Array(4), n = Math.max(1, Math.min(1000, parseInt(value, 10) || 60)), from = performance.now();
>     for (let i = 0; i < n; ++i) {
>       turn(0.05, 0.01);
>       draw();
>       gl.readPixels(0, 0, 1, 1, gl.RGBA, gl.UNSIGNED_BYTE, one);  // waits until it is drawn
>     }
>     document.body.dataset.fgFrameMs = ((performance.now() - from) / n).toFixed(2);
>     const info = gl.getExtension('WEBGL_debug_renderer_info');
>     document.body.dataset.fgRenderer = info ? gl.getParameter(info.UNMASKED_RENDERER_WEBGL) : 'not told';
>   }
> });
>
> // For checks from outside: what the page holds once it stands.
> document.body.dataset.fgEdges = String(model.parts.reduce((n, p) => n + p.edges.length, 0));
> document.body.dataset.fgSegments = String(layers.edges.count);
> document.body.dataset.fgChords = String(layers.chords.count);
> document.body.dataset.fgInstances = String(model.instances.length);
> document.body.dataset.fgSlices = String(sliceData.list.length);
> document.body.dataset.fgTriangles = String(surface ? surface.index.length / 3 : 0);
> document.body.dataset.fgCreases = String(creases ? creases.count : 0);
> // Panels that cover each other, or that reach out of the drawing or of the window. The left
> // column is one piece that scrolls, so nothing in it can cover anything else in it. In a narrow
> // window it stands under the drawing and the page scrolls down to it.
> function overlaps() {
>   const shown = ['left', 'bar', 'pick', 'readout', 'fail'].map((id) => [id, $(id).getBoundingClientRect()]).filter(([, r]) => r.width > 0);
>   const out = [], stage = $('stage').getBoundingClientRect();
>   if (stage.right > innerWidth + 1 || stage.bottom > innerHeight + 1 || stage.left < -1 || stage.top < -1) out.push('drawing leaves the window');
>   shown.forEach(([a, r], i) => {
>     if (a === 'left') {
>       if (r.right > innerWidth + 1 || r.left < -1) out.push(a + ' leaves the window');
>     } else if (r.right > stage.right + 1 || r.bottom > stage.bottom + 1 || r.left < stage.left - 1 || r.top < stage.top - 1) {
>       out.push(a + ' leaves the drawing');
>     }
>     shown.slice(i + 1).forEach(([b, q]) => {
>       if (r.left < q.right - 1 && q.left < r.right - 1 && r.top < q.bottom - 1 && q.top < r.bottom - 1) out.push(a + ' over ' + b);
>     });
>   });
>   return out.join(', ') || 'none';
> }
> document.body.dataset.fgOverlaps = overlaps();
> document.body.dataset.fgWindow = innerWidth + 'x' + innerHeight;
> document.body.dataset.fgLoadMs = performance.now().toFixed(0);
> if (document.body.dataset.fgStatus !== 'error') document.body.dataset.fgStatus = 'ok';
> </script>
> </body>
> </html>
> ```
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `references` [EXTRACTED]
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `references` [EXTRACTED]
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - `references` [EXTRACTED]
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - `references` [EXTRACTED]
- [[Placeholders for the title, the report and the model that fg view fills in]] - `references` [EXTRACTED]
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - `references` [EXTRACTED]
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - `references` [EXTRACTED]
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - `references` [EXTRACTED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [EXTRACTED]
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - `references` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `references` [EXTRACTED]
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - `references` [EXTRACTED]
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - `references` [EXTRACTED]
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_187