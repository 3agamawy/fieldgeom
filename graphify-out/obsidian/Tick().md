---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Tick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:109](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:109)

```text
function Tick({ shown, what, name, turn }: { shown: Shown; what: 'place' | 'face' | 'branch'; name: string; turn: () => void }) {
  return <button className="tick" role="checkbox" aria-checked={shown} aria-label={`Show ${name}`} title={shown === true ? 'Hide' : 'Show'} data-what={what}
    onClick={(e) => { e.preventDefault(); turn(); }}>{shown === 'mixed' ? '–' : shown ? '✓' : ''}</button>;
}
```
<!-- context:end -->

## Connections
- [[BranchTick()]] - `calls` [EXTRACTED]
- [[Faces()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107