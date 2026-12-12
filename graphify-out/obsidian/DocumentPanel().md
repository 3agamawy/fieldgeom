---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# DocumentPanel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:55)

```text
export function DocumentPanel({ model, doc, state, busy, last, act, show }: {
  model: number; doc: Doc; state: number | undefined; busy: boolean; last: string; act: Act;
  show: (at: Vec) => void;
}) {
  const { history: h, features: f } = doc;
  const [print, setPrint] = useState<PrintCheck | null>(null);
  const [asking, setAsking] = useState(false);
  const [most, setMost] = useState(40);
  const [open, setOpen] = useState(true);
  const round = f.round;
  return (
    <section id="document">
      {/* The last panel of the column. It folds away: its lists are long. */}
      <details open={open} onToggle={(e) => setOpen(e.currentTarget.open)}>
      <summary id="document-fold"><h2>{h.design ? 'Design' : 'Edits'}</h2></summary>
      <div className="work" id="history">
        <span>Step {h.at} of {h.size - 1}</span>
        <button disabled={busy || h.at === 0} onClick={() => act('Undo', () => api.undo(model))}>Undo</button>
        <button disabled={busy || h.at + 1 >= h.size} onClick={() => act('Redo', () => api.redo(model))}>Redo</button>
      </div>
      {h.size > 1 && <ol className="steps" start={0}>{h.labels.map((l, i) =>
        <li key={i} className={i === h.at ? 'on' : i > h.at ? 'dim' : ''}>{l || 'as opened'}</li>)}</ol>}
      {last && <div className="dim" id="last-step">{last}</div>}
      {!h.design && h.at > 0 && <div className="dim">The edges drawn are those of the file: an edited feature keeps its old outline.</div>}

      {f.parameters.length > 0 && <><div className="label">Sizes</div>
        <div id="sizes">{f.parameters.map((p) => <Size key={p.id} p={p} busy={busy}
          set={(value) => act(`${p.name} = ${mm(value)}`, () => api.set(model, { [p.name]: value }))} />)}</div></>}

      {f.features.length > 0 && <><div className="label">Features</div>
        <ul id="features">{f.features.map((x) => (
          <li key={x.id}><span>{x.name || x.kind}</span> <span className="dim">{x.kind}</span>{' '}
            <span className={x.state === 'ok' ? 'good' : x.state === 'waiting' || x.state === 'not checked' ? 'dim' : 'bad'}>{x.state}</span>
            {x.state !== 'ok' && (x.what || x.remedy) && <div className="warn">{[x.what, x.where, x.remedy].filter(Boolean).join('. ')}</div>}
            {x.note && <div className="dim">{x.note}</div>}</li>
        ))}</ul></>}

      {round && <><div className="label">Round features of the part</div>
        <p className="dim" id="round-counts">{round.recognized} recognized, {round.ambiguous} ambiguous, {round.unsupported} unsupported. Only a recognized one can be edited.</p>
        <ul id="round">{round.features.slice(0, most).map((e) => <Round key={`${e.solid}/${e.index}`} entry={e} busy={busy} show={show}
          edit={(asked, what) => act(what, () => api.edit(model, asked))} />)}</ul>
        {round.features.length > most && <button className="link" onClick={() => setMost(most + 200)}>{round.features.length - most} more</button>}</>}

      {f.datums.length > 0 && <><div className="label">Datums</div>
        <ul id="datums">{f.datums.map((d) => <li key={d.id}>{d.name || d.kind} <span className="dim">{d.kind}</span>{' '}
          <span className="mono">{d.values.map((v) => mm(v, 4)).join(', ')}</span></li>)}</ul></>}

      {SHOWN.fingerprintCheck && <>
      <div className="label">Fingerprint check</div>
      <div className="work">
        <button disabled={asking} onClick={() => {
          setAsking(true);
          api.fingerprint(model).then(setPrint, (e: Error) => setPrint({ state: state ?? 0, lines: e.message, holds: false, complete: false, edits_left_out: false }))
            .finally(() => setAsking(false));
        }}>Check the code</button>
        {print && <span className={print.holds && print.complete ? 'good' : print.holds ? 'warn' : 'bad'}>
          {print.holds ? (print.complete ? 'holds when the part is moved and turned' : 'holds, but is not complete') : 'does not hold'}</span>}
      </div>
      {print && <>
        {isStale(print.state, state) && <div className="warn stale" id="print-stale">{STALE}</div>}
        {print.edits_left_out && <div className="warn">The code is of the part as the file gives it: the edits made here are not in it.</div>}
        <pre id="print-lines">{print.lines}</pre></>}
      </>}
      </details>
    </section>
  );
}
```
<!-- context:end -->

## Connections
- [[Round()]] - `calls` [EXTRACTED]
- [[Size()_1]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[document.tsx]] - `contains` [EXTRACTED]
- [[isStale()]] - `calls` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74