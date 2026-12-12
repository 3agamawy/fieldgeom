---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L545"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# .of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:545](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:545)

```cpp
  std::uint32_t of(compile::Op op, std::uint32_t a, std::uint32_t b, const Interval& c) {
    const Key key{static_cast<std::uint8_t>(op), a, b, c.lo(), c.hi()};
    return known.try_emplace(key, static_cast<std::uint32_t>(known.size() + 2)).first->second;
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-root()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Op_8]] - `references` [EXTRACTED]
- [[Shapes]] - `method` [EXTRACTED]
- [[uint32_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333