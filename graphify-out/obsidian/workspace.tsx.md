---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 4"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# workspace.tsx

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/workspace.tsx](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx) · 509 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `3f84a12b6` · Tabs keep their view, and finished solids survive a reload (viewer fixes, item 7)
- 2026-12-09 · `f310b7de0` · Say on the page what the GPU did, and why not
- 2026-12-09 · `0fa70dc34` · Count a file's times from its own load, once
- 2026-12-08 · `e046cb527` · web: a drawing goes on while another file is shown
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// One model on the screen: the picture, its controls, and what the engine says about a spot.
```

> [!abstract]- Full source (509 lines)
> ```text
> // One model on the screen: the picture, its controls, and what the engine says about a spot.
> import { useEffect, useMemo, useRef, useState } from 'react';
> import type { ReactNode, RefObject } from 'react';
>
> import { CLOSED, api, finished } from './data.ts';
> import type { FaceNumbers, JobStatus, Patch, Pick, Progress, Sample, Unpacked, Vec, View } from './data.ts';
> import { BOUND, INSIDE, LESS, MORE, OUTSIDE, RIGHT, STATUS, bound, css, faceLines, groupsOf, hidden, mm, niceStep, plane, point, readPoint, sizeLines, switchGroup, switchMember } from './look.ts';
> import type { Off } from './look.ts';
> import { gpuLine } from './gpu.ts';
> import type { GpuUse } from './gpu.ts';
> import { Report, Tree } from './panels.tsx';
> import { Timings } from './timing.ts';
> import { Viewport } from './viewport.ts';
> import type { Camera, Chosen, Layer, Seen } from './viewport.ts';
>
> // What stays when another file is shown and this one comes back. A drawing goes on meanwhile.
> interface Drawing {
>   stop: AbortController;
>   solid: Promise<Unpacked | null>;
>   progress: Progress;
>   done?: number;  // when
>   watch?: (p: Progress) => void;
>   pictures: number;  // that the service has shown so far, while it draws
>   picture?: Unpacked;  // the latest
>   show?: (r: Unpacked) => void;
> }
> const drawings = new Map<number, Drawing>();
> // And what the tab looked like: the camera, the cut and the colours.
> interface Kept {
>   camera?: Camera; axis: number | null; share: number; flip: number; layer: Layer | 'none'; outside: boolean;
>   byFace: boolean; showSolid: boolean; showEdges: boolean; off: Off;
> }
> const kept = new Map<number, Kept>();
> const timings = new Timings();
> // Models being closed: their jobs go with them.
> const closed = new Set<number>();
> const reason = (model: number) => (closed.has(model) ? CLOSED : undefined);
> export const opened = (model: number, at: number) => { timings.opened(model, at); };
> export const forget = (model: number) => {
>   closed.add(model);
>   drawings.get(model)?.stop.abort(CLOSED);
>   drawings.delete(model);
>   kept.delete(model);
>   timings.forget(model);
> };
>
> function drawingOf(model: number): Drawing {
>   const there = drawings.get(model);
>   if (there) return there;
>   // After a reload the service may still be at it, or have the finished solid: it keeps it while
>   // the file is open.
>   const job = async () =>
>     (await api.state()).jobs.find((j) => j.model === model && j.kind === 'surface' && j.state !== 'failed' && j.state !== 'cancelled')
>     ?? api.surface(model);
>   const stop = new AbortController();
>   // A picture that cannot be had is not needed: the solid follows.
>   const picture = (id: number) => api.picture(id).then((r) => {
>     if (d.done === undefined && !stop.signal.aborted) { d.picture = r; d.show?.(r); }
>   }, () => undefined);
>   const d: Drawing = {
>     stop, pictures: 0, progress: { state: 'running', stage: 'starting', fraction: 0, failure: '' },
>     solid: finished(job(), stop.signal, (p) => {
>       d.progress = p;
>       d.watch?.(p);
>       const j = p as JobStatus;
>       if ((j.pictures ?? 0) > d.pictures) {
>         d.pictures = j.pictures!;
>         void picture(j.id);
>       }
>     }, true).then((r) => { d.done = performance.now(); d.picture = undefined; return r; }),
>   };
>   drawings.set(model, d);
>   // One that was cancelled or failed starts anew when it is asked for again.
>   const drop = () => { if (drawings.get(model) === d) drawings.delete(model); };
>   d.solid.then((r) => { if (!r) drop(); }, drop);
>   return d;
> }
>
> const AXES = ['x', 'y', 'z'] as const;
> const LAYER_NAMES: Record<Layer, string> = {
>   distance: 'distance', bound: 'error bound', face: 'nearest face', status: 'status',
> };
>
> function Scale({ colours, ticks, title }: { colours: string[]; ticks: string[]; title: string }) {
>   const box = useRef<HTMLDivElement>(null);
>   const ramp = colours.join(', ');
>   useEffect(() => { box.current!.style.background = `linear-gradient(to right, ${ramp})`; }, [ramp]);
>   return <div className="scale"><div>{title}</div><div ref={box} className="ramp" /><div className="ticks">{ticks.map((t, i) => <span key={i}>{t}</span>)}</div></div>;
> }
> function Swatch({ colour, children }: { colour: string; children: ReactNode }) {
>   const box = useRef<HTMLSpanElement>(null);
>   useEffect(() => { box.current!.style.background = colour; }, [colour]);
>   return <span className="swatch"><span ref={box} />{children}</span>;
> }
>
> // The engine's answer about one place.
> interface Spot { sample: Sample; what: string; from?: Vec; certain: boolean; within?: number; numbers?: FaceNumbers }
>
> function Readout({ spot }: { spot: Spot }) {
>   const s = spot.sample;
>   const step = spot.from && (s.point.map((x, i) => x - spot.from![i]!) as Vec);
>   return (
>     <table id="readout"><tbody>
>       <tr><th colSpan={2}>{spot.what}</th></tr>
>       <tr><th>Place, mm</th><td className="mono">{point(s.point)}</td></tr>
>       <tr><th>Distance to the surface</th>
>         {spot.what === 'On the surface' && spot.within !== undefined
>           ? <td><span className="mono">0</span>, to within <span className="mono">{bound(spot.within)}</span></td>
>           : <td><span className="mono">{s.value === null ? 'not known' : mm(s.value, 9) + ' mm'}</span> {s.side}</td>}</tr>
>       <tr><th>Error bound</th><td className="mono">{bound(s.error_bound)}</td></tr>
>       <tr><th>Status</th><td className={s.status === 'certified' ? 'good' : 'warn'}>{s.status}</td></tr>
>       {!spot.certain && <tr><th /><td className="warn">On the way here the ray passed a region where nothing is certain.</td></tr>}
>       {s.face && <tr><th>{spot.what === 'On the surface' ? 'Face' : 'Nearest face'}</th>
>         <td>#{s.face.entity} {s.face.surface}{s.face.name && ` “${s.face.name}”`}</td></tr>}
>       {s.part && <tr><th>Part</th><td>{s.part}{s.occurrence && <span className="dim"> at {s.occurrence}</span>}</td></tr>}
>       {s.node && <tr><th>Made by</th><td>{s.node.name || s.node.kind} <span className="dim">({s.node.kind}, node {s.node.id})</span></td></tr>}
>       {s.feature && <tr><th>Feature</th><td>{s.feature.name || s.feature.kind} {s.feature.role}</td></tr>}
>       {spot.numbers && sizeLines(spot.numbers).length > 0 && <tr><th>Sizes</th>
>         <td id="shape-sizes">{sizeLines(spot.numbers).map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
>       {spot.numbers && faceLines(spot.numbers).length > 0 && <tr><th>{spot.numbers.shape ? 'The face, on the part' : 'The face'}</th>
>         <td id="face-numbers">{faceLines(spot.numbers).map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
>       {s.closest && <tr><th>Nearest surface point</th><td className="mono">{point(s.closest)}</td></tr>}
>       {step && <tr><th>From the spot before</th>
>         <td className="mono">{mm(Math.hypot(...step))} mm<div className="dim">{point(step)}</div></td></tr>}
>     </tbody></table>
>   );
> }
>
> export function Workspace({ model, addMap, fail }: {
>   model: number; addMap: RefObject<((file: File) => void) | null>; fail: (why: string) => void;
> }) {
>   const canvas = useRef<HTMLCanvasElement>(null);
>   const cross = useRef<HTMLDivElement>(null);
>   const port = useRef<Viewport>(null);
>   const [view, setView] = useState<View | null>(null);
>   const [patches, setPatches] = useState<(Patch | null)[]>([null]);  // by number. 0 is none
>   const [solid, setSolid] = useState<Unpacked | null>(null);
>   const [drawing, setDrawing] = useState<Progress | null>(null);
>   const [times, setTimes] = useState(() => timings.get(model));
>   const [chosen, setChosen] = useState<Omit<Chosen, 'patches'> & { patch?: number; node?: number }>({});
>   const [spot, setSpot] = useState<Spot | null>(null);
>   const [busy, setBusy] = useState(false);
>   const [was] = useState(() => kept.get(model));  // as the tab was left
>   const [byFace, setByFace] = useState(was?.byFace ?? true);
>   const [showSolid, setShowSolid] = useState(was?.showSolid ?? true);
>   const [showEdges, setShowEdges] = useState(was?.showEdges ?? true);
>   const [off, setOff] = useState<Off>(was?.off ?? new Set());  // parts and faces that are hidden
>   const [axis, setAxis] = useState<number | null>(was?.axis ?? null);
>   const [share, setShare] = useState(was?.share ?? 0.5);  // where the cut is, from 0 to 1 along its axis
>   const [flip, setFlip] = useState(was?.flip ?? 1);
>   const [layer, setLayer] = useState<Layer | 'none'>(was?.layer ?? 'distance');
>   const [outside, setOutside] = useState(was?.outside ?? false);
>   const now = useRef<Kept>(null);
>   now.current = { axis, share, flip, layer, outside, byFace, showSolid, showEdges, off };
>   const [cutting, setCutting] = useState(false);
>   const [map, setMap] = useState<Unpacked | null>(null);
>   const [mapping, setMapping] = useState<Progress | null>(null);
>   const [range, setRange] = useState(0.1);
>   const [typed, setTyped] = useState('');
>   const stopMap = useRef<AbortController>(null);
>   const known = useRef(1);  // faces asked for so far, and one
>
>   const box = view?.field.box ?? (view?.report.summary.box_mm ? [view.report.summary.box_mm.min, view.report.summary.box_mm.max] as [Vec, Vec] : null);
>
>   // Names for the faces that a new result numbers.
>   const learn = async (): Promise<void> => {
>     const from = known.current;
>     const more = await api.patches(model, from);
>     if (from !== known.current) return learn();  // another result was quicker
>     known.current += more.length;
>     if (more.length) setPatches((list) => [...list, ...more]);
>   };
>   const wrong = (e: unknown) => fail((e as Error).message);
>
>   const draw = async () => {
>     const d = drawingOf(model);
>     d.watch = setDrawing;
>     // The triangles so far, while the drawing goes on.
>     d.show = (r) => {
>       if (!port.current) return;
>       port.current.setSolid(r);
>       setTimes(timings.mark(model, 'picture', performance.now()));
>       void learn();
>     };
>     if (d.picture && d.done === undefined) d.show(d.picture);
>     if (!d.done) setDrawing(d.progress);
>     try {
>       const r = await d.solid;
>       if (r && port.current) {
>         port.current.setSolid(r);
>         setSolid(r);
>         setTimes(timings.mark(model, 'solid', d.done!));
>         await learn();
>       }
>     } catch (e) {
>       if (port.current && !d.stop.signal.aborted) wrong(e);
>     } finally {
>       if (port.current) setDrawing(null);
>     }
>   };
>
>   useEffect(() => {
>     let gone = false;
>     let framed = false;
>     try {
>       port.current = new Viewport(canvas.current!, cross.current!);
>     } catch (e) {
>       fail('This browser cannot draw in 3D (WebGL 2): ' + (e as Error).message);
>       return;
>     }
>     api.view(model).then((v) => {
>       if (gone) return;
>       const b = v.field.box ?? (v.report.summary.box_mm ? [v.report.summary.box_mm.min, v.report.summary.box_mm.max] as [Vec, Vec] : null);
>       if (b) port.current!.setBox(b);
>       if (was?.camera) port.current!.setCamera(was.camera);
>       framed = true;
>       port.current!.setOutline(v.outline.parts, v.outline.instances);
>       setView(v);
>       requestAnimationFrame(() => { if (!gone) setTimes(timings.mark(model, 'outline', performance.now())); });
>       if (v.field.solid) void draw();
>     }, wrong);
>     return () => {
>       gone = true;
>       const d = drawings.get(model);
>       if (d) d.watch = d.show = undefined;
>       // The camera only once it looked at the part.
>       if (now.current) kept.set(model, { ...now.current, camera: framed ? port.current?.getCamera() : was?.camera });
>       stopMap.current?.abort(reason(model));
>       port.current?.dispose();
>       port.current = null;
>     };
>   }, [model]);
>
>   // ----------------------------------------------------------------------------- the cut
>   const at = axis !== null && box ? box[0][axis]! + share * (box[1][axis]! - box[0][axis]!) : 0;
>   const cut = useMemo(() => {
>     if (axis === null || !box) return null;
>     const along = (value: number) => [0, 1, 2].map((i) => (i === axis ? value : 0)) as Vec;
>     return { point: along(at), normal: along(flip) };
>   }, [axis, at, flip, view]);
>   useEffect(() => port.current?.setCut(cut), [cut]);
>   // The colours reach as deep as the deepest place seen so far, so they stay while the cut moves.
>   const [depth, setDepth] = useState(0);
>   const reach = depth || 1;
>   const step = niceStep(reach / 5);
>   // What the graphics card did for the cut on screen.
>   const [cutGpu, setCutGpu] = useState<GpuUse | undefined>();
>
>   useEffect(() => {
>     if (axis === null || !box || layer === 'none' || !view?.field.solid) {
>       port.current?.setSlice(null, null);
>       setCutGpu(undefined);
>       return;
>     }
>     // A coarse picture first, then a fine one. A newer cut stops both.
>     const stop = new AbortController();
>     const run = async () => {
>       setCutting(true);
>       for (const points of [120, 480]) {
>         const s = plane(axis, at, box, points);
>         const r = await finished(api.slice(model, s), stop.signal);
>         if (!r || stop.signal.aborted) return;
>         let deepest = 0;
>         for (let i = 0; i < r.arrays.value!.length; ++i) {
>           if (r.arrays.status![i] === 0) deepest = Math.max(deepest, -r.arrays.value![i]!);
>         }
>         setDepth((d) => Math.max(d, deepest));
>         port.current?.setSlice(s, r);
>         setCutGpu(r.meta.gpu as GpuUse | undefined);
>       }
>       await learn();
>       setCutting(false);
>     };
>     run().catch((e) => { if (!stop.signal.aborted) { setCutting(false); wrong(e); } });
>     return () => stop.abort(reason(model));
>   }, [axis, at, layer === 'none', view]);
>   useEffect(() => { if (layer !== 'none') port.current?.setLook({ layer, outside, reach, step }); }, [layer, outside, reach, step]);
>
>   const turnCut = (a: number | null) => {
>     // Take away the half that faces the viewer.
>     if (a !== null && port.current) setFlip(port.current.direction()[a]! < 0 ? -1 : 1);
>     setAxis(a);
>   };
>
>   // ----------------------------------------------------------------------------- the map
>   useEffect(() => {
>     addMap.current = async (file: File) => {
>       stopMap.current?.abort();
>       const stop = (stopMap.current = new AbortController());
>       setMapping({ state: 'running', stage: 'reading ' + file.name, fraction: 0, failure: '' });
>       try {
>         const r = await finished(api.deviation(model, file), stop.signal, setMapping);
>         if (r && !stop.signal.aborted) {
>           const worst = Math.abs((r.meta.worst as number | undefined) ?? 0);
>           const nice = niceStep(worst);
>           setRange(Math.max(0.001, nice < worst * 0.999 ? niceStep(1.6 * worst) : nice));
>           port.current?.setMap(r);
>           setMap(r);
>         }
>       } catch (e) {
>         if (!stop.signal.aborted) fail(`${file.name}: ${(e as Error).message}`);
>       } finally {
>         if (stopMap.current === stop) setMapping(null);
>       }
>     };
>     return () => { addMap.current = null; };
>   }, [model]);
>   useEffect(() => port.current?.setRange(range), [range]);
>   const dropMap = () => { port.current?.setMap(null); setMap(null); };
>
>   // ----------------------------------------------------------------------------- choosing
>   const picked = useMemo(() => {
>     const out = new Set<number>();
>     const path = chosen.instance === undefined ? null : view!.outline.instances[chosen.instance]!.path.split(' / ').join('/');
>     const alone = chosen.part !== undefined && view!.outline.instances.filter((i) => i.part === chosen.part).length === 1;
>     patches.forEach((p, i) => {
>       if (!p) return;
>       if (chosen.patch === i) out.add(i);
>       if (chosen.node !== undefined && p.node === chosen.node) out.add(i);
>       if (chosen.part === undefined || chosen.patch !== undefined || p.part_index !== chosen.part) return;
>       if (path !== null && !alone && p.path !== path) return;
>       if (chosen.face === undefined || p.face === chosen.face) out.add(i);
>     });
>     return out;
>   }, [chosen, patches]);
>   useEffect(() => port.current?.choose({ ...chosen, patches: picked }), [picked, chosen, solid]);
>   useEffect(() => port.current?.show({ solid: showSolid, edges: showEdges }), [showSolid, showEdges, solid, map]);
>   useEffect(() => port.current?.setColours(byFace), [byFace, solid]);
>
>   useEffect(() => { if (view) port.current?.setHidden(hidden(off, patches, view.outline.instances)); }, [off, patches, view]);
>   // What "Hide this" means: the part or shape that is chosen, and its face.
>   const aim = useMemo(() => {
>     if (!view) return null;
>     const p = chosen.patch === undefined ? null : patches[chosen.patch];
>     if (p) {
>       const group = groupsOf(view.outline.instances)(p)[0];
>       if (group === undefined) return null;
>       if (p.node === undefined) return { group, member: p.face, members: view.outline.parts[p.part_index!]!.faces.map((_, i) => i) };
>       return { group, member: chosen.patch, members: patches.flatMap((q, i) => (q?.node === p.node ? [i] : [])) };
>     }
>     if (chosen.node !== undefined) return { group: `n${chosen.node}`, member: undefined, members: [] };
>     if (chosen.instance === undefined) return null;
>     const part = view.outline.instances[chosen.instance]!.part;
>     return { group: `${chosen.instance}`, member: chosen.face, members: view.outline.parts[part]!.faces.map((_, i) => i) };
>   }, [chosen, patches, view]);
>   const [hiddenParts, hiddenFaces] = [[...off].filter((k) => !k.includes('/')).length, [...off].filter((k) => k.includes('/')).length];
>
>   const say = (s: Omit<Spot, 'from'>) => {
>     setSpot((before) => ({ ...s, from: before?.sample.point }));
>     port.current?.setMark(s.sample.point);
>   };
>   const click = async (ray: { origin: Vec; direction: Vec }, onMap: Vec | null, seen: Seen | null | undefined) => {
>     if (!view?.field.solid) return;
>     setBusy(true);
>     try {
>       if (onMap) {
>         say({ sample: await api.probe(model, onMap), what: 'On the STL', certain: true });
>         return;
>       }
>       if (map) return;
>       if (seen === null) {
>         setSpot(null);
>         setChosen({});
>         port.current?.setMark(null);
>         return;
>       }
>       if (seen) {
>         // The place on the surface beside the triangle that was clicked.
>         const near = await api.probe(model, seen.point);
>         const s = near.closest ? await api.probe(model, near.closest) : near;
>         const p = patches[seen.patch];
>         setChosen({ part: p?.part_index, face: p?.face, patch: seen.patch });
>         say({ sample: s, what: 'On the surface', certain: true, within: s.value !== null && s.error_bound !== null ? Math.abs(s.value) + s.error_bound : undefined });
>         // The numbers of the face, of a file or of a shape of a design. A face that has none
>         // (of a shape that is not a basic one) leaves the panel as it is.
>         if (p?.part_index !== undefined || p?.node !== undefined) {
>           const numbers = await api.face(model, seen.patch).catch(() => undefined);
>           if (numbers) setSpot((now) => (now?.sample === s ? { ...now, numbers } : now));
>         }
>         return;
>       }
>       const p: Pick = await api.pick(model, cut ? { ...ray, keep: cut } : ray);
>       if (!p.hit) {
>         setSpot(null);
>         setChosen({});
>         port.current?.setMark(null);
>         if (!p.certain) fail('Nothing certain is known along this line.');
>         return;
>       }
>       await learn();
>       const s = p.sample!;
>       setChosen({ part: s.part_index, face: s.face?.index, patch: p.patch });
>       say({ sample: s, what: p.cut ? 'On the cut, inside the material' : 'On the surface', certain: p.certain, within: p.within });
>       // The numbers of the face, when they come, while this spot is still shown.
>       if (!p.cut && (s.face || s.node) && p.patch) {
>         const numbers = await api.face(model, p.patch).catch(() => undefined);
>         if (numbers) setSpot((now) => (now?.sample === s ? { ...now, numbers } : now));
>       }
>     } catch (e) {
>       wrong(e);
>     } finally {
>       setBusy(false);
>     }
>   };
>   useEffect(() => { if (port.current) port.current.onClick = (ray, onMap, seen) => void click(ray, onMap, seen); });
>
>   const goTo = readPoint(typed);
>   const meta = solid?.meta as { note: string; tolerance: number; farthest: number; open: number; suspect: number; limited: boolean; no_bound: number; gpu?: GpuUse } | undefined;
>   const mapMeta = map?.meta as { name: string; worst?: number; worst_bound?: number; worst_at?: Vec; unknown: number } | undefined;
>   const seconds = (ms: number) => (ms / 1000).toFixed(ms < 10000 ? 2 : 0) + ' s';
>
>   return (
>     <div className="workspace">
>       <aside>
>         {view && <Report view={view} />}
>         {view && <Tree view={view} patches={patches} chosen={chosen} choose={setChosen} off={off} setOff={setOff} />}
>       </aside>
>       <main>
>         <div className="stage"><canvas ref={canvas} /><div ref={cross} className="cross" hidden /></div>
>         <div className="bar">
>           <fieldset><legend>Show</legend>
>             <label><input type="checkbox" checked={showSolid} onChange={(e) => setShowSolid(e.target.checked)} />solid</label>
>             <label><input type="checkbox" checked={showEdges} onChange={(e) => setShowEdges(e.target.checked)} />edges</label>
>             <label><input type="checkbox" checked={byFace} onChange={(e) => setByFace(e.target.checked)} />a colour per face</label>
>           </fieldset>
>           <fieldset><legend>Look</legend>
>             <span className="group">
>               <button onClick={() => port.current?.look([1, -1.4, 0.9])}>corner</button>
>               <button onClick={() => port.current?.look([1, 0, 0])}>x</button>
>               <button onClick={() => port.current?.look([0, -1, 0])}>y</button>
>               <button onClick={() => port.current?.look([0, -1e-4, 1])}>z</button>
>               <button onClick={() => port.current?.look(null)}>fit</button>
>             </span>
>           </fieldset>
>           <fieldset><legend>Cut</legend>
>             <span className="group">
>               <button aria-pressed={axis === null} onClick={() => turnCut(null)}>off</button>
>               {AXES.map((name, a) => <button key={name} aria-pressed={axis === a} disabled={!box} onClick={() => turnCut(a)}>{name}</button>)}
>             </span>
>               <input type="range" disabled={axis === null} min={0} max={1} step={0.001} value={share} aria-label="Where the cut is"
>                      onChange={(e) => setShare(Number(e.target.value))} />
>               <span className="mono at">{axis === null ? '' : `${AXES[axis]} = ${mm(at, 3)}`}</span>
>               <button disabled={axis === null} onClick={() => setFlip(-flip)}>other side</button>
>               <select disabled={axis === null} value={layer} aria-label="What the cut shows" onChange={(e) => setLayer(e.target.value as Layer)}>
>                 {Object.entries(LAYER_NAMES).map(([k, name]) => <option key={k} value={k}>{name}</option>)}
>                 <option value="none">no field</option>
>               </select>
>               <label><input type="checkbox" disabled={axis === null} checked={outside} onChange={(e) => setOutside(e.target.checked)} />outside too</label>
>           </fieldset>
>         </div>
>         <div className="foot">
>           <div className="card">
>             {off.size > 0 && <div id="hidden" className="work"><span className="warn">{[hiddenParts && `${hiddenParts} ${hiddenParts === 1 ? 'part' : 'parts'}`, hiddenFaces && `${hiddenFaces} ${hiddenFaces === 1 ? 'face' : 'faces'}`].filter(Boolean).join(' and ')} {hiddenParts + hiddenFaces === 1 ? 'is' : 'are'} hidden, in the picture only: distances still count them.</span>
>               <button onClick={() => setOff(new Set())}>Show all</button></div>}
>             {drawing && <div className="work"><span>Drawing the solid: {drawing.stage}</span><progress value={drawing.fraction} max={1} />
>               <button onClick={() => { drawings.get(model)?.stop.abort(); setDrawing(null); }}>Cancel</button></div>}
>             {!drawing && view?.field.solid && !solid && <div className="work">The solid is not drawn. <button onClick={() => void draw()}>Draw it</button></div>}
>             {mapping && <div className="work"><span>Comparing: {mapping.stage}</span><progress value={mapping.fraction} max={1} />
>               <button onClick={() => { stopMap.current?.abort(); setMapping(null); }}>Cancel</button></div>}
>             {cutting && axis !== null && layer !== 'none' && <div className="dim">computing the cut…</div>}
>             {meta && meta.note && <div className="warn">{meta.note}</div>}
>             {meta && meta.limited && <div className="warn">The drawing reached its limit: small details can be missing.</div>}
>             {meta && meta.open + meta.suspect + meta.no_bound > 0 &&
>               <div className="warn">The drawing is not sure everywhere: {meta.open} places left out, {meta.suspect} triangles unproven. Clicks still ask the field.</div>}
>             {axis !== null && layer === 'distance' && <Scale title={`Distance to the surface, mm. A line every ${mm(step)}`}
>               colours={outside ? [css(INSIDE[1]), css(INSIDE[0]), css(OUTSIDE[0]), css(OUTSIDE[1])] : [css(INSIDE[1]), css(INSIDE[0])]}
>               ticks={outside ? ['−' + mm(reach, 3) + ' inside', '0', mm(reach, 3) + ' outside'] : ['−' + mm(reach, 3) + ' inside', '0']} />}
>             {axis !== null && layer === 'bound' && <Scale title="Error bound, mm" colours={[css(BOUND[0]), css(BOUND[1])]} ticks={['1e-15', '1e-9', '1e-3 and more']} />}
>             {axis !== null && layer === 'status' && <div><Swatch colour={css(STATUS[0]!)}>certified</Swatch><Swatch colour={css(STATUS[1]!)}>bound only</Swatch><Swatch colour={css(STATUS[2]!)}>unknown</Swatch></div>}
>             {axis !== null && layer === 'face' && <div>Each spot has the colour of its nearest face.</div>}
>             {mapMeta && <div id="map">
>               <Scale title={`${mapMeta.name} against the part, mm (the STL read as mm)`} colours={[css(LESS), css(RIGHT), css(MORE)]}
>                      ticks={['−' + mm(range) + ' too little', '0', mm(range) + ' too much']} />
>               <div>Largest difference: <b className="mono">{mapMeta.worst === undefined ? 'not known' : `${mm(mapMeta.worst)} mm`}</b>
>                 {mapMeta.worst_at && <> at <button className="link mono" onClick={() => {
>                   api.probe(model, mapMeta.worst_at!).then((sample) => say({ sample, what: 'Where the STL differs most', certain: true }), wrong);
>                 }}>{point(mapMeta.worst_at, 3)}</button></>}</div>
>               {mapMeta.unknown > 0 && <div className="warn">At {mapMeta.unknown} points the distance is not known: chequered.</div>}
>               <div>Full colour at <select value={range} aria-label="Full colour at" onChange={(e) => setRange(Number(e.target.value))}>
>                 {[...new Set([0.001, 0.01, 0.1, 1, 10, range])].sort((a, b) => a - b).map((r) => <option key={r} value={r}>{mm(r)}</option>)}
>               </select> mm <button onClick={dropMap}>Close the map</button></div>
>             </div>}
>             {meta && <div className="dim" id="gpu-solid">Solid — {gpuLine(meta.gpu)}</div>}
>             {cutGpu && axis !== null && layer !== 'none' && <div className="dim" id="gpu-cut">Cut — {gpuLine(cutGpu)}</div>}
>             <div className="dim" id="times">
>               {times.outline !== undefined && `Outline after ${seconds(times.outline)}`}
>               {times.picture !== undefined && `, first picture after ${seconds(times.picture)}`}
>               {times.solid !== undefined && `, solid after ${seconds(times.solid)}`}
>               {meta && !meta.note && `. Drawn within ${mm(meta.tolerance, 4)} mm, for looking only`}
>             </div>
>           </div>
>           <div className="card spot">
>             {spot ? <Readout spot={spot} /> : <div className="dim">{busy ? 'asking the engine…' : 'Click the part: the engine says what is there. Drag turns, the wheel zooms, the right button moves.'}</div>}
>             {aim && <div className="hide">
>               {aim.member !== undefined && <button onClick={() => setOff(switchMember(off, aim.group, aim.members, aim.member!, false))}>Hide this face</button>}{' '}
>               <button onClick={() => setOff(switchGroup(off, aim.group, false))}>{view?.field.design ? 'Hide this shape' : 'Hide this part'}</button></div>}
>             <form onSubmit={(e) => {
>               e.preventDefault();
>               if (goTo) api.probe(model, goTo).then((sample) => say({ sample, what: 'At the place you typed', certain: true }), wrong);
>             }}>
>               <input value={typed} placeholder="x y z, mm" aria-label="A place to ask about" onChange={(e) => setTyped(e.target.value)} />
>               <button disabled={!goTo || !view?.field.solid}>Probe</button>
>             </form>
>           </div>
>         </div>
>       </main>
>     </div>
>   );
> }
> ```
<!-- context:end -->

## Connections
- [[AXES]] - `contains` [EXTRACTED]
- [[BOUND_2]] - `imports` [EXTRACTED]
- [[CLOSED_2]] - `imports` [EXTRACTED]
- [[Camera]] - `imports` [EXTRACTED]
- [[Chosen_1]] - `imports` [EXTRACTED]
- [[Drawing]] - `contains` [EXTRACTED]
- [[FaceNumbers]] - `imports` [EXTRACTED]
- [[GpuUse_1]] - `imports` [EXTRACTED]
- [[Hidden]] - `imports` [EXTRACTED]
- [[INSIDE_2]] - `imports` [EXTRACTED]
- [[JobStatus]] - `imports` [EXTRACTED]
- [[Kept_2]] - `contains` [EXTRACTED]
- [[LAYER_NAMES]] - `contains` [EXTRACTED]
- [[LESS_1]] - `imports` [EXTRACTED]
- [[Layer]] - `imports` [EXTRACTED]
- [[MORE_1]] - `imports` [EXTRACTED]
- [[OUTSIDE_1]] - `imports` [EXTRACTED]
- [[Off]] - `imports` [EXTRACTED]
- [[Patch_1]] - `imports` [EXTRACTED]
- [[Pick]] - `imports` [EXTRACTED]
- [[Progress]] - `imports` [EXTRACTED]
- [[RIGHT]] - `imports` [EXTRACTED]
- [[Readout()_1]] - `contains` [EXTRACTED]
- [[Report()]] - `imports` [EXTRACTED]
- [[STATUS_10]] - `imports` [EXTRACTED]
- [[Sample_3]] - `imports` [EXTRACTED]
- [[Scale()]] - `contains` [EXTRACTED]
- [[Seen_2]] - `imports` [EXTRACTED]
- [[Spot_1]] - `contains` [EXTRACTED]
- [[Swatch()]] - `contains` [EXTRACTED]
- [[Timings]] - `imports` [EXTRACTED]
- [[Tree()_1]] - `imports` [EXTRACTED]
- [[Unpacked_1]] - `imports` [EXTRACTED]
- [[Vec]] - `imports` [EXTRACTED]
- [[View_3]] - `imports` [EXTRACTED]
- [[Viewport]] - `imports` [EXTRACTED]
- [[Workspace()]] - `contains` [EXTRACTED]
- [[api]] - `imports` [EXTRACTED]
- [[app.tsx]] - `imports_from` [EXTRACTED]
- [[bound()]] - `imports` [EXTRACTED]
- [[closed_5]] - `contains` [EXTRACTED]
- [[css()]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[drawingOf()]] - `contains` [EXTRACTED]
- [[drawings]] - `contains` [EXTRACTED]
- [[faceLines()]] - `imports` [EXTRACTED]
- [[finished()]] - `imports` [EXTRACTED]
- [[forget()]] - `contains` [EXTRACTED]
- [[gpu.ts]] - `imports_from` [EXTRACTED]
- [[gpuLine()]] - `imports` [EXTRACTED]
- [[groupsOf()]] - `imports` [EXTRACTED]
- [[hidden()]] - `imports` [EXTRACTED]
- [[kept_6]] - `contains` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[niceStep()]] - `imports` [EXTRACTED]
- [[opened()]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports_from` [EXTRACTED]
- [[plane()]] - `imports` [EXTRACTED]
- [[point()_2]] - `imports` [EXTRACTED]
- [[react]] - `imports_from` [EXTRACTED]
- [[readPoint()]] - `imports` [EXTRACTED]
- [[reason()]] - `contains` [EXTRACTED]
- [[sizeLines()]] - `imports` [EXTRACTED]
- [[switchGroup()]] - `imports` [EXTRACTED]
- [[switchMember()]] - `imports` [EXTRACTED]
- [[timing.ts]] - `imports_from` [EXTRACTED]
- [[timings_1]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4