---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# panels.tsx

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/panels.tsx](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx) · 187 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// The left side: what was read, what was not, and the tree of parts and faces.
```

> [!abstract]- Full source (187 lines)
> ```text
> // The left side: what was read, what was not, and the tree of parts and faces.
> import { useState } from 'react';
> import type { ReactNode } from 'react';
>
> import type { Fingerprint, Issue, Patch, View } from './data.ts';
> import { SHOWN } from './doc.ts';
> import { isOff, mm, partlyOff, seamLine, switchGroup, switchMember, tree } from './look.ts';
> import type { Branch, Off } from './look.ts';
>
> const plural = (n: number, one: string, many = one + 's') => `${n} ${n === 1 ? one : many}`;
>
> function Fold({ title, open = false, children, className }: { title: ReactNode; open?: boolean; children: () => ReactNode; className?: string }) {
>   const [on, setOn] = useState(open);  // what is inside is made when it is opened
>   return <details open={on} onToggle={(e) => setOn(e.currentTarget.open)}><summary className={className}>{title}</summary>{on && children()}</details>;
> }
>
> function Issues({ list }: { list: Issue[] }) {
>   return <>{list.slice(0, 300).map((d, i) => (
>     <div key={i} className="issue">
>       <span className={d.severity === 'info' ? 'dim' : d.severity === 'warning' ? 'warn' : 'bad'}>{d.severity === 'info' ? 'note' : d.severity}</span>{' '}
>       {d.message}{d.effect && <span className="dim"> {d.effect}</span>}
>       <div className="dim mono">{d.code}{d.id ? ` #${d.id}` : ''}</div>
>     </div>
>   ))}{list.length > 300 && <p className="dim">and {list.length - 300} more</p>}</>;
> }
>
> function Print({ print, name }: { print: Fingerprint; name?: string }) {
>   return (
>     <div className="print">
>       {name && <div>{name}</div>}
>       <div className="mono code">{print.code}</div>
>       {!print.complete && <div className="warn">Not complete: {print.missing}</div>}
>       <Fold title="Equation">{() => <pre>{print.equation}</pre>}</Fold>
>     </div>
>   );
> }
>
> // The fingerprints of what is open: of the design, or of each solid of each part.
> const printsOf = (view: View): { print: Fingerprint; name: string | undefined }[] =>
>   view.field.fingerprint
>     ? [{ print: view.field.fingerprint, name: undefined }]
>     : view.outline.parts.flatMap((p) => p.fingerprints.map((print, i) =>
>         ({ print, name: view.outline.parts.length > 1 || i > 0 ? `${p.name} ${p.fingerprints.length > 1 ? i + 1 : ''}` : undefined })));
>
> export function Report({ view }: { view: View }) {
>   const { file, summary: s, parts, census, diagnostics } = view.report;
>   // Everything in the file that did not become part of the field, with the reason.
>   const all = [...diagnostics.items, ...view.field.diagnostics];
>   const serious = all.filter((d) => d.severity !== 'info');
>   const notes = all.filter((d) => d.severity === 'info');
>   const left = census.filter((c) => ['deferred', 'unsupported', 'unknown'].includes(c.treatment) || c.reported > 0);
>   const errors = all.filter((d) => d.severity === 'error' || d.severity === 'fatal').length;
>   return (
>     <section>
>       <h1>{file.name}</h1>
>       <p id="verdict" className={errors ? 'bad' : serious.length ? 'warn' : 'good'}>
>         {errors ? `Read, with ${plural(errors, 'error')}` : serious.length ? `Read, with ${plural(serious.length, 'warning')}` : 'Read without errors or warnings'}
>       </p>
>       {!file.complete && !view.field.design && <p className="bad">The file is cut short.</p>}
>       {!view.field.solid && <p className="bad">Nothing in it can be evaluated: there is no solid to look at.</p>}
>       <table><tbody>
>         {!view.field.design && <>
>           <tr><th>Contents</th><td>{plural(s.parts, 'part')}, {plural(s.solids, 'solid')} ({s.solids_closed} closed), {plural(s.faces, 'face')}</td></tr>
>           <tr><th>Faces</th><td>{Object.entries(s.faces_by_kind).filter(([, n]) => n > 0).map(([k, n]) => `${n} ${k}`).join(', ')}</td></tr>
>           {s.faces_not_exact > 0 && <tr><th /><td className="warn">{plural(s.faces_not_exact, 'face')} not evaluated exactly</td></tr>}
>           {parts.length > 0 && <tr><th>Units</th><td>{[...new Set(parts.map((p) => p.units.length + (p.units.length_to_mm === 1 ? '' : `, × ${p.units.length_to_mm} to mm`)))].join('; ')}</td></tr>}
>           {parts.length > 0 && <tr><th>Gaps in the file</th><td>up to {mm(Math.max(...parts.map((p) => p.measured_tolerance_mm)), 9)} mm</td></tr>}
>         </>}
>         {view.field.design && <tr><th>Kind</th><td>a design written as a field, without STEP</td></tr>}
>         {s.box_mm && <tr><th>Size, mm</th><td className="mono">{s.box_mm.size.map((x) => mm(x)).join(' × ')}</td></tr>}
>         {!s.box_mm && view.field.box && <tr><th>Size, mm</th><td className="mono">{view.field.box[1].map((h, i) => mm(h - view.field.box![0][i]!)).join(' × ')}</td></tr>}
>       </tbody></table>
>       <h2>Not read</h2>
>       <div id="not-read">
>         {left.length === 0 && serious.length === 0 && <p className="good">Nothing was left out.</p>}
>         {left.length > 0 && <table><tbody>{left.map((c) => (
>           <tr key={c.type}><th>{c.count} ×</th><td className="mono long">{c.type.split('+').join(' + ')}</td><td className="dim">{c.treatment}</td></tr>
>         ))}</tbody></table>}
>         {serious.length > 0 && <Fold title={plural(serious.length, 'error or warning', 'errors and warnings')} open={serious.length <= 12}>{() => <Issues list={serious} />}</Fold>}
>         {notes.length > 0 && <Fold title={plural(notes.length, 'note')}>{() => <Issues list={notes} />}</Fold>}
>       </div>
>     </section>
>   );
> }
>
> // The loosest seams of the file (shown only when SHOWN.seams says so) and the fingerprint. They
> // stand below the parts and the checks.
> export function Prints({ view }: { view: View }) {
>   const prints = printsOf(view);
>   const seams = SHOWN.seams && (view.field.seams?.length ?? 0) > 0;
>   if (!seams && prints.length === 0) return null;
>   return (
>     <section id="prints">
>       {seams && <><h2>Loosest seams</h2>
>         <div id="seams">
>           <p className="dim">Where the file's edges and faces miss each other most. A distance is trusted to twice the gap of the seams near it.</p>
>           {view.field.seams!.map((seam, i) => <div key={i} className="mono seam">
>             {seamLine(seam, view.outline.parts.length > 1 ? view.outline.parts[seam.part]?.name || `part ${seam.part + 1}` : undefined)}</div>)}
>         </div></>}
>       {prints.length > 0 && <><h2>Fingerprint</h2>
>         {prints.slice(0, 3).map((p, i) => <Print key={i} {...p} />)}
>         {prints.length > 3 && <Fold title={`${prints.length - 3} more`}>{() => prints.slice(3).map((p, i) => <Print key={i} {...p} />)}</Fold>}</>}
>     </section>
>   );
> }
>
> // Shows or hides a part or a face in the picture.
> type Shown = boolean | 'mixed';
> function Tick({ shown, what, name, turn }: { shown: Shown; what: 'place' | 'face' | 'branch'; name: string; turn: () => void }) {
>   return <button className="tick" role="checkbox" aria-checked={shown} aria-label={`Show ${name}`} title={shown === true ? 'Hide' : 'Show'} data-what={what}
>     onClick={(e) => { e.preventDefault(); turn(); }}>{shown === 'mixed' ? '–' : shown ? '✓' : ''}</button>;
> }
> const shownOf = (off: Off, group: string): Shown => (isOff(off, group) ? false : partlyOff(off, group) ? 'mixed' : true);
> interface Switches { off: Off; setOff: (off: Off) => void }
>
> // The places of a branch and of the branches under it.
> const placesOf = (b: Branch): string[] => [...b.places.map((p) => `${p.instance}`), ...b.branches.flatMap(placesOf)];
> function BranchTick({ branch, off, setOff }: { branch: Branch } & Switches) {
>   const groups = placesOf(branch);
>   const each = groups.map((g) => shownOf(off, g));
>   const shown = each.every((s) => s === true) ? true : each.every((s) => s === false) ? false : 'mixed';
>   return <Tick shown={shown} what="branch" name={branch.name} turn={() => setOff(groups.reduce((o, g) => switchGroup(o, g, shown !== true), off))} />;
> }
>
> type Choice = { part?: number; face?: number; instance?: number; patch?: number; node?: number };
>
> // The faces of a part, or of one place of it.
> function Faces({ view, part, instance, chosen, choose, off, setOff }: { view: View; part: number; instance: number; chosen: Choice; choose: (c: Choice) => void } & Switches) {
>   const [most, setMost] = useState(200);
>   const faces = view.outline.parts[part]!.faces;
>   return <ul>
>     {faces.slice(0, most).map(([id, kind], face) => (
>       <li key={face}><Tick shown={!isOff(off, `${instance}`, face)} what="face" name={`face #${id}`}
>         turn={() => setOff(switchMember(off, `${instance}`, faces.map((_, i) => i), face, isOff(off, `${instance}`, face)))} /><button className={chosen.part === part && chosen.face === face && (chosen.instance === undefined || chosen.instance === instance) ? 'row on' : 'row'}
>         onClick={() => choose({ part, face, instance })}>#{id} <span className="dim">{kind}</span></button></li>
>     ))}
>     {faces.length > most && <li><button className="link" onClick={() => setMost(most + 1000)}>{faces.length - most} more faces</button></li>}
>   </ul>;
> }
>
> function Places({ branch, ...rest }: { branch: Branch; view: View; chosen: Choice; choose: (c: Choice) => void } & Switches) {
>   const { view, chosen, choose, off, setOff } = rest;
>   const [most, setMost] = useState(200);
>   return <ul>
>     {branch.branches.map((b, i) => <li key={'b' + i}><Fold title={<><BranchTick branch={b} off={off} setOff={setOff} />{b.name || '(no name)'}</>} open={branch.branches.length < 6}>{() => <Places branch={b} {...rest} />}</Fold></li>)}
>     {branch.places.slice(0, most).map(({ instance, name }) => {
>       const part = view.outline.instances[instance]!.part;
>       const on = chosen.instance === instance && chosen.face === undefined;
>       const shown = shownOf(off, `${instance}`);
>       return <li key={instance}><Fold className={on ? 'on' : ''} title={<>
>         <Tick shown={shown} what="place" name={name || 'part'} turn={() => setOff(switchGroup(off, `${instance}`, shown !== true))} />
>         <button className="row" onClick={(e) => { e.preventDefault(); choose({ part, instance }); }}>{name || view.outline.parts[part]!.name || 'part'}</button>
>         <span className="dim"> {plural(view.outline.parts[part]!.faces.length, 'face')}</span>
>         {view.outline.instances.length > 1 && <> <button className="link" title="Hide all other parts" onClick={(e) => {
>           e.preventDefault();
>           setOff(new Set(view.outline.instances.map((_, i) => `${i}`).filter((g) => g !== `${instance}`)));
>         }}>only</button></>}</>}>
>         {() => <Faces part={part} instance={instance} {...rest} />}</Fold></li>;
>     })}
>     {branch.places.length > most && <li><button className="link" onClick={() => setMost(most + 1000)}>{branch.places.length - most} more</button></li>}
>   </ul>;
> }
>
> export function Tree({ view, patches, chosen, choose, off, setOff }: { view: View; patches: (Patch | null)[]; chosen: Choice; choose: (c: Choice) => void } & Switches) {
>   const [root] = useState(() => tree(view.outline.instances));
>   if (view.field.design) {
>     // A design has no file to name its faces: its nodes do, once the solid is drawn.
>     const nodes = new Map<number, { name: string; faces: [number, Patch][] }>();
>     patches.forEach((p, i) => {
>       if (!p || p.node === undefined) return;
>       const n = nodes.get(p.node) ?? { name: p.name || `${p.kind} ${p.node}`, faces: [] };
>       n.faces.push([i, p]);
>       nodes.set(p.node, n);
>     });
>     return <section id="tree"><h2>Shapes and faces</h2>
>       {nodes.size === 0 && <p className="dim">Listed once the solid is drawn.</p>}
>       <ul>{[...nodes].sort((a, b) => a[1].name.localeCompare(b[1].name, undefined, { numeric: true })).map(([node, n]) => <li key={node}><Fold title={<><Tick shown={shownOf(off, `n${node}`)} what="place" name={n.name}
>         turn={() => setOff(switchGroup(off, `n${node}`, shownOf(off, `n${node}`) !== true))} /><button className={chosen.node === node ? 'row on' : 'row'} onClick={(e) => { e.preventDefault(); choose({ node }); }}>{n.name}</button></>}>
>         {() => <ul>{n.faces.map(([i, p]) => <li key={i}><Tick shown={!isOff(off, `n${node}`, i)} what="face" name={`${n.name} ${p.side ?? ''}`}
>           turn={() => setOff(switchMember(off, `n${node}`, n.faces.map(([k]) => k), i, isOff(off, `n${node}`, i)))} /><button className={chosen.patch === i ? 'row on' : 'row'} onClick={() => choose({ patch: i })}>{p.side} <span className="dim">{p.path}</span></button></li>)}</ul>}
>       </Fold></li>)}</ul></section>;
>   }
>   return <section id="tree"><h2>Parts and faces</h2>
>     <Places branch={root} view={view} chosen={chosen} choose={choose} off={off} setOff={setOff} />
>     {!view.outline.instances_complete && <p className="bad">The assembly places more parts than are listed.</p>}
>   </section>;
> }
> ```
<!-- context:end -->

## Connections
- [[Branch]] - `imports` [EXTRACTED]
- [[BranchTick()]] - `contains` [EXTRACTED]
- [[Choice]] - `contains` [EXTRACTED]
- [[Faces()]] - `contains` [EXTRACTED]
- [[Fingerprint_2]] - `imports` [EXTRACTED]
- [[Fold()]] - `contains` [EXTRACTED]
- [[Issue]] - `imports` [EXTRACTED]
- [[Issues()]] - `contains` [EXTRACTED]
- [[Off]] - `imports` [EXTRACTED]
- [[Patch_1]] - `imports` [EXTRACTED]
- [[Places()]] - `contains` [EXTRACTED]
- [[Print()]] - `contains` [EXTRACTED]
- [[Prints()]] - `contains` [EXTRACTED]
- [[Report()]] - `contains` [EXTRACTED]
- [[SHOWN_6]] - `imports` [EXTRACTED]
- [[Shown]] - `contains` [EXTRACTED]
- [[Switches]] - `contains` [EXTRACTED]
- [[Tick()]] - `contains` [EXTRACTED]
- [[Tree()_1]] - `contains` [EXTRACTED]
- [[View_3]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[doc.ts]] - `imports_from` [EXTRACTED]
- [[isOff()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[partlyOff()]] - `imports` [EXTRACTED]
- [[placesOf()]] - `contains` [EXTRACTED]
- [[plural()]] - `contains` [EXTRACTED]
- [[printsOf()]] - `contains` [EXTRACTED]
- [[react]] - `imports_from` [EXTRACTED]
- [[seamLine()]] - `imports` [EXTRACTED]
- [[shownOf()]] - `contains` [EXTRACTED]
- [[switchGroup()]] - `imports` [EXTRACTED]
- [[switchMember()]] - `imports` [EXTRACTED]
- [[tree()]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107