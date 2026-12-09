---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 322"
location: "L300"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# field_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:300](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:300)

```cpp
Interval field_range(const Program& program, const IVec3& box) {
  if (program.tape.empty()) {
    return Interval::entire();
  }
  std::vector<Slot> slots;
  run(program, slots, [&](std::uint32_t leaf) {
    Slot s;
    s.f = compile::leaf_range(program, leaf, box).value;
    return s;
  });
  return slots.back().f;
}
```
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-range()_3]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322