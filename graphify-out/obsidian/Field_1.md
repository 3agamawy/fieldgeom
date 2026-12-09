---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L293"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# Field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Field` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:293](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:293)

```text
// What the tool is tried in. The code for everything else falls away: what a lane could need takes
// room from the lanes next to it.
enum Field { kAloneSolid, kSolids, kDesigns, kSolidsAndDesigns };
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[kAloneSolid]] - `case_of` [EXTRACTED]
- [[kDesigns]] - `case_of` [EXTRACTED]
- [[kSolids]] - `case_of` [EXTRACTED]
- [[kSolidsAndDesigns]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131