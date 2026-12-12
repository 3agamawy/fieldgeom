---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Swatch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:99](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:99)

```text
function Swatch({ colour, children }: { colour: string; children: ReactNode }) {
  const box = useRef<HTMLSpanElement>(null);
  useEffect(() => { box.current!.style.background = colour; }, [colour]);
  return <span className="swatch"><span ref={box} />{children}</span>;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252