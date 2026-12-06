---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 133"
location: "L411"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_133
---

# leaf_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:411](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:411)

```cpp
LeafRange leaf_range(const Program& program, std::uint32_t index, const IVec3& box) {
  const Leaf& leaf = program.leaves[index];
  LeafRange out;
  if (!is_primitive(leaf.kind)) {
    out.value = Interval::entire();
    out.lower_ok = out.upper_ok = false;
    return out;
  }
  const Placement& place = leaf.place;
  const prim::Shape shape = shape_of(leaf.kind);
  // First enclosure: the formula evaluated on the box.
  out.value = prim::range(shape, leaf.params, to_own(place, box)) * place.stretch;
  // Second: the value at the middle, give or take the distance to the farthest point of the box.
  // A distance changes by at most 1 per mm. This one does not get worse when the leaf is turned.
  const double reach = rad(box);
  if (reach > 0.0 && std::isfinite(reach)) {
    const Interval middle =
        prim::range(shape, leaf.params, to_own(place, IVec3(box.mid()))) * place.stretch;
    const Interval around = middle + Interval(-reach, reach);
    out.value =
        Interval(std::max(out.value.lo(), around.lo()), std::min(out.value.hi(), around.hi()));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[LeafRange]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[is_primitive()_1]] - `calls` [EXTRACTED]
- [[shape_of()]] - `calls` [EXTRACTED]
- [[to_own()]] - `calls` [EXTRACTED]
- [[uint32_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_133