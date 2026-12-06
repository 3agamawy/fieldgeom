---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L233"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .negate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:233](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:233)

```cpp
  Slot negate(const Slot& a) {
    out_.tape.push_back({Op::Neg, a.at, 0, Interval(0.0)});
    return {static_cast<std::uint32_t>(out_.tape.size() - 1), Box3::everything()};
  }
```
<!-- context:end -->

## Connections
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers