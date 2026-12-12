---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# Round()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:25](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:25)

```text
function Round({ entry, busy, edit, show }: {
  entry: RoundEntry; busy: boolean; edit: (e: RoundEdit, what: string) => void; show: (at: Vec) => void;
}) {
  const [op, setOp] = useState<RoundEdit['op']>('resize');
  const [typed, setTyped] = useState('');
  const [why, setWhy] = useState('');
  const now = roundNow(entry);
  return (
    <li className="round" data-kind={entry.kind} data-state={entry.state} data-now={entry.now.state}>
      <button className="row" title="Show where it is" onClick={() => show(entry.from)}>{roundLine(entry)}</button>
      <div className={now.tone}>{now.text}</div>
      {editable(entry) && <form onSubmit={(e) => {
        e.preventDefault();
        const asked = editOf(entry, op, typed);
        if (typeof asked === 'string') return setWhy(asked);
        setWhy('');
        edit(asked, `${op} ${entry.kind}`);
      }}>
        <select value={op} aria-label="What to do with it" onChange={(e) => { setOp(e.target.value as RoundEdit['op']); setWhy(''); }}>
          <option value="resize">resize</option><option value="move">move</option><option value="remove">remove</option>
        </select>
        {op !== 'remove' && <input value={typed} placeholder={op === 'resize' ? 'new diameter, mm' : 'by x y z, mm'}
          aria-label={op === 'resize' ? 'New diameter' : 'How far to move it'} onChange={(e) => setTyped(e.target.value)} />}
        <button disabled={busy}>Apply</button>
      </form>}
      {why && <div className="warn">{why}</div>}
    </li>
  );
}
```
<!-- context:end -->

## Connections
- [[DocumentPanel()]] - `calls` [EXTRACTED]
- [[document.tsx]] - `contains` [EXTRACTED]
- [[editOf()]] - `calls` [EXTRACTED]
- [[editable()]] - `calls` [EXTRACTED]
- [[roundLine()]] - `calls` [EXTRACTED]
- [[roundNow()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74