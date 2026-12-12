---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:241](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:241)

```text
  const draw = async (on: number) => {
    const d = drawingOf(model, on);
    d.watch = setDrawing;
    // The triangles so far, while the drawing goes on.
    d.show = (r) => {
      if (!port.current) return;
      port.current.setSolid(r);
      setTimes(timings.mark(model, 'picture', performance.now()));
      void learn();
    };
    if (d.picture && d.done === undefined) d.show(d.picture);
    if (!d.done) setDrawing(d.progress);
    try {
      const r = await d.solid;
      if (r && port.current && drawings.get(model) === d) {
        port.current.setSolid(r);
        setSolid(r);
        setTimes(timings.mark(model, 'solid', d.done!));
        await learn();
      }
    } catch (e) {
      if (port.current && !d.stop.signal.aborted) wrong(e);
    } finally {
      if (port.current && (drawings.get(model) ?? d) === d) setDrawing(null);
    }
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[drawingOf()]] - `calls` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252