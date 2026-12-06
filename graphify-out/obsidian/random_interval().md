---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# random_interval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:35)

```cpp
Interval random_interval(std::mt19937_64& rng) {
  const double a = random_value(rng);
  if (rng() % 8 == 0) {
    return Interval(a);
  }
  // Mostly narrow intervals, as in use, and some wide ones that straddle zero.
  const double b = rng() % 4 == 0 ? random_value(rng) : a + std::ldexp(random_value(rng), -20);
  return Interval(std::fmin(a, b), std::fmax(a, b));
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_6]] - `references` [EXTRACTED]
- [[random_value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity