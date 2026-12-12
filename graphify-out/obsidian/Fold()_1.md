---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Fold()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:118](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:118)

```text
// One group of the readout, which folds. Folded, its line says the gist (`brief`).
function Fold({ id, title, brief, children }: { id: string; title: string; brief?: ReactNode; children: ReactNode }) {
  const [open, setOpen] = useState(folds[id] ?? true);
  return (
    <details id={`fold-${id}`} className="fold" open={open}
      onToggle={(e) => { folds[id] = e.currentTarget.open; setOpen(e.currentTarget.open); }}>
      <summary>{title}{!open && brief && <span className="brief"> {brief}</span>}</summary>
      <table><tbody>{children}</tbody></table>
    </details>
  );
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252