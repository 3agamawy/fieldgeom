---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::run` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:101)

```cpp
  const char* run(std::span<const BoundaryRun> runs) {
    for (const BoundaryRun& r : runs) {
      pieces_.clear();
      if (const char* why = follow(r)) {
        return why;
      }
      for (std::vector<Sample>& piece : pieces_) {
        if (piece.size() >= 2) {
          add(piece);
        }
      }
    }
    return join();
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_14]] - `calls` [EXTRACTED]
- [[dot-follow()_1]] - `calls` [EXTRACTED]
- [[dot-join()_3]] - `calls` [EXTRACTED]
- [[BoundaryRun]] - `references` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155