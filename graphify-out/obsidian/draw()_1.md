---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:137](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:137)

```text
  const draw = async () => {
    const d = drawingOf(model);
    d.watch = setDrawing;
    if (!d.done) setDrawing(d.progress);
    try {
      const r = await d.solid;
      if (r && port.current) {
        port.current.setSolid(r);
        setSolid(r);
        const at = openedAt.get(model);
        if (at !== undefined) setTimes((t) => ({ ...t, solid: d.done! - at }));
        await learn();
      }
    } catch (e) {
      if (port.current && !d.stop.signal.aborted) wrong(e);
    } finally {
      if (port.current) setDrawing(null);
    }
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[drawingOf()]] - `calls` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259