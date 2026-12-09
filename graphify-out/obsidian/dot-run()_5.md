---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 272"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:254](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:254)

```cpp
  Surface run() {
    Cell root;
    root.size = units_;
    root.near_count = static_cast<std::uint32_t>(elements_.size());
    for (std::uint32_t e = 0; e < elements_.size(); ++e) near_.push_back(e);
    cells_.push_back(root);
    job_.report("looking for the surface", 0.0);
    grow({0});
    constexpr int kRounds = 10;
    for (int round = 0; round < kRounds && !job_.cancelled(); ++round) {
      job_.report("drawing the surface", static_cast<double>(round) / kRounds);
      find_crossings();
      place_corners();
      make_triangles();
      const std::vector<std::uint32_t> again = check_triangles();
      if (again.empty() || round + 1 == kRounds) break;
      std::vector<std::uint32_t> fresh;
      for (const std::uint32_t c : again) split(c, fresh);
      if (fresh.empty()) break;
      grow(std::move(fresh));
    }
    if (job_.cancelled()) {
      Surface none;
      none.note = "cancelled";
      return none;
    }
    write();
    return std::move(out_);
  }
```
<!-- context:end -->

## Connections
- [[dot-check_triangles()]] - `calls` [EXTRACTED]
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[dot-grow()_1]] - `calls` [EXTRACTED]
- [[dot-make_triangles()]] - `calls` [EXTRACTED]
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[dot-split()]] - `calls` [EXTRACTED]
- [[dot-write()_2]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Surface_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272