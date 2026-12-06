---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L239"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .transform_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:239](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:239)

```cpp
  // The map from the coordinates a Transform node sits in to those of its input.
  bool transform_of(const Node& n, IAffine& out) {
    double v[12];
    for (std::size_t i = 0; i < n.args.size(); ++i) {
      v[i] = g_.value(n.args[i]);
    }
    if (n.args.size() == 3) {
      out = IAffine{};
      out.c = IVec3(Vec3{-v[0], -v[1], -v[2]});
      return true;
    }
    const Frame3 frame{
        {v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
    const double off = orthonormality_error(frame);
    if (!(off <= kFrameTolerance)) {
      error(n, "compile.frame",
            describe(n) +
                ": its three axes must have length 1 and be perpendicular to each "
                "other, but they are off by " +
                number(off),
            "The shape cannot be built. Give the axes with full precision.");
      return false;
    }
    out = world_to_frame(frame);
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[describe()_2]] - `calls` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[world_to_frame()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers