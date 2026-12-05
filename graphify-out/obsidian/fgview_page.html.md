---
source_file: "apps/fg/view_page.html"
type: "document"
community: "View Page Builder"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# fg/view_page.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/view_page.html](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html) · 696 lines

Recent commits:

- 2026-12-05 · `165530e` · fg view: the file's header line reads "File exported by"
- 2026-12-03 · `903588c` · fg view: keep words whole in the report panel
- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

> [!abstract]- Full source (696 lines)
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
>   #side { width: 400px; min-width: 300px; overflow-y: auto; overflow-x: hidden;
>           overflow-wrap: break-word; background: var(--panel);
>           border-right: 1px solid var(--line); padding: 14px 16px 40px; }
>   #stage { position: relative; flex: 1; min-width: 0; }
>   canvas { position: absolute; inset: 0; width: 100%; height: 100%; display: block; cursor: grab; }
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
>   .item { padding: 4px 0; border-bottom: 1px solid var(--line); }
>   .link { color: var(--accent); cursor: pointer; text-decoration: underline; }
>   #bar { position: absolute; left: 12px; top: 12px; right: 12px; display: flex; flex-wrap: wrap;
>          gap: 14px; align-items: center; pointer-events: none; }
>   #bar > div { background: rgba(28, 32, 39, .92); border: 1px solid var(--line); border-radius: 6px;
>                padding: 6px 10px; pointer-events: auto; }
>   label { margin-right: 10px; white-space: nowrap; } input { vertical-align: -2px; }
>   button { background: #2a303a; color: var(--text); border: 1px solid var(--line);
>            border-radius: 4px; padding: 3px 10px; cursor: pointer; font: inherit; }
>   #pick { position: absolute; left: 12px; bottom: 12px; max-width: 520px;
>           background: rgba(28, 32, 39, .95); border: 1px solid var(--line); border-radius: 6px;
>           padding: 8px 12px; }
>   #legend { position: absolute; right: 12px; bottom: 12px; max-width: 300px; max-height: 45%;
>             overflow-y: auto; background: rgba(28, 32, 39, .92); border: 1px solid var(--line);
>             border-radius: 6px; padding: 8px 12px; }
>   .sw { display: inline-block; width: 10px; height: 10px; border-radius: 2px; margin-right: 6px; }
>   #fail { display: none; position: absolute; inset: 60px 12px auto 12px; background: #3a1d1d;
>           border: 1px solid var(--bad); border-radius: 6px; padding: 10px 14px; white-space: pre-wrap; }
> </style>
> </head>
> <body>
> <div id="app">
>   <aside id="side"></aside>
>   <main id="stage">
>     <canvas id="gl"></canvas>
>     <div id="bar">
>       <div>Colour by
>         <label><input type="radio" name="mode" value="face" checked> face</label>
>         <label><input type="radio" name="mode" value="instance"> instance</label>
>         <label><input type="radio" name="mode" value="curve"> curve kind</label>
>       </div>
>       <div id="layers">Layers
>         <label><input type="checkbox" id="layer-edges" checked> edges</label>
>         <label><input type="checkbox" id="layer-chords" checked> edges not drawn</label>
>       </div>
>       <div><button id="fit">Fit</button>
>         <span class="dim">drag: rotate &middot; right drag or shift+drag: move &middot; wheel: zoom &middot; click an edge</span>
>       </div>
>     </div>
>     <div id="fail"></div>
>     <div id="pick" class="dim">Nothing selected. Click an edge.</div>
>     <div id="legend"></div>
>   </main>
> </div>
> <script id="fg-report" type="application/json">/*FG_REPORT*/</script>
> <script id="fg-model" type="application/json">/*FG_MODEL*/</script>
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
> const cam = { target: [0, 0, 0], rot: [1, 0, 0, 0, 1, 0, 0, 0, 1], scale: 1, radius: 1 };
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
>   cam.scale = 0.45 * Math.min(canvas.clientWidth, canvas.clientHeight) / cam.radius;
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
>           h / 2 - cam.scale * (r[3] * x + r[4] * y + r[5] * z), r[6] * x + r[7] * y + r[8] * z];
> }
>
> // ------------------------------------------------------------------------------------ drawing
> const canvas = $('gl');
> const gl = canvas.getContext('webgl2', { antialias: true });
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
> out vec3 col_a;
> out vec3 col_b;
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
>   gl_Position = p;
>   col_a = colourA.rgb;
>   col_b = colourB.rgb;
>   run = mix(along.x, along.y, corner.x) * px_per_mm;
> }`;
> const FS = `#version 300 es
> precision highp float;
> in vec3 col_a;
> in vec3 col_b;
> in float run;
> uniform float dash;
> uniform vec4 force;
> out vec4 colour;
> void main() {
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
> let picked = null;  // { layer, inst, edge, vao, count }
> function draw() {
>   if (!gl || !program) return;
>   const dpr = window.devicePixelRatio || 1;
>   const w = Math.max(1, Math.round(canvas.clientWidth * dpr));
>   const h = Math.max(1, Math.round(canvas.clientHeight * dpr));
>   if (canvas.width !== w || canvas.height !== h) { canvas.width = w; canvas.height = h; }
>   gl.viewport(0, 0, w, h);
>   gl.clearColor(20 / 255, 23 / 255, 28 / 255, 1);
>   gl.clear(gl.COLOR_BUFFER_BIT);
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
>   m[15] = 1;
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
>   if (layers.chords.visible) pass(layers.chords, 1.6, 4, [0, 0, 0, 0]);
>   if (picked && picked.count) pass(picked, 4.5, 9, [1, 1, 1, 0.55]);
>   gl.bindVertexArray(null);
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
> function select(hit) {
>   const box = $('pick');
>   box.textContent = '';
>   if (picked && picked.vao) { gl.deleteVertexArray(picked.vao); }
>   picked = null;
>   if (!hit) {
>     box.className = 'dim';
>     box.textContent = 'Nothing selected. Click an edge.';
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
> function buildReport() {
>   const side = $('side'), f = report.file, s = report.summary;
>   side.appendChild(el('h1', f.name));
>   side.appendChild(el('p', [f.format, f.application_protocol, plural(report.accounting.instances, 'instance', 'instances'),
>                             plural(f.lines, 'line', 'lines')].filter(Boolean).join(' · '), 'dim'));
>   if (f.originating_system || f.preprocessor) {
>     side.appendChild(el('p', 'File exported by ' + [f.originating_system, f.preprocessor].filter(Boolean).join(' / '), 'dim'));
>   }
>   const status = s.errors > 0 ? ['Read, with ' + plural(s.errors, 'error', 'errors') + ' and ' + plural(s.warnings, 'warning', 'warnings'), 'bad']
>                : s.warnings > 0 ? ['Read, with ' + plural(s.warnings, 'warning', 'warnings'), 'warn']
>                : ['Read without errors or warnings', 'good'];
>   side.appendChild(el('p', status[0], status[1]));
>   if (!f.complete) side.appendChild(el('p', 'The file is not complete: its end was not reached in good order.', 'bad'));
>
>   section(side, 'Model');
>   table(side, null, [
>     ['Parts', s.parts], ['Solids', s.solids + ' (' + s.solids_closed + ' closed)'],
>     ['Faces', s.faces + ':  ' + kinds(s.faces_by_kind)], ['Edges', s.edges + ':  ' + kinds(s.edges_by_kind)],
>     ['Vertices', s.vertices], ['Placed parts', model.instances.length]]);
>   if (s.faces_not_exact > 0) {
>     side.appendChild(el('p', plural(s.faces_not_exact, 'face is', 'faces are') +
>         ' not evaluated exactly yet: a surface or an edge curve that is read later.', 'warn'));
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
>     side.appendChild(el('p', '"deferred": recognized, read in a later step (freeform geometry). "unsupported": recognized,' +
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
>   const list = (parent, items) => items.forEach((i) => {
>     const d = el('div', null, 'item');
>     d.appendChild(el('span', i.severity + '  ', i.severity === 'error' ? 'bad' : i.severity === 'warning' ? 'warn' : 'dim'));
>     d.appendChild(el('span', i.code + (i.id ? '  #' + i.id : '') + (i.line ? '  line ' + i.line : ''), 'mono'));
>     d.appendChild(el('div', i.message));
>     if (i.effect) d.appendChild(el('div', '→ ' + i.effect, 'dim'));
>     parent.appendChild(d);
>   });
>   if (serious.length > 0) list(fold(side, 'Errors and warnings (' + serious.length + ' listed)', serious.length <= 12), serious);
>   if (notes.length > 0) list(fold(side, 'Notes (' + notes.length + ')', false), notes);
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
> function buildLegend() {
>   const mode = document.querySelector('input[name=mode]:checked').value;
>   const box = $('legend');
>   box.textContent = '';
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
> }
> function recolour() {
>   const mode = document.querySelector('input[name=mode]:checked').value;
>   colourLayer(layers.edges, mode, false);
>   colourLayer(layers.chords, mode, true);
>   if (gl && program) { uploadColours(layers.edges); uploadColours(layers.chords); }
>   buildLegend();
>   draw();
> }
>
> // -------------------------------------------------------------------------------------- start
> buildReport();
> if (!gl) {
>   fail('This browser does not offer WebGL 2, which the drawing needs. The report on the left is complete.');
> } else {
>   program = gl.createProgram();
>   gl.attachShader(program, compile(gl.VERTEX_SHADER, VS));
>   gl.attachShader(program, compile(gl.FRAGMENT_SHADER, FS));
>   gl.linkProgram(program);
>   if (!gl.getProgramParameter(program, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(program));
>   ['view', 'half_size', 'width', 'px_per_mm', 'dash', 'force'].forEach((n) => { uniforms[n] = gl.getUniformLocation(program, n); });
>   setupLayer(layers.edges);
>   setupLayer(layers.chords);
> }
> recolour();
> fit(true);
>
> let drag = null;
> canvas.addEventListener('contextmenu', (e) => e.preventDefault());
> canvas.addEventListener('pointerdown', (e) => {
>   canvas.setPointerCapture(e.pointerId);
>   drag = { x: e.clientX, y: e.clientY, moved: 0, pan: e.button === 2 || e.button === 1 || e.shiftKey };
> });
> canvas.addEventListener('pointermove', (e) => {
>   if (!drag) return;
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
>     select(nearest(e.clientX - box.left, e.clientY - box.top));
>   }
>   drag = null;
> });
> canvas.addEventListener('wheel', (e) => {
>   e.preventDefault();
>   const box = canvas.getBoundingClientRect();
>   const k = Math.exp(-e.deltaY * 0.0015);
>   // Zoom about the pointer: the model point under it stays under it.
>   const px = e.clientX - box.left - box.width / 2, py = -(e.clientY - box.top - box.height / 2);
>   const r = cam.rot, shift = (1 / cam.scale) * (1 - 1 / k);
>   for (let c = 0; c < 3; ++c) cam.target[c] += (px * r[c] + py * r[3 + c]) * shift;
>   cam.scale *= k;
>   draw();
> }, { passive: false });
> document.querySelectorAll('input[name=mode]').forEach((i) => i.addEventListener('change', recolour));
> $('layer-edges').addEventListener('change', (e) => { layers.edges.visible = e.target.checked; draw(); });
> $('layer-chords').addEventListener('change', (e) => { layers.chords.visible = e.target.checked; draw(); });
> $('fit').addEventListener('click', () => fit(true));
> window.addEventListener('resize', draw);
>
> // A link can open the page on one edge and one colouring:  page.html#colour=instance&pick=1.7
> // (pick = placed part, counted from 1, then the edge's index in its part).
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
>   }
> });
>
> // For checks from outside: what the page holds once it stands.
> document.body.dataset.fgEdges = String(model.parts.reduce((n, p) => n + p.edges.length, 0));
> document.body.dataset.fgSegments = String(layers.edges.count);
> document.body.dataset.fgChords = String(layers.chords.count);
> document.body.dataset.fgInstances = String(model.instances.length);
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

#graphify/document #graphify/EXTRACTED #community/View_Page_Builder