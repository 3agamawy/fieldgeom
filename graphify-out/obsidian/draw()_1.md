---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:107](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:107)

```text
  const draw = async () => {
    stopSolid.current?.abort();
    const stop = (stopSolid.current = new AbortController());
    setDrawing({ state: 'running', stage: 'starting', fraction: 0, failure: '' });
    try {
      const r = solids.get(model) ?? (await finished(api.surface(model), stop.signal, setDrawing));
      if (r && !stop.signal.aborted) {
        solids.set(model, r);
        port.current?.setSolid(r);
        setSolid(r);
        const at = openedAt.get(model);
        if (at !== undefined) requestAnimationFrame(() => setTimes((t) => (t.solid ? t : { ...t, solid: performance.now() - at })));
        await learn();
      }
    } catch (e) {
      if (!stop.signal.aborted) wrong(e);
    } finally {
      if (stopSolid.current === stop) setDrawing(null);
    }
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259