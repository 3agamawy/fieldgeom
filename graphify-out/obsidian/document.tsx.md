---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# document.tsx

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/document.tsx](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx) · 182 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```text
// The model as a document: its sizes, its features, its history, and the questions about making
// it. Everything here is asked of the engine: the page computes none of it.
```

> [!abstract]- Full source (182 lines)
> ```text
> // The model as a document: its sizes, its features, its history, and the questions about making
> // it. Everything here is asked of the engine: the page computes none of it.
> import { useEffect, useState } from 'react';
>
> import { api } from './data.ts';
> import type { DfmAnswer, DfmRequest, Doc, ModelState, Parameter, PrintCheck, Progress, RoundEdit, RoundEntry, Step, Vec } from './data.ts';
> import { SHOWN, STALE, dfmLines, editOf, editable, isStale, readNumber, roundLine, roundNow } from './doc.ts';
> import { mm } from './look.ts';
>
> // Runs a step of the document and shows what it did.
> export type Act = (what: string, run: () => Promise<Step>) => void;
>
> function Size({ p, busy, set }: { p: Parameter; busy: boolean; set: (value: number) => void }) {
>   const [typed, setTyped] = useState(String(p.value));
>   useEffect(() => setTyped(String(p.value)), [p.value]);  // an undo brings the old value back
>   const n = readNumber(typed);
>   return (
>     <form className="size" onSubmit={(e) => { e.preventDefault(); if (n !== null && n !== p.value) set(n); }}>
>       <label>{p.name} <input value={typed} aria-label={p.name} onChange={(e) => setTyped(e.target.value)} /></label>
>       <button disabled={busy || n === null || n === p.value}>Set</button>
>     </form>
>   );
> }
>
> function Round({ entry, busy, edit, show }: {
>   entry: RoundEntry; busy: boolean; edit: (e: RoundEdit, what: string) => void; show: (at: Vec) => void;
> }) {
>   const [op, setOp] = useState<RoundEdit['op']>('resize');
>   const [typed, setTyped] = useState('');
>   const [why, setWhy] = useState('');
>   const now = roundNow(entry);
>   return (
>     <li className="round" data-kind={entry.kind} data-state={entry.state} data-now={entry.now.state}>
>       <button className="row" title="Show where it is" onClick={() => show(entry.from)}>{roundLine(entry)}</button>
>       <div className={now.tone}>{now.text}</div>
>       {editable(entry) && <form onSubmit={(e) => {
>         e.preventDefault();
>         const asked = editOf(entry, op, typed);
>         if (typeof asked === 'string') return setWhy(asked);
>         setWhy('');
>         edit(asked, `${op} ${entry.kind}`);
>       }}>
>         <select value={op} aria-label="What to do with it" onChange={(e) => { setOp(e.target.value as RoundEdit['op']); setWhy(''); }}>
>           <option value="resize">resize</option><option value="move">move</option><option value="remove">remove</option>
>         </select>
>         {op !== 'remove' && <input value={typed} placeholder={op === 'resize' ? 'new diameter, mm' : 'by x y z, mm'}
>           aria-label={op === 'resize' ? 'New diameter' : 'How far to move it'} onChange={(e) => setTyped(e.target.value)} />}
>         <button disabled={busy}>Apply</button>
>       </form>}
>       {why && <div className="warn">{why}</div>}
>     </li>
>   );
> }
>
> export function DocumentPanel({ model, doc, state, busy, last, act, show }: {
>   model: number; doc: Doc; state: number | undefined; busy: boolean; last: string; act: Act;
>   show: (at: Vec) => void;
> }) {
>   const { history: h, features: f } = doc;
>   const [print, setPrint] = useState<PrintCheck | null>(null);
>   const [asking, setAsking] = useState(false);
>   const [most, setMost] = useState(40);
>   const [open, setOpen] = useState(true);
>   const round = f.round;
>   return (
>     <section id="document">
>       {/* The last panel of the column. It folds away: its lists are long. */}
>       <details open={open} onToggle={(e) => setOpen(e.currentTarget.open)}>
>       <summary id="document-fold"><h2>{h.design ? 'Design' : 'Edits'}</h2></summary>
>       <div className="work" id="history">
>         <span>Step {h.at} of {h.size - 1}</span>
>         <button disabled={busy || h.at === 0} onClick={() => act('Undo', () => api.undo(model))}>Undo</button>
>         <button disabled={busy || h.at + 1 >= h.size} onClick={() => act('Redo', () => api.redo(model))}>Redo</button>
>       </div>
>       {h.size > 1 && <ol className="steps" start={0}>{h.labels.map((l, i) =>
>         <li key={i} className={i === h.at ? 'on' : i > h.at ? 'dim' : ''}>{l || 'as opened'}</li>)}</ol>}
>       {last && <div className="dim" id="last-step">{last}</div>}
>       {!h.design && h.at > 0 && <div className="dim">The edges drawn are those of the file: an edited feature keeps its old outline.</div>}
>
>       {f.parameters.length > 0 && <><div className="label">Sizes</div>
>         <div id="sizes">{f.parameters.map((p) => <Size key={p.id} p={p} busy={busy}
>           set={(value) => act(`${p.name} = ${mm(value)}`, () => api.set(model, { [p.name]: value }))} />)}</div></>}
>
>       {f.features.length > 0 && <><div className="label">Features</div>
>         <ul id="features">{f.features.map((x) => (
>           <li key={x.id}><span>{x.name || x.kind}</span> <span className="dim">{x.kind}</span>{' '}
>             <span className={x.state === 'ok' ? 'good' : x.state === 'waiting' || x.state === 'not checked' ? 'dim' : 'bad'}>{x.state}</span>
>             {x.state !== 'ok' && (x.what || x.remedy) && <div className="warn">{[x.what, x.where, x.remedy].filter(Boolean).join('. ')}</div>}
>             {x.note && <div className="dim">{x.note}</div>}</li>
>         ))}</ul></>}
>
>       {round && <><div className="label">Round features of the part</div>
>         <p className="dim" id="round-counts">{round.recognized} recognized, {round.ambiguous} ambiguous, {round.unsupported} unsupported. Only a recognized one can be edited.</p>
>         <ul id="round">{round.features.slice(0, most).map((e) => <Round key={`${e.solid}/${e.index}`} entry={e} busy={busy} show={show}
>           edit={(asked, what) => act(what, () => api.edit(model, asked))} />)}</ul>
>         {round.features.length > most && <button className="link" onClick={() => setMost(most + 200)}>{round.features.length - most} more</button>}</>}
>
>       {f.datums.length > 0 && <><div className="label">Datums</div>
>         <ul id="datums">{f.datums.map((d) => <li key={d.id}>{d.name || d.kind} <span className="dim">{d.kind}</span>{' '}
>           <span className="mono">{d.values.map((v) => mm(v, 4)).join(', ')}</span></li>)}</ul></>}
>
>       {SHOWN.fingerprintCheck && <>
>       <div className="label">Fingerprint check</div>
>       <div className="work">
>         <button disabled={asking} onClick={() => {
>           setAsking(true);
>           api.fingerprint(model).then(setPrint, (e: Error) => setPrint({ state: state ?? 0, lines: e.message, holds: false, complete: false, edits_left_out: false }))
>             .finally(() => setAsking(false));
>         }}>Check the code</button>
>         {print && <span className={print.holds && print.complete ? 'good' : print.holds ? 'warn' : 'bad'}>
>           {print.holds ? (print.complete ? 'holds when the part is moved and turned' : 'holds, but is not complete') : 'does not hold'}</span>}
>       </div>
>       {print && <>
>         {isStale(print.state, state) && <div className="warn stale" id="print-stale">{STALE}</div>}
>         {print.edits_left_out && <div className="warn">The code is of the part as the file gives it: the edits made here are not in it.</div>}
>         <pre id="print-lines">{print.lines}</pre></>}
>       </>}
>       </details>
>     </section>
>   );
> }
>
> const WAYS: { name: string; way: Vec }[] = [
>   { name: 'from above (+z)', way: [0, 0, 1] }, { name: 'from below (−z)', way: [0, 0, -1] },
>   { name: 'from +x', way: [1, 0, 0] }, { name: 'from −x', way: [-1, 0, 0] },
>   { name: 'from +y', way: [0, 1, 0] }, { name: 'from −y', way: [0, -1, 0] },
> ];
> export interface Check { answer: DfmAnswer; faces: ArrayLike<number>; madeOn: number }
>
> // Questions about making the part: each is one job of the engine, and its answer stays, marked,
> // when the model changes.
> export function ChecksPanel({ model, state, check, checking, run, cancel, choose }: {
>   model: number; state: number | undefined; check: Check | null; checking: Progress | null;
>   run: (request: DfmRequest) => void; cancel: () => void; choose: (patch: number | undefined, at: Vec | undefined) => void;
> }) {
>   const [kind, setKind] = useState<DfmRequest['check']>('walls');
>   const [typed, setTyped] = useState('2');
>   const [way, setWay] = useState(0);
>   const [other, setOther] = useState(0);
>   const [others, setOthers] = useState<ModelState[]>([]);
>   const [why, setWhy] = useState('');
>   // The other open files: a second body for a clearance, or a fixture in a tool's way.
>   const look = () => api.state().then((s) => setOthers(s.models.filter((m) => m.id !== model && m.state === 'succeeded')), () => undefined);
>   useEffect(() => { void look(); }, [model]);
>   const ask = () => {
>     const n = readNumber(typed);
>     const size = n !== null && n > 0;
>     setWhy('');
>     if (kind === 'walls') return size ? run({ check: kind, under: n }) : setWhy('Type a thickness in mm, above 0.');
>     if (kind === 'corners') return size ? run({ check: kind, tool_radius: n, way: WAYS[way]!.way }) : setWhy('Type the radius of the tool in mm, above 0.');
>     if (kind === 'reach') return run(other ? { check: kind, way: WAYS[way]!.way, other } : { check: kind, way: WAYS[way]!.way });
>     return other ? run({ check: kind, other }) : setWhy('Open the other body as a second file, and choose it here.');
>   };
>   return (
>     <section id="checks">
>       <h2>Checks for making it</h2>
>       <form className="check" onSubmit={(e) => { e.preventDefault(); ask(); }}>
>         <select value={kind} aria-label="What to check" onChange={(e) => { setKind(e.target.value as DfmRequest['check']); setWhy(''); }}>
>           <option value="walls">walls thinner than</option>
>           <option value="corners">inside corners against a tool of radius</option>
>           <option value="reach">what a tool reaches</option>
>           <option value="clearance">clearance to another body</option>
>         </select>
>         {(kind === 'walls' || kind === 'corners') && <><input value={typed} aria-label={kind === 'walls' ? 'Thickness' : 'Tool radius'} onChange={(e) => setTyped(e.target.value)} /> mm</>}
>         {(kind === 'corners' || kind === 'reach') && <select value={way} aria-label="Where the tool comes from" onChange={(e) => setWay(Number(e.target.value))}>
>           {WAYS.map((w, i) => <option key={i} value={i}>{w.name}</option>)}</select>}
>         {(kind === 'reach' || kind === 'clearance') && <select value={other} aria-label="The other body" onFocus={() => void look()} onChange={(e) => setOther(Number(e.target.value))}>
>           <option value={0}>{kind === 'reach' ? 'nothing in the way' : 'choose the other body'}</option>
>           {others.map((m) => <option key={m.id} value={m.id}>{m.name}</option>)}</select>}
>         <button disabled={checking !== null}>Check</button>
>       </form>
>       {why && <div className="warn">{why}</div>}
>       {checking && <div className="work"><span>Checking: {checking.stage}</span><progress value={checking.fraction} max={1} /><button onClick={cancel}>Cancel</button></div>}
>       {check && <div id="check-answer">
>         {isStale(check.madeOn, state) && <div className="warn stale" id="check-stale">{STALE}</div>}
>         {dfmLines(check.answer, check.faces).map((line, i) => (line.patch !== undefined || line.at
>           ? <button key={i} className={`row ${line.tone}`} onClick={() => choose(line.patch, line.at)}>{line.text}</button>
>           : <div key={i} className={line.tone}>{line.text}</div>))}
>       </div>}
>     </section>
>   );
> }
> ```
<!-- context:end -->

## Connections
- [[Act]] - `contains` [EXTRACTED]
- [[Check]] - `contains` [EXTRACTED]
- [[ChecksPanel()]] - `contains` [EXTRACTED]
- [[DfmAnswer]] - `imports` [EXTRACTED]
- [[DfmRequest_1]] - `imports` [EXTRACTED]
- [[Doc]] - `imports` [EXTRACTED]
- [[DocumentPanel()]] - `contains` [EXTRACTED]
- [[ModelState]] - `imports` [EXTRACTED]
- [[Parameter]] - `imports` [EXTRACTED]
- [[PrintCheck]] - `imports` [EXTRACTED]
- [[Progress]] - `imports` [EXTRACTED]
- [[Round()]] - `contains` [EXTRACTED]
- [[RoundEdit_1]] - `imports` [EXTRACTED]
- [[RoundEntry_1]] - `imports` [EXTRACTED]
- [[SHOWN_6]] - `imports` [EXTRACTED]
- [[STALE]] - `imports` [EXTRACTED]
- [[Size()_1]] - `contains` [EXTRACTED]
- [[Step_2]] - `imports` [EXTRACTED]
- [[Vec]] - `imports` [EXTRACTED]
- [[WAYS_2]] - `contains` [EXTRACTED]
- [[api]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[dfmLines()]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports_from` [EXTRACTED]
- [[editOf()]] - `imports` [EXTRACTED]
- [[editable()]] - `imports` [EXTRACTED]
- [[isStale()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[react]] - `imports_from` [EXTRACTED]
- [[readNumber()]] - `imports` [EXTRACTED]
- [[roundLine()]] - `imports` [EXTRACTED]
- [[roundNow()]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74