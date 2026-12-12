---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 240"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# forget()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:44](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:44)

```text
export const forget = (model: number) => {
  closed.add(model);
  drawings.get(model)?.stop.abort(CLOSED);
  drawings.delete(model);
  kept.delete(model);
  timings.forget(model);
};
```
<!-- context:end -->

## Connections
- [[app.tsx]] - `imports` [EXTRACTED]
- [[close()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240