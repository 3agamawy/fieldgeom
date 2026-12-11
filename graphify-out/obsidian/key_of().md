---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# key_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:79)

```cpp
std::string key_of(const Curve& k) {
  std::string key;
  key.reserve(160 + 24 * k.bezier.size());
  add(key, static_cast<double>(k.kind));
  add(key, k.f);
  for (const double v : {k.a, k.b, k.lo, k.hi, k.closed ? 1.0 : 0.0}) add(key, v);
  for (const Vec3& p : k.bezier) add(key, p);
  return key;
}
```
<!-- context:end -->

## Connections
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[Curve_11]] - `references` [EXTRACTED]
- [[add()_1]] - `calls` [EXTRACTED]
- [[string_68]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278