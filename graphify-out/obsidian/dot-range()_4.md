---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 322"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:287](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:287)

```cpp
  void range(std::span<const Box3> boxes, std::span<Range> out) const override {
    const std::size_t n = std::min(boxes.size(), out.size());
    for (std::size_t i = 0; i < n; ++i) {
      const Interval r = field_range(*program_, IVec3(boxes[i]));
      out[i] = {r.lo(), r.hi()};
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Range_6]] - `references` [EXTRACTED]
- [[Reference]] - `method` [EXTRACTED]
- [[field_range()]] - `calls` [EXTRACTED]
- [[span_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322