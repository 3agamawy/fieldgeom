---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# sweep_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:46)

```cpp
Sweep sweep_of(double span) {
  if (span >= 2.0 * kPi) {
    return Sweep::Full;
  }
  return span < kPi ? Sweep::Minor : (span > kPi ? Sweep::Major : Sweep::Half);
}
```
<!-- context:end -->

## Connections
- [[Sweep_2]] - `references` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[make_stretch()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders