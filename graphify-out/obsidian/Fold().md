---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 252"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Fold()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:11](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:11)

```text
function Fold({ title, open = false, children, className }: { title: ReactNode; open?: boolean; children: () => ReactNode; className?: string }) {
  const [on, setOn] = useState(open);  // what is inside is made when it is opened
  return <details open={on} onToggle={(e) => setOn(e.currentTarget.open)}><summary className={className}>{title}</summary>{on && children()}</details>;
}
```
<!-- context:end -->

## Connections
- [[Places()]] - `calls` [EXTRACTED]
- [[Print()]] - `calls` [EXTRACTED]
- [[Report()_1]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252