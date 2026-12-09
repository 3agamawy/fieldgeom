---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 252"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Print()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:26](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:26)

```text
function Print({ print, name }: { print: Fingerprint; name?: string }) {
  return (
    <div className="print">
      {name && <div>{name}</div>}
      <div className="mono code">{print.code}</div>
      {!print.complete && <div className="warn">Not complete: {print.missing}</div>}
      <Fold title="Equation">{() => <pre>{print.equation}</pre>}</Fold>
    </div>
  );
}
```
<!-- context:end -->

## Connections
- [[Fold()]] - `calls` [EXTRACTED]
- [[Report()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252