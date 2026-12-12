---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1584"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# FaceSet::build_with()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build_with` · in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1584](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1584)

```cpp
std::shared_ptr<const FaceSet> FaceSet::build_with(const Model& model, std::uint32_t solid,
                                                   double tolerance, const ModelCheck* check,
                                                   Diagnostics& diagnostics,
                                                   const FaceSetOptions& options) {
  std::shared_ptr<FaceSet> set(new FaceSet());
  set->data_ = std::make_unique<Data>();
  Data& d = *set->data_;
  d.info.tolerance = std::isfinite(tolerance) && tolerance > 0.0 ? tolerance : 0.0;
  Builder builder{model, d, diagnostics, {}, {}, {}};
  builder.run(solid);
  // The gap of each face (docs/specs/P2.md, section 14): never more than the solid's largest,
  // and that where it is not known.
  std::vector<double> gaps(d.faces.size(), d.info.tolerance);
  for (std::uint32_t i = 0; i < d.faces.size(); ++i) {
    const PFace& f = d.faces[i];
    const double g = check != nullptr ? face_gap(model, *check, f.model_face) : d.info.tolerance;
    gaps[i] = g >= 0.0 && g < d.info.tolerance ? g : d.info.tolerance;
    if (gaps[i] > 0.0) {
      d.loose.push_back({gaps[i], f.boxed ? f.box : Box3::everything(), i});
    }
  }
  std::stable_sort(d.loose.begin(), d.loose.end(),
                   [](const Data::Loose& x, const Data::Loose& y) { return x.gap > y.gap; });
  {
    Dump dump(model);
    dump.f64(d.info.tolerance);
    if (solid < model.solids.size()) {
      dump.solid(model.solids[solid]);
    }
    if (check != nullptr) {
      for (const double g : gaps) {
        dump.f64(g);
      }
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
      const FaceSetSample s = set->eval(centre + size * way, {true, false, true, false});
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
    const bool look = options.overlap == OverlapCheck::All || d.info.freeform != 0;
    if (look && CrossingSearch(*set, model).found(where)) {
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
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-finish()_3]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[face_gap()]] - `calls` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[ref()_1]] - `calls` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151