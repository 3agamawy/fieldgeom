---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Geometry Reader"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::frame` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:76)

```cpp
// An AXIS2_PLACEMENT_3D as a frame. The axis defaults to z. The reference direction defaults to
// x, or to y when the axis runs along x, and need not be perpendicular to the axis.
bool Reader::frame(Inst placement, const Context& c, Frame3& out) {
  if (!is(placement, Ent::AXIS2_PLACEMENT_3D)) {
    diag(Severity::Error, "step.unexpected_type", placement,
         label(placement) + " stands where a placement in space is needed", std::string(kBelow));
    reported(placement);
    return false;
  }
  const Inst location = follow(placement, a_.location, kBelow);
  const Inst axis = follow_optional(placement, a_.axis, kBelow);
  const Inst ref = follow_optional(placement, a_.ref_direction, kBelow);
  if (location == kNoInst || axis == kFailed || ref == kFailed) return false;
  Vec3 origin;
  Vec3 z{0.0, 0.0, 1.0};
  Vec3 x{1.0, 0.0, 0.0};
  if (!point3(location, c, origin)) {
    unusable(placement, a_.location, location, kBelow);
    return false;
  }
  if (axis != kNoInst && !direction3(axis, z)) {
    unusable(placement, a_.axis, axis, kBelow);
    return false;
  }
  if (ref != kNoInst) {
    if (!direction3(ref, x)) {
      unusable(placement, a_.ref_direction, ref, kBelow);
      return false;
    }
  } else if (std::fabs(z.y) <= 1e-12 * std::fabs(z.x) && std::fabs(z.z) <= 1e-12 * std::fabs(z.x)) {
    x = {0.0, 1.0, 0.0};
  }
  double skew = 0.0;
  if (!make_frame(origin, z, x, out, skew)) {
    diag(
        Severity::Error, "step.invalid_geometry", placement,
        label(placement) + ": its axis or its reference direction is zero, or the two are parallel",
        std::string(kBelow));
    reported(placement);
    return false;
  }
  use(placement);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-direction3()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-follow_optional()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Context_4]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader