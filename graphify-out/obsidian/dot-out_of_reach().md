---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L509"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .out_of_reach()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:509](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:509)

```cpp
  // Can no point that `corners` stands for have the link as its nearest, or as near as `limit`?
  static bool out_of_reach(const Link& k, const Corners& corners, const Vec3& c, double limit) {
    if (box_distance(k.arc.box, c) > limit + kStray) {
      return true;
    }
    if (!(k.arc.off < kInf)) {
      return corners.beats(c, k.arc.box);
    }
    const Vec3 chord = k.arc.to - k.arc.from;
    const double s = std::clamp(dot(c - k.arc.from, chord) / dot(chord, chord), 0.0, 1.0);
    return corners.beats(c, k.arc.from + s * chord, k.fat);
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[Corners]] - `references` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Link]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_89