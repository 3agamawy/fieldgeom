---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 353"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# is()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise_test.cpp]] · [tests/recognise_test.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:84)

```cpp
bool is(const RoundFeature& f, const Made& m) {
  const auto near = [](double a, double b) { return std::abs(a - b) <= 1e-9; };
  if (f.kind != m.kind) return false;
  if (!near(f.from.x, m.x) || !near(f.from.y, m.y) || !near(f.to.x, m.x) || !near(f.to.y, m.y)) {
    return false;
  }
  if (!near(f.radius, m.radius) || !near(f.radius_to, m.radius_to)) return false;
  // A through hole may run either way.
  const bool as_made = near(f.from.z, m.z_from) && near(f.to.z, m.z_to);
  const bool turned = near(f.from.z, m.z_to) && near(f.to.z, m.z_from);
  return as_made || (m.through && turned);
}
```
<!-- context:end -->

## Connections
- [[Made_1]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[TEST()_30]] - `calls` [EXTRACTED]
- [[recognise_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353