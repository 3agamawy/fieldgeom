---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L636"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# leaf_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:636](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:636)

```cpp
LeafRange leaf_range(const Program& program, std::uint32_t index, const IVec3& box) {
  const Leaf& leaf = program.leaves[index];
  LeafRange out;
  const Placement& place = leaf.place;
  if (leaf.kind == LeafKind::FaceSet) {
    // The distance at the middle of the box, give or take the way to its farthest point. That
    // holds for the true distance whatever the solid is made of, but only when the middle has a
    // certified answer: otherwise nothing is said about the box.
    out.value = Interval::entire();
    out.lower_ok = out.upper_ok = false;
    const IVec3 own = to_own(place, box);
    const double reach = rad(own);
    if (!std::isfinite(reach)) {
      return out;
    }
    const brep::FaceSetSample s = program.face_sets[leaf.resource]->eval(own.mid());
    if (s.lower_ok || s.upper_ok) {
      // An answer may hold on one side only, where a surface passes through itself.
      const Interval near = (s.value + Interval(-reach, reach)) * place.stretch;
      constexpr double kInf = std::numeric_limits<double>::infinity();
      out.value = Interval(s.lower_ok ? near.lo() : -kInf, s.upper_ok ? near.hi() : kInf);
      out.lower_ok = s.lower_ok;
      out.upper_ok = s.upper_ok;
    }
    return out;
  }
  if (leaf.kind == LeafKind::Sweep) {
    // The value encloses the field over the box on both ends. Which end also bounds the true
    // distance is what the two marks say.
    const sweep::SweptRange r = program.sweeps[leaf.resource]->range(to_own(place, box));
    out.value = place.identity ? r.value : r.value * place.stretch;
    out.lower_ok = r.lower_ok;
    out.upper_ok = r.upper_ok;
    return out;
  }
  if (!is_primitive(leaf.kind)) {
    out.value = Interval::entire();
    out.lower_ok = out.upper_ok = false;
    return out;
  }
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
- [[shape_of()_1]] - `calls` [EXTRACTED]
- [[to_own()]] - `calls` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27