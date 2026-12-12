---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L563"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# leaf_eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:563](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:563)

```cpp
LeafSample leaf_eval(const Program& program, std::uint32_t index, const Vec3& p) {
  const Leaf& leaf = program.leaves[index];
  LeafSample out;
  const Placement& place = leaf.place;
  if (leaf.kind == LeafKind::FaceSet) {
    // The solid is asked at one point of its own frame: the middle of the box the world point
    // maps into. A distance changes by at most 1 per mm, so the rest of that box (the rounding
    // of the placement) widens the value by its radius.
    const IVec3 own = to_own(place, IVec3(p));
    const brep::FaceSetSample s = program.face_sets[leaf.resource]->eval(own.mid());
    out.face = s.face;
    out.lower_ok = s.lower_ok;
    out.upper_ok = s.upper_ok;
    out.has_closest = s.has_closest;
    if (place.identity) {
      out.value = s.value;
      out.closest = s.closest;
      out.gradient = s.gradient;
      return out;
    }
    const double spread = rad(own);
    out.value = (s.value + Interval(-spread, spread)) * place.stretch;
    out.closest = to_world(place, s.closest);
    const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
    IVec3 unit;
    out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
    return out;
  }
  if (leaf.kind == LeafKind::Sweep) {
    // Asked at one point of its own frame, as an imported solid is: the middle of the box the
    // world point maps into, and the rest of that box widens the value by its radius.
    const IVec3 own = to_own(place, IVec3(p));
    const sweep::SweptSample s = program.sweeps[leaf.resource]->eval(own.mid());
    out.face = s.stage * kSweepMoves + s.move;
    out.lower_ok = s.lower_ok;
    out.upper_ok = s.upper_ok;
    out.has_closest = s.has_closest;
    if (place.identity) {
      out.value = s.value;
      out.closest = s.closest;
      out.gradient = s.gradient;
      return out;
    }
    const double spread = rad(own);
    out.value = (s.value + Interval(-spread, spread)) * place.stretch;
    out.closest = to_world(place, s.closest);
    const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
    IVec3 unit;
    out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
    return out;
  }
  if (!is_primitive(leaf.kind)) {
    out.value = Interval::entire();
    out.lower_ok = out.upper_ok = out.has_closest = false;
    return out;
  }
  const prim::Sample s = prim::eval(shape_of(leaf.kind), leaf.params, to_own(place, IVec3(p)));
  out.face = s.face;
  if (place.identity) {
    out.value = s.value;
    out.closest = s.closest;
    out.gradient = s.gradient;
    return out;
  }
  out.value = s.value * place.stretch;
  out.closest = to_world(place, s.closest);
  // The gradient of f(M p + c) is transpose(M) times the gradient of f.
  const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
  IVec3 unit;
  out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-transposed()_1]] - `calls` [INFERRED]
- [[LeafSample]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[is_primitive()_1]] - `calls` [EXTRACTED]
- [[shape_of()_1]] - `calls` [EXTRACTED]
- [[to_own()]] - `calls` [EXTRACTED]
- [[to_world()]] - `calls` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27