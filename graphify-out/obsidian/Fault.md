---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Expected Part Data"
location: "L693"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# Fault

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:693](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:693)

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
- [[at_7]] - `defines` [EXTRACTED]
- [[code_3]] - `defines` [EXTRACTED]
- [[name_23]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]
- [[written_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data