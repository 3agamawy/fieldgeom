---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 293"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# any_place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:61)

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
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[make_frame()]] - `calls` [INFERRED]
- [[mt19937_64_9]] - `references` [EXTRACTED]
- [[onto_itself()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[seams_elsewhere()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293