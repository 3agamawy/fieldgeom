---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Reader Test Helpers"
location: "L682"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Test_Helpers
---

# Fault

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:682](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:682)

```cpp
struct Fault {
  const char* name;
  const char* written;
  const char* code;
  std::uint64_t at;  // the instance that reports it. 0: the curve
};
```
<!-- context:end -->

## Connections
- [[at_2]] - `defines` [EXTRACTED]
- [[code_3]] - `defines` [EXTRACTED]
- [[name_15]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_11]] - `references` [EXTRACTED]
- [[written]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Test_Helpers