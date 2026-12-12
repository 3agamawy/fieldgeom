---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# Size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:13](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:13)

```text
function Size({ p, busy, set }: { p: Parameter; busy: boolean; set: (value: number) => void }) {
  const [typed, setTyped] = useState(String(p.value));
  useEffect(() => setTyped(String(p.value)), [p.value]);  // an undo brings the old value back
  const n = readNumber(typed);
  return (
    <form className="size" onSubmit={(e) => { e.preventDefault(); if (n !== null && n !== p.value) set(n); }}>
      <label>{p.name} <input value={typed} aria-label={p.name} onChange={(e) => setTyped(e.target.value)} /></label>
      <button disabled={busy || n === null || n === p.value}>Set</button>
    </form>
  );
}
```
<!-- context:end -->

## Connections
- [[DocumentPanel()]] - `calls` [EXTRACTED]
- [[document.tsx]] - `contains` [EXTRACTED]
- [[readNumber()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74