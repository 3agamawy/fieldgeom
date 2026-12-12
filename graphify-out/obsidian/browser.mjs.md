---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# browser.mjs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/test/browser.mjs](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs) · 569 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `3f84a12b6` · Tabs keep their view, and finished solids survive a reload (viewer fixes, item 7)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `f310b7de0` · Say on the page what the GPU did, and why not
- 2026-12-09 · `0fa70dc34` · Count a file's times from its own load, once
- 2026-12-08 · `e046cb527` · web: a drawing goes on while another file is shown
- and 1 earlier

Opening comment:

```text
// The viewer as a person uses it: starts the service, opens the page in a real browser without a
// window, does everything the page offers and checks what it says. Pictures go to the output folder.
//
//   node test/browser.mjs <fg_service> <browser> <output folder> [step file, for a timing only]
```

> [!abstract]- Full source (569 lines)
> ```text
> // The viewer as a person uses it: starts the service, opens the page in a real browser without a
> // window, does everything the page offers and checks what it says. Pictures go to the output folder.
> //
> //   node test/browser.mjs <fg_service> <browser> <output folder> [step file, for a timing only]
> import assert from 'node:assert/strict';
> import { spawn } from 'node:child_process';
> import { mkdirSync, rmSync, writeFileSync } from 'node:fs';
> import { resolve } from 'node:path';
>
> const [service, browser, outArg, timeOnly] = process.argv.slice(2);
> const out = resolve(outArg);
> const web = resolve(import.meta.dirname, '../dist');
> const data = resolve(import.meta.dirname, '../../../tests/data');
> const pause = (ms) => new Promise((done) => setTimeout(done, ms));
> mkdirSync(out, { recursive: true });
>
> function started(program, args, pattern, stream) {
>   const child = spawn(program, args);
>   return new Promise((done, failed) => {
>     let text = '';
>     child[stream].on('data', (d) => {
>       text += d;
>       const m = pattern.exec(text);
>       if (m) done([child, m[1]]);
>     });
>     child.on('exit', (code) => failed(new Error(`${program} ended with ${code}: ${text}`)));
>   });
> }
> const [server, url] = await started(service, ['--web', web, '--no-open'], /(http:\S+)/, 'stdout');
> const profile = resolve(out, 'profile');
> const [edge, debug] = await started(browser, ['--headless=new', '--remote-debugging-port=0', '--no-first-run',
>   '--window-size=1400,900', '--user-data-dir=' + profile, 'about:blank'], /listening on (ws:\S+)/, 'stderr');
>
> const socket = new WebSocket(debug);
> await new Promise((done) => socket.addEventListener('open', done));
> let next = 1;
> const waiting = new Map();
> const complaints = [];
> socket.addEventListener('message', (e) => {
>   const m = JSON.parse(e.data);
>   if (m.id) {
>     const [done, failed] = waiting.get(m.id);
>     waiting.delete(m.id);
>     if (m.error) failed(new Error(m.error.message)); else done(m.result);
>   } else if (m.method === 'Runtime.exceptionThrown') {
>     complaints.push(m.params.exceptionDetails.exception?.description ?? m.params.exceptionDetails.text);
>   } else if (m.method === 'Runtime.consoleAPICalled' && ['error', 'warning'].includes(m.params.type)) {
>     complaints.push(m.params.args.map((a) => a.value ?? a.description).join(' '));
>   } else if (m.method === 'Log.entryAdded' && m.params.entry.level === 'error') {
>     complaints.push(m.params.entry.text + (m.params.entry.url ? ` (${new URL(m.params.entry.url).pathname})` : ''));
>   } else if (m.method === 'Network.requestWillBeSent' && m.params.request.method !== 'GET') {
>     // FG_TRACE=1: every request of the page that changes something, in the order it was sent.
>     console.log('  sent:', m.params.request.method, new URL(m.params.request.url).pathname);
>   }
> });
> let session;
> const send = (method, params = {}) => new Promise((done, failed) => {
>   waiting.set(next, [done, failed]);
>   socket.send(JSON.stringify({ id: next++, method, params, sessionId: session }));
> });
> const { targetInfos } = await send('Target.getTargets');
> session = (await send('Target.attachToTarget', { targetId: targetInfos.find((t) => t.type === 'page').targetId, flatten: true })).sessionId;
> for (const d of ['Page', 'Runtime', 'DOM', 'Log', ...(process.env.FG_TRACE ? ['Network'] : [])]) await send(d + '.enable');
> await send('Emulation.setDeviceMetricsOverride', { width: 1400, height: 900, deviceScaleFactor: 1, mobile: false });
>
> const run = async (code) => {
>   const r = await send('Runtime.evaluate', { expression: code, awaitPromise: true, returnByValue: true });
>   if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? code);
>   return r.result.value;
> };
> const until = async (code, what = code, seconds = 60) => {
>   for (let i = 0; i < seconds * 20; ++i) {
>     if (await run(`Boolean(${code})`)) return;
>     await pause(50);
>   }
>   await picture('stuck');
>   throw new Error('never happened: ' + what + '\n' + (await run('document.body.innerText')).slice(0, 1500));
> };
> const has = (text, where = 'body') => `document.querySelector('${where}')?.innerText.includes(${JSON.stringify(text)})`;
> const picture = async (name) => {
>   await pause(150);
>   writeFileSync(resolve(out, name + '.png'), Buffer.from((await send('Page.captureScreenshot')).data, 'base64'));
> };
> const open = async (file) => {
>   const { root } = await send('DOM.getDocument');
>   const { nodeId } = await send('DOM.querySelector', { nodeId: root.nodeId, selector: '#file' });
>   await send('DOM.setFileInputFiles', { nodeId, files: [file] });
> };
> const press = (text, where = 'body') => run(`(() => {
>   const b = [...document.querySelectorAll('${where} button, ${where} summary, ${where} label')].find((x) => x.innerText.trim() === ${JSON.stringify(text)});
>   if (!b) throw new Error('no button ' + ${JSON.stringify(text)});
>   b.click();
> })()`);
> const choose = (label, value) => run(`(() => {
>   const s = document.querySelector('[aria-label="${label}"]');
>   Object.getOwnPropertyDescriptor(Object.getPrototypeOf(s), 'value').set.call(s, ${JSON.stringify(value)});
>   s.dispatchEvent(new Event(s.tagName === 'SELECT' ? 'change' : 'input', { bubbles: true }));
> })()`);
> const mouse = (type, x, y) => send('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons: type === 'mouseReleased' ? 0 : 1, clickCount: 1 });
> // A spot of the picture, from 0 to 1 both ways.
> const spot = (fx, fy) => run(`(() => { const r = document.querySelector('canvas').getBoundingClientRect(); return [r.left + ${fx} * r.width, r.top + ${fy} * r.height]; })()`);
> const click = async (fx, fy) => {
>   const [x, y] = await spot(fx, fy);
>   await mouse('mousePressed', x, y);
>   await mouse('mouseReleased', x, y);
> };
> const readout = () => run(`document.querySelector('#readout')?.innerText ?? ''`);
> const times = () => run(`document.querySelector('#times').innerText`);
> // Waits until the cut is there in its fine form.
> const cutDone = async () => { await pause(120); await until(`!${has('computing the cut')}`, 'the cut'); };
> // What the graphics card did, as the page says it: both shares, which add up to 100%.
> const gpuShares = async (where) => {
>   const line = await run(`document.querySelector('${where}')?.innerText ?? ''`);
>   const m = /GPU: ([0-9.]+)% of the points, processor: ([0-9.]+)%/.exec(line);
>   assert.ok(m, `${where} gives the shares of the graphics card and the processor: "${line}"`);
>   assert.ok(Math.abs(Number(m[1]) + Number(m[2]) - 100) < 1e-9, `the shares add up to 100%: ${line}`);
>   return line;
> };
>
> // The steps below were written for the triangles, so their links ask for them. A link that names
> // no way gives the points (docs/DECISIONS.md, U54): that has a step of its own further down.
> const triangles = (link) => `${link}#surface=triangles`;
>
> try {
>   await send('Page.navigate', { url: triangles(url) });
>   if (timeOnly) {
>     // Says nothing about the part: the file can be a private one.
>     await until(has('Drop a STEP file here'));
>     await open(resolve(timeOnly));
>     let solid = false;
>     for (let i = 0; i < 600 && !solid; ++i) {
>       await pause(200);
>       solid = await run(has('solid after'));
>     }
>     console.log(/Outline after [0-9.]+ s(, first picture after [0-9.]+ s)?(, solid after [0-9.]+ s)?/.exec(await run('document.body.innerText'))?.[0] ?? 'no outline',
>                 solid ? '' : '(no solid within 120 s)');
>   } else {
>     await until(has('Drop a STEP file here'));
>     assert.equal(await run('location.search'), '', 'the key does not stay in the address');
>     await picture('1_start');
>
>     // A drawing goes on while another file is shown.
>     const drawing = () => run(`fetch('/api/v1/state').then((r) => r.json()).then((s) => s.jobs.filter((j) => j.kind === 'surface').map((j) => j.id))`);
>     await open(resolve(data, 'step/assembly_nauo.stp'));
>     await until(has('Drawing the solid'), 'a drawing that takes a while');
>     // The page says so before the service has the job: wait for it there.
>     let [slow] = await drawing();
>     for (let i = 0; i < 100 && slow === undefined; ++i) {
>       await pause(50);
>       [slow] = await drawing();
>     }
>     assert.ok(slow !== undefined, 'the service draws the first file');
>     await open(resolve(data, 'step/bracket.stp'));
>     await until(has('solid after'), 'the solid');
>     console.log('bracket:', await times());
>     assert.ok((await drawing()).includes(slow), 'the first drawing goes on');
>     await press('assembly_nauo.stp', 'nav');
>     await until(`${has('solid after')} || ${has('Drawing the solid')}`, 'the first file again');
>     const now = await drawing();
>     assert.ok(now.length === 0 || now.includes(slow), 'and does not start over');
>     await until(has('solid after'), 'the first solid');
>     await run(`document.querySelector('[aria-label="Close assembly_nauo.stp"]').click()`);
>     await until(has('bracket.stp', 'h1'), 'the bracket again');
>     await until(has('solid after'), 'its solid, kept');
>     assert.ok(await run(has('Nothing was left out.', '#not-read')));
>     console.log('bracket, solid:', await gpuShares('#gpu-solid'));
>     await picture('2_solid');
>
>     await click(0.45, 0.65);
>     await until(has('On the surface', '#readout'));
>     assert.match(await readout(), /certified/);
>     await picture('3_click');
>
>     await press('z', 'fieldset:nth-child(4)');
>     await cutDone();
>     console.log('bracket, cut:', await gpuShares('#gpu-cut'));
>     await picture('4_cut_distance');
>     await choose('What the cut shows', 'bound');
>     await cutDone();
>     await picture('5_cut_bound');
>     await choose('What the cut shows', 'face');
>     await choose('Where the cut is', '0.3');
>     await press('outside too');
>     await cutDone();
>     await picture('6_cut_faces_outside');
>
>     // A tab keeps its view and its cut while another file is shown (plans/VIEWER_FIXES.md, item 7).
>     await press('x', 'fieldset:nth-child(3)');
>     const viewOf = async () => JSON.parse(await run(`JSON.stringify({
>       camera: JSON.parse(document.querySelector('canvas').dataset.camera ?? 'null'),
>       cut: [...document.querySelectorAll('fieldset:nth-child(4) button[aria-pressed="true"]')].map((b) => b.innerText),
>       at: document.querySelector('[aria-label="Where the cut is"]').value,
>       shows: document.querySelector('[aria-label="What the cut shows"]').value,
>       outside: document.querySelector('fieldset:nth-child(4) input[type=checkbox]').checked,
>       colours: [...document.querySelectorAll('fieldset:nth-child(1) input')].map((i) => i.checked) })`));
>     await pause(300);
>     const left = await viewOf();
>     assert.ok(left.camera, 'the picture says where its camera is');
>     await open(resolve(data, 'step/box.stp'));
>     await until(`${has('box.stp', 'aside h1')} && ${has('solid after')}`, 'the box');
>     await press('bracket.stp', 'nav');
>     await until(`${has('bracket.stp', 'aside h1')} && ${has('solid after')}`, 'the bracket again');
>     await cutDone();
>     await pause(300);
>     const back = await viewOf();
>     // The camera to the last digits that a turn of the controls can leave.
>     const near = (a, b) => a.every((x, i) => Math.abs(x - b[i]) <= 1e-9 * (1 + Math.abs(x)));
>     for (const k of ['position', 'target', 'up']) assert.ok(near(back.camera[k], left.camera[k]), `the camera's ${k}: ${back.camera[k]} and ${left.camera[k]}`);
>     assert.ok(near([back.camera.zoom], [left.camera.zoom]), 'the zoom');
>     assert.deepEqual({ ...back, camera: 0 }, { ...left, camera: 0 }, 'the cut and the colours as they were left');
>     await picture('6_kept');
>     await press('off', 'fieldset:nth-child(4)');
>
>     // Number by number: the box is 40 by 30.5 by 12.7 mm.
>     await press('box.stp', 'nav');
>     await until(`${has('box.stp', 'aside h1')} && ${has('solid after')}`, 'the box');
>     await until(has('40 × 30.5 × 12.7', 'aside'));
>     await press('z', 'fieldset:nth-child(3)');
>     await click(0.5, 0.5);
>     await until(has('On the surface', '#readout'));
>     assert.match(await readout(), /,\s+12\.7\s/);
>     // The numbers of the picked face (plans/VIEWER_FIXES.md, item 10).
>     // They start folded, with the first line as the gist, and open at a click. Open, they stay
>     // open for the clicks that follow.
>     await until(`document.querySelector('#fold-numbers') && !document.querySelector('#fold-numbers').open && ${has('Plane through', '#fold-numbers > summary')}`,
>       'the numbers of the face, folded');
>     await picture('6_face_folded');
>     await run(`document.querySelector('#fold-numbers > summary').click()`);
>     await until(`document.querySelector('#fold-numbers').open && ${has('Plane through', '#face-numbers')}`, 'the numbers of the top');
>     assert.deepEqual(await run(`[...document.querySelectorAll('#readout > details')].map((d) => d.id)`),
>       ['fold-place', 'fold-face', 'fold-numbers']);
>     assert.ok(await run(`!!document.querySelector('#fold-face #record')`), 'the record is with the face');
>     assert.match(await readout(), /12\.7, facing 0,\s+0,\s+1/);
>     await run(`document.querySelector('[aria-label="A place to ask about"]').focus()`);
>     await send('Input.insertText', { text: '20 15 3' });
>     await press('Probe');
>     await until(has('-3 mm', '#readout'), 'the probe');
>     assert.match(await readout(), /From the spot before/);
>     // The readout is in groups that fold. The step from the spot before is in the first, with the
>     // place and the distance, and a group that was folded stays folded for the next question.
>     // A place that was typed in has no face under it, so the third group is not there.
>     assert.deepEqual(await run(`[...document.querySelectorAll('#readout > details')].map((d) => d.id)`),
>       ['fold-place', 'fold-face']);
>     assert.ok(await run(`!!document.querySelector('#fold-place #from-before')`), 'the step is with the place');
>     await run(`document.querySelector('#fold-place > summary').click()`);
>     await until(`!document.querySelector('#fold-place').open && ${has('-3 mm', '#fold-place > summary')}`, 'the first group folded, with its gist');
>     await picture('7_probe_folded');
>     await press('Probe');
>     await pause(400);
>     assert.ok(await run(`!document.querySelector('#fold-place').open`), 'it stays folded');
>     await run(`document.querySelector('#fold-place > summary').click()`);
>     await until(`document.querySelector('#fold-place').open`, 'the first group open again');
>     await picture('7_probe');
>
>     // A cylinder of radius 7.5 mm, seen along x: the face in the middle says its radius.
>     await open(resolve(data, 'step/cylinder_seam.stp'));
>     await until(`${has('cylinder_seam.stp', 'aside h1')} && ${has('solid after')}`, 'the cylinder');
>     await press('x', 'fieldset:nth-child(3)');
>     await click(0.5, 0.5);
>     await until(has('radius 7.5 mm, diameter 15 mm', '#face-numbers'), 'the radius of the cylinder');
>     console.log('cylinder face:', (await run(`document.querySelector('#face-numbers').innerText`)).replace(/\n/g, ' | '));
>     await picture('7_face');
>     await run(`document.querySelector('[aria-label="Close cylinder_seam.stp"]').click()`);
>     await until(`!${has('cylinder_seam.stp', 'nav')}`, 'the cylinder closed');
>
>     // An STL that is 0.1 mm too high on one half.
>     const z = 12.7;
>     const quads = [[[0, 0, 0], [0, 30.5, 0], [40, 30.5, 0], [40, 0, 0]], [[0, 0, z], [20, 0, z], [20, 30.5, z], [0, 30.5, z]],
>       [[20, 0, z + 0.1], [40, 0, z + 0.1], [40, 30.5, z + 0.1], [20, 30.5, z + 0.1]]];
>     const stl = quads.flatMap(([a, b, c, d]) => [[a, b, c], [a, c, d]]).map((t) =>
>       `facet normal 0 0 0\nouter loop\n${t.map((p) => 'vertex ' + p.join(' ')).join('\n')}\nendloop\nendfacet`).join('\n');
>     writeFileSync(resolve(out, 'step.stl'), `solid s\n${stl}\nendsolid s\n`);
>     await open(resolve(out, 'step.stl'));
>     await until(has('Largest difference', '#map'));
>     assert.ok(await run(has('0.1 mm', '#map')));
>     await press('corner', 'fieldset:nth-child(3)');
>     await click(0.62, 0.42);
>     await until(has('On the STL', '#readout'));
>     await picture('8_map');
>     await press('Close the map');
>
>     // What could not be read is said.
>     await open(resolve(data, 'step/box_missing_face.stp'));
>     await until(has('box_missing_face.stp', 'aside h1'));
>     assert.ok(await run(`document.querySelectorAll('#not-read .issue').length > 0`));
>     await pause(1500);
>     await picture('9_not_read');
>     // Closed again: this test may have little memory (tools/gentle.ps1).
>     await run(`document.querySelector('[aria-label="Close box_missing_face.stp"]').click()`);
>     await until(`!${has('box_missing_face.stp', 'nav')}`, 'the box without a face closed');
>
>     // A file with a corner off its edges (plans/VIEWER_FIXES.md, item 5, E4). The list of its
>     // loosest seams is built and not shown (SHOWN in src/doc.ts): the service still sends it.
>     await open(resolve(data, 'step/box_displaced_vertex.stp'));
>     await until(`${has('box_displaced_vertex.stp', 'aside h1')} && ${has('Outline after')}`, 'the loose box');
>     assert.equal(await run(`document.querySelector('#seams')`), null, 'the seams are not shown');
>     await picture('9_seams');
>     // Its drawing is a long one (the corner is far off the tolerance of the drawing), and it fills
>     // more memory than this test may have: a first picture comes early, then the tab is closed and
>     // the drawing stops (plans/VIEWER_FIXES.md, item 8).
>     await until(has('first picture after'), 'a picture of the loose box');
>     console.log('loose box:', await times());
>     await run(`document.querySelector('[aria-label="Close box_displaced_vertex.stp"]').click()`);
>     await until(`!${has('box_displaced_vertex.stp', 'nav')}`, 'the loose box closed');
>
>     // An assembly and its tree.
>     await open(resolve(data, 'step/assembly_nauo.stp'));
>     await until(`${has('assembly_nauo.stp', 'aside h1')} && ${has('solid after')}`, 'the assembly');
>     await run(`[...document.querySelectorAll('#tree button.row')].at(0).click()`);
>     await picture('10_assembly');
>
>     // Its parts and faces go off and on, in the picture only.
>     const drawn = async () => { await pause(200); return JSON.parse(await run(`document.querySelector('canvas').dataset.drawn`)); };
>     const tick = (n) => run(`document.querySelectorAll('#tree .tick[data-what="place"]')[${n}].click()`);
>     const ticks = () => run(`[...document.querySelectorAll('#tree .tick[data-what="place"]')].map((b) => b.getAttribute('aria-checked'))`);
>     const everything = await drawn();
>     const count0 = (await ticks()).length;
>     assert.ok(count0 > 1 && everything.triangles > 0 && everything.edges > 0, 'an assembly of some parts');
>     await tick(0);
>     const without = await drawn();
>     assert.ok(without.triangles < everything.triangles && without.edges < everything.edges, 'a part that is off is not drawn');
>     assert.ok(await run(has('1 part is hidden', '#hidden')), 'and the page says so');
>     await picture('10_part_off');
>     for (let i = 1; i < count0; ++i) await tick(i);
>     assert.deepEqual(await drawn(), { triangles: 0, edges: 0, points: 0 }, 'all parts off');
>     await click(0.5, 0.5);
>     await pause(500);
>     assert.equal(await readout(), '', 'a click finds nothing where nothing is shown');
>     await press('Show all', '#hidden');
>     assert.deepEqual(await drawn(), everything, 'all of it back');
>     await run(`document.querySelectorAll('#tree .tick[data-what="place"]')[0].closest('details').open = true`);
>     await until(`document.querySelector('#tree .tick[data-what="face"]') !== null`, 'the faces of a part');
>     // The second face: the first lies against another part, where there is no surface to draw.
>     await run(`document.querySelectorAll('#tree .tick[data-what="face"]')[1].click()`);
>     const faceless = await drawn();
>     assert.ok(faceless.triangles < everything.triangles && faceless.triangles > without.triangles, 'a face that is off is not drawn');
>     assert.equal((await ticks())[0], 'mixed', 'its part says that some of it is off');
>     await press('Show all', '#hidden');
>     // A part that is pointed at is hidden, and a click then finds what stood behind it or nothing.
>     await click(0.5, 0.5);
>     await until(`${has('On the surface', '#readout')}`, 'a part under the pointer');
>     const before = await run(`[...document.querySelectorAll('#readout tr')].find((r) => r.innerText.startsWith('Part'))?.innerText`);
>     await press('Hide this part');
>     assert.ok((await drawn()).triangles < everything.triangles, 'the part that was pointed at is off');
>     await click(0.5, 0.5);
>     await pause(800);
>     const after = await run(`[...document.querySelectorAll('#readout tr')].find((r) => r.innerText.startsWith('Part'))?.innerText ?? ''`);
>     assert.notEqual(after, before, 'and is not found by a click');
>     await press('Show all', '#hidden');
>     assert.deepEqual(await drawn(), everything, 'all of it back again');
>
>     // A design: no STEP, no outline, the field from the start.
>     await open(resolve(data, 'shape/milled_part.shape.json'));
>     await until(`${has('milled_part', 'aside h1')} && ${has('solid after')}`, 'the design');
>     console.log('design:', await times());
>     await click(0.5, 0.5);
>     await until(has('Made by', '#readout'));
>     await picture('11_design');
>
>     // Phase 1.5 on the page (docs/specs/PHASE_1_5.md, marks 134, 137 and 138 to 141). A size of the
>     // design is changed in place: the same model in the same tab, and no reload.
>     const change = (name) => run(`fetch('/api/v1/state').then((r) => r.json()).then((s) => s.models.find((m) => m.name === ${JSON.stringify(name)})?.change)`);
>     await until(`document.querySelector('#sizes [aria-label="bore"]') !== null`, 'the sizes of the design');
>     assert.equal(await change('milled_part.shape.json'), 0);
>     const tabsBefore = await run(`document.querySelectorAll('.tab').length`);
>     await choose('bore', '23.5');
>     await run(`document.querySelector('#sizes [aria-label="bore"]').closest('form').querySelector('button').click()`);
>     await until(`document.querySelector('#spot-stale') !== null`, 'the answer under the click marked after a change');
>     assert.equal(await change('milled_part.shape.json'), 1);
>     assert.equal(await run(`document.querySelectorAll('.tab').length`), tabsBefore, 'the same model in the same tab');
>     await until(has('Step 1 of 1', '#history'), 'the change in the history');
>     await until(has('solid after'), 'the solid drawn again');
>     await picture('12_changed');
>     // The left side from the top: the parts and faces, the checks for making it, the fingerprint,
>     // and last the edits, which fold away. The check of the fingerprint is not shown.
>     assert.deepEqual(await run(`[...document.querySelectorAll('aside > section')].map((s) => s.id).filter((id) => id)`),
>                      ['tree', 'checks', 'prints', 'document']);
>     assert.ok(!(await run(has('Fingerprint check', 'aside'))), 'the check of the fingerprint is not shown');
>     await run(`document.querySelector('#document-fold').click()`);
>     await until(`!document.querySelector('#document-fold').parentElement.open`, 'the edits folded away');
>     await picture('12_edits_folded');
>     await run(`document.querySelector('#document-fold').click()`);
>     await until(`document.querySelector('#document-fold').parentElement.open && ${has('Step 1 of 1', '#history')}`, 'the edits unfolded');
>     // The three ways to a picture, chosen on the page.
>     await press('direct', '#surface-path');
>     await until(`document.querySelector('#direct-line') !== null`, 'the direct picture');
>     console.log('design,', await run(`document.querySelector('#direct-line').innerText`));
>     await picture('13_direct');
>     // The direct picture is made of the part as it is cut (mark 145).
>     await press('x', 'fieldset:nth-child(4)');
>     await until(has('on the cut', '#direct-line'), 'the direct picture with the cut');
>     console.log('design, cut,', await run(`document.querySelector('#direct-line').innerText`));
>     await cutDone();
>     await picture('13_direct_cut');
>     await press('off', 'fieldset:nth-child(4)');
>     await until(`!${has('on the cut', '#direct-line')}`, 'the direct picture without the cut');
>     await press('points', '#surface-path');
>     await until(`document.querySelector('#points-line') !== null`, 'the points');
>     assert.ok((await drawn()).points > 0, 'points are drawn');
>     console.log('design,', await run(`document.querySelector('#points-line').innerText`));
>     await picture('14_points');
>     await press('triangles', '#surface-path');
>     await until(`document.querySelector('#points-line') === null`, 'the triangles again');
>     // Undo gives the size back, and what was asked before stays marked (U50).
>     await press('Undo', '#history');
>     await until(`document.querySelector('#sizes [aria-label="bore"]').value === '20'`, 'the size after an undo');
>     assert.equal(await change('milled_part.shape.json'), 2);
>     assert.ok(await run(`document.querySelector('#spot-stale') !== null`), 'still marked after an undo');
>     assert.deepEqual(complaints, []);
>
>     // An imported part: its round features, a check, and an edit that makes the check stale.
>     await open(resolve(data, 'step/plate_features.stp'));
>     await until(`${has('plate_features.stp', 'aside h1')} && ${has('solid after')}`, 'the plate with features');
>     await until(has('8 recognized, 0 ambiguous, 3 unsupported', '#round-counts'), 'the round features of the plate');
>     await choose('Thickness', '4.5');
>     await press('Check', '#checks');
>     await until(`document.querySelector('#check-answer') !== null`, 'the answer of the wall check', 240);
>     assert.equal(await run(`document.querySelector('#check-stale') !== null`), false, 'a new answer is not marked');
>     console.log('walls under 4.5 mm:', (await run(`document.querySelector('#check-answer').innerText`)).split('\n')[0]);
>     await run(`(() => {
>       const li = [...document.querySelectorAll('#round li[data-kind="hole"]')].find((x) => x.querySelector('form'));
>       const input = li.querySelector('[aria-label="New diameter"]');
>       Object.getOwnPropertyDescriptor(Object.getPrototypeOf(input), 'value').set.call(input, '9');
>       input.dispatchEvent(new Event('input', { bubbles: true }));
>       li.querySelector('form button').click();
>     })()`);
>     await until(`document.querySelector('#check-stale') !== null`, 'the check marked after an edit');
>     await until(`document.querySelector('#round li[data-now="changed"]') !== null`, 'the feature says that it changed');
>     assert.equal(await change('plate_features.stp'), 1);
>     await until(has('solid after'), 'the edited solid');
>     await picture('15_edited');
>     await press('Check', '#checks');
>     await until(`document.querySelector('#check-answer') !== null && document.querySelector('#check-stale') === null`, 'the check run again', 240);
>     await press('Undo', '#history');
>     await until(`document.querySelector('#check-stale') !== null`, 'marked again after an undo');
>     assert.deepEqual(complaints, []);
>     await run(`document.querySelector('[aria-label="Close plate_features.stp"]').click()`);
>
>     // The times of a file count from the start of its own load, and a tab that comes back keeps them.
>     const count = () => run(`fetch('/api/v1/state').then((r) => r.json()).then((s) => s.models.length)`);
>     const outlineAfter = async () => Number(/Outline after ([0-9.]+) s/.exec(await times())?.[1]);
>     // Each solid is finished before its tab is left or closed: a file closed while it is drawn
>     // drops a job that went with it, which the browser lists as a failed request.
>     await open(resolve(data, 'step/cylinder_seam.stp'));
>     await until(`${has('cylinder_seam.stp', 'aside h1')} && ${has('Outline after')}`, 'the first of two');
>     const first = await outlineAfter();
>     await pause(5000);
>     await until(has('solid after'), 'the first solid of two');
>     await open(resolve(data, 'step/torus.stp'));
>     await until(`${has('torus.stp', 'aside h1')} && ${has('Outline after')}`, 'the second of two');
>     const second = await outlineAfter();
>     console.log('outline after', first, 's, and', second, 's for a file opened 5 s later');
>     assert.ok(second < 5, `the second file counts from its own start: ${second} s`);
>     await until(has('solid after'), 'the second solid of two');
>     await press('cylinder_seam.stp', 'nav');
>     await until(`${has('cylinder_seam.stp', 'aside h1')} && ${has('solid after')}`, 'the first again');
>     assert.equal(await outlineAfter(), first, 'a tab that comes back keeps its times');
>     for (const name of ['cylinder_seam.stp', 'torus.stp']) {
>       await run(`document.querySelector('[aria-label="Close ${name}"]').click()`);
>     }
>     // Open: the bracket, the box, the assembly and the design.
>     for (let i = 0; i < 40 && (await count()) !== 4; ++i) await pause(50);
>
>     // Closed means gone, and a reload finds what is still open.
>     assert.equal(await count(), 4);
>     await run(`document.querySelector('[aria-label="Close milled_part.shape.json"]').click()`);
>     for (let i = 0; i < 40 && (await count()) !== 3; ++i) await pause(50);
>     assert.equal(await count(), 3);
>     // A finished solid stays with the service while its file is open: after a reload it is shown,
>     // not drawn again (item 7).
>     const solids = await drawing();
>     assert.ok(solids.length > 0, 'the service keeps the finished solids of open files');
>     await send('Page.reload');
>     await until(`document.querySelectorAll('.tab').length === 3`);
>     await until(`document.querySelector('#gpu-solid') !== null`, 'the solid after a reload');
>     assert.deepEqual((await drawing()).filter((id) => !solids.includes(id)), [], 'nothing is drawn again');
>     // A link can name the way to a picture: what follows "#" outlives the redirect of the start link.
>     for (const [name, line] of [['direct', '#direct-line'], ['points', '#points-line']]) {
>       await send('Page.navigate', { url: `${url}#surface=${name}` });
>       await until(`document.querySelector('${line}') !== null`, `the ${name} of the link`);
>       assert.equal(await run('location.search + location.hash'), `#surface=${name}`, 'the key goes and the choice stays');
>       assert.equal(await run(`document.querySelector('#surface-path [aria-pressed="true"]').innerText`), name);
>     }
>     // A link that names no way starts with the points (U54).
>     await send('Page.navigate', { url });
>     await until(`document.querySelector('#points-line') !== null`, 'the points of a plain link');
>     assert.equal(await run('location.search + location.hash'), '', 'the key goes');
>     assert.equal(await run(`document.querySelector('#surface-path [aria-pressed="true"]').innerText`), 'points');
>     assert.deepEqual(complaints, []);
>
>     // Started without the graphics card, the page says that the processor did it all, and why.
>     const [plain, plainUrl] = await started(service, ['--web', web, '--no-open', '--no-gpu'], /(http:\S+)/, 'stdout');
>     try {
>       await send('Page.navigate', { url: triangles(plainUrl) });
>       await until(has('Drop a STEP file here'));
>       await open(resolve(data, 'step/bracket.stp'));
>       await until(`${has('bracket.stp', 'aside h1')} && ${has('solid after')}`, 'the solid without the card');
>       const solidLine = await run(`document.querySelector('#gpu-solid')?.innerText ?? ''`);
>       assert.match(solidLine, /Processor only: \S/, 'the solid without the card');
>       await press('z', 'fieldset:nth-child(4)');
>       await cutDone();
>       const cutLine = await run(`document.querySelector('#gpu-cut')?.innerText ?? ''`);
>       assert.match(cutLine, /Processor only: \S/, 'a cut without the card');
>       console.log('without the card:', solidLine, '|', cutLine);
>       assert.deepEqual(complaints, []);
>     } finally {
>       plain.removeAllListeners('exit');
>       plain.kill();
>     }
>
>     // With a limit for the bricks, a large file and then a small one: both on the card, the header
>     // says how much they take, and closing one gives its memory back (plans/P6.md, item 1).
>     const memoryText = () => run(`document.querySelector('#memory')?.innerText ?? ''`);
>     const usedMb = async () => Number(/memory: ([0-9.]+) MB used of/.exec(await memoryText())?.[1]);
>     const [tight, tightUrl] = await started(service, ['--web', web, '--no-open', '--gpu-memory', '11'], /(http:\S+)/, 'stdout');
>     try {
>       await send('Page.navigate', { url: triangles(tightUrl) });
>       await until(has('Drop a STEP file here'));
>       await until(`/memory: 0\\.0 MB used of 11 MB allowed/.test(document.querySelector('#memory')?.innerText ?? '')`, 'the memory line');
>       await open(resolve(data, 'step/bracket.stp'));
>       await until(`${has('bracket.stp', 'aside h1')} && ${has('solid after')}`, 'the large solid under a limit');
>       console.log('large under 11 MB:', await gpuShares('#gpu-solid'));
>       await until(`!/memory: 0\\.0 MB/.test(document.querySelector('#memory')?.innerText ?? '')`, 'the memory it takes');
>       const large = await usedMb();
>       await open(resolve(data, 'step/box.stp'));
>       await until(`${has('box.stp', 'aside h1')} && ${has('solid after')}`, 'the small solid after it');
>       console.log('small after it:', await gpuShares('#gpu-solid'));
>       for (let i = 0; i < 60 && (await usedMb()) <= large; ++i) await pause(100);
>       const both = await usedMb();
>       assert.ok(both > large && both <= 11, `both take their memory, within the limit: ${await memoryText()}`);
>       await run(`document.querySelector('[aria-label="Close bracket.stp"]').click()`);
>       for (let i = 0; i < 60 && (await usedMb()) >= both; ++i) await pause(100);
>       const after = await usedMb();
>       assert.ok(after < both, `closing the large file gives its memory back: ${await memoryText()}`);
>       console.log(`memory: ${large} MB with the large file, ${both} MB with both, ${after} MB after closing the large`);
>       assert.deepEqual(complaints, []);
>     } finally {
>       tight.removeAllListeners('exit');
>       tight.kill();
>     }
>     // A file whose bricks cannot fit says how much they would need.
>     const [tiny, tinyUrl] = await started(service, ['--web', web, '--no-open', '--gpu-memory', '1'], /(http:\S+)/, 'stdout');
>     try {
>       await send('Page.navigate', { url: triangles(tinyUrl) });
>       await until(has('Drop a STEP file here'));
>       await open(resolve(data, 'step/bracket.stp'));
>       await until(`${has('bracket.stp', 'aside h1')} && ${has('solid after')}`, 'the solid with too little memory');
>       const line = await run(`document.querySelector('#gpu-solid')?.innerText ?? ''`);
>       assert.match(line, /Processor only: not enough memory for its bricks, they would need at least [0-9.]+ MB/, line);
>       console.log('too little memory:', line);
>       assert.deepEqual(complaints, []);
>     } finally {
>       tiny.removeAllListeners('exit');
>       tiny.kill();
>     }
>     console.log('every step worked');
>   }
> } finally {
>   if (complaints.length) console.log('the browser complains:', complaints.slice(0, 5));
>   // A browser that closes may not answer first: then the test would wait for ever and never say why
>   // it failed.
>   await Promise.race([send('Browser.close').catch(() => undefined), pause(5000)]);
>   server.removeAllListeners('exit');
>   server.kill();
>   await pause(800);
>   rmSync(profile, { recursive: true, force: true, maxRetries: 5, retryDelay: 300 });
>   edge.kill();
> }
> process.exit(process.exitCode ?? 0);
> ```
<!-- context:end -->

## Connections
- [[service, browser, outArg, timeOnly]] - `contains` [EXTRACTED]
- [[choose()]] - `contains` [EXTRACTED]
- [[click()]] - `contains` [EXTRACTED]
- [[complaints]] - `contains` [EXTRACTED]
- [[cutDone()]] - `contains` [EXTRACTED]
- [[data]] - `contains` [EXTRACTED]
- [[gpuShares()]] - `contains` [EXTRACTED]
- [[has()_3]] - `contains` [EXTRACTED]
- [[mouse()]] - `contains` [EXTRACTED]
- [[open()]] - `contains` [EXTRACTED]
- [[out_1]] - `contains` [EXTRACTED]
- [[pause()_1]] - `contains` [EXTRACTED]
- [[picture()]] - `contains` [EXTRACTED]
- [[press()]] - `contains` [EXTRACTED]
- [[profile_2]] - `contains` [EXTRACTED]
- [[readout()]] - `contains` [EXTRACTED]
- [[ref_node_assert]] - `imports_from` [EXTRACTED]
- [[ref_node_child_process]] - `imports_from` [EXTRACTED]
- [[ref_node_fs]] - `imports_from` [EXTRACTED]
- [[ref_node_path]] - `imports_from` [EXTRACTED]
- [[run()]] - `contains` [EXTRACTED]
- [[send()]] - `contains` [EXTRACTED]
- [[socket]] - `contains` [EXTRACTED]
- [[spot()]] - `contains` [EXTRACTED]
- [[started()]] - `contains` [EXTRACTED]
- [[times()_1]] - `contains` [EXTRACTED]
- [[triangles()]] - `contains` [EXTRACTED]
- [[until()]] - `contains` [EXTRACTED]
- [[waiting]] - `contains` [EXTRACTED]
- [[web]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112