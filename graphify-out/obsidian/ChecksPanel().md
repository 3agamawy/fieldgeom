---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# ChecksPanel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:132](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:132)

```text
// Questions about making the part: each is one job of the engine, and its answer stays, marked,
// when the model changes.
export function ChecksPanel({ model, state, check, checking, run, cancel, choose }: {
  model: number; state: number | undefined; check: Check | null; checking: Progress | null;
  run: (request: DfmRequest) => void; cancel: () => void; choose: (patch: number | undefined, at: Vec | undefined) => void;
}) {
  const [kind, setKind] = useState<DfmRequest['check']>('walls');
  const [typed, setTyped] = useState('2');
  const [way, setWay] = useState(0);
  const [other, setOther] = useState(0);
  const [others, setOthers] = useState<ModelState[]>([]);
  const [why, setWhy] = useState('');
  // The other open files: a second body for a clearance, or a fixture in a tool's way.
  const look = () => api.state().then((s) => setOthers(s.models.filter((m) => m.id !== model && m.state === 'succeeded')), () => undefined);
  useEffect(() => { void look(); }, [model]);
  const ask = () => {
    const n = readNumber(typed);
    const size = n !== null && n > 0;
    setWhy('');
    if (kind === 'walls') return size ? run({ check: kind, under: n }) : setWhy('Type a thickness in mm, above 0.');
    if (kind === 'corners') return size ? run({ check: kind, tool_radius: n, way: WAYS[way]!.way }) : setWhy('Type the radius of the tool in mm, above 0.');
    if (kind === 'reach') return run(other ? { check: kind, way: WAYS[way]!.way, other } : { check: kind, way: WAYS[way]!.way });
    return other ? run({ check: kind, other }) : setWhy('Open the other body as a second file, and choose it here.');
  };
  return (
    <section id="checks">
      <h2>Checks for making it</h2>
      <form className="check" onSubmit={(e) => { e.preventDefault(); ask(); }}>
        <select value={kind} aria-label="What to check" onChange={(e) => { setKind(e.target.value as DfmRequest['check']); setWhy(''); }}>
          <option value="walls">walls thinner than</option>
          <option value="corners">inside corners against a tool of radius</option>
          <option value="reach">what a tool reaches</option>
          <option value="clearance">clearance to another body</option>
        </select>
        {(kind === 'walls' || kind === 'corners') && <><input value={typed} aria-label={kind === 'walls' ? 'Thickness' : 'Tool radius'} onChange={(e) => setTyped(e.target.value)} /> mm</>}
        {(kind === 'corners' || kind === 'reach') && <select value={way} aria-label="Where the tool comes from" onChange={(e) => setWay(Number(e.target.value))}>
          {WAYS.map((w, i) => <option key={i} value={i}>{w.name}</option>)}</select>}
        {(kind === 'reach' || kind === 'clearance') && <select value={other} aria-label="The other body" onFocus={() => void look()} onChange={(e) => setOther(Number(e.target.value))}>
          <option value={0}>{kind === 'reach' ? 'nothing in the way' : 'choose the other body'}</option>
          {others.map((m) => <option key={m.id} value={m.id}>{m.name}</option>)}</select>}
        <button disabled={checking !== null}>Check</button>
      </form>
      {why && <div className="warn">{why}</div>}
      {checking && <div className="work"><span>Checking: {checking.stage}</span><progress value={checking.fraction} max={1} /><button onClick={cancel}>Cancel</button></div>}
      {check && <div id="check-answer">
        {isStale(check.madeOn, state) && <div className="warn stale" id="check-stale">{STALE}</div>}
        {dfmLines(check.answer, check.faces).map((line, i) => (line.patch !== undefined || line.at
          ? <button key={i} className={`row ${line.tone}`} onClick={() => choose(line.patch, line.at)}>{line.text}</button>
          : <div key={i} className={line.tone}>{line.text}</div>))}
      </div>}
    </section>
  );
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[ask()_7]] - `contains` [EXTRACTED]
- [[dfmLines()]] - `calls` [EXTRACTED]
- [[document.tsx]] - `contains` [EXTRACTED]
- [[isStale()]] - `calls` [EXTRACTED]
- [[look()_2]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74