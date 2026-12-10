---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 320"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# any_place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:64)

```cpp
Frame3 any_place(std::mt19937_64& rng, double far) {
  Frame3 f;
  double skew = 0.0;
  while (!make_frame({far * any(rng), far * any(rng), far * any(rng)},
                     {any(rng), any(rng), any(rng)}, {any(rng), any(rng), any(rng)}, f, skew)) {
  }
  return f;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[make_frame()]] - `calls` [INFERRED]
- [[mt19937_64_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320