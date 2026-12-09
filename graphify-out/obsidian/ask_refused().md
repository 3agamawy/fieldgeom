---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# ask_refused()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:409](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:409)

```cpp
// Prepares the model and asks points all around it. No answer that is given may be wrong.
Refused ask_refused(const fg::brep::Model& model, const Twin& twin, const std::string& name) {
  Refused out;
  fg::brep::Model m = model;
  fg::Diagnostics found;
  const double tolerance = fg::brep::check(m, -1.0, found).solids.at(0).measured_tolerance;
  fg::Diagnostics diagnostics;
  const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, tolerance, diagnostics);
  out.bound_only = set->info().bound_only;
  out.unbounded = set->info().unbounded;
  for (const fg::Diagnostic& d : diagnostics.items()) {
    out.said += d.code + ": " + d.message + "\n";
  }
  // The solid's own box, and when nothing bounds it, the box of its vertices.
  Box3 box = set->info().bounds;
  if (!box.is_finite()) {
    box = Box3{m.vertices.front().point, m.vertices.front().point};
    for (const fg::brep::Vertex& v : m.vertices) {
      box = hull(box, Box3{v.point, v.point});
    }
  }
  const Vec3 centre = 0.5 * (box.lo + box.hi);
  const double reach = norm(box.hi - box.lo) + 5.0;
  std::mt19937_64 rng(kSeed + 34);
  for (int i = 0; i < 3000; ++i) {
    const Vec3 p = centre + Vec3{between(rng, -reach, reach), between(rng, -reach, reach),
                                 between(rng, -reach, reach)};
    const FaceSetSample s = set->eval(p);
    if (!s.lower_ok || !s.upper_ok) {
      continue;
    }
    ++out.certified;
    const double want = plain_field(twin.g, twin.root, p);
    const fg::DistanceClass cls = twin.g.classify(twin.root);
    const bool closed_form =
        cls.inside == fg::DistanceKind::Exact && cls.outside == fg::DistanceKind::Exact;
    const bool wrong_side = std::fabs(want) > 1e-9 && ((s.value.lo() > 0.0 && want < 0.0) ||
                                                       (s.value.hi() < 0.0 && want > 0.0));
    const bool wrong_size =
        closed_form && (want < s.value.lo() - 1e-9 || want > s.value.hi() + 1e-9);
    if ((wrong_side || wrong_size) && ++out.wrong <= 3) {
      ADD_FAILURE() << name << ": a certified answer is wrong at (" << p.x << ", " << p.y << ", "
                    << p.z << "): value [" << s.value.lo() << ", " << s.value.hi() << "], twin "
                    << want;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Model_27]] - `references` [EXTRACTED]
- [[Refused_1]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[plain_field()]] - `calls` [INFERRED]
- [[string_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34