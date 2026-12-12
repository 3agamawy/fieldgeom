---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:59](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:59)

```text
  // After a reload the service may still be at it, or have the finished solid: it keeps it while
  // the file is open. A solid of an earlier state is given back.
  const job = async () => {
    const mine = (await api.state()).jobs.filter((j) => j.model === model && j.kind === 'surface');
    for (const j of mine) if (j.stale) api.drop(j.id).catch(() => undefined);
    return mine.find((j) => !j.stale && j.state !== 'failed' && j.state !== 'cancelled') ?? api.surface(model);
  };
```
<!-- context:end -->

## Connections
- [[drawingOf()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252