---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# nearby()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:204](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:204)

```cpp
FG_HD Near nearby(std::uint32_t head, const float* v, V3 p) {
  Near o;
  o.y = {0.0F, 0.0F, 0.0F};
  o.dist = kFar;
  o.w = 0.0F;
  const std::uint32_t kind = head & 15U;
  const std::uint32_t flags = head >> 4;
  if (kind == kLine) {
    const V3 x = p - v3(v);
    const V3 d = v3(v + 3);
    float s = dot(d, x);
    if (s < v[6]) {
      if ((flags & kPastStart) == 0U) {
        return o;
      }
      s = v[6];
    } else if (s > v[7]) {
      if ((flags & kPastEnd) == 0U) {
        return o;
      }
      s = v[7];
    }
    o.y = x - s * d;
    o.dist = norm(o.y);
    o.w = dot(o.y, v3(v + 8));
  } else if (kind == kCircle) {
    const V3 z = v3(v + 3);
    const std::uint32_t arc = flags & kArcMask;
    if (arc != 0U) {
      // Each end cuts space with the plane through it and the axis.
      const V3 y0 = p - v3(v + 14);
      const V3 y1 = p - v3(v + 20);
      const bool a = dot(y0, v3(v + 11)) >= 0.0F;
      const bool b = dot(y1, v3(v + 17)) >= 0.0F;
      if (!(arc == kArcMinor ? a && b : (arc == kArcHalf ? a : a || b))) {
        const float s0 = dot(y0, y0);
        const float s1 = dot(y1, y1);
        const bool first = s0 <= s1;
        if ((flags & (first ? kPastStart : kPastEnd)) == 0U) {
          return o;
        }
        // From the axis to that end.
        const V3 out = first ? cross(v3(v + 11), z) : cross(z, v3(v + 17));
        o.y = first ? y0 : y1;
        o.dist = root(first ? s0 : s1);
        o.w = v[9] * dot(o.y, out) + v[10] * dot(o.y, z);
        return loosened(flags, o);
      }
    }
    const Radial c = radial(v, p, (flags & kDirect) != 0U);
    const float h = v[8] + c.up;
    o.y = c.m * unit_of(c) + h * z;
    o.dist = root(c.m * c.m + h * h);
    o.w = v[9] * c.m + v[10] * h;
  } else if (kind == kPoint) {
    o.y = p - v3(v);
    o.dist = norm(o.y);
    o.w = dot(o.y, v3(v + 3));
  } else {
    const float dx = larger(larger(v[0] - p.x, p.x - v[3]), 0.0F);
    const float dy = larger(larger(v[1] - p.y, p.y - v[4]), 0.0F);
    const float dz = larger(larger(v[2] - p.z, p.z - v[5]), 0.0F);
    o.dist = root(dx * dx + dy * dy + dz * dz);
  }
  return loosened(flags, o);
}
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[cross()_4]] - `calls` [EXTRACTED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[larger()]] - `calls` [EXTRACTED]
- [[loosened()]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [EXTRACTED]
- [[radial()_1]] - `calls` [EXTRACTED]
- [[root()_1]] - `calls` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]
- [[unit_of()]] - `calls` [EXTRACTED]
- [[v3()]] - `calls` [EXTRACTED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86