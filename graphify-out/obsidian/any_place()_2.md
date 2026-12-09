---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 320"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# any_place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:96)

```cpp
Frame3 any_place(std::mt19937_64& rng) {
  Frame3 f;
  double skew = 0.0;
  while (!make_frame({1000.0 * any(rng), 1000.0 * any(rng), 1000.0 * any(rng)},
                     {any(rng), any(rng), any(rng)}, {any(rng), any(rng), any(rng)}, f, skew)) {
  }
  return f;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[make_frame()]] - `calls` [INFERRED]
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320