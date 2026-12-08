---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 256"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# Placement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Placement` · in [[program.h]] · [include/fieldgeom/compile/program.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:46)

```cpp
// How a leaf sits in the world. The map from world coordinates to the leaf's own frame is the
// composition of every Transform and Scale node above it, each taken exactly as its numbers state
// it. The composition is carried as intervals, so `to_local` contains that exact map. A frame
// whose axes are not perfectly perpendicular shears the leaf by about 1e-16 of its size: that is
// the shape the numbers describe, and `stretch` and `back` bound what it does to distances.
struct Placement {
  bool identity = true;   // no transform above the leaf: the two frames are the same
  IAffine to_local;       // world -> the leaf's own frame
  Interval stretch{1.0};  // a world distance is an own-frame distance times a factor in here
  double g = 1.0;         // transpose(M) * M = g * (I + E), M the matrix of to_local, and
  double back = 0.0;      // the norm of E * inverse(I + E) is at most this
};
```
<!-- context:end -->

## Connections
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[back]] - `defines` [EXTRACTED]
- [[g_4]] - `defines` [EXTRACTED]
- [[identity]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[stretch_4]] - `defines` [EXTRACTED]
- [[to_local_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256