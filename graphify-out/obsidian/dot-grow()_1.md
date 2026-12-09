---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L311"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:311](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:311)

```cpp
  // Refines the given cells until none of them can hide anything: at most one smooth piece of
  // surface in a cell, or two or three that meet at a clear angle.
  void grow(std::vector<std::uint32_t> queue) {
    while (!queue.empty() && !job_.cancelled()) {
      std::vector<std::uint32_t> reached;
      std::vector<char> enough;
      std::vector<Vec3> centres;
      for (const std::uint32_t c : queue) {
        const std::uint32_t begin = static_cast<std::uint32_t>(near_.size());
        const bool ok = look(c);
        cells_[c].near = begin;
        cells_[c].near_count = static_cast<std::uint32_t>(near_.size()) - begin;
        if (cells_[c].near_count == 0) continue;
        reached.push_back(c);
        enough.push_back(ok ? 1 : 0);
        centres.push_back(centre(c));
      }
      // The engine's word: a cell that is farther from the surface than its corners reach is
      // empty, whatever pieces pass through it (a piece can lie inside the material).
      const std::vector<eval::Sample> s = field_.ask(centres, eval::Certify::None);
      std::vector<std::uint32_t> next;
      for (std::size_t i = 0; i < reached.size(); ++i) {
        const double reach = 0.8660254037844387 * unit_ * cells_[reached[i]].size;
        if (std::abs(s[i].value) - s[i].error_bound > reach * (1.0 + 1e-9)) continue;
        cells_[reached[i]].live = true;
        if (enough[i] == 0) split(reached[i], next);
      }
      queue = std::move(next);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-centre()]] - `calls` [EXTRACTED]
- [[dot-look()_1]] - `calls` [EXTRACTED]
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-split()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[size_3]] - `calls` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[vector_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179