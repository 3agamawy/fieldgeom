---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L311"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:311](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:311)

```cpp
  // ---- 4. what is at each end of a whole wall
  void ends(std::uint32_t g) {
    Wall& wall = walls_[g];
    if (!wall.whole) return;
    if (wall.to_apex) {
      const double apex = -wall.round.r0 / wall.round.k;
      const bool apex_low = apex < wall.rims[0].w;
      RoundEnd& at_rim = apex_low ? wall.end_hi : wall.end_lo;
      std::uint32_t& joined = apex_low ? wall.joined_hi : wall.joined_lo;
      (apex_low ? wall.end_lo : wall.end_hi) = RoundEnd::Apex;
      at_rim = end(g, wall.rims[0], apex_low, joined);
      return;
    }
    wall.end_lo = end(g, wall.rims[0], false, wall.joined_lo);
    wall.end_hi = end(g, wall.rims[1], true, wall.joined_hi);
  }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238