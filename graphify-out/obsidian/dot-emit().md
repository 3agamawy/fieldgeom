---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .emit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:230](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:230)

```cpp
  Slot emit(Op op, const Slot& a, const Slot& b, const Box3& box) {
    out_.tape.push_back({op, a.at, b.at, Interval(0.0)});
    return {static_cast<std::uint32_t>(out_.tape.size() - 1), box};
  }
```
<!-- context:end -->

## Connections
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Op_5]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27