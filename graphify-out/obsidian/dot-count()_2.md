---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:143](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:143)

```cpp
  // How many placed solids the field would have. A file can make the expanded tree far larger
  // than itself, and every placed solid is a leaf of the program.
  bool count() {
    std::uint64_t total = 0;
    for (const std::uint32_t c : order_) {
      const io::Component& component = *at(c);
      std::uint64_t n = 0;
      if (component.part >= 0 &&
          static_cast<std::size_t>(component.part) < s_.import.parts.size()) {
        n = s_.import.parts[static_cast<std::size_t>(component.part)].model.solids.size();
      }
      for (const io::Occurrence& o : component.children) {
        if (usable(c, o)) n = add_capped(n, placed_[o.component]);
      }
      placed_[c] = n;
    }
    for (const std::uint32_t r : s_.import.assembly.roots) {
      if (at(r) != nullptr) total = add_capped(total, placed_[r]);
    }
    if (total <= kMaxPlacedSolids) return true;
    s_.diagnostics.add(
        Severity::Error, "scene.too_many_placements", SourceRef{}, 0,
        "the assembly places " +
            (total >= kCountLimit ? std::string("more than 4e18") : std::to_string(total)) +
            " solids, and the limit is " + std::to_string(kMaxPlacedSolids),
        "no field is built for this import");
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-at()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-usable()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[add_capped()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data