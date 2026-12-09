---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .split()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:287](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:287)

```cpp
  void split(std::uint32_t c, std::vector<std::uint32_t>& fresh) {
    if (cells_[c].size < 2) return;
    if (cells_.size() + 8 > options_.max_cells) {
      out_.limited = true;
      return;
    }
    const std::uint32_t first = static_cast<std::uint32_t>(cells_.size());
    const Cell parent = cells_[c];
    cells_[c].child = first;
    cells_[c].live = false;
    for (std::uint32_t k = 0; k < 8; ++k) {
      Cell child = parent;
      child.size = parent.size / 2;
      child.x += (k & 1) != 0 ? child.size : 0;
      child.y += (k & 2) != 0 ? child.size : 0;
      child.z += (k & 4) != 0 ? child.size : 0;
      child.live = false;
      cells_.push_back(child);
      fresh.push_back(first + k);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_1]] - `calls` [EXTRACTED]
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[size_3]] - `calls` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[vector_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179