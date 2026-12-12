---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# drawingOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:52](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:52)

```text
function drawingOf(model: number, on: number): Drawing {
  const there = drawings.get(model);
  if (there?.on === on) return there;
  // One of the model as it was before a change is of no use any more.
  there?.stop.abort();
  // After a reload the service may still be at it, or have the finished solid: it keeps it while
  // the file is open. A solid of an earlier state is given back.
  const job = async () => {
    const mine = (await api.state()).jobs.filter((j) => j.model === model && j.kind === 'surface');
    for (const j of mine) if (j.stale) api.drop(j.id).catch(() => undefined);
    return mine.find((j) => !j.stale && j.state !== 'failed' && j.state !== 'cancelled') ?? api.surface(model);
  };
  const stop = new AbortController();
  // A picture that cannot be had is not needed: the solid follows.
  const picture = (id: number) => api.picture(id).then((r) => {
    if (d.done === undefined && !stop.signal.aborted) { d.picture = r; d.show?.(r); }
  }, () => undefined);
  const d: Drawing = {
    on, stop, pictures: 0, progress: { state: 'running', stage: 'starting', fraction: 0, failure: '' },
    solid: finished(job(), stop.signal, (p) => {
      d.progress = p;
      d.watch?.(p);
      const j = p as JobStatus;
      if ((j.pictures ?? 0) > d.pictures) {
        d.pictures = j.pictures!;
        void picture(j.id);
      }
    }, true).then((r) => { d.done = performance.now(); d.picture = undefined; return r; }),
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
- [[draw()]] - `calls` [EXTRACTED]
- [[drop()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[job()]] - `contains` [EXTRACTED]
- [[picture()_1]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252