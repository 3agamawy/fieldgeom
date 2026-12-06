---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:21)

```cpp
double unit(std::mt19937_64& rng) {
  // 53 random bits: the same sequence on every compiler, unlike the standard distributions.
  return static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
}
```
<!-- context:end -->

## Connections
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_6]] - `references` [EXTRACTED]
- [[pick()]] - `calls` [EXTRACTED]
- [[random_value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity