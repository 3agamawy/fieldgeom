---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# learn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:131](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:131)

```text
  // Names for the faces that a new result numbers.
  const learn = async (): Promise<void> => {
    const from = known.current;
    const more = await api.patches(model, from);
    if (from !== known.current) return learn();  // another result was quicker
    known.current += more.length;
    if (more.length) setPatches((list) => [...list, ...more]);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[click()_1]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259