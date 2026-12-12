---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 387"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_387
---

# .operator+=()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:216](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:216)

```cpp
  Tally& operator+=(const Tally& o) {
    pixels += o.pixels;
    judged += o.judged;
    meets += o.meets;
    open += o.open;
    closed += o.closed;
    astray += o.astray;
    through += o.through;
    shown += o.shown;
    shown_wrong += o.shown_wrong;
    not_proven += o.not_proven;
    no_claim += o.no_claim;
    return *this;
  }
```
<!-- context:end -->

## Connections
- [[Tally_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_387