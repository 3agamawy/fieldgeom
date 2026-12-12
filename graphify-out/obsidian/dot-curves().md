---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L321"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .curves()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:321](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:321)

```cpp
  void curves() {
    std::map<std::vector<std::uint32_t>, std::vector<std::uint32_t>> known;
    std::vector<Curve> found;
    for (std::uint32_t a = 0; a < carriers_.size(); ++a) {
      for (std::uint32_t b = a + 1; b < carriers_.size(); ++b) {
        // Only where a piece with the one surface and a piece with the other come together.
        bool any = false;
        Box3 where{};
        for (const std::uint32_t i : users_[a]) {
          for (const std::uint32_t j : users_[b]) {
            Box3 both;
            if (!overlap(pieces_[i].box, pieces_[j].box, both)) continue;
            if (!overlap(both, grown(design_.bounds, 1.0), both)) continue;
            where = any ? hull(where, both) : both;
            any = true;
          }
        }
        if (!any) continue;
        found.clear();
        meeting(carriers_[a], carriers_[b], where, found);
        for (Curve& k : found) keep(std::move(k), a, b, known);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-keep()_2]] - `calls` [EXTRACTED]
- [[dot-meeting()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[grown()_2]] - `calls` [EXTRACTED]
- [[overlap()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20