---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L12"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Fold()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:12](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:12)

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
- [[Prints()]] - `calls` [EXTRACTED]
- [[Report()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107