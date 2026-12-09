---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# OutlinePart

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:31](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:31)

```text
export interface OutlinePart {
  name: string;
  fingerprints: Fingerprint[];
  faces: [number, string][];  // entity number in the file, kind of surface
  edges: OutlineEdge[];
}
```
<!-- context:end -->

## Connections
- [[dot-setOutline()]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107