---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Case

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:122)

```cpp
struct Case {
  Stretch st;
  double t0 = 0.0;
  double span = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Stretch]] - `references` [EXTRACTED]
- [[expect_nearest()]] - `references` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[random_case()]] - `references` [EXTRACTED]
- [[span_14]] - `defines` [EXTRACTED]
- [[st]] - `defines` [EXTRACTED]
- [[t0_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders