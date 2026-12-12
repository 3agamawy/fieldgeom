---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L857"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .answer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::answer` · in [[patch.cpp]] · [src/brep/patch.cpp:857](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:857)

```cpp
  PatchFoot answer() const {
    PatchFoot out;
    bool agree = true;
    for (const Found& f : found()) {
      if (f.lo > best_) {
        continue;
      }
      const bool first = !(out.lo < kInf);
      agree = agree && f.side != 0 && (first || f.side == out.side);
      out.side = f.side;
      out.lo = std::min(out.lo, f.lo);
      if (first || f.hi < out.hi) {
        out.hi = f.hi;
        out.at = f.at;
        out.normal = f.normal;
        out.u = f.u;
        out.v = f.v;
      }
    }
    if (!agree) {
      out.side = 0;
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-found()]] - `calls` [INFERRED]
- [[dot-run()_18]] - `calls` [EXTRACTED]
- [[PatchFoot]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153