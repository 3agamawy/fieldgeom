---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 362"
location: "L884"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# .picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:884](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:884)

```cpp
  // The triangles so far, to be shown while the drawing goes on.
  void picture() {
    Surface p;
    p.tolerance = out_.tolerance;
    p.smallest_cell = out_.smallest_cell;
    std::vector<Triangle> copy = triangles_;
    write(p, copy);
    options_.on_round(std::move(p));
    pictured_ = true;
    last_picture_ = Clock::now();
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-write()_2]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362