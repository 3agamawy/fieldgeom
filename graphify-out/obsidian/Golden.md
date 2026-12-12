---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 294"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# Golden

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:72)

```cpp
struct Golden {
  const char* file;
  const char* hash;
  // With glibc, where that differs. The field takes sin and atan from the C library. Measured on
  // 2026-12-11: for the slope of the cone in milled_part the Windows library's sin(atan(-1)) is
  // one bit off the correctly rounded value, and the Linux build gives another surface for that
  // one example. It is stored here, so that the Linux build still sees every change.
  const char* glibc_hash = nullptr;
};
```
<!-- context:end -->

## Connections
- [[file_1]] - `defines` [EXTRACTED]
- [[glibc_hash]] - `defines` [EXTRACTED]
- [[hash_2]] - `defines` [EXTRACTED]
- [[surface_golden_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294