---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# away_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:146)

```cpp
// What a solid would state at least of every point of `q`, told from its box alone: above 0, all
// of `q` is certainly outside it. 0 when the box does not tell.
double away_from(const Program& program, const compile::Leaf& leaf, const IVec3& q) {
  if (leaf.kind != compile::LeafKind::FaceSet || !leaf.bounds.is_finite()) {
    return 0.0;
  }
  const brep::FaceSetInfo& solid = program.face_sets[leaf.resource]->info();
  if (!solid.closed || solid.crossing || solid.bound_only != 0 || solid.unbounded != 0) {
    return 0.0;  // it may have more to say than how far it is
  }
  const Interval at[3] = {q.x, q.y, q.z};
  const double lo[3] = {leaf.bounds.lo.x, leaf.bounds.lo.y, leaf.bounds.lo.z};
  const double hi[3] = {leaf.bounds.hi.x, leaf.bounds.hi.y, leaf.bounds.hi.z};
  double sum = 0.0;
  double reach = 1.0;
  for (int i = 0; i < 3; ++i) {
    const double d = std::max({0.0, lo[i] - at[i].hi(), at[i].lo() - hi[i]});
    sum += d * d;
    reach += std::max({-lo[i], hi[i], -at[i].lo(), at[i].hi()});
  }
  // Less what its answer is widened by for the gaps of its file and for rounding.
  const double less = 4.0 * solid.tolerance * leaf.place.stretch.hi() + 1e-11 * reach;
  const double away = std::sqrt(sum) - less;
  return away > 0.0 ? away : 0.0;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Leaf_20]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[witness()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51