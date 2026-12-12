---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L498"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# more()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:498](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:498)

```text
  // What else the engine knows about a place on the surface: the numbers of its face, its 64-bit
  // record, and how the surface bends there. Each comes when it comes, while the spot is shown.
  const more = (s: Sample, patch: number | undefined, numbers: boolean) => {
    const put = (extra: Partial<Spot>) => setSpot((now) => (now?.sample === s ? { ...now, ...extra } : now));
    if (patch && numbers) api.face(model, patch).then((n) => put({ numbers: n }), () => undefined);
    if (patch) api.record(model, patch).then((record) => put({ record }), () => undefined);
    if (SHOWN.curvature) api.curvature(model, s.point).then((curvature) => put({ curvature }), () => undefined);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[click()_1]] - `calls` [EXTRACTED]
- [[put()_3]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252