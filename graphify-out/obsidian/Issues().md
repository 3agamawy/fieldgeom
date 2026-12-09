---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 252"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Issues()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:16](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:16)

```text
function Issues({ list }: { list: Issue[] }) {
  return <>{list.slice(0, 300).map((d, i) => (
    <div key={i} className="issue">
      <span className={d.severity === 'info' ? 'dim' : d.severity === 'warning' ? 'warn' : 'bad'}>{d.severity === 'info' ? 'note' : d.severity}</span>{' '}
      {d.message}{d.effect && <span className="dim"> {d.effect}</span>}
      <div className="dim mono">{d.code}{d.id ? ` #${d.id}` : ''}</div>
    </div>
  ))}{list.length > 300 && <p className="dim">and {list.length - 300} more</p>}</>;
}
```
<!-- context:end -->

## Connections
- [[Report()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252