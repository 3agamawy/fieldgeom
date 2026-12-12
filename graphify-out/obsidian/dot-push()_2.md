---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L456"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .push()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:456](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:456)

```cpp
  Slot push(const Leaf& leaf) {
    out_.leaves.push_back(leaf);
    out_.tape.push_back(
        {Op::Leaf, static_cast<std::uint32_t>(out_.leaves.size() - 1), 0, Interval(0.0)});
    return {static_cast<std::uint32_t>(out_.tape.size() - 1), leaf.bounds};
  }
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sweep()]] - `calls` [EXTRACTED]
- [[Leaf_14]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27