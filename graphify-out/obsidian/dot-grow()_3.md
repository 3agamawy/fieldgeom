---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 311"
location: "L335"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_311
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::grow` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:335](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:335)

```cpp
  static std::uint32_t grow(trial::Part& p, const std::vector<Box>& boxes,
                            std::span<std::uint32_t> some) {
    const auto at = static_cast<std::uint32_t>(p.nodes.size());
    p.nodes.emplace_back();
    const Box all = around(boxes, some);
    int axis = 0;
    for (int k = 1; k < 3; ++k) {
      axis = all.hi[k] - all.lo[k] > all.hi[axis] - all.lo[axis] ? k : axis;
    }
    const std::size_t half = some.size() / 2;
    std::nth_element(some.begin(), some.begin() + static_cast<std::ptrdiff_t>(half), some.end(),
                     [&](std::uint32_t a, std::uint32_t b) {
                       return boxes[a].lo[axis] + boxes[a].hi[axis] <
                              boxes[b].lo[axis] + boxes[b].hi[axis];
                     });
    // A single piece stands on both sides.
    const std::span<std::uint32_t> parts[2] = {some.first(std::max<std::size_t>(half, 1)),
                                               some.subspan(half)};
    for (int k = 0; k < 2; ++k) {
      const Box box = around(boxes, parts[k]);
      const std::uint32_t child =
          parts[k].size() == 1 ? parts[k][0] | trial::kIsPiece : grow(p, boxes, parts[k]);
      std::copy(box.lo, box.lo + 3, p.nodes[at].lo[k]);
      std::copy(box.hi, box.hi + 3, p.nodes[at].hi[k]);
      p.nodes[at].child[k] = child;
    }
    return at;
  }
```
<!-- context:end -->

## Connections
- [[dot-around()_1]] - `calls` [EXTRACTED]
- [[dot-grow()_3]] - `calls` [EXTRACTED]
- [[dot-part()]] - `calls` [EXTRACTED]
- [[Box_2]] - `references` [EXTRACTED]
- [[Part_19]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[span_25]] - `references` [EXTRACTED]
- [[uint32_t_57]] - `references` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_311