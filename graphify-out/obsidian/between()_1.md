---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 332"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:64)

```cpp
fg::dfm::Clearance between(const Part& a, const Part& b, double tolerance) {
  fg::dfm::ClearanceOptions how;
  how.tolerance = tolerance;
  return fg::dfm::clearance(a.body(), b.body(), how, fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[Clearance_1]] - `references` [EXTRACTED]
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[dfm_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332