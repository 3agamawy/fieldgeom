---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L119"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_211
---

# nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:119)

```cpp
// The point of a body's surface next to p, and how far off the stated place may be. False: the
// field does not name one.
bool nearest(const Body& body, const Vec3& p, Vec3& on, double& slack) {
  const eval::Detail d = eval::evaluate(*body.program, p);
  if (!d.has_closest) return false;
  on = d.closest.mid();
  const Vec3 half = 0.5 * (Vec3{d.closest.x.hi(), d.closest.y.hi(), d.closest.z.hi()} -
                           Vec3{d.closest.x.lo(), d.closest.y.lo(), d.closest.z.lo()});
  slack = norm(half);
  return is_finite(on) && std::isfinite(slack);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Body_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[clearance()]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_211