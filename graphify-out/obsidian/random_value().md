---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# random_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:27)

```cpp
// A value with a random sign and a magnitude between 2^-30 and 2^30, now and then exactly zero.
double random_value(std::mt19937_64& rng) {
  if (rng() % 64 == 0) {
    return 0.0;
  }
  const double mag = std::ldexp(1.0 + unit(rng), static_cast<int>(rng() % 61) - 30);
  return (rng() & 1) != 0 ? mag : -mag;
}
```
<!-- context:end -->

## Connections
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_6]] - `references` [EXTRACTED]
- [[random_interval()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity