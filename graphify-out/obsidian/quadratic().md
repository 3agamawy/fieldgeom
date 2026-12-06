---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# quadratic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:217)

```cpp
// A x^2 + 2 B x + C = 0 for x > 0. False when a root cannot be placed. A root that may be 0 is
// one: with `at_zero` it is left out and reported there instead.
bool quadratic(const Interval& A, const Interval& B, const Interval& C, std::vector<Interval>& x,
               bool* at_zero) {
  if (!(A.lo() > 0.0 || A.hi() < 0.0)) {
    return false;
  }
  const Interval disc = sqr(B) - A * C;
  if (disc.hi() < 0.0) {
    return true;
  }
  if (!(disc.lo() > 0.0)) {
    return false;
  }
  const Interval root = sqrt(disc);
  for (const Interval& r : {(-B - root) / A, (-B + root) / A}) {
    if (r.lo() > 0.0) {
      x.push_back(r);
    } else if (!(r.hi() < 0.0)) {
      if (at_zero == nullptr) {
        return false;
      }
      *at_zero = true;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[ray_hits()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[vector_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry