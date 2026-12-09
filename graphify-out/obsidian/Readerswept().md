---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 152"
location: "L549"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# Reader::swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::swept` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:549](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:549)

```cpp
bool Reader::swept(Inst s, std::string_view face_text, brep::Surface& out) {
  const Inst c = follow(s, a_.swept_curve, kNoSurface);
  if (c == kNoInst) return false;
  if (bool same = true;
      is(c, Ent::TRIMMED_CURVE) && flag(get(c, a_.trimmed_sense), same) && !same) {
    diag(Severity::Warning, "step.unsupported_surface", s,
         label(s) +
             " sweeps a curve that is trimmed against its own direction: it is the surface "
             "of " +
             std::string(face_text),
         std::string(kNoSurface));
    return false;
  }
  Vec3 z;
  if (out.kind == brep::SurfaceKind::Extrusion) {
    const Inst v = follow(s, a_.extrusion_axis, kNoSurface);
    const Inst d =
        v != kNoInst && is(v, Ent::VECTOR) ? follow(v, a_.vector_orientation, kNoSurface) : kNoInst;
    if (d == kNoInst || !direction3(d, z)) {
      if (v != kNoInst) unusable(s, a_.extrusion_axis, v, kNoSurface);
      return false;
    }
    use(v);
  } else {
    const Inst a = follow(s, a_.axis_position, kNoSurface);
    if (a == kNoInst) return false;
    const Inst at = follow(a, a_.location, kNoSurface);
    const Inst d = is(a, Ent::AXIS1_PLACEMENT) ? follow_optional(a, a_.axis1, kNoSurface) : kNoInst;
    z = {0.0, 0.0, 1.0};  // what the standard says for an axis without a direction
    if (!is(a, Ent::AXIS1_PLACEMENT) || at == kNoInst || !point3(at, *ctx_, out.frame.origin) ||
        (d != kNoInst && !direction3(d, z))) {
      unusable(s, a_.axis_position, a, kNoSurface);
      return false;
    }
    use(a);
  }
  const double len = norm(z);
  if (!(len > 0.0) || !std::isfinite(len)) {
    diag(Severity::Error, "step.invalid_geometry", s, label(s) + " has a direction of length zero",
         std::string(kNoSurface));
    return false;
  }
  out.frame.z = z / len;
  out.frame.x = any_perpendicular(out.frame.z);
  out.frame.y = cross(out.frame.z, out.frame.x);
  out.curve = curve_at(c, "surface #" + std::to_string(id(s)));
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-curve_at()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-direction3()]] - `calls` [EXTRACTED]
- [[dot-flag()_1]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-follow_optional()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Surface_9]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[string_view_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152