---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1295"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# FaceSet::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1295](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1295)

```cpp
std::shared_ptr<const FaceSet> FaceSet::build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics) {
  std::shared_ptr<FaceSet> set(new FaceSet());
  set->data_ = std::make_unique<Data>();
  Data& d = *set->data_;
  d.info.tolerance = std::isfinite(tolerance) && tolerance > 0.0 ? tolerance : 0.0;
  Builder builder{model, d, diagnostics, {}, {}, {}};
  builder.run(solid);
  {
    Dump dump(model);
    dump.f64(d.info.tolerance);
    if (solid < model.solids.size()) {
      dump.solid(model.solids[solid]);
    }
    d.info.id = dump.finish();
  }

  // Which way round is the solid? A point outside the box of a solid is outside the solid. If
  // the faces say it is inside, they point into the material, and every sign is turned.
  if (d.info.closed && d.info.unbounded == 0 && !d.exact.empty() && d.info.bounds.is_finite()) {
    const Vec3 centre = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
    const double size = norm(d.info.bounds.hi - d.info.bounds.lo) + 1.0;
    const Vec3 ways[4] = {
        {0.36, 0.48, 0.8}, {-0.8, 0.36, 0.48}, {0.48, -0.8, -0.36}, {-0.6, 0.0, -0.8}};
    for (const Vec3& way : ways) {
      const FaceSetSample s = set->eval(centre + size * way);
      if (s.sign_by != SignBy::Features || !s.lower_ok || !s.upper_ok) {
        continue;
      }
      if (s.value.hi() < 0.0) {
        d.flip = -1.0;
        d.info.inside_out = true;
        const Solid& source = model.solids[solid];
        diagnostics.add(Severity::Warning, "face_set.inside_out", source.source, 0,
                        "the faces of solid " + ref(source.source) + " point into its material",
                        "it is read the other way round, as the bounded solid");
      }
      break;
    }
    Vec3 where;
    if (d.info.freeform != 0 && CrossingSearch(*set).found(where)) {
      d.info.crossing = true;
      char place[96];
      std::snprintf(place, sizeof place, "(%.6g, %.6g, %.6g)", where.x, where.y, where.z);
      const Solid& source = model.solids[solid];
      diagnostics.add(
          Severity::Warning, "face_set.crossing", source.source, 0,
          "the surface of solid " + ref(source.source) + " passes through itself, next to " + place,
          "it is read as one body: what is inside any part of it is inside. Where parts overlap, "
          "a point is at least as deep as its distance says");
    }
  }
  return set;
}
```
<!-- context:end -->

## Connections
- [[dot-CrossingSearch()]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-finish()_3]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceSet_4]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Model_26]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[ref()_1]] - `calls` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151