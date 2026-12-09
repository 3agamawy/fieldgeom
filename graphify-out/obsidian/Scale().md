---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# Scale()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:23](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:23)

```text
function Scale({ colours, ticks, title }: { colours: string[]; ticks: string[]; title: string }) {
  const box = useRef<HTMLDivElement>(null);
  const ramp = colours.join(', ');
  useEffect(() => { box.current!.style.background = `linear-gradient(to right, ${ramp})`; }, [ramp]);
  return <div className="scale"><div>{title}</div><div ref={box} className="ramp" /><div className="ticks">{ticks.map((t, i) => <span key={i}>{t}</span>)}</div></div>;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259