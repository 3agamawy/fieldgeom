---
source_file: "tests/spline_test.cpp"
type: "code"
community: "B-spline Forms"
location: "L682"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-spline_Forms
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
- [[at_3]] - `defines` [EXTRACTED]
- [[code_4]] - `defines` [EXTRACTED]
- [[name_21]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_23]] - `references` [EXTRACTED]
- [[written_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-spline_Forms