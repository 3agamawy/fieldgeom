---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L408"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .push()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:408](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:408)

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
- [[Leaf_1]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers