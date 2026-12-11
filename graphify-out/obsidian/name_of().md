---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# name_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:206)

```cpp
const char* name_of(IntervalOp op) {
  static const char* const kNames[] = {"add", "sub", "mul", "div", "sqrt"};
  return kNames[static_cast<int>(op)];
}
```
<!-- context:end -->

## Connections
- [[IntervalOp]] - `references` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95