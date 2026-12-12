---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# curvature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:203](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:203)

```cpp
Curvature curvature(const compile::Program& program, const Vec3& p, double reach) {
  Curvature out;
  if (program.tape.empty() || !is_finite(p)) return refuse(out, "there is no shape or no point");
  const eval::Detail at = eval::evaluate(program, p);
  out.status = at.sample.status;
  out.patch = at.sample.patch;
  out.off = std::abs(at.sample.value);
  if (at.sample.status == eval::Status::Unknown || at.sample.patch.none()) {
    return refuse(out, "the field has no answer at the point");
  }
  if (!(std::abs(at.sample.value) <= reach + at.sample.error_bound)) {
    return refuse(out, "the point is not on the surface");
  }
  // The point of the surface next to p.
  const Vec3 on = at.has_closest ? at.closest.mid() : p - at.sample.value * at.sample.gradient;
  out.point = on;

  const FaceGeometry face = face_geometry(program, at.sample.patch);
  // Without a closed form the piece is still needed, for the differences below.
  if (!face.piece) return refuse(out, face.why);
  const std::uint32_t leaf_index = face.leaf;
  const compile::Leaf& leaf = program.leaves[leaf_index];
  const Own own(leaf.place);

  // The piece's own distance at the point. Its gradient says on which side its material lies,
  // and its value is the level the piece is cut at: 0, or the size of an offset above it.
  const compile::LeafSample mine = compile::leaf_eval(program, leaf_index, on);
  const Vec3 n = unit(mine.gradient);
  if (!(norm(n) > 0.5) || !std::isfinite(mine.value.mid())) {
    return refuse(out, "the winning piece has no direction at the point");
  }
  const bool flipped = dot(at.sample.gradient, n) < 0.0;  // the piece is cut away, not added
  const double level = mine.value.mid();
  const auto give = [&](double k1, const Vec3& d1, double k2, const Vec3& d2) {
    out.found = true;
    out.normal = flipped ? -1.0 * n : n;
    if (flipped) {
      out.k1 = -k2;
      out.d1 = d2;
      out.k2 = -k1;
      out.d2 = d1;
    } else {
      out.k1 = k1;
      out.d1 = d1;
      out.k2 = k2;
      out.d2 = d2;
    }
  };

  const bool same_face = compile::patch_of(leaf, mine.face).bits == at.sample.patch.bits;
  if (face.found && same_face) {
    const Vec3 foot_own = own.point(on - level * n);
    const Vec3 n_own = own.way(n);
    const brep::SurfaceCurvature c = brep::curvature(face.surface, foot_own, n_own);
    // The closed form holds where the nearest place lies inside the smooth face: there the
    // piece's gradient is the face's normal. Beside an edge it is not.
    if (c.found && dot(c.normal, n_own) >= 1.0 - 1e-9) {
      // The surface through the point is the face moved out by the level: 1/k grows by it.
      const double v = level / own.stretch;
      const double s1 = 1.0 + v * c.k1;
      const double s2 = 1.0 + v * c.k2;
      if (!(s1 > 0.0) || !(s2 > 0.0)) {
        return refuse(out, "the offset is past the middle of the face's curvature");
      }
      out.by = c.closed_form ? CurvatureBy::ClosedForm : CurvatureBy::SecondDerivatives;
      out.evaluations = 1;
      give(c.k1 / s1 / own.stretch, own.way_back(c.d1), c.k2 / s2 / own.stretch,
           own.way_back(c.d2));
      return out;
    }
  }

  // Differences of the one piece's gradient, on the plane square to it.
  Vec3 t[2];
  basis(n, t[0], t[1]);
  const Vec3 size = program.bounds.hi - program.bounds.lo;
  const double whole = std::isfinite(norm(size)) ? norm(size) : 100.0;
  const double h = std::clamp(1e-6 * whole, 1e-5, 1e-2);
  double a[2][2] = {};
  for (int j = 0; j < 2; ++j) {
```
*… 31 more lines: [src/query/curvature.cpp:203-313](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:203)*
<!-- context:end -->

## Connections
- [[10. Curvature and creases_1]] - `references` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-none()]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[basis()_3]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curvature()_2]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[face_geometry()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[refuse()_1]] - `calls` [EXTRACTED]
- [[unit()_10]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56