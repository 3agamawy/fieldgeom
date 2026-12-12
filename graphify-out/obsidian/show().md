---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L559"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# show()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:559](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:559)

```text
  // A place the document or a check points at: its faces chosen, a cross where it is.
  const show = (patch: number | undefined, at: Vec | undefined) => {
    if (patch !== undefined) setChosen({ part: patches[patch]?.part_index, face: patches[patch]?.face, patch });
    if (at) port.current?.setMark(at);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252