---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 4"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# drawingOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:39](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:39)

```text
function drawingOf(model: number): Drawing {
  const there = drawings.get(model);
  if (there) return there;
  // After a reload the service may still be at it, or have the finished solid: it keeps it while
  // the file is open.
  const job = async () =>
    (await api.state()).jobs.find((j) => j.model === model && j.kind === 'surface' && j.state !== 'failed' && j.state !== 'cancelled')
    ?? api.surface(model);
  const stop = new AbortController();
  const d: Drawing = {
    stop, progress: { state: 'running', stage: 'starting', fraction: 0, failure: '' },
    solid: finished(job(), stop.signal, (p) => { d.progress = p; d.watch?.(p); }, true).then(
      (r) => { d.done = performance.now(); return r; }),
  };
  drawings.set(model, d);
  // One that was cancelled or failed starts anew when it is asked for again.
  const drop = () => { if (drawings.get(model) === d) drawings.delete(model); };
  d.solid.then((r) => { if (!r) drop(); }, drop);
  return d;
}
```
<!-- context:end -->

## Connections
- [[7. Tabs keep their view, and finished solids survive a reload]] - `references` [INFERRED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[drop()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[job()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4